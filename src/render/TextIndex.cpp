#include "render/TextIndex.h"

#include "render/Document.h"
#include "render/PageCancellation.h"
#include "io/JobContext.h"

#include <mupdf/fitz.h>
#include <mupdf/pdf.h>

#include <QRegularExpression>
#include <QThread>

#include <algorithm>
#include <iterator>
#include <cstring>
#include <limits>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace mervin {

namespace {

bool isWordChar(QChar c)
{
    return c.isLetterOrNumber() || c == QLatin1Char('_');
}

bool isTrailingUrlPunctuation(QChar c)
{
    return c == QLatin1Char('.') || c == QLatin1Char(',') || c == QLatin1Char(';')
           || c == QLatin1Char(':') || c == QLatin1Char('!') || c == QLatin1Char('?');
}

QString normalizedWebUrl(const QString &raw)
{
    QString url = raw.trimmed();
    if (url.startsWith(QStringLiteral("www."), Qt::CaseInsensitive))
        url.prepend(QStringLiteral("https://"));
    return url;
}

} // namespace

TextIndex::TextIndex(std::shared_ptr<fz_context> baseCtx, Document *doc, bool geometry)
    : base_(std::move(baseCtx)), lifetime_(doc ? doc->lifetime() : nullptr), doc_(doc),
      geometry_(geometry)
{
    // Clone the base context so text extraction runs on its own context,
    // independent of the render workers (MuPDF's documented multi-thread model;
    // the shared store is protected by the base context's lock callbacks).
    if (base_)
        ctx_ = fz_clone_context(base_.get());
    // Text colours are not kept, so they need no colour management. The setting
    // belongs to this clone alone.
    if (ctx_)
        fz_disable_icc(ctx_);
    pageCount_ = doc_ ? doc_->pageCount() : 0;
}

TextIndex::~TextIndex()
{
    if (ctx_)
        fz_drop_context(ctx_);
}

namespace {

// The last character of `page` so far, or null before its first.
const fz_stext_char *lastChar(const fz_stext_page *page)
{
    for (const fz_stext_block *block = page->last_block; block; block = block->prev) {
        if (block->type != FZ_STEXT_BLOCK_TEXT)
            continue;
        for (const fz_stext_line *line = block->u.t.last_line; line; line = line->prev) {
            if (line->last_char)
                return line->last_char;
        }
    }
    return nullptr;
}

} // namespace

