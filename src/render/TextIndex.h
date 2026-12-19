#pragma once

#include <QRectF>
#include <QString>

#include <optional>
#include <functional>
#include <memory>
#include <vector>
#include <unordered_map>

// Forward declaration of the MuPDF context (defined in <mupdf/fitz.h>). Keeps
// the heavy MuPDF headers confined to render/ translation units.
typedef struct fz_context fz_context;

namespace mervin {

class Document;
struct DocumentLifetime;

// One match of a search query: a contiguous run of UTF-16 code units within a
// single page's extracted text. Page text never spans pages, so matches don't
// either.
struct TextMatch
{
    int page = 0;
    int start = 0;  // offset into the page's text (UTF-16 code units)
    int length = 0;
};

// One URL-shaped text run found in the extracted page text. `url` is normalized
// for opening (for example, "www.example.com" becomes "https://www.example.com").
struct TextLink
{
    int page = 0;
    int start = 0;
    int length = 0;
    QString url;
};

// Lazily cache MuPDF page text, character/line geometry and links for selection and case/whole-
// word search. Coordinates are unscaled, unrotated page points at 72 dpi.
// Owns a cloned MuPDF context, which may outlive the RenderEngine. Serialize calls; viewer and
// background search use separate indexes. On the screen thread a page reads as empty while a
// job holds the document or waits for it, and is extracted on a later call (see
// Document::ScreenQuery).
class TextIndex
{
public:
    // Without `geometry`, only the page text is kept, for an index that only searches.
    // Positions, rectangles and links then read as empty.
    TextIndex(std::shared_ptr<fz_context> baseCtx, Document *doc, bool geometry = true);
    ~TextIndex();

    TextIndex(const TextIndex &) = delete;
    TextIndex &operator=(const TextIndex &) = delete;

    int pageCount() const { return pageCount_; }

    // Full plain text of a page, lines joined by '\n'. Extracted lazily, cached.
    const QString &pageText(int pageNo);
    int pageTextLength(int pageNo);

    // Caret offset nearest a page-space point (for placing/extending selection).
    int offsetAt(int pageNo, QPointF pagePoint);

    // Word boundaries [start,end) around an offset (for double-click select).
    void wordBoundsAt(int pageNo, int offset, int *start, int *end);

    // Text of a [start, start+length) range on a page (for copy).
    QString textRange(int pageNo, int start, int length);

    // Highlight rectangles (page-point space) for a [start, start+length) range,
    // one merged rect per visual line the range covers.
    std::vector<QRectF> rangeRects(int pageNo, int start, int length);
    // The position in the page's widget list of the form widget whose appearance holds the
    // character at `offset` of page `pageNo`, or -1 when the page's content or another
    // annotation does. An index without geometry does not track widgets and gives -1.
    int widgetAt(int pageNo, int offset);
    struct WidgetSpan
    {
        int start = 0;
        int length = 0;
        int widget = -1; // widgetAt() of each character of the span
    };
    // [start, start+length) of page `pageNo` split where widgetAt() changes, in order.
    std::vector<WidgetSpan> widgetSpans(int pageNo, int start, int length);

    // URL-shaped text under a page-space point, if any.
    std::optional<TextLink> linkAt(int pageNo, QPointF pagePoint);

    // All matches of `query` across the whole document, ordered by (page, start).
    // An empty query yields no matches. Pages are extracted lazily and cached.
    std::vector<TextMatch> search(const QString &query, bool caseSensitive, bool wholeWord,
                                  const std::function<bool()> &canceled = {});

    // search() over page texts that are already extracted, indexed by page.
    static std::vector<TextMatch> searchTexts(const std::vector<QString> &pages, const QString &query,
                                              bool caseSensitive, bool wholeWord,
                                              const std::function<bool()> &canceled = {});

    // The text of every page, or nothing while a page is not extracted yet.
    std::optional<std::vector<QString>> pageTexts() const;
    // The length of all pages' text together, or nothing while a page is not extracted yet.
    std::optional<qsizetype> textLength() const;

    struct LineSpan
    {
        int start = 0; // [start, end) into PageText::text, excludes the '\n'
        int end = 0;
        QRectF bbox;   // page-point space
    };

    struct PageText
    {
        bool ready = false;
        QString text;                 // line-joined, includes '\n' separators
        std::vector<QRectF> rects;    // one per UTF-16 code unit in `text`
        std::vector<LineSpan> lines;  // visual lines, in reading order
        // Where the text of each form widget begins, as an offset into `text`, ascending,
        // with the widget's position in the page's widget list, or -1 where text of the
        // page's content or of another annotation begins.
        std::vector<std::pair<int, int>> widgets;
        bool linksReady = false;
        std::vector<TextLink> links;
    };

    // Transfer a fully extracted page to a UI-owned index. No worker shares its cache.
    PageText snapshot(int pageNo);
    void storePage(int pageNo, PageText page) { pages_[pageNo] = std::move(page); }
    void discardPage(int pageNo) { pages_.erase(pageNo); }
    bool pageReady(int pageNo) const { return pages_.contains(pageNo) && pages_.at(pageNo).ready; }
    void setPageLoader(std::function<void(int)> loader) { loader_ = std::move(loader); }

private:
    const PageText &ensure(int pageNo);
    static std::vector<TextLink> detectLinksInText(const QString &text, int page);
    static void matchInText(const QString &text, int page, const QString &query,
                            bool caseSensitive, bool wholeWord, std::vector<TextMatch> &out);

    std::shared_ptr<fz_context> base_; // see RenderEngine::baseContext()
    fz_context *ctx_ = nullptr; // cloned from the base context; owned
    std::shared_ptr<DocumentLifetime> lifetime_;
    Document *doc_ = nullptr;   // not owned
    int pageCount_ = 0;
    bool geometry_ = true;
    std::unordered_map<int, PageText> pages_;
    std::function<void(int)> loader_;
};

} // namespace mervin
