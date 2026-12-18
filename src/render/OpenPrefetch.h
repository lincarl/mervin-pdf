#pragma once

#include <QString>

#include <memory>

struct fz_context;

namespace mervin {

class Document;
class DocumentOpener;

// The document a launch shows first, opened on a background thread while the window
// is built and taken by the tab's open in RenderEngine::open.
namespace openprefetch {

// Opens `path` without a password through `opener`, whose context comes from `base`.
// Replaces a prefetch that nothing took.
void start(std::shared_ptr<DocumentOpener> opener, const fz_context *base, const QString &path);

// The first open of `path` without a password through `base` takes the prefetched
// document, waiting for it while its own job runs. It reports the prefetch's reading
// as the job's progress, and Stop gives up the wait. Null when there is none, the
// prefetch failed or the file changed since, and the caller then opens the file itself.
std::unique_ptr<Document> take(const fz_context *base, const QString &path, const QString &password);

// Drops a prefetch that nothing took.
void discard();

} // namespace openprefetch

} // namespace mervin