const TextIndex::PageText &TextIndex::ensure(int pageNo)
{
    static PageText empty;
    if (pageNo < 0 || pageNo >= pageCount_)
        return empty;

    if (auto found = pages_.find(pageNo); found != pages_.end() && found->second.ready)
        return found->second;
    if (loader_) {
        loader_(pageNo);
        return empty;
    }
    PageText &pt = pages_[pageNo];
    if (!ctx_ || !lifetime_) {
        pt.ready = true;
        return pt;
    }
    // Before the page is marked ready, so a page refused while a job holds the
    // document is read once the job lets go.
    const Document::ScreenQuery query(*lifetime_, "TextIndex::ensure");
    if (query.refused())
        return empty;
    std::unique_ptr<Document::Hold> hold;
    std::unique_lock<std::timed_mutex> screenGate;
    if (QThread::isMainThread())
        screenGate = std::unique_lock(lifetime_->mutex);
    else
        hold = std::make_unique<Document::Hold>(lifetime_, [] { return job::stopped(); }, false);
    if ((!QThread::isMainThread() && !hold->document())
        || !lifetime_->document || job::stopped())
        return empty;
    pt.ready = true;

    fz_page *page = nullptr;
    fz_stext_page *stext = nullptr;
    fz_device *device = nullptr;
    fz_device *cancelDevice = nullptr;
    fz_cookie cookie{};
    fz_var(device);
    fz_var(cancelDevice);
    fz_var(cookie);
    fz_var(page);
    fz_var(stext);
    // Declared before fz_try: a MuPDF error longjmps past the destructors of objects in its
    // block. `parts` is the text each widget's appearance added, as the last character before
    // and after it ran, with the widget's position in the page's widget list; `owners` maps
    // those characters to that position, by pointer because closing the device reorders
    // right-to-left runs within a line.
    struct WidgetPart
    {
        const fz_stext_char *before;
        const fz_stext_char *after;
        int widget;
    };
    std::vector<WidgetPart> parts;
    std::unordered_map<const fz_stext_char *, int> owners;
    fz_var(parts);
    fz_var(owners);
    // Text extraction loads the page and parses its content stream, both of
    // which touch the document's (non-thread-safe) object cache. Serialize
    // against the render workers via the document's access lock. Iterating the
    // resulting stext is in-memory and could run unlocked, but it is cheap, so
    // we hold the lock for the whole block for simplicity.
    std::lock_guard<std::mutex> docLk(doc_->accessMutex());
    fz_try(ctx_) {
        page = fz_load_page(ctx_, doc_->handle(), pageNo);

        // Page bounds may not start at the origin; the renderer shifts the
        // pixmap so its top-left is the transformed bound's min. Express text
        // coordinates relative to that same origin so the viewer's transform
        // (which assumes a (0,0)-based page) lines up exactly.
        const fz_rect bound = fz_bound_page(ctx_, page);
        const float ox = bound.x0;
        const float oy = bound.y0;

        fz_stext_options opts;
        std::memset(&opts, 0, sizeof(opts)); // default flags: ligatures expanded, whitespace normalised
        stext = fz_new_stext_page(ctx_, bound);
        device = fz_new_stext_device(ctx_, stext, &opts);
        cancelDevice = cancellablePageDevice(ctx_, device, &cookie);
        // An index without geometry, as Find's search uses, needs no widget ownership. With
        // geometry, fz_run_page() runs in its three parts, so the text is the same, and the
        // widgets one by one to see which text each adds.
        pdf_page *ppage = geometry_ ? pdf_page_from_fz_page(ctx_, page) : nullptr;
        if (!geometry_) {
            fz_run_page(ctx_, page, cancelDevice, fz_identity, &cookie);
        } else if (ppage) {
            fz_run_page_contents(ctx_, page, cancelDevice, fz_identity, &cookie);
            fz_run_page_annots(ctx_, page, cancelDevice, fz_identity, &cookie);
            // As fz_run_page_widgets(): an abort ends the widgets' part and goes no further, and
            // any other error is passed on.
            fz_try(ctx_) {
                int position = 0;
                for (pdf_annot *w = pdf_first_widget(ctx_, ppage); w && !cookie.abort;
                     w = pdf_next_widget(ctx_, w), ++position) {
                    const fz_stext_char *before = lastChar(stext);
                    pdf_run_annot(ctx_, w, cancelDevice, fz_identity, &cookie);
                    if (const fz_stext_char *after = lastChar(stext); after != before)
                        parts.push_back({before, after, position});
                }
            }
            fz_catch(ctx_) {
                cancelDevice->close_device = nullptr;
                fz_rethrow_unless(ctx_, FZ_ERROR_ABORT);
                fz_ignore_error(ctx_);
            }
        } else {
            fz_run_page(ctx_, page, cancelDevice, fz_identity, &cookie);
        }
        if (!parts.empty()) {
            // Characters are added at the end of the text, so before the close the text is in
            // the order the parts ran.
            std::size_t next = 0;
            int widget = -1;
            const auto beginsAfter = [&](const fz_stext_char *at) {
                if (widget < 0 && next < parts.size() && parts[next].before == at)
                    widget = parts[next].widget;
            };
            beginsAfter(nullptr);
            for (fz_stext_block *block = stext->first_block; block; block = block->next) {
                if (block->type != FZ_STEXT_BLOCK_TEXT)
                    continue;
                for (fz_stext_line *line = block->u.t.first_line; line; line = line->next) {
                    for (fz_stext_char *ch = line->first_char; ch; ch = ch->next) {
                        if (widget >= 0) {
                            owners.emplace(ch, widget);
                            if (ch == parts[next].after) {
                                widget = -1;
                                ++next;
                            }
                        }
                        beginsAfter(ch);
                    }
                }
            }
        }
        fz_close_device(ctx_, cancelDevice);
        // A page without widget text needs no runs: widgetAt() is -1 before the first.
        const bool owned = !owners.empty();
        int widget = -1;
        const auto noteWidget = [&](const fz_stext_char *ch) {
            const auto found = owners.find(ch);
            const int owner = found == owners.end() ? -1 : found->second;
            if (owner != widget) {
                widget = owner;
                pt.widgets.emplace_back(static_cast<int>(pt.text.size()), owner);
            }
        };

        for (fz_stext_block *block = stext->first_block; block; block = block->next) {
            if (block->type != FZ_STEXT_BLOCK_TEXT)
                continue;
            for (fz_stext_line *line = block->u.t.first_line; line; line = line->next) {
                const int lineStart = static_cast<int>(pt.text.size());
                for (fz_stext_char *ch = line->first_char; ch; ch = ch->next) {
                    int c = ch->c;
                    if (c < 0x20 && c != 0x09)
                        continue; // drop control characters
                    if (c == 0x09)
                        c = ' '; // normalise tabs to spaces

                    if (owned)
                        noteWidget(ch);
                    if (QChar::requiresSurrogates(c)) {
                        pt.text.append(QChar(QChar::highSurrogate(c)));
                        pt.text.append(QChar(QChar::lowSurrogate(c)));
                    } else {
                        pt.text.append(QChar(c));
                    }
                    if (geometry_) {
                        const fz_rect r = fz_rect_from_quad(ch->quad);
                        const QRectF box(r.x0 - ox, r.y0 - oy, r.x1 - r.x0, r.y1 - r.y0);
                        pt.rects.resize(pt.text.size(), box);
                    }
                }
                const int lineEnd = static_cast<int>(pt.text.size());
                if (lineEnd > lineStart) {
                    const fz_rect lb = line->bbox;
                    if (geometry_)
                        pt.lines.push_back(
                            LineSpan{lineStart, lineEnd,
                                     QRectF(lb.x0 - ox, lb.y0 - oy, lb.x1 - lb.x0, lb.y1 - lb.y0)});
                    pt.text.append(QLatin1Char('\n')); // line separator
                    if (geometry_)
                        pt.rects.push_back(QRectF()); // null rect for the separator
                }
            }
        }
    }
    fz_always(ctx_) {
        fz_drop_device(ctx_, cancelDevice);
        fz_drop_device(ctx_, device);
        if (stext)
            fz_drop_stext_page(ctx_, stext);
        if (page)
            fz_drop_page(ctx_, page);
    }
    fz_catch(ctx_) {
        // Keep whatever was extracted; pt stays marked ready so we don't retry.
    }
    if (job::stopped()) pt = {};
    return pt;
}

TextIndex::PageText TextIndex::snapshot(int pageNo)
{
    PageText page = ensure(pageNo);
    if (page.ready && !page.linksReady) {
        page.links = detectLinksInText(page.text, pageNo);
        page.linksReady = true;
    }
    return page;
}

const QString &TextIndex::pageText(int pageNo)
{
    return ensure(pageNo).text;
}

int TextIndex::pageTextLength(int pageNo)
{
    return static_cast<int>(ensure(pageNo).text.size());
}

int TextIndex::offsetAt(int pageNo, QPointF p)
{
    const PageText &pt = ensure(pageNo);
    if (pt.lines.empty())
        return 0;

    // Choose by vertical containment first, then horizontal distance. Overlapping table rows
    // can share a vertical band; horizontal tie-breaking keeps selection in the clicked column.
    int bestLine = -1;
    bool bestInside = false;
    double bestDy = std::numeric_limits<double>::max();
    double bestDx = std::numeric_limits<double>::max();
    for (int li = 0; li < static_cast<int>(pt.lines.size()); ++li) {
        const QRectF &b = pt.lines[li].bbox;
        const bool inside = p.y() >= b.top() && p.y() <= b.bottom();
        const double dy = inside ? 0.0 : (p.y() < b.top() ? b.top() - p.y() : p.y() - b.bottom());
        double dx = 0.0;
        if (p.x() < b.left())
            dx = b.left() - p.x();
        else if (p.x() > b.right())
            dx = p.x() - b.right();

        bool better;
        if (bestLine < 0)
            better = true;
        else if (inside != bestInside)
            better = inside; // a vertically-containing line always wins
        else if (inside)
            better = dx < bestDx; // among containing lines, nearest in x
        else
            better = dy < bestDy || (dy == bestDy && dx < bestDx); // else nearest in y, then x

        if (better) {
            bestLine = li;
            bestInside = inside;
            bestDy = dy;
            bestDx = dx;
        }
    }
    if (bestLine < 0)
        return 0;

    const LineSpan &ls = pt.lines[bestLine];
    for (int i = ls.start; i < ls.end; ++i) {
        const QRectF &r = pt.rects[i];
        if (r.isNull())
            continue;
        const double mid = r.left() + r.width() / 2.0;
        if (p.x() < mid)
            return i;
    }
    return ls.end; // caret after the last glyph on the line (before its '\n')
}

void TextIndex::wordBoundsAt(int pageNo, int offset, int *start, int *end)
{
    const PageText &pt = ensure(pageNo);
    const int n = static_cast<int>(pt.text.size());
    offset = std::clamp(offset, 0, n);

    int i = offset;
    if (i >= n || !isWordChar(pt.text.at(i))) {
        if (i > 0 && isWordChar(pt.text.at(i - 1)))
            i = i - 1; // click just past the end of a word selects that word
        else {
            *start = offset;
            *end = offset;
            return;
        }
    }
    int s = i;
    while (s > 0 && isWordChar(pt.text.at(s - 1)))
        --s;
    int e = i;
    while (e < n && isWordChar(pt.text.at(e)))
        ++e;
    *start = s;
    *end = e;
}

QString TextIndex::textRange(int pageNo, int start, int length)
{
    const PageText &pt = ensure(pageNo);
    const int n = static_cast<int>(pt.text.size());
    start = std::clamp(start, 0, n);
    const int end = std::clamp(start + length, start, n);
    return pt.text.mid(start, end - start);
}

int TextIndex::widgetAt(int pageNo, int offset)
{
    const PageText &pt = ensure(pageNo);
    const auto after = std::upper_bound(pt.widgets.begin(), pt.widgets.end(), offset,
        [](int value, const std::pair<int, int> &span) { return value < span.first; });
    return after == pt.widgets.begin() ? -1 : std::prev(after)->second;
}

std::vector<TextIndex::WidgetSpan> TextIndex::widgetSpans(int pageNo, int start, int length)
{
    const PageText &pt = ensure(pageNo);
    std::vector<WidgetSpan> spans;
    const int end = start + length;
    auto run = std::upper_bound(pt.widgets.begin(), pt.widgets.end(), start,
        [](int value, const std::pair<int, int> &span) { return value < span.first; });
    int widget = run == pt.widgets.begin() ? -1 : std::prev(run)->second;
    for (int at = start; at < end;) {
        const int next = run == pt.widgets.end() ? end : std::min(end, run->first);
        if (!spans.empty() && spans.back().widget == widget)
            spans.back().length += next - at;
        else
            spans.push_back({at, next - at, widget});
        at = next;
        if (run != pt.widgets.end() && run->first <= at)
            widget = (run++)->second;
    }
    return spans;
}

std::vector<QRectF> TextIndex::rangeRects(int pageNo, int start, int length)
{
    if (!geometry_)
        return {};
    const PageText &pt = ensure(pageNo);
    const int n = static_cast<int>(pt.text.size());
    start = std::clamp(start, 0, n);
    const int end = std::clamp(start + length, start, n);

    std::vector<QRectF> out;
    QRectF run;
    bool have = false;
    for (int i = start; i < end; ++i) {
        if (pt.text.at(i) == QLatin1Char('\n')) {
            if (have) {
                out.push_back(run);
                have = false;
            }
            continue;
        }
        const QRectF &r = pt.rects[i];
        if (r.isNull())
            continue;
        if (!have) {
            run = r;
            have = true;
        } else {
            run = run.united(r);
        }
    }
    if (have)
        out.push_back(run);
    return out;
}

std::vector<TextLink> TextIndex::detectLinksInText(const QString &text, int page)
{
    std::vector<TextLink> out;
    static const QRegularExpression rx(
        QStringLiteral(R"((?:https?://|www\.)[^\s<>()\[\]{}"]+)"),
        QRegularExpression::CaseInsensitiveOption);

    QRegularExpressionMatchIterator it = rx.globalMatch(text);
    while (it.hasNext()) {
        const QRegularExpressionMatch m = it.next();
        const int start = m.capturedStart();
        int length = m.capturedLength();
        QString raw = m.captured();

        while (length > 0 && isTrailingUrlPunctuation(raw.at(length - 1)))
            --length;
        if (length <= 0)
            continue;

        raw.truncate(length);
        out.push_back(TextLink{page, start, length, normalizedWebUrl(raw)});
    }
    return out;
}

std::optional<TextLink> TextIndex::linkAt(int pageNo, QPointF pagePoint)
{
    if (!geometry_ || pageNo < 0 || pageNo >= pageCount_)
        return std::nullopt;

    if (!ensure(pageNo).ready)
        return std::nullopt;
    PageText &pt = pages_.at(pageNo); // refused (see ensure()); find the links once it is read
    if (!pt.linksReady) {
        pt.links = detectLinksInText(pt.text, pageNo);
        pt.linksReady = true;
    }

    for (const TextLink &link : pt.links) {
        for (const QRectF &rect : rangeRects(pageNo, link.start, link.length)) {
            if (rect.adjusted(-1.5, -2.0, 1.5, 2.0).contains(pagePoint))
                return link;
        }
    }
    return std::nullopt;
}

void TextIndex::matchInText(const QString &text, int page, const QString &query,
                            bool caseSensitive, bool wholeWord, std::vector<TextMatch> &out)
{
    if (query.isEmpty())
        return;

    const Qt::CaseSensitivity cs = caseSensitive ? Qt::CaseSensitive : Qt::CaseInsensitive;
    const int qlen = static_cast<int>(query.size());
    const int n = static_cast<int>(text.size());

    int from = 0;
    while (from <= n) {
        const int idx = text.indexOf(query, from, cs);
        if (idx < 0)
            break;
        const int matchEnd = idx + qlen;
        bool ok = true;
        if (wholeWord) {
            if (idx > 0 && isWordChar(text.at(idx - 1)))
                ok = false;
            if (matchEnd < n && isWordChar(text.at(matchEnd)))
                ok = false;
        }
        if (ok) {
            out.push_back(TextMatch{page, idx, qlen});
            from = matchEnd; // count non-overlapping matches
        } else {
            from = idx + 1; // keep scanning for a word-boundary match
        }
    }
}

std::vector<TextMatch> TextIndex::search(const QString &query, bool caseSensitive, bool wholeWord,
                                         const std::function<bool()> &canceled)
{
    std::vector<TextMatch> out;
    if (query.isEmpty())
        return out;
    for (int p = 0; p < pageCount_; ++p) {
        if (canceled && canceled())
            break;
        const PageText &pt = ensure(p);
        if (!pt.text.isEmpty())
            matchInText(pt.text, p, query, caseSensitive, wholeWord, out);
    }
    return out;
}

std::vector<TextMatch> TextIndex::searchTexts(const std::vector<QString> &pages, const QString &query,
                                              bool caseSensitive, bool wholeWord,
                                              const std::function<bool()> &canceled)
{
    std::vector<TextMatch> out;
    if (query.isEmpty())
        return out;
    for (int p = 0; p < static_cast<int>(pages.size()); ++p) {
        if (canceled && canceled())
            break;
        if (!pages[p].isEmpty())
            matchInText(pages[p], p, query, caseSensitive, wholeWord, out);
    }
    return out;
}

std::optional<std::vector<QString>> TextIndex::pageTexts() const
{
    std::vector<QString> texts;
    texts.reserve(pageCount_);
    for (int p = 0; p < pageCount_; ++p) {
        const auto found = pages_.find(p);
        if (found == pages_.end() || !found->second.ready)
            return std::nullopt;
        texts.push_back(found->second.text);
    }
    return texts;
}

std::optional<qsizetype> TextIndex::textLength() const
{
    qsizetype length = 0;
    for (int p = 0; p < pageCount_; ++p) {
        const auto found = pages_.find(p);
        if (found == pages_.end() || !found->second.ready)
            return std::nullopt;
        length += found->second.text.size();
    }
    return length;
}

} // namespace mervin
