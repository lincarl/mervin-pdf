# Mervin PDF - Design and architecture

This document summarizes the current implementation for contributors. It focuses on
the components and data flows needed to understand the application. User-facing
behavior is described in [spec.md](spec.md).

## Technology

Mervin is a C++20 desktop application built with CMake.

| Component | Responsibility |
| --- | --- |
| Qt 6 Core, GUI, Widgets, Network, and PrintSupport | Native UI, printing, networking, and local IPC |
| Qt Linguist tools (lupdate, lrelease) | UI translation catalogs |
| MuPDF | Document parsing, rendering, text extraction, forms, annotations, and OCR |
| qpdf | Page operations, encryption, permissions, and measurement PDF output |
| toml++ | Settings serialization |
| Tesseract data through MuPDF | Local OCR language models |

MuPDF is built from source with Mervin's [patches](#mupdf-patches) and linked
statically. Windows also statically links qpdf, toml++ and their vcpkg library
dependencies using `x64-windows-static-md`.
Qt, its plugins and the Microsoft runtime remain dynamic. Linux packages bundle
the upstream Qt binaries and vcpkg's `x64-linux-dynamic` libraries under
`/usr/lib/mervin-pdf`, with a launcher in `/usr/bin`. MuPDF's archives bundle their own copies of libjpeg, FreeType, zlib
and Brotli, libraries that qpdf and Qt also use. On Windows, MuPDF's build prefixes
its JPEG symbols (`FZ_HIDE_INTERNAL_JPEG`). On Linux, `--exclude-libs` keeps every
MuPDF archive symbol out of the executable's dynamic symbol table, so the shared
libraries and Qt's plugins keep using their separate copies. The application is
licensed under AGPL-3.0; dependency notices are maintained in
[THIRD_PARTY_LICENSES.md](../THIRD_PARTY_LICENSES.md).

## Source layout

The build produces the static libraries `mervin_core`, `mervin_viewer`, and
`mervin_app`, plus the `MervinPDF` executable. Widget tests link the same
implementations as the application.

```text
src/
  main.cpp       application startup and single-instance handoff
  app/           process-level window and store ownership
  config/        paths and TOML settings
  dialogs/       application dialogs
  extract/       extract-plan model
  i18n/          UI language list, OS language matching, and catalog loading
  ipc/           process lock, local socket, launch handoff, and message framing
  merge/         merge-plan model
  net/           safe URL request and download helpers
  ocr/           language-model discovery and validation
  platform/      Windows and Linux integration
  print/         print ranges, sheet placement, raster plans, and the preview
  recent/        recent-file and per-file view-state stores, volume checks
  render/        MuPDF documents, rendering, text, tools, forms, and annotations
  security/      qpdf page, security, and measurement-output services
  session/       open-session and closed-tab state
  ui/            main window, viewer, tabs, panels, sidebars, theme, and icons
  update/        release checks, per-package downloads, and installing updates
```

`mervin_core` owns the document and service code that can be tested without Qt
Widgets. The executable owns windows, dialogs, and the coordination between user
actions and core services.

## Runtime ownership

The principal ownership tree is:

```text
main() / runUi()
├── QApplication
└── WindowManager
    ├── RenderEngine
    ├── recent, view-state, session, and closed-tab stores
    └── MainWindow(s)
        ├── outline, thumbnail, and comments sidebars
        └── TabPage(s)
            ├── Document
            ├── ViewerWidget
            │   ├── TextIndex, layout, and caches
            │   └── FormModel, AnnotModel, measurement, and OCR state
            └── tool panels
```

`WindowManager` is the process-level coordinator. It owns the shared render engine,
tracks every window, routes file-open requests, prevents duplicate tabs for the same
canonical path during normal opens, moves tabs between windows, and is the sole
writer of the shared recent, view-state, and session files. Queued jobs hold a
shared lifetime gate: document destruction clears its pointer under the gate lock,
waiting only for active document access. Rasterization of an independent display
list can finish afterward. A document, a render worker or a search can outlive the
engine (see Rendering and document access).

The explicit Duplicate to new window command bypasses normal path deduplication and
creates a second independent view.

A first-run main window starts at up to 1100 by 820 logical pixels, bounded to
90 percent of the available work area to leave room for native window decorations.
Qt restores saved geometry when creating a window. On Windows, opening a file
in a minimized window uses `SW_RESTORE` to restore the previous position and
maximized state. `WindowPlacement` fits new and growing windows to the work
area. An X11 window manager can report a new window's frame only with a later move,
after those fits, so a window fitted without a frame is fitted again once its frame is
reported. Other moves, also ones that change a frame already reported, as between
screens with different scaling, keep the window where it is. It ignores spontaneous show events and any native
resize that arrives while Qt still considers the window minimized.

The permanent document tab row follows its layout's minimum height, so a larger
application font does not squeeze its text into the old fixed-height row.

### Tab order across nested event loops

A tab's position changes whenever a tab in front of it arrives or goes, and tabs
arrive at any time. Session restore, late restore, Ctrl+Shift+T and other instances
open them from timers and answers. Code that keeps a tab across a nested event loop,
such as a question, a menu, a password prompt or a tab drag, therefore keeps the tab
itself, not its position, and finds its position again afterwards. The close
questions, the tab menu and the resume password prompt hold a `QPointer<TabPage>`,
and a drag out of the bar follows the page that `MainWindow` stores in each tab's
data of the visible bar (`DetachableTabBar`). A page's right-click menu closes when
another document takes the view, since its rows act on the document on screen and
its Save Page As on a page of the document clicked. Closing a window includes tabs
that arrived while its close waits. Close all tabs closes the tabs it recorded and
leaves newcomers. A single-tab close follows its tab across moves, while a window
close and Close all tabs skip tabs moved out. Quit includes newly opened windows.
Close rechecks edits before approval, so changing a tab after Don't save asks again.

A move within the bar is `QTabBar`'s own and follows the pressed position, so a tab
that arrives while the button is held can make it move the tab now at that position.
This can change tab order. New-file password prompts belong to a placeholder tab
that was already inserted, so they retain that tab's identity.

Removing a tab later, from a background answer, waits until the window can change
its tabs (`MainWindow::canChangeTabs`). That means no modal dialog or popup in the
application, no document operation or unload in the window, and no tab pressed or
dragged in any window. A modal dialog in one window therefore holds back changes in
the others too. Only a press on a tab counts as held input
(`DetachableTabBar::pressInProgress`), not Qt's application-wide button state. On
Windows that state stays held after a click on the title bar or a caption button
such as Minimize, as Windows sends no release (QTBUG-75678). Qt makes one up only
at the next mouse move over one of its windows. A new tab opened from Explorer
while Mervin was minimized or in the tray therefore stayed at Loading until then. `MainWindow::whenTabsCanChange` queues such a change and never runs it inside
the call. The window runs its queue in order on the next turn of the event loop,
after a mouse button release, after a modal window closes, when a document operation
ends (`MainWindow::OperationScope`) and on the one-second activity tick. A change
finds its tab and window again when it runs. Once a quit or restart closes a window,
it runs no more changes, and those still queued go with it. `MainWindow::openFile`
inserts its placeholder synchronously. Accepted picker choices and completed
downloads enter through `queueOpenPaths`; active session requests prevent admission.
A tab's operation that has ended shows its questions and errors through this
queue too, in the window that holds the tab by then (see Page and security
operations).

### Disk access off the UI thread

A file call on a drive or network share that stopped answering blocks its thread
until the system gives up, which can take minutes or never happen on a hard NFS
mount, and nothing can cancel it. The UI thread therefore hands disk work to
`background::start` (`io/Background`) and never waits for it. Results come back
through `background::post`, which drops them if the object that asked is gone.
Nothing joins these threads. Ordinary close requests first wait asynchronously
for user operations through `CloseFlow`. Once closing is allowed, a window or the
application can leave stuck work behind, and the process ends without running
static destructors while any is left (`main.cpp`). A stuck call keeps its thread, so
work is bounded by its caller, one task per drive or per user action, never one per
file. `background::SerialQueue` runs a caller's jobs one at a time on such a task,
so one that is stuck holds up only the jobs behind it, on one thread. Work that
nothing can tell to stop, such as a printer search, uses `background::startUnawaited`.
Exit gives it its own short wait before it destroys the application, and while it
still runs, the process ends without destroying the application or running static
destructors (see the printer search under Save and print pipeline).

Work that reads a document follows the same rule. The render workers, the find
search, OCR recognition and a tab's asynchronous load all run on background tasks,
and closing a tab, the OCR popup or a window never waits for them. Destroying a
`Document` waits for the work in it and closes its file, so a closing tab, and a tab
unloaded when its window goes to the tray or after a time inactive, hands its
document to `Document::closeInBackground`. Each close takes its own task: closing is
the user's action, one tab or window at a time. A tab's load runs in the tab's job
slot (`TabPage::Job`). A tab that stops waiting for its load, or closes, lets go of
it through `abandon()`, which never waits. A load still running closes what it opened
itself, on its own thread, and a document the load already read closes in the
background. Either way the load ends only after that close, and a file such as the
recovery copy of a tab that closed goes after it. A document on its way between
threads is an `OwnedDocument`, which closes in the background wherever it is dropped,
so a result that nobody takes never closes on the UI thread. Code that removes or
replaces the file next closes the document itself first. A recovery copy the document
has open is removed only after it is closed, as Windows cannot remove an open file.
Ordinary cleanup queues the manifest removal immediately. Recovery removals respect
the session outcome gate described below, preserving committed copies after
successful session end. Ordinary quitting waits for those removals within the time
it gives the app's own files (see Persistence).
MuPDF's Tesseract runs one recognition at a time in a process, so a canceled OCR
still finishing makes the next one wait its turn on its background thread. At
ordinary exit, `main.cpp` flushes only standard output and error before leaving with stuck work
behind, as flushing every C stream would wait for one that a stuck read of a document
holds. Successful session end skips this flush and the ordinary exit waits.

A tab follows and stops the job it started through a `job::State` (`io/JobContext`),
which the job makes current on its thread with a `job::Scope`. The code that reads and
writes document files reports each step to the current scope: `AtomicPdfWriter`,
`DocumentOutput::replace`, the qpdf sources in `PageOps`, `QpdfService` and
`MeasureExport`, and `RenderEngine::open`. A read names its file, a write its folder
and a commit the file it replaces, and the writers tick for each piece written, so the
tab can tell what it waits for and that a long write still answers. qpdf reads most of
a source only while it writes the output, so the qpdf sources (`security/QpdfSource`)
report their file again whenever a read follows a write, and `AtomicPdfWriter` reports
its folder again whenever a write follows a read (`job::switchTo`). A thread blocked
in a file call cannot be stopped, so a stopped job gives up at its next step and
starts no later commit. A writer asks `job::beginCommit()` right before
`QSaveFile::commit()`, which syncs the temporary file to disk and renames it. A stop
before that makes it discard its temporary file, and a stop after it answers
Committing and lets the commit finish. `job::DestinationLock` orders the writers of
one file in the process. A writer takes it before it opens its temporary file and
keeps it until the commit returned, so a newer write waits behind a stopped writer
that is still stuck instead of being replaced by it later. The key is `fileKey()`
(`recent/PathKey.h`), the canonical file, or the canonical folder and the name of a
new file, normalized by `normalizePathKey`. The writer computes it on its own thread,
and a writer that waits checks every 20 ms whether its job stopped, then gives up.
Outside a scope nothing is reported to a job and every step goes ahead, and two
writers of one file still take turns, also when one of them runs on the GUI thread.
Test hooks hold a step as a stuck disk would, make one fail, and count the steps
reported on the GUI thread. They act inside and outside a scope.

`FileProbe` (`io/FileProbe`) checks files for the UI: whether each exists, its size,
the mount it is on, and for a missing file whether its volume is attached and its
folder is still there (`FileFacts`). Each drive, share or mount gets one thread at a
time, which checks its files in order, so a share that stopped answering holds up
only its own files and never collects more threads. On Windows the volume is the
drive or share in the path. Elsewhere it is the deepest mount point above the path
(`mounts::answeringFolder`), and below an automount map or GVFS, the server's or
share's own folder. Every file is checked, and within one run of a thread, files in
the same folder with the same recorded mount share a volume check that found the
volume away, since an offline share can stall each check. An attached answer is not
reused, as a volume that went away meanwhile would then have files forgotten as
removed. A check is the file with the mount recorded for
it, which the volume check depends on. One already waiting is not queued twice, an
answer younger than the caller's limit is announced again rather than checked again,
and checks that a decision waits for, such as session restore's, go ahead of those
already waiting on their volume. `WindowManager` owns one probe for every window, so
each file is checked once whichever list shows it.

Before installing a PDF, `RenderEngine::open` reads the complete source in 64 KiB
chunks into a MuPDF buffer. It checks cancellation before and after each read and
ticks progress for each chunk. A stream error fails the open rather than accepting
partial bytes. `fz_open_document_with_buffer` gives the document its own reference
to those bytes, and the opener closes the source stream. Later page renders, forms,
outline, measurements, text selection and pointer lookups use the loaded bytes,
including after Stop waiting while the original drive still does not answer. The
existing document lifetime owns the buffer, and unloading releases it.

Each loaded document therefore keeps roughly its file size in additional memory,
and its first page waits until the complete read finishes. Allocation failure fails
the open, without a file-backed fallback that would restore lazy disk reads. Other
self-contained formats use the same buffer. Formats that need their containing
directory or a named file keep their existing path opener for compatibility.
Document save uses a full rewrite, so it does not need the original source stream.
Fresh opens and resumed tabs both preload on their worker.

Each `TabPage` groups one tab with its viewer, document when loaded, and retained
state when unloaded. Tab detachment and merging reparent this tab object rather
than reopening the file.

Open from URL creates its download folder, streams to a `QSaveFile` and commits
on one background worker. The reply and each write use a 64 KiB buffer, so a slow
drive stops further reads instead of queuing the download in memory. Cancellation
or window destruction abandons the worker without waiting for storage. It skips
remaining work when the current OS call returns, although a commit already in
progress may complete. The progress dialog stays available through the commit.
Only successful completion queues the local PDF through the background loader.

#### Disk access still on the UI thread

These still touch the disk on the UI thread and are planned work:

- Reads at startup before the first window, and the system file dialogs, which
  run on the UI thread by design.

The updater identifies this copy's installation on its disk worker, including
Windows registry reads and the Linux `$APPIMAGE` file check. Requests made while
that check is pending wait without blocking the UI and use the identified
provider. An open Settings dialog refreshes its update controls when detection
finishes, keeping unrelated edits.
Windows installer launches also run on that worker. Confirmed document windows
remain allocated but hidden until the launch returns, so a nested Settings dialog
can unwind safely. A separate installation notice continues to paint during the
launch, and the verified staging directory survives until the helper takes over
cleanup or the failed handoff restores the pending update.

Windows browser and Microsoft Store links dispatch their native shell calls to
workers. The UI thread still routes Qt URL handlers, so application handlers
remain on their owning thread. Windows folder launches already use the same
background shell-call pattern. Other platforms retain Qt's desktop integration.

### Opening a new tab

Every normal open creates or focuses a tab before returning. The initial key is the
absolute clean path, normalized for Windows case and separators without disk access.
The tab shows Loading and starts its worker even if it is not selected. The worker
resolves links, reads the source stamp and complete document bytes, loads embedded
measurements and caches whether it has form fields. A failed open stays in its tab
with a plain reason and Retry. The reader's own message remains the fallback for an
unclassified failure. Fresh failures are exempt from removed-file cleanup.
The shell claims its initial path in memory before reading, and its resolved path
before installation. An output reserved by a page tool keeps a reason and Retry
until that writer finishes or releases its reservation. A denied private result
closes in the background, and Duplicate follows its failure policy below.

A path match alone cannot reuse a loaded or edited tab. A fresh background read
compares the source's file and volume identity, size and precise timestamps with
the existing tab's captured version. Unchanged sources return to the existing tab;
replacements keep the new tab and preserve the earlier document and its edits.
The metadata must remain stable across the read. A replacement that needs a
password keeps its own prompt. Recovery manifests retain the optional identity
and timestamp precision while remaining compatible with older manifests.

The worker admits a fresh load's resolved canonical path before reading the file
and retains that admission until installation transfers it to the tab. Retry also
checks the known path before starting another read. The result waits in the tab's
job slot until its current window's tab-change queue can accept it. Reading has
finished at that point, so the placeholder returns to Loading and the slow-drive
clock stops. A load-generation check rejects old attempts, and a moved tab joins
its new owner's queue. If its previous owner is destroyed with a queued load,
password prompt or removal, the surviving tab queues that action in its new owner.
Before installation, the owner compares the resolved canonical
key against other tabs. It removes an ordinary duplicate newcomer without recording
history and focuses the existing tab only if the newcomer was still being shown.
The first accepted identity wins when aliases complete together. Independent
recovery copies keep their edited tabs even when their canonical source matches,
and use the original identity cached in their manifests. Successful opens
refresh the title and tooltip and record Recent with the page count. The session
contains placeholders too. Focusing a pending or failed placeholder does not record
an open in Recent. A failed fresh open keeps its reason and generation when selected
or moved, until Retry or an accepted password starts another attempt.

Stop waiting closes an ordinary fresh tab through the queue, without recording a
view state or adding it to Reopen Closed Tab. A result already stored closes in the
background, and a late result never installs. An initial open that adopted unsaved
recovery edits instead keeps its original path, snapshot and Retry, using the same
Stop behavior as a resume. Its recovery view and tools take precedence over fresh
viewer defaults and older stored view state.

All open/resume password prompts use Enter the password for the document, run
window-modal through the current owner's queue, and appear only for its visible,
selected tab. Cancel leaves an ordinary fresh failure with Retry. Duplicate to new
window carries its source view into the pending tab, including an unloaded source's
saved view. A failed Duplicate, including a canceled password prompt, removes only
that duplicate tab and closes its owning window if it is empty. Other tabs that
arrived meanwhile remain open.

## Startup and single-instance behavior

The first process acquires a per-user `QLockFile` and starts a `QLocalServer`
(`ipc::SingleInstanceServer`). `ipc::instancePaths()` builds both names. On Linux
and other Unix systems the folder for the lock file and the socket comes from what
is on disk, not from the environment, so that a launch from the desktop session and
one from ssh, cron or `sudo -u`, with or without `$XDG_RUNTIME_DIR`, take the same
lock. It is `/run/user/<uid>`, as systemd-logind makes it, if that is this user's
own 0700 folder and not a link. That folder is per user and /tmp cleaners do not
reach it. The group name hashes the uid instead of `$USER`. The socket is an
absolute path, and both files have the sticky bit, which keeps them from the
age-based cleanup that the XDG base directory spec allows in a runtime folder.
Without such a folder, or where the socket path is longer than Qt takes there, the
lock goes with the files it guards. It is in `instance-<host>` in the profile folder
that holds `config.toml`, `recent.json`, `viewstate.json` and `session.json`
(`ConfigPaths::configDir()`), for the default profile as for a `--profile` folder.
Launches that use the same profile folder take the same lock, whatever their
`$XDG_CACHE_HOME`, `$HOME` or `$TMPDIR`, and launches with different profile folders
share none of those files. Mervin makes the instance folder with mode 0700 and
leaves the profile folder's own mode as it is. One that already exists is used only
if it is this user's own 0700 folder and not a link. The host part keeps machines
that share a profile folder apart, as a lock that another machine holds never goes
stale. Qt needs a socket path to fit into the 108 bytes of `sockaddr_un` with two
bytes to spare on Linux, one for the terminating zero and one for abstract names, so
the longest path it takes is 106 bytes. Where the profile folder makes the path
longer, or where listening there fails because its file system holds no sockets, as
sshfs, vboxsf and some CIFS mounts, the lock and the carry file stay in the instance
folder and the socket goes to `mervin-pdf-<uid>` in /tmp, which is fixed, unlike
`$TMPDIR`. Anyone can create names in /tmp, so Mervin uses that folder only if it
created it or it already is this user's folder, not a link, with mode 0700. The
primary records where it listens in `<group>.endpoint` in the instance folder
(`ipc::recordEndpoint()`), so a launch that reaches the profile folder through
another path, as through a link, still finds it. If no folder takes the socket, or
listening fails in /tmp as well, the primary keeps the lock and listens nowhere, so
later launches open their files standalone, as beside a primary that does not
answer. Without a usable instance folder there is no lock, and each launch runs on
its own. Two launches of one profile that spell its folder differently, as a
relative and an absolute `--profile` path, form the same group because
`ConfigPaths` normalizes them before the group name is computed. Group naming also
resolves profile symlinks, including links in the existing ancestor of a profile
that has not been created yet. Windows hashes the current user's SID rather than
an environment username. Its lock and carry file live in the profile's
`instance-<machine>` folder, independently of `%TEMP%`, and its endpoint is a named
pipe. A new Windows instance folder gets a protected DACL for the current user and
SYSTEM. Existing folders must have a matching owner and private protected DACL;
reparse points are rejected. Failure leaves the process without shared-state
ownership. A Store copy and each `--profile` directory form groups of their own.

Subsequent launches send newline-delimited JSON containing file paths and open
behavior, wait for an acknowledgement, and exit. A launch first checks that the
process at the other end runs as the same user and sends nothing otherwise. Linux
compares the uid from `SO_PEERCRED`, and Windows compares the user SID of the pipe
server's process token, as the pipe namespace is shared by the whole machine. The
server runs its socket work on its own thread. It acknowledges each Open as soon as
it decodes the frame and keeps the Open until the GUI thread takes it, so a primary
that is still starting, or whose GUI thread waits for a profile folder or a dialog,
answers within milliseconds. The first-run window adds the files of waiting Opens to
those of the first window. `WindowManager` then takes them and opens each on a later
event-loop turn, as an earlier Open can show a nested password or error dialog.

`ipc::claimOrHandOff()` makes the launch decision. `start()` tells a lock held by a
live process apart from a lock that cannot be made. While a live process
holds the lock without answering, a launch tries to start and to hand off again for
up to `ipc::kLaunchWaitMs` (10 s, the five-second exit wait plus a margin). An Open
that a primary has taken over a connection without acknowledging it is never sent
again. A launch that gives up closes its connection, and a server that reads an Open
only after that drops it, so a primary that was stopped does not show the files of a
launch that opened them itself. On Linux the frame waits in the socket and the
server sees the end of the connection behind it. Qt's Windows pipes have no buffer,
so the launch's write is still pending when it closes, and closing cancels it. The
gap left is a launch whose deadline passes between the server's check and its
acknowledgement, which is a matter of microseconds. Once a quit is final, the
primary closes its endpoint and keeps the lock until its exit wait is over, so a
launch during that wait becomes the next primary and reads the last writes. If
writes of its own are still in flight when that wait ends, as on a profile folder
that stopped answering, the process never releases the lock
(`SingleInstanceServer::keepLockUntilExit()`). The next copy then waits while the
process lives, and takes the lock as stale once it has ended. QLockFile counts a
lock as stale when the process it names has ended or runs another program. On
Windows the open handle also keeps another process from deleting the file until
then. That copy can be the one `relaunch::startIfDue()` starts at once on Windows.
After the exit wait the process gives printer work 200 ms, or 3 s on X11 while
it owns the clipboard. If that work finishes, the process tears down the
application and gives other background work 200 ms before it ends. Otherwise
it skips teardown, so the copy normally waits well under
`ipc::kLaunchWaitMs`. A write stuck in a request the system cannot abort, as on a
FUSE or network folder that stopped answering, keeps the process from ending until
the request returns. A launch then waits `ipc::kLaunchWaitMs` and opens its files
standalone. On Windows the copy `startIfDue()` started does the same, and the
carried launches stay in the carry file for the next primary within
`relaunch::kCarriedMaxAgeMs`. On Linux that copy starts only after the process has
ended. While
Quit or a language restart is in progress, or an update asks about unsaved edits
before it closes the windows, `WindowManager` holds the Opens that arrive. If that
is cancelled, they open then. An ordinary close also holds them while every
remaining window has a window-wide close request. Cancel resumes those Opens; a
successful final window close carries them to the next process. Opens the server acknowledged
before a quit became final and that did not open go to `relaunch::carry()`. Before
the process lets go of the lock, `~WindowManager` writes them to `<group>.carried`
next to the lock, as UTF-8 JSON with mode 0600 (`relaunch::writeCarried()`), after
any a previous primary left there. Unreadable or malformed carry data is preserved,
and a new write refuses to overwrite it. Whichever copy next becomes the primary
reads that file when it takes over its server, under its lock. It returns the
launches only after removing the file successfully. This prevents repeat adoption
after a failed removal but is not a durable acknowledgement of opened tabs. A crash
between removal and opening can still lose them. It also takes the carry files in
the group's other folders whose lock no
live process holds, as a primary that ran in another folder leaves them (see
below). On Windows, it reads its current carry file first, then the preceding
username-based TEMP carry file if it can acquire that group's lock. Migration
requires current-user ownership of the TEMP folder and existing carry and lock
files. It rejects reparse points and ACL grants to principals other than the user,
SYSTEM and Administrators. Inherited legacy ACLs are accepted without changing
the protected owner-and-SYSTEM policy for new instance folders. The primary pins
the legacy directory and retains its lock through consumption. Unsafe paths,
live locks and unreadable or unremovable carry data remain untouched. Discovery
does not search historical TEMP locations, usernames or other profile aliases.
That is the copy `relaunch::startIfDue()` starts once the process has quit,
which is also the copy of a language restart, the copy an update starts, or a copy
the user starts first. No path goes on a command line or into the environment,
unless the carry file cannot be written. The launches then stay with `relaunch`,
and the copy that `startIfDue()` starts gets their files as arguments. They are
absolute paths, so the copy cannot read one as an option. On Windows QProcess builds
the command line itself and no cmd runs. On Linux the helper shell that waits for
this process gets them as positional parameters and passes them on with a quoted
`"$@"`, so it never parses them. A copy an update started before that write failed
cannot get them, so they are logged instead. A failed process start retains unwritten
launches and the pending-start state in memory for a retry. That state does not
survive process exit, and the command-line fallback preserves paths but not mixed
per-launch options or empty-window launches. A file older than 10 minutes
(`relaunch::kCarriedMaxAgeMs`), as one left by a copy that crashed, is removed
unread, as is one dated more than a minute ahead (`relaunch::kCarriedMaxAheadMs`),
which allows for a clock set back a little between the two copies. The age bound
leaves time for an installer between the two copies. At session end nothing is
written or started, so those files are lost with the session. On Linux `start()`
connects to the socket before it removes it, so a lock file that something deleted
while its primary runs does not make the next launch a second primary. The server
closes its socket before it releases the lock. QLockFile cannot tell whether a lock
file without content is stale, as a process leaves one that ended between making and
writing it, so `start()` removes such a file once it is 2 s old and tries again. On
Unix it does the same for any lock without a live holder. QLockFile does not let it
remove a file that a live process holds.

If a live process holds the lock but no primary takes the Open in that time, as
when the lock holder is stopped, the launch opens its files in a standalone process.
It shows no first-run window, restores no session, adopts no recovery copies, writes
none of `recent.json`, `viewstate.json`, `session.json` and `config.toml`, and has
no updater, as those belong to the lock holder. Preference and geometry changes
remain in memory through `Settings::setPersistenceEnabled(false)`. If no usable
lock or endpoint can be made, ownership is unknown. The same restrictions apply
to that uncoordinated copy, so it cannot overwrite another process's shared state.

While nothing holds this group's lock, `claimOrHandOff()` first looks for a primary
elsewhere. One of this version can listen in another of the folders above, as when
`/run/user/<uid>` appeared with a desktop login after it started from ssh.
`ipc::otherInstancePaths()` lists the group's paths in those folders that already
are this user's private folders, and creates nothing. On Linux, this includes the
preceding UID-based group hashed from the launch's noncanonical profile spelling.
An upgraded launch can therefore find an older primary that used the same
symlinked `--profile` path, including its remaining lock after its endpoint closes.
The current canonical group retains precedence. This does not discover a different
historical alias that the launch was not given. A copy that holds the lock in
one of them and does not answer there is starting or in its exit wait. The launch
waits for it as for a holder of this group's lock, within the same
`ipc::kLaunchWaitMs`, and hands off once it answers. On Linux, copies built before
these locations moved listen in the temp folder, under a group name hashed from
`$USERNAME` or `$USER` (`ipc::legacyEndpoint()`). That is upgrade support, to be
removed once such copies are no longer expected. Each is offered the Open in the
same protocol, after the same check that the process runs as this user. The lock
check (`ipc::lockHeldByLiveProcess()`) only reads the lock file, so it never makes a
lock another launch could see. Only this user's processes write locks in these
folders, so it counts a lock as held only while the process the file names lives and
this user can signal it. A lock does not count if its process ID now belongs to
another user, root or the kernel, if it comes from another machine ID or an earlier
boot, or, on Linux, if that ID now runs another program of this user. A process of
this user whose program cannot be read still counts, as one whose last thread waits
in a stuck file system call after the rest of it ended. A file without content
counts as held for 2 s while its maker writes it. A copy of this version that holds
the lock gets the launch with the whole wait, and the other folders and an older
copy are not asked. If one of them takes the Open, the launch exits. If it takes the
connection but does not answer within the wait, it keeps the Open, so the launch
opens the files in a standalone process, as beside a primary of this version that
does not answer. An older copy, which has no rule to drop such an Open, shows the
files as well once it runs again. If nothing answers, the process is another user's,
or it closes the connection without an acknowledgement, as a quitting copy does, the
launch goes on as above. The reverse case cannot be fixed in the older code. An
older copy that cannot discover the newer group starts a second primary until one
of them exits. Windows probes the current endpoint first, then the legacy
environment-username endpoint before trying to acquire the new lock, with the same
SID peer check. This supports new-to-old handoff only;
an already released copy cannot discover the new SID-based endpoint.

Session restoration creates the tab list but opens only the selected document. Other
restored tabs load when selected. Restoring a tab preserves Recent order and its
last-opened time, and does not re-add a document removed from Recent. Explicit file
opens still update Recent, including command-line opens that use a recovery copy.

Before the first window is created, a background thread starts to open the last
command-line file, which takes the view (`openprefetch`). The window is shown
without waiting for it or for any other document check, and command-line files
create their placeholders at once. The first load of that path through the same
engine without a password takes the document, waiting for it as its own read and
passing on its progress and Stop. Stop then ends the load without reading the
file. A failed read or a source stamp that changed since leaves the load to read
the file itself. A file that opens from a recovery copy starts no such read, and a
read that nothing takes is dropped after 10 seconds. Staged batches finish when their shells are queued,
so a command-line read that stopped answering cannot delay session restore. The
development-only `--quit-after-startup` option separately waits for requested loads
after both shell batches are queued, so startup timing still measures usable documents.
The session's batch places each restored tab right after the last tab in the bar that
the session saved before it, or first when there is none (`insertIndexForSaved`).
Saved tabs therefore keep their relative order, and a command-line file that the
session also lists stays where its own batch opened it.
`WindowManager::restoreSession` has `FileProbe` check each saved path
(`SessionStore::filesToCheck`) and waits, with the window live, until every check has
answered or `kRestoreWaitMs` (1.5 s) has passed. `SessionStore::prepareRestore` then
decides from the answers, without touching the disk. A file that is there is
restored. A missing file whose folder is still there on an attached volume was
deleted, moved or renamed and is dropped. Any other missing file gets no tab. Its
volume is away, as for a detached drive, an offline network share or an unmounted
volume, or its folder is missing, which can be a share mounted where the volume
check does not look. A file whose check has not answered in time counts as away
too. The file stays in `session.json` under `unavailable`, next to `open`, with the
date it was first found missing. If its check answers later in the same run, a file
that is there opens as an unloaded tab, placed the same way once the session's other
tabs are in, without taking the view unless the window shows no document yet. One
gone from its folder is dropped. The session is not saved from the start until its
documents are queued (`WindowManager::holdSession`), so nothing the restore has not
decided on yet can be lost. A document the user opens during the wait keeps the
view, as a command-line file does, and a command-line file with a recovery copy
opens from that copy.
`WindowManager::updateSession` writes the kept entries back without checking the
disk. An entry leaves the list once its file is open in a tab. A later start that
finds the file reopens it after the other restored tabs. Entries expire 30 days
after that date, without a disk check. With session restore off, the saved session
is not loaded and nothing is kept. Restored tabs take the canonical paths the
session stores, so creating them does not touch the disk either.

`WindowManager` owns the system tray lifecycle. With Close to tray enabled, a window
close hides that window without destroying its tabs. Tray actions restore windows
or explicitly quit, including the usual unsaved-edit checks. Disabling Close to tray
or having no available system tray preserves normal window closing. The process
exits when its final window is actually closed. A file-open handoff can bring a
hidden window back without creating a second copy of its document.
Closing one window while others remain saves the surviving tabs to the session
immediately. Closing the final window or choosing Quit saves the complete final
session for the next start and keeps it while the windows are destroyed.

On Windows, `commitDataRequest` uses a direct connection to
`WindowManager::prepareSessionEnd`. `sessionend::RecoveryWrite` counts scheduled
loaded Save and edited unload snapshots independently of their tab or GUI job slot.
Admission and the initial count share one mutex, so a worker created before its
first document Hold is included. The worker releases protection when its recovery
manifest commits, or when failed or canceled work ends. Ordinary unsaved tabs,
copies, exports, printing, original replacement and reopening do not start a grace
period by themselves.

The callback closes snapshot admission and polls memory state without processing
GUI events, showing dialogs or accessing files. It uses a 3900 ms monotonic budget,
leaving 100 ms within the four-second limit for returning. This bounds Mervin's
wait, but an OS scheduling delay can still postpone the callback's return. The
callback allows session end when snapshots settle or the deadline expires. Edits
without a committed recovery manifest can be lost. Repeated queries reuse the
answer. The single-instance server keeps acknowledging launches on its own thread
meanwhile. Their files wait with the other accepted opens and open after a
cancellation, and are lost if the session ends. A native WM_ENDSESSION filter resets
admission after cancellation and retains it after successful end.
Queued tab changes and dialogs wait for that outcome too. Cancellation posts their
resumption for the next GUI turn, after Qt has restored Windows input handling.
The successful session path skips the normal five-second close/write budget,
restart and background-settlement delay.

Completed Security and Merge results, retained Security choices and document-load
reactions enter the tab-change queue before checking final shutdown. Accepted
Security and Merge requests preserve any already captured destination consent
through pending session end. Accepted document passwords, Open picker choices,
completed URL downloads and output-open confirmations also wait in that queue.
Cancellation delivers eligible continuations in their surviving owner without
replacing the approved destination snapshot or repeating downloads. Load
continuations reject stale generations. Successful session end keeps them suppressed until
their owners are destroyed. These operations add no recovery grace.

Startup batches retain both pending documents and their completion callbacks.
Confirmed late restores, Reopen Closed presses and accepted IPC path batches also
wait for the session outcome. Cancellation resumes this manager-owned work on a
coalesced GUI turn, retaining path order and each batch's window behavior. Reopen
starts a fresh file check so an expired pre-cancellation timer cannot consume its
press. Closed restore targets stay closed. These continuations add no recovery
grace and remain suppressed after successful session end.

Qt 6.12 normally flushes every buffered C output stream after its logoff callback.
A writer holding a stream lock can extend that wait beyond our deadline. The native
filter forwards logoff queries for existing Qt windows back through Qt with only
`ENDSESSION_LOGOFF` removed. It returns Qt's exact result and preserves the other
flags, input suspension, process-wide callback and normal `WM_ENDSESSION` handling.
This avoids the global flush without replacing Qt's session manager. Native
helper windows and non-logoff queries retain their normal handling.

Before a worker deletes a committed pre-adoption recovery, it atomically rearms
its protection. If a session request already started, the worker keeps the copy
and waits for the OS outcome. Cancellation permits deletion. Successful end keeps
the discoverable copy for startup. `appfiles::removeRecovery` gates adopted
recovery removals on its writer thread against an already active OS request.
Superseded Unload cleanup uses the same `sessionend::beginRecoveryRemoval` gate
after the old document closes and its retained readers finish. It removes the PDF
before the manifest, and keeps the manifest if PDF removal fails. Neither path
adds snapshot protection. Cleanup admitted before the query remains ordinary
cleanup, so obsolete copies do not add grace after a newer recovery or the original
is durable. File calls occur outside the registry mutex. Ordinary appfiles jobs
keep their existing behavior.

The development-only `--profile <directory>` option redirects application files and
Qt settings, and gives the process a separate single-instance identity. Tests and
manual checks use it to avoid touching normal user state.

## UI languages

The UI text is written in English. Every other language has a Qt Linguist catalog,
`i18n/mervin_<id>.ts`, named by locale ID (`sv`, `zh_CN`, `zh_TW`) or the explicit
Montenegrin app ID `cnr`. In
`CMakeLists.txt`, `qt_add_translations` compiles each catalog into `mervin_core`
as `:/i18n/mervin_<id>.qm`, so every package and test carries them without install
rules. The build embeds a separate standard-widget catalog (`qtbase_<id>.qm`).
It uses Qt's catalog where available and reviewed `i18n/qt/` supplements for missing
languages or widget contexts. Configure stops when neither exists. The loader
installs Qt's catalog, its supplement, then the app catalog, so app translations
take precedence while upstream internal diagnostics remain available. `lrelease`
runs with `-nounfinished`, so a message not yet marked finished shows in English
rather than as a draft. `mervin_en.ts` holds only the English plural forms of `%n`
strings. [TRANSLATING.md](TRANSLATING.md) covers updating catalogs and adding a
language.

`i18n::availableLanguages()` lists the compiled catalogs and `i18n::apply()`
installs one. `main()` applies the language before it builds any window, because
widgets set their text once, when they are built. It takes `--language <id>` for
that run, otherwise the `ui_language` setting; an unknown ID shows English. While
`ui_language` is empty, the first-run window (`FirstRunDialog`) asks for the
language before the first main window. As the only window open, it follows a
change at once through `LanguageChange`, and it opens the files of launches that the
server acknowledges meanwhile with the first main window.

`LanguageCombo` in Settings and the first-run window keeps the language codes
available for keyboard navigation. It sizes the closed field from the selected
name, including any taller fallback font, and asks the layout to update when
the selection changes. The popup list gets its source model on first open.
Until then a style change on the hidden list cannot lay out the other scripts.
The open list reserves space for the widest name and the tallest row.

The first-run window also offers **Download OCR**, checked by default. Continue
saves the display language before scheduling one background download attempt for
each matching OCR model. This first-run choice takes effect without a restart.
Closing the first-run window keeps the display language but skips the downloads.

The other windows never retranslate. When Settings picks a different language, OK or
Apply saves it and `WindowManager::restart()` closes every window as Quit does, so
unsaved documents still prompt and cancelling one cancels the restart. `relaunch`
then starts the new copy from `main()` once the single-instance server is gone. That
copy also opens any launches carried (see above). On Linux it waits until this
process has exited. From an AppImage it starts the AppImage file, and a `--profile`
run keeps its profile.

`i18n::suggestedLanguage()` pre-selects the first-run language. It walks
`QLocale::uiLanguages()` in order and takes the first catalog with the same
language and script, preferring the same territory, so zh-HK picks the zh_TW
catalog and de-AT a de one. The first tag of a language decides its script. Qt
ends a Taiwan list with a bare "zh" (zh-Hant-TW, zh-TW, zh-Hant, zh) and turns the
"zh" in Debian's and Ubuntu's `LANGUAGE=zh_TW:zh` into zh-Hans-CN. Both mean
Simplified Chinese, so they are skipped after a Traditional tag. Nothing matching
gives English.

Only text is translated. Mervin never calls `QLocale::setDefault`, so `QLocale()`
stays the OS regional format whatever the UI language. Recent and Settings format
their dates and file sizes with it. The annotation card shows its date as
`yyyy-MM-dd` in every language. Measurement values, zoom and page ranges keep
their fixed, locale-independent format, and unit symbols, settings keys, log
output and text written into PDFs stay as they are. `apply()` also sets the layout
direction from the language. For Simplified Chinese, Traditional Chinese, Japanese
and Korean, it adds an installed font for that language as the fallback for Han text and the relevant
kana or Hangul script. Otherwise Han text can fall back to a Japanese font with
different glyph shapes. These languages and Arabic and Thai also use an installed
primary font for their script, preventing standard
controls from sizing taller text with Latin-only font metrics. Font size and
weight remain unchanged; switching back restores the original font families.

## Inactive documents and memory

`unload_inactive_minutes` defaults to 30 and accepts whole minutes up to 10080. Zero
means Never and disables both timed unloading and unloading when closing to the
tray. `close_to_tray` defaults to true and controls window hiding separately.
Activity tracking keeps the selected document in a visible, non-minimized window
loaded even without keyboard focus. Background tabs, documents hidden by Recent,
and documents in minimized or hidden windows become eligible after the timeout.

Suspension preserves the tab identity and view state while releasing its document,
rendered pages, extracted text, geometry, and editing models. It cancels outstanding
render and search work so old results cannot repopulate a suspended viewer or replace
the resumed document's state. Closing to the tray requests suspension immediately
unless the interval is Never. Selecting a suspended tab reloads it asynchronously.
A tab busy with an operation (see Page and security operations) keeps its document.
Closing a tab abandons its housekeeping load without waiting. Choosing Save in the
close question writes the retained recovery copy on a worker without loading the
document. Explicit Save uses the same path for an unloaded edited tab. Stop or
failure cancels the close and retains its edits. Operations that need a loaded
document remain unavailable until its load finishes.

An unloaded or loading tab shows a placeholder on the page canvas, with its own canvas
tokens for text and buttons in both themes. A load shows "Loading" at once. The tab
polls what its job reports every 250 ms, and after 2 s without progress
(`TabPage::kSlowMs`) the placeholder names the document and the folder the load reads,
"Opening plan.pdf from /nas/docs. The drive is not answering.", with Stop waiting. The
folder is the recovery folder when the load reads the recovery copy. The folder wraps
after each separator that ends a folder name, also on Windows, but a line never ends
on the separators a path starts with or on the ellipsis of a shortened part. A name or
folder with a piece still too wide for a line is shortened in the middle, each only as
far as it needs. Both are bidirectional isolates, so a path keeps its order in a
right-to-left language. Stop waiting never waits. The tab shows "Document is
unloaded." with Retry, keeps its recovery copy, and selecting it does not load it
again until Retry. The read goes on until the drive answers, because a thread in a
file call cannot be stopped, and then closes what it opened. Retry while it still
reads takes it back instead of starting another read, so a tab keeps at most one read
waiting for the drive. A document that a load had already read when the user stopped
closes in the background. A read that Retry starts while the stopped load still closes
what it read waits for that close.

A clean document releases immediately. An edited document or unfinished measurement
schedules a worker that writes a local recovery snapshot with its forms, annotations,
measurements, and manual scales. The activity tick returns after scheduling, while
the tab remains resident and busy. The worker captures the live PDF under a
stop-aware `Document::Hold`, then releases document access before embedding
measurements and committing the version-1 manifest. The UI adopts the completed
recovery files and closes the original document in the background. The tab retains
its logical path and dirty state, and the snapshot preserves PDF encryption.
Passwords remain in memory, never in the recovery metadata or settings.

Selection and the first document reservation share the job mutex. Selecting before
that reservation cancels unload and restores the live tab immediately. Selecting
afterward lets the worker finish, keeps the same live document, and discards the
new recovery files. Stop during a reservation keeps the existing locked notice
until the drive answers. Closing silently stops this housekeeping job and never
waits on the UI thread. Snapshot failure leaves the live document available and
reports through the tab's current window. Reload failure keeps the tab and its
saved recovery state for retry.

`WindowManager::closeRemovedTabs` closes loaded and unloaded idle tabs without
unsaved edits after a native metadata lookup confirms absence. Access and I/O
errors do not prove deletion. The mount recorded by the session or Recent must
remain attached, and the nearest surviving parent must belong to the source's
captured volume. This permits deleting a whole temporary folder while preserving
tabs when another drive takes the same letter. A never-loaded tab without captured
identity retains the older parent-folder requirement. Tabs with unsaved edits
reload from their recovery snapshot and stay. The check runs on window activation and
after a failed asynchronous reload, on its own worker thread, since network paths can
stall. Each file found gone is reported at once, not after the other files. The window then removes the tab on the UI thread without a prompt, a
view-state write or a reopen history entry, and without touching the disk. While the
window cannot change its tabs (see Tab order across nested event loops), or older tab
changes still wait in its queue, it keeps the tab and queues the whole check again
behind them. Results also validate the original tab, load generation and source
metadata before closing. Windows in the tray keep their tabs until shown. Each
automatic close displays a translated status message. Removing a tab never leaves the Recent
screen, and moving a tab between windows saves the session once, after the move, so
the document keeps its recorded mount.

The shared MuPDF store and allocator can retain memory after individual objects are
released, so process resident memory is not the sum of the live tab caches.

## Rendering and document access

`RenderEngine` owns one base MuPDF context and a small worker pool. Each worker uses
a cloned context, which is MuPDF's supported multithreaded pattern. Requests are
processed newest-first so pages that just became visible take priority. The workers
run on `background::start` tasks and deliver results through `background::post`.
`shutdown()` stops them without joining, so a worker stuck reading a document from a
share that stopped answering cannot hold up a closing window or the end of the
process. Workers, documents, text indexes and OCR services can therefore outlive the
engine. Each keeps the base context alive and drops its own clone first: MuPDF frees
the base context's memory before the parts it shares with its clones, so the base
must be the last of them dropped. `RenderEngine::opener()` clones a context on the
UI thread for an open that runs later on another thread.

All these contexts share one MuPDF resource store. Unpatched MuPDF 1.28 reads a store
entry it has found after it releases the store lock, so a call that frees an entry
another thread has just found hands that thread freed memory. Mervin's build reads the
entry while it holds the lock (see [MuPDF patches](#mupdf-patches)). Eviction by
size takes only entries that nothing else holds. MuPDF runs it when the store is full,
and `fz_shrink_store` runs it on request. A lookup takes its reference before it
releases the lock, so eviction by size never frees an entry another thread has found.
`fz_empty_store`, `fz_filter_store` and `fz_remove_item` free entries whatever their
references, and the application never calls them.

A closed document can leave decoded images and colour links in the store. A PDF
purges the glyph cache when it closes, but other formats do not, and a render that
finishes after the close adds glyphs again, each of which keeps its font. The
activity check observes `Document::completedCloses()`, which advances only after
background destruction finishes, and requests `RenderEngine::scheduleCacheTrim()`.
It coalesces those requests and posts one trim after the render queue and active
workers become idle, even while another document stays loaded. This frees closed
document resources but also discards warm resources for surviving documents,
which their next render rebuilds. While no document is loaded, each activity check (`WindowManager::checkDocumentActivity`,
which runs every second) calls `RenderEngine::trimCache()`. The trim shrinks the store
with `fz_shrink_store`, lowering the target in steps of 1% of the store's limit so
that freeing thousands of entries takes linear time, and purges the glyph cache, which
hands out glyphs under its own lock. Both are safe while workers render. MuPDF itself
still frees entries in use when a PDF closes, because it filters the document's
pattern tiles out of the store while that document's display lists may still
rasterize. The first and third patches keep a tile that a worker has just found or is
storing valid. The second keeps the direct object keys of different documents apart,
so one document no longer finds another document's entries that depend on that
document or reads its cross-reference index (see [MuPDF patches](#mupdf-patches)).

A single MuPDF document handle is not safe for concurrent access. `Document`
therefore provides an access mutex used while loading pages, parsing content,
extracting text, reading geometry, or changing PDF objects. Workers build display
lists while holding that mutex, then rasterize the independent lists in parallel.

Work on other threads locks the document's lifetime gate (`DocumentLifetime`) before
the access mutex, never after it. A background job that uses a document a tab shows
takes `Document::Hold`, which locks only the gate, and then calls `Document`'s
methods, which each take the access mutex. The hold waits for the gate in 20 ms
steps and gives up when its job stops or the document has closed. The gate is not
recursive, so the holding thread releases the hold before it reads the document
through a `TextIndex` or OCR, destroys it or waits for it to close. Render workers
wait for the gate in the same steps and drop a request canceled meanwhile, so a
held document does not keep the two to four workers from other tabs once its tab
has canceled its requests. Text extraction uses the same stop-aware gate acquisition.
OCR retains its own queue and lifetime handling.

Viewer queries use one serial `ViewerQueries` queue per viewer. Only requested
pages are parsed. Page snapshots contain plain text geometry, form fields,
annotations, resolved links, KiCad properties and measurement metadata. The UI
owns the transferred values and retains 24 page snapshots, or the visible set
plus a newly requested interaction page when that set is larger. Geometry has
one cached page, and form, annotation and text caches allocate entries only for
requested pages. Outline loading, comments listing and keyboard form traversal
also run on the worker. The latter two process one page at a time and retain only
the list output. Form focus alone does not start a whole-document traversal.

A missing snapshot defers the complete mouse gesture in page coordinates. Once
ready, the viewer replays the gesture against the current layout. Tool changes,
rebinding and hiding reject obsolete gestures. Missing search destinations and
sidebar selections retain their navigation intent. Copy and markup explicitly
read the selected range page by page, so cache eviction cannot truncate them.
Read cancellation and model revisions reject stale results. Text and geometry
parsing check cancellation on the parsing thread between device operations.
Individual native calls can still take time to return, without blocking the UI.

Viewer form and annotation mutations use the same serial queue as reads. A
pending-edit fence is acquired before queueing. Save and print `Document::Hold`
users, and background destruction, wait for this fence before accessing or
closing the document. An edit owns this lifetime protection while its methods
take their access locks, so text extraction never nests a nonrecursive lifetime
gate. Pausing cancels reads but retains accepted edits. Dirty state includes
accepted edits immediately. Worker results refresh sibling fields and rasters,
while an editor's last synchronized value protects newer uncommitted typing. A form
edit reads back the fields of every page whose data the viewer holds, that has an
editor, or that is being read again (an edit drops the edited pages' text, so they are
read again), so a shared field's editor on a page still being read follows the edit.

Legacy synchronous model callers retain `Document::ScreenQuery` refusal while
another job holds or waits for the document. The viewer uses cache-only model
reads and queued mutations, so this guard cannot silently discard its edits.
The thumbnail sidebar and the strip of the Extract and Delete Pages dialog render on
the UI thread through the same guard. While a job holds the document, they try the
pages in view again every 100 ms until they render or leave the view. These retries
expect the refusal, so it is counted but not logged; other refused callers log a
warning. Neither tries a page that failed to render again until its document (for the
strip, its source) changes; an edit that changes pages gives the sidebar a new document.
The strip, whose thumbnails follow the display scale, also tries again when that scale
changes; a screen with the same scaling changes nothing. A refusal while a job holds the document is not a failure. A page that shows in several
strip cells fills all of them once rendered.
`isPdf` and form presence are immutable facts resolved during document opening.

Each render request carries the requesting viewer's identifier, view epoch, and
token. A viewer discards results that belong to an older zoom, rotation, or view.
This avoids cross-window cancellation while preventing stale images from replacing
current ones. Replacing requests, changing the view, and destroying viewers also
cancel obsolete jobs before further parsing, rasterization, or color processing.

`ViewerWidget` is a `QAbstractScrollArea` responsible for layout, visible-page render
requests, cache use, coordinate conversion, selection, links, and tool overlays.
`ViewerDocumentTools.cpp` implements form and annotation editing;
`ViewerMeasurements.cpp` implements measurement interactions and saved-state comparison.
`ViewLayout` handles continuous or single-page scrolling and the independent spread
setting. Visible pages and current rows use binary search over ordered rows. A page-image cache limits memory use; high zoom levels render visible tiles
and use a preview layer while fresh pixels arrive.

Zoom runs from 8% to 10000%. MuPDF's rasteriser clamps every edge to `kMaxDevicePixel`
(2^20) device pixels from the device origin, and a tile is placed in the page's whole
raster, so a raster longer than that would give blank tiles beyond it and move long
shapes in the tiles before it. `ViewerWidget::maximumScale` therefore lowers the top of
the zoom range for a document whose largest page would pass the limit at the current
device pixel ratio, and every zoom, fit and restored view is clamped to it. The zoom
box shows the clamped zoom. The cap applies to the whole document, because one zoom
lays out every page and maps page points to the screen for selection, annotations,
forms and measurements. It only binds for pages longer than about 3.7 m at 100%
display scaling, or 1.2 m at 300%, so an A0 page keeps 10000% up to 300%. The cap never
goes below 8% for the raster limit. A separate document-wide geometry cap reserves
space for every page, spread, margin and gap within `INT_MAX / 4` logical pixels.
It considers every page and bounds the accumulated canvas as well as individual
rectangles. For extreme input that cannot fit at 8%, zoom can fall below that
minimum to retain bounded, reachable rows. Tiny page rectangles retain at least
one pixel. This fallback favors safe navigation over useful scale and does not
provide arbitrary-size coordinates or full precision at every zoom. Fixed gaps
alone exceed the reserved range above 41,297,760 rows; those counts remain bounded
but are not guaranteed distinct reachable rows. A page too
large to rasterize at the normal minimum does not control the raster cap, but
still participates in the geometry cap.
`RenderEngine` refuses a raster beyond the limit instead of returning a blank image.
The viewer shows a page-specific failure notice with a Zoom Out action after a matching
failed result arrives. Pending and stale results never show this notice. Failed pages
are not requested again on every repaint. Changing the view clears their failure state.
Zoom Out lowers the document-wide scale enough to bring a rejected raster within range,
with rounding headroom. This explicit recovery may go below 8%, without raising either
geometry cap. The lower minimum lasts for that loaded document. Other render failures
offer a lower zoom only while one is available. The notice stays inside the viewport,
including when only a small part of an enormous page is visible. A move to a screen
with another device pixel ratio (`QEvent::DevicePixelRatioChange`) re-renders at the
new ratio and clamps the zoom again, in every zoom mode. When that changes the zoom, it
keeps the page point in the middle of the view, as any other zoom does.

All interactive geometry uses a consistent unrotated page-point space with a
top-left origin. The viewer converts between that space, screen coordinates, and PDF
user space for rotated pages and non-zero page origins.

## Text, search, and navigation

`TextIndex` extracts structured text per document and keeps glyph rectangles for
selection, hit testing, copying, and find highlights. The in-document matcher adds
case-sensitive and whole-word behavior on top of the extracted text. `DocumentSearch`
owns a separate serial worker and a text-only cache so changing queries leaves the UI
responsive. Nothing waits for the worker: a newer query or closing the tab cancels the
running search, and one stuck reading a page ends once the read returns. Once a search
has read every page of a document with at most 64K characters of text, later searches
match that text on the UI thread and post the result, so it arrives before the next
paint. Larger documents keep matching on the worker. A form field or annotation edit
changes the page text, so it drops the edited pages from the viewer's `TextIndex` and
the search cache, along with the text kept for small documents, and an open search
runs again without moving the view.

The viewer starts every in-document search through one function, and each request
leaves one target that stays until a search delivers matches for it: the first match
from the current page on, scrolled to (a new query, also one whose matches had not
arrived when the tab was saved or unloaded); a match index (a document reopened from a
recovery file or another document opened in the tab); or a place, given as page and text
offset. Restoring replaces the target and starts that function. An edit starts it with
the target that waits, or, when none waits, with a place (see below); resuming after an
operation runs the search the pause stopped, with its target. Matches that arrive while a
form edit waits to reach the document describe the document as it was, so they are
dropped: the matches shown, the current match, the target and the view stay as they are,
and the edit starts the search again when it ends, also when it changed nothing or failed. Next
and Previous while a search runs replace the target and start nothing, so the step
stands when the matches arrive. A later request never undoes an earlier one. A match at
exactly the place of a place target is current, also one that an edit removed and a
later edit put back. Without one there, no match is current, the counter shows 0 of the
new total, and Next or Previous goes to the first match after that place or the last one
before it. An edit made while no target waits sets the place of the current match (or of
the one an edit removed). An edit that ends while a new search still waits keeps that
search's target, so it still goes to the first match from the current page on and shows
it. While the tab runs an operation (see `TabPage::startOperation`), requests from the
find card, edits and restores only record the query and target; the viewer runs one
search with the newest query once the operation ends. Unloading a tab keeps the target
in memory, so the current match, or the place of a removed one, comes back with the
document. Recovery files store only the current match's index, as before.

The find card is the one source of the query whenever a tab operation ends (Save that
succeeded, failed or was stopped, among others) and whenever the tab reloads its document
(`TabPage::restoreViewer`, `TabPage::alignFindWithCard`). The card delivers typing after 200 ms, so at those points the tab
drops the card's undelivered typing and decides from the card what to search before the
viewer restores or resumes: nothing while the card is closed or empty, and the card's
query and options otherwise. A saved search whose query and options equal the card's
keeps its target, so the same match stays current after a Save without moving the view;
a different query goes to the match nearest the view, as a new search does. So one
search runs, for the card's query.

In Fill Forms mode the opaque editors over editable text and choice fields cover the
page's find highlights. So the viewer tints the editor of each field whose widget holds
a match, with the find match colour blended over the editor surface, and the current
match's editor with the current-match colour. The text index knows which widget each
character comes from: it runs a PDF page in `fz_run_page()`'s three parts (content,
annotations, widgets), with the same error handling, so the text is the same, and runs the
widgets one by one to note the characters each adds, by character so that the
right-to-left reordering at the end of the page keeps them. A widget is known by its position in the page's widget list, which every widget
has. So a match in a widget's text belongs to that widget's field however far its text
runs past the field, and a match whose text several widgets drew tints each of their
editors. Text no widget drew, such as a date pattern printed under a field, tints the
editor whose field contains the centre of its highlight. The page does not paint the
highlight of a match only when editors show all its text; the paint only reads the set
of such matches the tint update keeps. Find, Next and Previous bring a match into view
by its text, clear of the find card. For text in a field with an editor, that is the
part of the text inside the field, or the field when none of it is, as for a long value
that runs past the field; the editor may place the word elsewhere in the field, since it
does not follow the field's alignment, comb cells or line breaks. The tint is worked out again only when the matches, the
current match, the editors or a page's text changed, not on every scroll step, and not
at all while there are no matches and nothing is tinted. The tint follows the committed
field text, and editors made later start with it. Fields without an editor, such as
read-only ones, keep the page highlight, and with Fill Forms off nothing changes.

Find, Next and Previous first scroll a match that lies under the find card just clear
of it (`ViewerWidget::keepClearOfFindCard`): below the card while it sits in the top
half of the view, its usual place, above it otherwise, and left of it when no vertical
room is left. Where scrolling cannot uncover the match, as at Fit Page where neither
scroll bar has a range, `PanelStack` shows the card in the viewport's bottom-right
corner with the stack's 12-pixel insets, and the page stays where it is. The other
panels keep their places, and the card keeps its focus and typing. The card stays in
its usual place when the match would lie under it in the corner too, or when another
panel takes up the corner. A match can also come under the card without Find, as when a
zoom, a resize, Fill Forms or a reload moves it. So after each zoom, resize, page change,
search result and Fill Forms change, once the change is done (`placeFindCard`), the
viewer moves the card aside under the same conditions while the current match lies under
its usual place, without scrolling, and puts it back once the match is clear of that
place or no match is current. A scroll only puts back a card that is aside and never
moves it there, so the card does not hop while the user scrolls. Ending the search or
closing Find puts the card back. Dragging another panel of the stack moves the card's
usual place too, and the card comes back once that place is clear of the match (the
stack's `stackDragged` signal). Dragging the card from the corner moves the stack from
there.
The stack always lays its panels out downward from the card, so with the Measure or
Comment panel open the whole stack does not fit below the corner. The first drag step
then clamps the stack into the view, the other panel lands at the bottom right and the
card jumps up by that panel's height and the gap, away from the pointer.
The stack also raises its panels above widgets the viewport gains later, such as form
field editors.

Recent-file content search runs on its own worker and opens files independently. It
returns the first matching page and a short snippet for each file. The Recent page's
All scope lists file-name matches at once and scans only the remaining files. Generation tokens are checked when queued results reach the UI.
Searches run on one `background::start` task per window at a time, with a MuPDF
context of its own that shares the process's MuPDF locks. The task takes the newest
query waiting and ends when none is, so no thread is kept between searches. Nothing
joins it. Each search reads files on up to four threads, the task and three helpers
with cloned contexts, each file on a document of its own. A thread that finds no
unopened file helps with the remaining pages of an open file once its first page has
no match. It reads them only when its own open finds the source stamp that the
opening thread read before its open, and skips a file that a writer has taken since.
The opening thread looks up the first page without loading the page tree when that
lookup, which trusts each `/Pages` node's `/Count`, finds the page the tree numbers
first. Hits and progress are reported in path order, each file once it is
complete, and a match abandons the file's later pages. The next query starts only
after the helpers end. A newer search or destroying the service stops the running one
at its next file or page. One stuck in a file on a share that stopped answering keeps
only the newest query waiting, so stuck searches never collect threads. Results for
later files wait while one does not answer.

PDF links, search state, and viewer state remain tab-local. The window-owned sidebars
are rebound to the active tab. Per-file view state is written when tabs or windows
close and restored on the next open.

## Document tools

### Measurement

`Document` reads rectilinear `/VP` and `/Measure` metadata and extracts vector paths
for snapping. `MeasureModel` stores page-local manual and calibrated scale
overrides. `ViewerWidget` owns measurement geometry and handles creation and editing;
`MeasurePanel` exposes the controls.

Editable measurements are serialized into a private PDF catalog stream so Mervin can
restore them. `MeasureExport` uses qpdf to embed that data or to emit flattened PDF
content streams for portable export and printing.

### OCR

`OcrService` renders only the selected page rectangle at 300 DPI and feeds the image
to MuPDF's OCR device. The selected Tesseract language code and the per-user tessdata
directory are passed explicitly; there is no automatic language-selection stage.

`TessdataManager` locates installed `.traineddata` files. The language manager reads
the official `tessdata_best` catalog from GitHub, validates downloaded model files
before they replace anything, and stores them in the writable per-user tessdata
directory. That directory is in the
profile, so listing, saving and removing models runs on one background thread for
the folder, in the order asked (`listModels`, `saveModel`, `removeModel`), and
Settings, the language manager and the OCR selection take the answers as they come.
An OCR selection goes on only for the newest one, only while its document is still on
screen, and only if the languages arrive within 5 s, so a profile that stopped answering
does not bring up OCR windows later. The OCR dialog displays
and edits the result, while the caller retains the selected page rectangle so a
language change can submit the recognition again. OCR captures a display list under the
document lock, then recognizes on a private context in a serial background worker.
Closing the popup or changing languages invalidates results and signals Tesseract
cancellation without waiting for the worker.

Installers include the OCR engine but no language models. When enabled in the
first-run window, `OcrProvisioner` downloads the official `tessdata_best` files for
the selected display language and the OS's primary display language. The fixed
`OcrLanguageMapping` table matches language and script, deduplicates model codes,
and skips unsupported languages without a fallback download. Bokmål and Nynorsk
both use `nor`; Montenegrin and Romansh have no matching model. Simplified Chinese
uses `chi_sim.traineddata`, and Traditional Chinese (`zh_TW`, including OS matches
for Hong Kong and Macao) uses `chi_tra.traineddata`. Explicit Hans or Hant scripts
take precedence over territory. The selected language's model becomes the initial
OCR default, or the OS model when only that one matches. Canceling, as when the app
quits, also stops a finished download whose file the folder's thread has not started
to install.

Saving `ui_language` consumes the first-run offer before any network request.
Downloads fail silently and stop after 30 seconds without data. Explicit cancel,
including application exit, also cancels queued installations that have not started.
Destroying the provisioner alone aborts downloads but permits already queued
completed downloads to install. The folder and
the staging files are made on the folder's thread first, and a download starts only
once its staging file exists, so an unwritable folder costs no download. Received
data and the final check and copy go to the same thread, and a write that fails
stops the download. A quit that leaves the folder's thread busy can leave a staging
file behind. There is no retry or resume on a later launch, including
after a failed download or a later display-language change. If saving the choice
fails, no download starts. Completed files are validated before atomic installation;
failed downloads never replace an existing model. The language manager remains
available for manual installation.

### Forms and annotations

`FormModel` enumerates and edits AcroForm widgets on the live MuPDF PDF document.
`AnnotModel` performs the same role for supported text markup and note annotations.
All changes run through `Document::withPdfDocument`, which serializes them against
render workers. A form change refreshes the appearances, cached values and active
editors on every page sharing the field. Those pages leave the image cache and
render again so screen, print, and save output agree.
Sibling discovery skips unrelated widgets with malformed parent chains. The
selected target remains strict, and non-format failures still abort the edit.

Form fields and annotations are standard PDF objects. `Document::savePdfTo` performs
one full MuPDF rewrite that captures both kinds of edits and preserves existing
encryption.

### Page and security operations

`PageOps` uses qpdf for rotation, deletion, extraction, splitting, and merging.
`QpdfService` inspects and changes encryption and permission settings. These services
write new files and do not share live MuPDF document handles with the viewer.

Rotate and Delete write the source document again, and qpdf keeps its encryption.
Extract, Split and Merge build each output from `emptyPDF()`, which has none, so
`PageOps` gives the writer the source's encryption
(`QPDFWriter::copyEncryptionParameters`) when every output page comes from one opened
source. That covers every Extract and Split output, and a merge whose rows all name
one canonical source, including path aliases. The copy keeps the source's password
and permission entries and its first
/ID, on which R2-R4 keys depend, so the same passwords open it and its flags stay.
qpdf writes every V4 copy with AES, so a V4 RC4 source, which Mervin's RC4-128 option
writes, gives an AES-128 copy, as it does for Rotate and Delete. A revision 3 RC4
source keeps RC4. When qpdf keeps or copies encryption, it takes the key length from
/Length, which V4 and V5 files may omit. Before Rotate, Delete and each encrypted
copy, `setKeyLength` in PageOps.cpp therefore sets that entry, in memory, to the
length qpdf read the source with. A merge of several files writes no encryption.
`PageOps::probe` reports whether a file is encrypted, including a file with only an
owner password, and `MergePlan::losesEncryption` tells the Merge dialog when to say
that the result will not be encrypted. The window opens an Extract or Delete result,
or a one-file merge (`MergePlan::resultPassword`), with the password that read its
source.

They copy each page into that output with `QPDFPageDocumentHelper::addPage`, which copies
a page but not its form fields. `FormCopy` records each copied page, and before writing,
`FormCopy::finish` gives the pages private annotations and adds their fields to the
output's `/AcroForm`, renaming a field whose name is taken. It calls
`QPDFAcroFormDocumentHelper::transformAnnotations`, the function behind the
`fixCopiedAnnotations` that qpdf's own page selection calls per page, once for all pages
of a source. Each call copies the whole tree of every field it meets, so per page a
200-page form with one top-level field took minutes and gigabytes, and a field shown on
two pages became two fields. A page copied again goes in a later pass and gets fields of
its own. If a pass throws, as qpdf before 12.4 can on damaged annotations, its pages are
copied one at a time with `fixCopiedAnnotations`, and a page that still fails stays as
`addPage` copied it. `FormCopy` then points each annotation's `/P` at its new page,
because `transformAnnotations` leaves it on the page that `addPage` copied first, which
is another page when a page is copied again, and `fixCopiedAnnotations` does the same
before qpdf 12.3. A copied field tree comes along whole, so `finish` then removes the
fields that have no widget on an output page, keeping a parent that a copied widget
shares. The source helpers are built with the `QPDFAcroFormDocumentHelper` constructor,
as `get` needs qpdf 12.3.

Split avoids copying an entire valid field tree for every output. `SplitFormPages`
builds an independent one-page QPDF with the selected widgets and their ancestor
branches, then uses the same annotation transformation and pruning above. It never
changes the original source's `/Kids`. Malformed or deep trees and object
dependencies into other fields, pages or annotations use the original copy path.
Full-source field and movie names are cached separately, so action filtering still
distinguishes a deleted target from a name that never existed. The fallback retains
its original cost; the optimization does not change JavaScript or XFA policy.

`transformAnnotations` first copies each field tree whole with `copyForeignObject` and
then copies that copy field by field, so the actions of the copied annotations, such as a
reset button's `/Fields` or a hide action's `/T`, still name the first copy, with every
page's values. `copyBatch` maps each node of the first copy to the node at the same place
in the second and rewrites those references in `/A`, `/AA` and `/Next`. A field can also
be named by its fully qualified name as text, so `copyBatch` records the names of the
copied fields before `addAndRenameFormFields` and afterwards rewrites the text names that
the rename changed, such as `name` to `name+1` in the second copy of a page. `finish` then
climbs `/Parent` from every widget in the output, listed on a page or not, prunes each
field tree it reaches and replaces the fields that go with null, except those above a
widget that a page lists. That also covers a source without `/AcroForm`, whose widgets
reach their field tree only through `/Parent`, and a reference that could not be
rewritten. Calculation order is mapped separately. Each source pass pairs the copied
widgets and their ancestors with the corresponding source objects. Only these existing
copies can enter `/CO`, in source calculation order. After pruning, every entry must
remain reachable from `/AcroForm /Fields`. Split's independent page projection uses
the same rule and excludes `/CO` from generic property copying. This prevents a
calculation reference from importing an omitted field or page. Different sources and
repeated passes retain separate references after field renaming. JavaScript remains
unchanged and may still refer to old field names.

Extract, Split and Merge reject any non-null `/XFA` before writing output. Even a
complete page copy uses a new catalog and renamed form trees, so raw XFA copying is
not a safe preservation rule. Delete also rejects XFA before removing any page.
Split checks before its overwrite callback or first output. An unchanged Delete copy
skips pruning and preserves the original XFA. Stream, packet-array and malformed
non-null XFA entries all receive the same translated unsupported-operation error.

`addPage` also copies the annotations that a copied annotation names, so a reply's `/IRT`
brings along the note it answers, with its contents and popup, from a page left out.
`copyBatch` points `/IRT`, `/Popup` and a popup's `/Parent` of the copied annotations at
the copies that the same pass made. `finish` then replaces with null every annotation that
no output page lists and whose `/P` is not an output page, and every popup whose `/Parent`
is such an annotation. This is the rule of Delete Pages below, so a copied reply stays and
answers nothing.

A SubmitForm or ResetForm action without `/Fields`, with an empty `/Fields`, which
viewers such as PDF.js read as every field, or with the Exclude flag (bit 1 of `/Flags`)
acts on every field of the document, or every field but the listed ones. When an output
has pages from more than one file, `FormCopy::scopeFormActions` therefore gives each such
action, in `/A`, `/AA` and `/Next` of the pages, their annotations and the fields above
their widgets, an explicit `/Fields` list of the top-level fields copied from its own
file, without the excluded fields and without the flag. Otherwise a submit button of one
file would send the fields that came from another. In every output it also drops the
entries that name a field the copy left out, or, in a merge, a field of another file. An
action whose listed fields are all gone, or that would list no field, is removed instead
of getting an empty `/Fields`. The actions in its `/Next` take its place, and a key whose
only action goes is removed. An Exclude list whose fields are all gone excludes nothing.
Repeated pages of one file and single-file outputs keep an action that names no fields as
it was.

Actions can also name their targets by text. A Hide action names fields by fully
qualified name, or fields and annotations by reference, in `/T`. A Movie action names a
movie annotation by reference in `/Annotation` or by title in `/T`, and Rendition,
GoTo3DView and RichMediaExecute name an annotation by reference in `/AN` or `/TA`. In an
output with pages from more than one file, a name could find a field or annotation of
another file, so `scopeAction` keeps only the targets of the action's own file, which
are its copied fields, by object and by name, and the annotations that its copied pages
list. An action with no target left is removed like an emptied submit. A Movie title
becomes a reference to the file's own movie annotation of that title, as nothing renames
movie annotations. A single-file output drops only the targets it left out, and keeps a
name that named nothing in the source. Before that, `mapAction` points these references
at the copies that the pages list, as `transformAnnotations` copies each annotation
twice, and it maps `/T` as field names only for Hide, since a Movie's `/T` is a title.
JavaScript and ImportData actions cannot be limited this way and stay. ImportData fills
the fields that an external FDF file names. GoToE, GoToR and Thread name pages by number
or by reference, and SetOCGState names optional content groups, so they act on no field.

Delete Pages removes pages from the source's own `QPDF` and writes it, so it keeps
encryption, outlines and structure. `QPDFPageDocumentHelper::removePage` only takes a
page out of `/Pages`, so `removeDeletedContent` then removes what only the deleted pages
used. It removes the outline items that only go to a deleted page and have no items left
below them, relinking their siblings and correcting `/Count`. A direct item, which
ISO 32000 does not allow but viewers follow, is made indirect first, and an outline
`/Last`, `/Prev` or `/Parent` that names something outside the chain of `/First` and
`/Next` is set to the item the chain reached, so a stray bookmark is no longer
referenced and the writer drops it. It removes the named destinations of deleted pages
from `/Dests` and the `/Names /Dests` tree, after the outline, which looks some
bookmarks up through them. It removes the structure elements whose content is only on
deleted pages, with their `/ParentTree` and `/IDTree` entries, and the deleted pages'
content items from the elements that stay. It removes the form fields whose widgets are
all on deleted pages from `/Fields`, `/CO` and their parents' `/Kids`. XFA forms are
refused before deletion. It also prunes the trees that the widgets of kept pages reach
through `/Parent` when `/AcroForm` does not list them, as in files that Extract wrote
before it copied forms. Finally it replaces the deleted pages, their annotations that no
kept page lists and the removed fields with null (`QPDF::replaceObject`), so links and
other references cannot keep their content in the output. Like the copies, it keeps a
removed field that is above a widget of a kept page, which a damaged tree can have when
the field's `/Kids` does not list the widget's branch, because the widget inherits its
type, flags and name from it. The field's other kids that only deleted pages show still
go. A reply on a kept page keeps its `/IRT`, which then names null, so it answers
nothing. An outline or structure tree that qpdf cannot read is left as it was.

The recursive walks in `PageOps.cpp` follow at most `kMaxDepth` (100) levels, as qpdf's
own form traversal does, and fail closed there. They cut what lies deeper instead of
keeping it unchecked. An outline item at that depth loses the items below it, and an
outline chain that comes back to an item it has seen ends before it, with `/Count`
corrected above. A structure element below that depth goes, with the elements below it.
A field at that depth loses its `/Kids`, and the fields and widgets below it go, except
widgets that an output or kept page lists, which keep their annotation and the fields
above them, while the tree leaves `/Fields`. An action chain under `/A`, `/AA` or
`/Next` ends after 100 actions, or where it comes back to an action it has seen, in the
field mapping and the scoping of form actions of every Merge, Extract and Split output.
Walks that do not recurse, such as the climb from a widget through `/Parent` and the
gathering of a file's field names, reach each object once and have no depth limit, so
they see whole trees and a field tree is always pruned from its top. Each field on the
climb is then pruned on its own too, which costs a lookup for a field that the walk from
the top reached, and checks a field whose parent's `/Kids` does not list it.

Pages can share one resources dictionary, or inherit it from `/Pages`, and then list the
images and fonts of every page. Some writers also give each page its own copy of such a
dictionary. `sharesResources` makes the test of qpdf's own page selection
(`QPDFJob::shouldRemoveUnreferencedResources`), a shared resources or `/XObject`
dictionary or resources on a `/Pages` node, and adds one case: an indirect XObject or font
that the resources of more than one page or form XObject list. That also holds for files
that share a font or a logo, where it costs one content read per copied or kept page,
and the walk itself visits each page and resource entry once. Only then does
`trimResources` call `QPDFPageObjectHelper::removeUnreferencedResources`, which reads
the page's content and gives the page its own resources without the ones it does not
use. Delete Pages trims the kept pages after the cleanup, and `ResourceTrim` trims each
source page before `addPage` first copies it for Extract, Split and Merge. Otherwise a deleted page's image
would stay in the copy, and a copied page would bring the images of pages left out. The
test runs before `removePage` or `addPage`, which move inherited resources onto the pages.

In `PageOps::merge`, an exception while an input is read, such as unreadable
measurement data, sets `failedIndex` to that input. `PageOps::deletePages` sets its
`failedIndex` to 0 in the same cases, as it reads the measurement data before it removes
anything. Extract and Delete map index 0 to their unreadable-source failure. Errors after
the inputs are read keep -1. The dialogs report them as a failed write, except that Merge
shows `PageOps::measurementsTooLargeError()` as its reason.

Rotate Pages, Split, accepted Merge plans and Security run as their tab's operation
(`TabPage::startOperation`), so only that tab waits for the file. Page tool prompts
and file dialogs run first, as before.
The tab then commits its form and comment editors, takes a still picture of its pages
(`StillPicture`), pauses the viewer (`ViewerWidget::pauseForOperation`, which stops
its renders on their way, a find search, a zoom ease, auto scroll, its popups and form
editors) and shows the picture in its place. The job runs on `background::start` in the tab's job slot,
the same one a load uses, with values only: the paths, pages, password and the files
open in tabs. It never touches the shown document, which a hidden, paused viewer does
not read either. The window treats a busy tab as having no usable document
(`TabPage::isUsable`): Save, Print, the Document menu, the tools and the view
commands are off, the page number and zoom show where the viewer stopped, and the
sidebars keep what they showed, with thumbnails paused. Switching to a busy tab
clears them, as for an unloaded tab. Duplicate to new window is off for a busy tab,
and unloading skips it. Other tabs and windows stay usable.

The tab polls what the job reports every 250 ms, as for a load. After 2 s without
progress (`TabPage::kSlowMs`) a bar (`WaitBar`) at the top of the tab, from the left
edge to the scroll bar's column, says what the job waits for, with Stop waiting on the
right, or below the text on a narrow tab, and a veil covers the picture below it.
A write names its folder, "Saving to
/nas/out. The drive is not answering.", as does a read of a file in that folder. A
read elsewhere names the file, "Reading plan.pdf from /nas/docs. The drive is not
answering." The text wraps and shortens like the slow load notice
(`fitFileSentence`). Once shown, the bar stays until the operation ends and follows
its latest step. Its colours are the `notice`, `borderNotice` and `veil` tokens. Stop
waiting never waits. The tab is usable at once, the job begins no commit afterwards
(see Disk access off the UI thread), and nothing it finds is shown. Split keeps the
files it committed before the stop.

Each job first refuses an output that is open in a tab, the source included, with
"The destination is open in a tab." It compares `fileKey()` of the output, on its own
thread, with the tabs' canonical paths. Split checks all its names before it writes
the first. A shared in-memory admission registry also checks the tabs opened after
the operation started. The job reserves all resolved outputs before any write,
atomically with tab admission. A later open is refused while the reservation lasts.
Stop releases the reservation before a commit, so a canceled writer cannot block a
new tab. A commit already started retains it until the replacement returns. Normal
completion and failure release it when the job's scope closes.

Split reads every output with `DestinationConsent` on the tab's worker after the
open-tab check, so that refusal comes before any replacement question, as in Security.
When an output exists and the run carries no approval, Split writes nothing and
returns every output's state, absent ones included, in `PageToolResult::toApprove`.
`finishPageTool` checks that before the failure messages and asks one window-modal
question with No as the default, "%n file(s) in %1 already exist. Replace them?", with
the folder fitted like the wait bar's (`fitFileSentence`) to half the screen's width.
Yes runs a copy of the `PageTool` whose `approved` field holds those states. Before
writing, the approved run reads only outputs that the approval lacks, as when the
source gained pages, and asks again if one of them exists. `PageOps::split` passes
each part's `mayCommit` to `AtomicPdfWriter::write`. It reads that output again under
the destination lock, after flushing and before commit admission, and compares it with
the state Split checked. Split replaces no file that changed, appeared or was removed
since then. It stops there with the earlier parts committed, and the window names that
file in a warning. A failed check fails the split with the file's name and reason. As
in Merge, another process can still change a file between the final comparison and the
rename. A window in the tray retains the question until its source tab is selected
in the restored window, and writes nothing while consent is pending.

When the tab's password does not open the file, the window asks for one
and runs the tool again with it. Rotate retains a working password on the tab;
Split keeps its retry password only until the retained command ends. Everything
a finished operation raises, the password prompt, an error or "Open it now?", is
window-modal in the window that holds the tab by then and waits in that window's tab
change queue. A window in the tray shows an error as a tray message and asks nothing.
`CloseFlow` continues tab, window, Quit and language restart requests through the
event loop. A close waits for a running user operation, selects its tab and shows
the existing wait notice immediately. It restores a waiting tray window. Stop on
that operation continues with the unsaved-changes question. Don't save can close
a stopped tab while its document closes in the background. Save waits for document
release, and Stop during that prerequisite cancels the close.

The close question is window-modal in the tab's current window. Permanent edit
generations and a final commit of active editors catch edits made after an earlier
Don't save answer. Tab removals and final window closes use the current owner's
ordered tab-change queue. A close claim suppresses automatic resume and suspension,
but never blocks that queue. Close all tabs removes each resolved original tab
promptly. Window close, Quit and restart preserve their windows and tabs until all
decisions pass. A Save result settles its original retained decision even after the
tab leaves that window's close scope, and also reaches any current close owner.
Cancel ends the remaining close request, preserving completed saves.
It releases the close claims and schedules the normal current-tab resume in each
affected window. A suspended tab selected for its close question therefore resumes
from its retained recovery copy without another click.
Cancel after a window close or Quit keeps an abandoned fresh tab with Retry. The
application records it in Recent after Retry succeeds.
The relaunch flag is set only after restart approval, before its windows close.

The updater keeps a separate synchronous `tryCloseAllForUpdate` adapter. A running
user operation, another pending close or an open dialog makes it answer `Busy`
immediately. The Settings dialog is the exception, because **Check for update** runs
from it. The windows close under it, and the updater quits in the same call, before
Settings' event loop can return into a closed window. A dialog that Settings opens
still counts. A chosen Save starts as the tab's background job after the callback
answers `Busy`, once no dialog is open, for loaded and unloaded tabs alike, and
never triggers a later shutdown. Cancel in a save prompt answers `Declined`. The
adapter answers `Closed` only when approved windows close in that call.

Security first reads the document's encryption and permission information as a
tab operation, including any retry with a newly entered password. `SecurityDialog`
receives the information or read error as values and does no document I/O. Choosing
Encrypt, Remove Password or Strip Owner Restrictions closes the dialog and returns
the destination, passwords, algorithm and permissions to the window. Its save
picker chooses a path without confirming replacement. The next tab operation
captures the destination's absence or exact contents through `DestinationConsent`
before reading the source filesystem. An absent destination continues in the same
worker. An existing destination returns that snapshot for a window-modal replacement
question, then a new immutable request carries the approved snapshot into the write.
The window does not refresh consent while that question is open. Open-tab checks
reject known protected outputs before asking, and every actual write still checks
the source identity and reserves the destination.

qpdf uses password bytes as given. Every qpdf source in `QpdfService`, `PageOps` and
`MeasureExport` opens through `openQpdf` (`security/QpdfSource`), which tries the
password as UTF-8 and, after a password error, once more in PDFDocEncoding on a fresh
`QPDF`. AES-256 (R6) keys use UTF-8. R2 to R4 keys use PDFDocEncoding, which MuPDF
also sends. The UTF-8 attempt keeps AES-128 and RC4-128 files readable that earlier
versions of Mervin keyed with UTF-8, though MuPDF still rejects those when the password
has characters beyond ASCII. `QpdfService::keyBytes` gives the bytes each algorithm keys
a file with: the first 32 bytes of the PDFDocEncoding form for AES-128 and RC4-128, and
the first 127 bytes of UTF-8 for AES-256, as qpdf and MuPDF cut them. `encrypt` passes
those bytes to qpdf and fails before it reads the source when a password has no
PDFDocEncoding form. Without an owner password, it uses the open password when every
permission is allowed and 32 random bytes in hex otherwise, because owner rights
ignore the permission flags. `SecurityDialog` compares the two passwords' key bytes and
refuses equal ones while a permission is restricted, in a line below the owner field.
Different passwords with equal key bytes get a reason that names the chosen algorithm's
limit, 32 characters for AES-128 and RC4-128 (PDFDocEncoding has one byte per character)
or 127 bytes for AES-256.
Its sections scroll above Close in a `ContentScroll` (`dialogs/ContentScroll`) when
the work area is too short for them. `ContentScroll` reports its whole content as its
size hint and keeps the content's minimum width plus the vertical scroll bar, so the
content never scrolls sideways. Its minimum height is at most the number of lines of
text each dialog gives it: eight in Security, four in Extract, Delete and Merge. It
grows the window toward the work area when the window opens and when the content
itself needs more height. Text that wraps further because the window became narrower
or the scroll bar appeared scrolls instead, so a window the user made smaller keeps
its size. A control that gains focus, from code or from the keyboard, scrolls into
view and stays in view while the content's layout or the view changes. While the
content scrolls, the wheel scrolls past closed dropdowns and number fields in it
without changing them, as in Settings. The dialog grows for that line while the work
area allows and otherwise scrolls the line and then the field to correct, the one with
focus, into view. The line reports the height it needs at its own width, because
`QFormLayout` inside a scroll area can lay out a wrapped field for a wider width and
cut lines off. The summary of the current security asks for the width of its longest
line and wraps only on a narrower screen. Spare height gathers above Close, so the
fields stay in place when the line goes away, and the dialog returns to its height
from before the line. `readInfo` names RC4 for V1 and V2 files, for which qpdf reports
no method.
For V4 and V5 it names the first method in use, in stream, string and attachment
order, so a file that encrypts only attachments reads as their method. It
counts printing as allowed only with high-resolution printing (bit 12 from R3) and
modifying only with bit 4, and reports low-resolution printing and page assembly
alone (bit 11) as limited states.

Both encryption and decryption compare the approved snapshot again after flushing
the temporary output, under `AtomicPdfWriter`'s destination lock and before commit
admission. A changed or unreadable destination is preserved and reopens the retained
Security choices for another attempt. Source-password retries keep the original
snapshot, including an output that was absent before the password question. Fresh
form acceptance discards old consent. Hashing stays on the tab worker and checks
Stop between filesystem calls and chunks. Identical-byte replacement remains
approved. The lock orders this process's writers; another process can still change
the destination between the final comparison and rename because `QSaveFile` does
not provide an atomic compare-and-swap.

An encrypted result opens with its new open password. A failed write reopens
Security with the choices, destination and original information or read error
retained. Stop discards the result and opens no dialog. Queued results follow a
moved tab if its previous window disappears, select that tab in its current window
before showing the dialog, and are suppressed after confirmed shutdown. A replacement
question cannot authorize a write after its owner disappears, the tab moves away,
or the window becomes hidden or minimized. If the tab survives an interrupted
replacement question, it retains the Security choices and reopens the form when
that tab is usable and selected in a visible, restored window. A confirmation
result that arrives while the window is hidden or minimized retains the same
form. Neither path reuses an old Yes answer. Accepting the reopened form captures
fresh destination consent. The retained form belongs to the tab, follows owner
changes, and does not block other queued work while waiting for visibility. A
successful Security information read that finishes while its window is hidden in
the tray retains the populated form for restoration without repeating the read.
Automatic unloading before queued delivery also preserves that information until
the tab resumes, including a source password accepted for the completed read.

`MergePlan` and `ExtractPlan` are the GUI-free models behind the Merge PDFs and
Extract Pages dialogs, tested in `tst_merge_plan` and `tst_extract_plan`; each dialog
only renders its plan and writes edits back to it. Both dialogs show their rows in
the same reorderable `RowList`. Extract writes through `PageOps::merge`, which fails
on an out-of-range page instead of skipping it, so a stale page count cannot silently
shorten the output.

The list refits row widgets after Qt updates its viewport width. Row layout changes,
including status badges, update the minimum the content needs, and with it the
dialog's minimum width. Both dialogs keep their rows in a `ContentScroll`, as Security
keeps its sections. The result summary, the encryption note, the line for errors and
pending reads, the password and the Save as field stay below it beside the buttons, so
nothing that explains or holds back the action can scroll out of view. The rows scroll
only when the window is shorter than their minimum, because `ContentScroll` asks the
scroll area for the content's minimum height for its width rather than the preferred
one, so the list gives up its spare height first. The dialogs' minimum sizes give way
to a work area smaller than them, as `followLayoutMinimum` keeps every floor within
the work area of the window's screen. Count and Output columns grow to fit their
actual displayed values, with matching header widths. Merge refreshes filename elision
when the labels resize, so shrinking the dialog or adding a scrollbar keeps the range
and removal controls visible.

Extract and Delete first probe the source in a tab job, then open their dialog with
the returned page count and password state. Their constructors do no source I/O.
Acceptance captures parsed page indices, output and password, closes the dialog,
and starts another tab job. This job resolves the current source identity and refuses
an output that would replace it, including a source redirected after the dialog opened.
It reserves the output, verifies the password and page count again, then writes through
qpdf and the guarded atomic writer. The dialog and its Browse picker are window-modal.
A changed count reopens the choices before writing. A failed write or password check also
reopens the dialog with its rows, chosen filename, password and Open when done
choice. Completion follows the tab to its current window. Stop suppresses reopening
and output opening, while a rename already begun may finish. A hidden window shows
failures through its tray notice.

Merge's constructor and Add Files append pending rows immediately, each with a
probe ticket. A shared `background::SerialQueue` per lexical `RecentStore::volumeKey`
reads the PDF information under a separate job state. A running probe keeps its
queue alive after its dialog closes, so reopening against the same blocked source
adds no worker. The lexical key is a drive or UNC share on Windows and a folder on
Unix. Other keys keep their own queues.
Reading rows keep Merge disabled. Destination checks wait until the input probes
finish, avoiding another filesystem call to the source's default folder. The
footer names the first pending row and its file, following row moves and removals
until every probe answers. A filename that cannot wrap shortens in the middle to
keep the row number and reading reason visible. The footer then shows any settled
validation error. Duplicate pending rows share a ticket, and completion follows
that ticket through row removal and reordering. Answers update existing widgets
in place, preserving a range editor or drag grip. One warning reports the remaining
failed rows after their Add Files batch finishes. Closing the dialog stops its
probes and removes only its pending requests without waiting or dropping another
dialog's work. A read already inside a filesystem call keeps its queue until it
returns. Independent destination checks after input reads finish still use each
dialog's SaveCheck and can outlive the dialog if their filesystem calls stall.

Pressing Merge captures replacement consent on its background SaveCheck. It records
the resolved destination key and either true absence or the SHA-256 of an existing
regular file. Missing directory entries are distinct from unreadable files,
nonregular entries and dangling links, which fail the check. Closing the dialog
or requesting another check stops the old capture after its current filesystem
call returns. Consent stays fixed across the replacement question's nested event
loop.

Before publication, Merge compares this consent with the destination again while
AtomicPdfWriter owns its destination lock, after flushing and before commit
admission. A changed output keeps its current bytes and reopens the retained plan
for another explicit Merge and replacement decision. Failed destination checks
also preserve the output and remain retryable. Existing outputs require one full
read at acceptance and another before commit, using bounded memory and checking
Stop between reads. Identical-byte replacement remains approved. The lock orders
writers in this process; another process can still change a file after the final
comparison and before rename.

After SaveCheck and replacement confirmation, Merge accepts its plan and output
without writing. The launching tab's operation checks input and output identities,
refuses open tabs and reserves the destination before calling `PageOps::merge`.
Failure reopens the previously probed rows, ranges, passwords and output with the
existing error summary and detail. A reopened plan assigns new probe tickets above
its inherited ones. Completion follows the tab's current window, including when
an older queued move destroys its original owner. Reopening a failed plan selects
its launching tab. A hidden owner sends the same translated failure summary to
the tray. Stop and confirmed shutdown suppress all completion prompts.

Neither plan touches the disk on the UI thread. Each dialog checks its Save as text
with `SaveCheck` (`io/SaveCheck`) on a background thread. Extract checks whether the
folder exists, whether the name is a folder and whether the file exists. Both find
the file's canonical path, for telling it from the source, Merge's inputs and the
files open in tabs; Merge canonicalizes its inputs only for a write. While Save as
is not edited, the same check steps the default name past files in use. The tabs
hold canonical paths already, so the open files are compared as given. A newer check
drops one that has not started and only the newest answer counts, so a folder that
stopped answering holds one thread per dialog, and later checks in that dialog wait
behind it. Until a check answers, the error line keeps a reason about Save as, so
typing does not make it flicker, and drops any other reason; after 300 ms it says
the folder is being checked and disables the button. Pressing Extract or Merge
checks Save as again and proceeds once that answers, if the rows and Save as are
still what it was pressed for. Extract and Merge close with their captured requests
for the tab's worker. A default name that stepped past a file in use meanwhile
still counts, as the user did not choose it.

Delete Pages is the same `ExtractDialog` and `ExtractStrip` over an `ExtractPlan` in
`Mode::Delete`, not a separate dialog. The rows, Save as, the password row, job
acceptance and keyboard handling are shared, and the mode changes only what
differs. Its rows are a set of pages to leave out, so `RowList` drops the grips and
the Output column and there are no moves. Nor is there a Remove button beside the
rows, since each row's ✕ removes it. `ExtractPlan::cells()` returns every
source page, unfolded, flagged `deleted`, and `deletePage()`/`keepPage()` turn a
click on the strip into row edits, widening, joining or splitting ranges. The worker writes through
`PageOps::deletePages`, which writes the source without those pages and without what
only they used, so the copy keeps the source's structure and encryption, and refuses
to delete every page.

## Save and print pipeline

The application has two complementary writers:

- MuPDF writes the live document when forms or standard annotations changed.
- qpdf embeds editable measurement data, flattens measurement graphics, and performs
  structural or security operations.

Document commands live in `ui/DocumentActions.cpp`. `DocumentOutput` prepares a
snapshot through MuPDF and qpdf, including current forms, annotations, measurements,
and manual scales. An empty measurement set is written too, so deleting the final
measurement persists. Measurement dirty state compares serialized data against its
saved baseline.

In-place Save captures active editors, the full viewer state and measurements on
the UI thread, then freezes the tab behind its still picture. A worker checks the
original's source stamp and queues the existing changed-file question in the tab's
current window when needed. Save reserves the destination using the tab's stable
admission identity, so another admitted view or a new open cannot acquire edits
that this replacement would overwrite. Closing and reopening another tab with the
same path cannot impersonate the captured admission.

For a loaded document, the worker creates a private edited PDF and commits its
recovery manifest before the UI transfers the old document. The worker closes that
document before replacing the original through `QSaveFile`, with direct-write
fallback disabled, then reopens the result. Success restores the full viewer state
and clears the recovery files. Failure or Stop before recovery adoption retains
the original live document and its edits. After adoption, it loads the private copy
under the original logical path and keeps it unsaved. A failed recovery load keeps
its manifest and Retry placeholder. Save from an unloaded edited tab copies its
existing recovery PDF directly, without opening a PDF document.

Stop during a live snapshot keeps the trapped notice until the document Hold is
released. A stopped replacement that already began its rename can still finish.
A new Save waits on the earlier worker before replacing its recovery input, then
checks the original's source stamp again. The changed-file question also applies
if that earlier rename changed the original. Close and quit accept only explicit
Save success. Failure, Stop or a canceled question preserves the tab's edits.
Queued questions and Save reports follow a moved tab even when its previous
window closes and discards its queue. Stopped or superseded attempts cannot show
a late question, warning or Saved status. If replacing the original succeeded but
reopening failed, the warning reports that the file was saved even while the
recovery copy is still loading. It gives that retained copy's path without
claiming that the copy is already open.

Save as Copy and measured export capture the measurement data, password, document
lifetime and path identities before starting one background tab operation. The worker
checks and reserves the destination, creates its private temporary folder, and takes
`Document::Hold` while it writes the live PDF. Export also builds its page transforms
and measurement labels under that hold. The hold ends before qpdf embeds or flattens
measurements and before the final atomic replacement. Both commands preserve the
source's edits and dirty state. A frozen or deleted original remains copyable because
the loaded document owns its bytes.

Entering document use and Stop share the job state's mutex. Stop before that use
restores the tab immediately. Stop during a blocked live-snapshot write keeps the
still picture and says "Stopped waiting. The document stays locked until the drive
answers." Its Stop button disappears. The viewer resumes only after the worker
releases the document. Other tabs and windows remain usable. Stop suppresses result
messages and prevents a later commit, while a commit already started may finish.
The worker owns and removes only its private temporary files. It never removes the
user's final destination as cancellation cleanup.

Completion follows the tab through its current owner's tab-change queue. Success
offers to open the output with its captured password. A window in the tray receives
failure through its existing tray notice and receives no success question. The
Export explanation and completion prompts use guarded heap ownership because a
Quit in another window can destroy their owner during the nested dialog loop.

Print captures the committed document state before showing its existing dialog.
Measured documents first prepare a complete flattened copy on a worker under a
document hold. Its preview and output use that same owned copy. Cancel closes the
copy in the background before removing its temporary folder.

Prepared Print dialogs and failure messages follow the tab's current window queue.
If an earlier tab move closes that queue's owner, its destruction reposts delivery
through the surviving tab. The prepared document remains owned until delivery, and
the dialog still checks that its live document identity matches before opening.

After the dialog, the worker owns the QPrinter, begins and ends its QPainter, and
renders pages with Document::renderPage on the document's own context.
`printing::rasterPlan` sets the raster scale from the page's printed size, so the
quality setting holds on paper. A page reduced to the sheet renders fewer pixels, and
an enlarged page is not stretched. A device-pixel clip limits the raster to the part
of the page inside the printable area, and `printing::rasterBands` splits that part
into horizontal bands of whole raster rows, at most 2^24 pixels each. In Qt's PDF
engine, which Print to file and CUPS printers use, a band holds about 8 bytes a pixel
while it is drawn, so the job's peak memory stays near 135 MB above the app's own on
any sheet and quality. Qt's Windows engine records a sheet's images in a QPicture and
replays them when the sheet ends, so on a Windows printer the whole visible raster of
a sheet stays in memory until then. Each band but the last also renders the next
band's first row, which the next band draws over, because Qt's Windows engine
truncates an image's position and height to whole device pixels. Black and white
renders without antialiasing, so its threshold acts on colours, and MuPDF draws every
stroke at least one pixel wide.

MuPDF's rasteriser clamps every edge to 2^20 device pixels from the device origin, so
on a larger page raster the shapes beyond that vanish or bend. Rendering each band at
the device origin would not lift the limit, because an edge that reaches further from
the band is still clamped, which moves its part inside the band. `rasterPlan` therefore
plans no raster wider or taller than 2^20 pixels, and Document::renderPage returns no
image for one. Such a page reports that it could not be rendered instead of printing a
blank or distorted sheet.

Each band takes a short document hold for rendering. Holds end before colour
conversion, temporary-file writes, painting or printer calls. The worker prepares
every band of a page before starting that sheet. A single-band page stays in memory;
a multi-band page uses a private temporary raw-image file that is removed after the
page or on failure. The worker reads one prepared band at a time for submission.
This keeps the application memory bound while adding local disk I/O and space for
one sheet. Qt's Windows engine still retains its own page images until that sheet ends.

A render or conversion failure before submission starts no sheet. Stop during
preparation discards that page. Once a sheet starts, Stop finishes its prepared bands
without further document access before attempting cancellation. This reduces partial
sheets on cancellation, but a spool read or driver failure can still leave part of a
page. `Document::renderPage` checks atomic cancellation between paint operations.
A native page load, image decode, draw or blocked printer call must still return
before the next check. The tab remains covered only while live document access lasts.

The worker counts pages whose first band was sent to the backend separately from
band progress. It calls `QPrinter::abort()` on its owning thread before fallback
painter teardown after cancellation or failure. Backend support varies and a successful
abort cannot retract physical sheets. After Stop, a separate settled callback can
report irreversible submission even after the tab becomes usable. Native cancellation
and failure notices warn that submitted pages may already have printed when at least
one page was sent. Closing the tab suppresses its later notice. Print to file still
discards staged output and does not show this native-printer warning. Final submission
checks `painter.end()` and reports failure.

The print preview renders through RenderEngine with the same raster plan, at screen
resolution for colour and grayscale, and like printing for black and white, at the
print quality without antialiasing. It lowers the resolution so that the visible part
stays within 2048 or 4096 pixels on a side. It shows that it could not render the
page when even that raster is beyond 2^20 pixels, or when the plan at the print quality
is, so it predicts the pages that printing refuses. It keeps the colour conversion and
its reduction to the device size between paints, and redoes them only for a new
render, colour mode or device size.

The first settings change after a 100 ms pause updates the preview at once. Changes
within 100 ms of each other wait for a 100 ms pause and render only the final state,
so a burst renders at most twice. Resizes and typed page selections always wait for
that pause. The preview renders once the dialog has sized itself to its settings.

On Windows, `printing::PrinterPreparation` starts once the first window is visible
and not minimized. A background thread asks Windows for the installed printer
names and the default. Mervin prepares the default printer or, if there is no
default, the first printer listed. Windows or a driver can contact that printer
even if the user never chooses Print. Mervin reads paper sizes and the default
paper only for the printer it prepares. With no printers it uses PDF output.

Both `WM_DEVMODECHANGE` and registry notifications for the user's printer
settings immediately invalidate cached settings and any automatic preparation
in progress. A dialog or job keeps the printer it already has. Cached settings
expire after one hour with registry monitoring or five minutes without it.
Until then an unreported change can go unnoticed. Mervin does not poll printers
for changes. It retries failed setup on demand, including when the driver could
not create the initial device context.

Print uses the last list and starts a fresh Windows lookup. If the first list
has not arrived, Print waits for it without blocking the window. Repeated requests
in that window keep only the latest one. A prepared printer can supply its paper
and preview immediately. Saved choices for the document and an explicit choice
in the dialog take precedence over a changed Windows default. While the requested
device is being prepared, the paper list and preview show "Loading…". The user
can change pages, select another printer or cancel. A late result cannot replace
a newer choice. When the dialog opens or the user switches printers, the
selected printer supplies defaults for copies, colour and two-sided printing.
Each saved or edited value takes precedence. Editing the page range alone
leaves all three defaults in effect. The same rules apply when the user
selects Print to file during setup and then switches back to a printer.
Print and the system dialogue button wait for the lookup and the correct
device. If Windows cannot confirm the list, the preview reports that
failure and only PDF output is available. Choosing a printer retries the lookup.

Qt's Windows print devices share an unlocked lookup table. Mervin prepares
and configures one native printer at a time. Name lookups use the Windows
spooler directly and can run independently. If the dialog closes without
printing, the next setup waits for the unused printer to close in the background.
Otherwise the next setup can start as soon as the output worker takes the
configured `QPrinter`. The worker alone uses and destroys that printer.

At each fresh setup, the background thread calls `qt_mervinForgetPrinterForms`
in the bundled Windows Qt to clear the selected queue's cached paper forms
and two-sided printing support. It reads both before constructing `QPrinter`.
Opening Print with a prepared printer adds no paper lookup. When the support
lookup succeeds, restoring a different two-sided setting skips that lookup on
the UI thread. Applying the change can still call the driver. Qt leaves failed
support lookups out of the shared cache so it can retry on demand. Stock Qt
lacks this function and can retain outdated information.

If the document's saved choice is Print to file, the dialog requests PDF output
directly. A temporary request for a native printer could otherwise cancel
another job waiting for overwrite confirmation.
The bundled Windows Qt exports `qt_mervinCreatePdfPrinter`, which creates a PDF
printer without looking up a native printer or waiting for native setup.
With stock Qt this optional function is absent. Mervin queues PDF creation
with native setup because Qt's constructor can contact the default printer.

Printer discovery can wait for network browsing, about 250 ms with CUPS and Avahi.
On Linux, `printing::PrinterSearch` searches for printers ahead of Print, on a
background thread. It is installed at startup. Its first search starts on its own
2.5 s after startup, and another every 5 minutes while any window is open and not
minimized. Searches pause while every window is minimized or hidden in the tray, and
a window shown again more than 5 minutes after the last search starts one at once.
The age of a list counts time the computer was suspended. The interval timer stops
during a suspend, so an overdue search also starts when the application becomes active
again, as when the screen is unlocked after a suspend. An application that stays
active through a suspend searches when the timer next fires, up to five minutes late.
Print opens with the last
list and starts a new search, or joins the one already running, and the interval
starts again. A running search that has already begun its listing may miss a printer
added just before Print, so one more search follows it at once, also after several
Prints, and the interval counts from that one. A search whose thread has not begun
lists after Print anyway and needs none, nor does one when Print lists the printers
itself after a search was refused a password, as below. One
search runs at a time, so a search that
never returns holds one thread and stops later ones.

QPrinter, constructed without a printer, searches again itself when there is no
default printer, so a list alone would not spare Print that wait. After its list, a
search therefore builds on its thread the QPrinter for the next dialog, with that
printer's details: for the default printer it found, else the first printer found, else
Print to file. Print and its dialog take the default printer from the last list and do
not ask the print server, which may be a remote one that does not answer. Each prepared
QPrinter serves one dialog. A search started on its own builds it again with fresh
details when the printer has a permanent queue, which asks only the print server. For a
printer the print server discovered on the network without a permanent queue, it keeps
a prepared QPrinter while its list wants the same printer and builds nothing, so the
search does not ask that printer; the search Print starts, or a changed default printer,
builds the next one. It keeps only a QPrinter that prints on that printer and was built
with its details: one built when they could not be read is on another printer or on PDF
output, and the next search builds it again. Print likewise takes a prepared QPrinter
only when it prints on the printer the list gives, and otherwise builds one; one prepared
for Print to file without printers, or for a default printer the list lacks, which
QPrinter finds itself, it takes as it is. When Print takes the kept QPrinter while
such a search runs, that search may end with nothing prepared. When it had begun, the
search that follows it, as above, builds the next one; when it had not, it builds one
itself rather than keep the QPrinter Print took. A second Print before the next search
ends builds one for the printer the list gives, which reads that printer's details from
the server unless the list brought them.

A search lists the printers from libcups's destinations: their names and descriptions,
which ask only the print server and the local DNS-SD service
(`printing::listPrinters()`). It takes the default printer from Qt
(`QPrinterInfo::defaultPrinterName()`), which asks the same, as the destinations mark no
default when the user's lpoptions file has options for the print server's default
printer, or when `PRINTER` names an instance, while Qt still finds one. Reading a printer's details builds a
print device, and for a printer CUPS discovered on the network without a queue, as a
driverless printer on a desktop without cups-browsed, that makes the print server create
a temporary queue and ask the printer. Its destination lacks the queue URI
(`printer-uri-supported`) the print server gives its own queues, also while the
temporary queue exists, and one marked `printer-is-temporary` counts as discovered too.
`QPrinterInfo::availablePrinters()` builds a print device for every printer, so it would
ask every such printer at every search. Before this search existed, that happened each
time the Print dialog opened. After listing, on its thread and before it delivers the
list, a search therefore reads the details of every printer with a permanent queue,
which asks only the print server, and of a discovered printer only when it is the one
the search prepares a QPrinter for and does not keep one; it never reads the details of
any other discovered printer. The list carries the details read. Details refused a
password, or not given, as while the print server restarts, stay unread, and the search
prepares no QPrinter from them. Before the first list exists, Print builds its QPrinter
while the search runs, as it did before searches ran ahead, then waits for the search's
list, details included, if it has begun. A search whose thread has not begun by then may never begin, so Print
searches itself instead, and the thread does nothing if it begins later.

A listing that cannot ask the print server, as when the print service is stopped,
restarting or out of reach, finds no list. libcups then gives no destinations and an
error other than the "not found" with which a print server without printers answers.
The last list and the QPrinter prepared for it stay, an open dialog does not change,
and the next search tries again. When Print has no list yet and its search finds none
for this reason, the dialog opens without printers, as it does for a server without
printers, and Print does not search again on the GUI thread.

A print server can ask for a password. CUPS asks through a callback it keeps per
thread, and Qt registers its password dialog only on the GUI thread, so on a search's
thread CUPS would prompt on the terminal, which can stop a process started in the
background, or fail, which looks like a list without printers. Each search therefore
sets a callback on its thread that refuses without asking and notes the request, and
restores the callback it replaced afterwards (`printing::refusingPasswords()`). It finds `cupsSetPasswordCB2` in the libcups
(`libcups.so.2`) that Qt's print support loaded, so building needs no CUPS development
package. Without that library or symbol, no callback is set. A search that was refused
a password while it made its list drops that list, which may lack every printer, so
the last list stays and an open dialog does not change. Until a later search makes its
list without a request, Print searches on the GUI thread, where Qt's password dialog
answers the server, and starts no search on another thread, which would be refused
again. When Print lists the printers there while a search that has begun runs on its
own thread, that search's list, which may be older, is dropped, as no search follows it
to correct it; this also leaves Print searching on the GUI thread until the next search
that makes its list without a request. Searches still run on their own at the interval,
so when the server stops asking, lists and live updates return without a restart. A
search refused a password only while it built the QPrinter for the next dialog keeps
its list, and Print builds that QPrinter on the GUI thread.

This relies on CUPS. The CUPS print devices keep no shared state, CUPS keeps its
connection state per thread, and QPrinter, its PDF and CUPS engines and QPrinterInfo
have no thread affinity. Qt creates its print support lazily without a lock, and CUPS
keeps the password prompt Qt registers then per thread. The GUI thread therefore
creates it before any search, with `printing::loadPrintSupport()`. No public Qt call
does this without asking the print server, so on Linux that function uses Qt's private
print support API. Creating it loads libcups and its libraries, which takes a few
milliseconds, so the first automatic search waits 2.5 s, like the update check. A
search never shares state with the open dialog, a print job's QPrinter on its tab
worker or the native print dialog. When the Linux worker cannot start, Print
searches on the GUI thread after the QPrinter exists. The dialog uses the details the lists bring,
which give a printer's paper sizes and default paper. It reads a printer's details
itself only for a printer the latest list has none for, as a discovered printer, when
that printer is chosen or named by the saved choices it restores, and not again while it
stays selected; on Linux it reads them on the thread that prepares that printer's
QPrinter, as described below. Records Qt could not resolve have no name and are left out.

On exit, Mervin asks a running Linux search to stop at its next step. It gives
the search or outstanding Windows printer work 200 ms to finish, extended to 3 s
on X11 while Mervin owns the clipboard. If that work is still running, Mervin
flushes its own output and exits without destroying the application or running
static destructors. This keeps Qt's print support available until exit.

On Windows, before this forced exit Mervin calls `OleFlushClipboard` if it owns
the clipboard, so copied data can survive as it does on normal exit. On X11,
forced exit skips Qt's handoff to the clipboard manager, so text copied just
before quitting can be lost. Mervin normally releases the single-instance lock
before this wait. If writes to its own files are stuck, it keeps the lock until
exit and the next copy can wait up to 3 s longer.

On Linux the Print dialog opens on the default printer of the last search, which can be up to
five minutes old, and keeps that selection. Every search that finishes while the dialog
is open updates its printer list, including the first one after opening. New printers
join the list and printers that left disappear, without changing the selection, the
focus, the preview or the dialog's size. A name wider than the list is shortened until
the list opens. A changed default printer does not change the selection. When the
selected printer leaves, the dialog selects the default printer, else the first one
left, as choosing it by hand would, with its paper sizes and preview, or Print to file
when none is left. While Print to file is selected, it stays selected. As with a choice
by hand, the new selection is remembered only when the user then prints. Every list a
search brings from its thread has the details of each printer with a permanent queue,
except details refused a password or not given by the print server; a list Print makes
on the GUI thread, after a password request or when the search's thread does not begin,
has none. Those details replace the ones the dialog had, and when they
give the selected printer other paper sizes, its paper list changes, keeping the chosen
paper when the printer still offers it. Otherwise Print looks for a usable
default as described below. A discovered
printer has details only in the list of a search that prepared a QPrinter for it, as the
search Print starts usually does. Without them, the selected printer keeps the details
and paper list the dialog has until it is chosen again, and details read earlier for any
other printer are read again when it is chosen.

In two cases the first search after opening does more, as long as the user has not
given the dialog any input yet, every choice is still as the dialog opened, and
neither Print nor the system dialogue button was pressed. Input means a key press, a
mouse button press, a wheel turn, touch, a tablet press or input method text in the
dialog or in one of its popups, such as an open list. Input ends this even before it
changes a value, as when Copies is cleared to type another number. A key held down and
repeating, as the Ctrl+P that opened the dialog, and a modifier key alone are no input,
nor is input in the password dialog over the Print dialog, while a printer is prepared.
Choices changed without input, as by code, still end it through the comparison. A
search that ends without a list, refused a password or unable to ask the print server,
ends it too, so the search after it changes no more than any other. When the dialog opened without printers and the search finds some, it shows
what it would have opened with: the default printer, else the first, with the
defaults a new QPrinter on it has, read by the same code as when the dialog opens,
and then the file's saved choices. Print to file is cleared unless the saved choices
say Print to file, in which case it stays selected throughout. The defaults and the
saved choices apply as one change with one preview update. Reading those defaults asks
the print server for that printer. When the saved choices name a printer the list
lacked and the search finds it, they are restored again, also when they say Print to
file, so the system dialogue opens on that printer and Print to file saves it as the
file's printer. In every other case the first search changes no more than any other.

Print and the system dialogue button check that the QPrinter is on the selected
printer. That comparison of names asks nobody. Qt leaves a QPrinter on its previous
printer when the selected one no longer exists. A printer Qt cannot switch to counts as gone and the
dialog switches as above, and again past every further printer Qt cannot switch to,
until one takes it or none is left. Print then stays open and names the first printer
that is no longer available in the preview area until the next change or Print, with
Print available. Pressing Print again within the system's double-click interval does
nothing, so a double-click or a second Enter does not print on the replacement before
the notice can be read. The system dialogue opens on the printer that replaces the gone
one, or, when none is left, names the gone printer in the same way. While either button
is handled, including the file picker, a password dialog for the print server, which
choosing a printer can open, and the wait for an answer about a printer below, a search
that finishes waits and applies only if the dialog stays open. The native print dialog
opens after the dialog has closed, so no search reaches it.

On Linux the QPrinter changes printer only by name. Leaving PDF output in any other way makes Qt
look for a printer itself, which without a default printer is a full search, so the
dialog never does that. Qt asks the print server each time it is asked for a printer it
cannot switch to, which for a queue that is gone takes about 220 ms and longer when the
server does not answer. The dialog therefore asks Qt about such a printer once, and not
again until the selection changes, saved choices are restored or a search delivers a
list. Meanwhile the preview stays on the QPrinter's previous printer or on PDF output.
Print and the system dialogue button ask once more before they treat the printer as
gone, as it may be back.
Print applies the dialog's options after that switch, as Qt maps some of them to the
new printer.

Setting the same paper, orientation, copies or colour again can make the Windows
driver repeat its setup. When opening Print, updating the preview or handing
off to the system dialog, Mervin checks the current printer's settings before
applying the requested values. It still checks that the
selected paper is supported. Paper names, keys and Windows paper IDs matter even
when the dimensions match. Differently named printer forms have separate rows.
For forms sharing a name, key and size, Mervin uses the first reported ID
unless a specific form is selected. On the same printer, Mervin restores the
saved form when the name, Windows ID, key and dimensions still match. If the
driver renumbers the form, a unique match on name, key and dimensions suffices.
Older records may give a rotated or large sheet the key and dimensions from
Qt's table. On the same printer, Mervin also checks that old mapping for forms
now listed with their actual dimensions.
When several forms match the key and size but the saved form is missing or unknown,
Mervin prefers the active form on that printer or its default when switching
printers. Otherwise it uses the first direct match, then the first old mapping.
On Windows, a fresh printer uses the driver's current settings, including
the user's printing preferences where the driver supplies them. These defaults
include paper, copies, colour and two-sided printing. Saved choices take precedence.
Mervin reads the initial paper and margins together. When switching an
existing printer object to another printer, Mervin asks for that printer's
default because Qt can carry the previous printer's paper across the switch.
The patched Qt engine checks for a PostScript custom size before using a
driver-defined form. The printer default and the system dialog use the same
rules to match paper IDs, form names and dimensions. When Windows identifies
a form by name alone, Qt looks for a unique match. It keeps the dimensions Windows
lists for each form in tenths of a millimeter. This distinguishes labels
that round to the same size in points and preserves envelope IDs when
Windows and Qt round the dimensions differently.
Explicit dimensions can override a stale paper ID. If the printer accepts
only fixed stock or the size falls outside its custom paper limits, Qt
uses the listed form if exactly one matches the dimensions.
A difference of one tenth of a millimeter on either axis can be a rounding
difference. If the printer accepts the custom size, Qt can use the
explicit dimensions.
When Windows supplies conflicting dimensions without marking them as valid,
Qt checks the physical sheet size reported by the driver. It keeps the
marked form if both sizes fit the same pixels or the driver confirms neither.
If Windows and PostScript report different orientations for custom paper,
Qt uses the orientation that matches the physical sheet when only one fits.
For this check and for queue settings, Qt compares the original PostScript
dimensions with the sheet in device pixels. The driver can round or truncate
each measurement independently. In either unit, a reported value of `n`
can represent any length from `n - 0.5` up to but excluding `n + 1`.
On each axis, the two ranges must overlap after conversion to the same unit.
The same measurements can resolve a PostScript custom size one point below
the printer's rounded minimum. For example, a 50 mm width can appear as
141 points and 1,181 pixels at 600 dpi, while Qt rounds the minimum to 142
points. Qt checks whether both measurement ranges overlap the printer's
original metric limits. It rejects a sheet that falls outside either limit
on either axis.
Qt keeps a uniquely measured size in tenths of a millimeter, even slightly
above the minimum. Narrowing the ranges to the printer's limits first could
hide an equally plausible undersized sheet.
At 300 dpi, 50 × 150 mm and 50 × 150.1 mm labels can produce the same points
and pixels. A width and length marked as valid by Windows can resolve the
tie if both fit the readings and the metric limits.
If Windows explicitly selects a listed form by ID or unique name, Qt keeps
its ID when the registered dimensions fit those same checks and agree with
any explicit dimensions. An unmarked ID cannot resolve the tie.
If the size remains uncertain or falls between tenths, Qt skips that default.
For a job already accepted by the Windows print dialog, Qt keeps the PostScript
points, resolved orientation and driver settings when the readings agree
and fit the limits.
In that case, Qt can suggest the paper sent to the dialog for a future job
on the same printer. For custom paper, the width and length a reprint would
request in tenths of a millimeter must agree with the settings sent to the
Windows dialog. If the custom default is unchanged, Qt sends the driver's
original settings. Both 55 mm and 55.2 mm can appear as 156 points, but
restoring an unlisted 156-point width requests 55 mm.
For a listed form, Qt uses its registered dimensions. The form must still
match the original page size and name, and its Windows ID must be unique.
Converting the form's rounded points back to millimeters could turn a
50 × 150 mm label into a 50.1 × 149.9 mm label.
For this check, PostScript ID `0x7fff` alone indicates custom paper, even
if the driver lists placeholder dimensions for that ID.
Qt sets `_mervin_reprintPaper` on the dialog only if both dimensions fit
the points, pixels and metric limits and no explicit paper setting conflicts.
For example, the same 425 points can describe a 150.2 mm label, but
1,772 pixels at 300 dpi rule it out.
For recovered custom sizes, the Windows print engine requests
`QPageSize::MervinCustom` even when the dimensions match a standard size.
For instance, Qt defines Postcard as 284 × 419 points, while rounding
a custom 100 × 148 mm sheet gives 283 × 420 points. Mervin uses the
same policy when available to restore saved custom dimensions in millimeters.
Ordinary exact matches still select the corresponding standard size.
When opening or switching printers, Qt skips the queue lookup for
a usable, unambiguous default. If the driver supplies a paper ID without
marking any paper settings as valid, Qt checks the listed form against
the physical sheet. It converts the driver's tenths of a millimeter
directly to pixels. A rounded match takes priority over a truncated match.
Conflicting unmarked dimensions block a truncated match only when
they also fit the sheet by rounding or truncation.
If the ID matches but several forms fit, Qt asks the driver to combine
the queue's preferred matching form with the user's other preferences.
If the driver rejects the form or changes another standard Windows setting
such as the paper tray or two-sided printing, Qt keeps the user's working
form and preferences.
Qt does not interpret the driver's private settings.
If the user's default is unusable, including an unlisted size outside
the printer's custom range, Qt tries the queue's paper with the user's
other preferences. In this case the driver may adjust those preferences
to accept the paper. If that fails, Qt uses the full queue settings only
if they produce a usable, verified sheet. Using those settings can change
the tray, number of copies and orientation. If no usable default remains,
the dialog resolves the paper.
Before using the queue's paper, Qt checks the accepted form and the
physical sheet in the orientation the driver reports, allowing for
rounding in both device pixels and registered paper sizes.
Qt reads the margins from the updated printer context. Mervin fits the
preferred margins to the printer's limits after applying job settings,
since two-sided printing can change the printable area. It repeats that
step when handing a different printer to the system dialog so larger
preview margins do not carry over. A rejected setting
that invalidates the layout disables Print until a valid layout is restored.
If Windows ignores a two-sided request and leaves a valid single-sided
layout, Mervin clears and disables the checkbox for that printer. Switching
back to a printer that supports two-sided printing restores the requested
binding edge. A driver that selects the wrong binding edge still blocks Print.
If the printer has no initial layout, Mervin applies the chosen sheet before
checking whether the printer accepts two-sided printing. It keeps the
preferred margins separately while waiting for a paper choice, then fits
them to the printer's limits in both dialogs.
If a saved size is no longer available or a printer stops offering the
selected size, the dialog tries the printer's default. After a printer
switch without a usable default, it can keep the previous size if the new
printer accepts it. When no suitable size remains, including on first use,
the dialog tries supported A4 or the printer's only fixed size.
If there is no match and several choices remain, the preview asks the
user to choose a paper size before printing. Mervin sends the
orientation when setting up the first sheet because the orientation of an
invalid layout can differ from the printer's.
Mervin sets the initial paper even when it matches if all four minimum
margins are zero, which can mean Qt skipped
the lookup. It also does this for printers that default to multiple copies, so
the driver receives Qt's collation setting.
After a printer switch Mervin sets the paper in the chosen orientation.
It also refreshes the paper when rotation leaves the margin limits unchanged
because older builds of Qt can leave the previous limits in place.

Switching the QPrinter to a printer asks the print server for that printer's device,
and its details when the dialog has none, which for a printer discovered on the network
also asks the printer, about a second, and a server that does not answer holds the
thread until it does. On Linux, where a search runs ahead, the dialog therefore does not
switch the QPrinter it was given. Whenever the selected printer changes, by hand, by
restored saved choices, by the first search or by a replacement for a printer that left
or is gone, and the dialog has no QPrinter on that printer, it prepares a new QPrinter
for it on a background thread, with the details the dialog has or reads there, as a
search prepares the next dialog's QPrinter (`PrintDialog::backgroundPreparer()`). The
dialog keeps the QPrinter it was given, on the printer it opened with, and the latest one
it prepared, and uses whichever is on the selected printer; the caller takes the
prepared one at Print (`PrintDialog::takePrinter()`). Opening the dialog prepares nothing
when the given QPrinter is on the printer it opens on, as the search's prepared QPrinter
is. A printer chosen again while its QPrinter is still prepared shares that preparation,
so a printer whose server does not answer holds one thread, which exit does not wait for,
as with a search. A printer chosen again uses the QPrinter the dialog has for it, unless
a list dropped its details meanwhile, as above; then a new QPrinter is prepared, which
reads them again.

The rules above keep their outcomes; only when a choice takes effect changes. What
needs the printer's QPrinter or details waits for them, in the order it would have run:
the paper sizes, the printer's default paper, the saved paper of restored choices with
the preview and the system dialogue's saved layout, and what the first search shows for a
dialog that opened without printers. Everything else applies at once. Under Print to
file nothing waits for the selected printer, so a printer chosen then, whose details the
dialog has not read, keeps the paper as it is. Its default paper stays pending: a
preparation that arrives while Print to file is selected changes nothing, as below. It
applies once a preparation brings its details, not empty ones, while Print to file is no
longer selected and that printer is still the selected one. Another printer chosen, a
paper the user picks, or Print or the system dialogue button pressed for a printer
meanwhile drops it, so they use the paper shown at the press. Meanwhile the paper list,
the system dialogue button and Print are disabled, and the preview keeps what it showed.
When the answer takes longer than 300 ms, the preview says "Waiting for the print
server to give the settings of %1." with the printer's name. The printer list,
Print to file, Cancel and the other choices stay usable. A QPrinter that arrives for a
printer that is no longer selected, or while Print to file is selected, unless the system
dialogue button or what the first search shows waits for it, changes nothing and is
destroyed, and choosing that printer again prepares another; so is one that
arrives after the dialog closed. What the first search shows waits only while the user
gives no input, as before. A printer whose QPrinter could not be prepared counts as one Qt
cannot switch to, as above: the preview stays on the previous QPrinter, Print is
available, and Print or the system dialogue button asks once more by preparing it again,
waits for that answer with Print disabled, and goes on as above once it arrives. Its
details count as unread; when a later preparation reads them, they replace the missing
ones, with the paper sizes and default paper read from them, as a list with new details
does, and a Print that waited stays open when the chosen paper changed. A choice
of printer or of Print to file meanwhile ends that Print. A new list prepares again for a
selected printer that could not be prepared. A password request of the print server
while a printer is prepared goes, as for a print job (`printing::answeringPasswords()`),
to a window-modal "Password required" dialog over the Print dialog, only while that
printer is still the selected one the dialog waits for; otherwise, and when the Print
dialog closes while the request is open, it is refused without leaving the preparation
waiting. Cancel, or a refused request, ends the preparation as one that could not be
prepared, without a second request, and Print asks again as above. So on Linux no chosen
printer's QPrinter is built on the GUI thread when a search runs ahead.

On Linux the GUI thread can still ask the print server when the default printer's
details or prepared QPrinter are missing, when no list has arrived yet or when
a background search was refused a password. A slow server can then delay Print.

A queue removed after the dialog switched to it is found by the print job. On Linux the
job asks the print server about the queue before it submits anything, on its worker
thread, so a server that does not answer leaves the windows responsive and shows the
job's waiting notice with Stop waiting. Qt's CUPS engine ignores a refusal of the job
by the server, so without this check the job would be lost without a word. The job
first sends one IPP Get-Printer-Attributes request about the queue through libcups,
found as for password requests and with them refused, because Qt's lookup reports every
failure, a stopped or unreachable server included, as a printer that does not exist.
When the server answers that it has no such queue, the job also looks the printer up as
Qt does. That finds a printer CUPS discovered on the network without a queue in the
print server, a driverless printer on a desktop without cups-browsed, also after the
print server removed the temporary queue it made for it, about five minutes after its
last use, and the lookup makes that queue again. Only when the lookup finds nothing
either does the job end as failed with a message that names the printer, and nothing is
printed. When the server asks for a password, nothing is known and the job goes on as
it did before this check. When no answer comes, as when the print
service is stopped, restarting or out of reach, or the server answers with an error
other than that it has no such queue, as when it refuses the request as forbidden, the
job ends with "Could not start the print job.".

On Windows the output worker checks the selected device and looks up the queue
again before submission. A missing queue or a failed lookup stops the job.
An installed printer can still be offline.
If Windows rejects the final page or fails to finish the job, the patched Qt
engine reports failure and Mervin warns that pages may already have printed.

Qt's CUPS engine sends the job when the painter ends, on the job's worker. A print server
that wants a user name and password then asks through the worker thread's CUPS callback,
where CUPS would prompt on the terminal, or fail without one, and Qt's engine ignores the
failure, so the job would be lost while the app reported nothing. The job therefore runs
inside `printing::answeringPasswords()`, which sets a callback on its thread that posts
the request to the tab's current window and waits for the answer. That window asks in a
window-modal "Password required" dialog with the user name CUPS would send, which the user
can change, and the password. When CUPS would send the password unencrypted to a print
server on another computer, neither over an encrypted connection nor over the local socket
or loopback address, the dialog warns that others on the network could read it; the user
can still give it. It asks once the window's queued tab changes are done, and
follows a moved tab. A window in the tray, a closed tab or a stopped job refuses the
request. While the request is open, the tab shows no wait notice, as the job waits for
the user rather than the printer, and the time without progress after which the notice
appears counts again from the answer. When the server refuses an answer, CUPS asks again and the dialog says so.
After Cancel, CUPS's further requests in the same job are refused without asking.
Afterwards the worker reads CUPS's status of the last request on its thread, after
clearing any earlier one (`printing::submissionFrom()`). A job the server refused before
it took anything, with a client error (IPP status 0x0400 to 0x04ff) or one of CUPS's own
authentication statuses (from 0x1000), and a job whose password request got no answer, as
after Cancel, end with "The print server did not accept the print job." Any other
failure, such as a server error or an answer CUPS could not read, after which the server
may have taken the job, ends with "Could not finish the print job." and, for a printer,
the warning that pages sent may already have printed. So does a successful status other
than successful-ok (0x0001 to 0x00ff), as CUPS cancels a job whose document got one,
after sending it, and leaves that status as the last one; only successful-ok counts as
printed. The password is kept
only until CUPS has sent it, and is never logged. As worker threads are reused, also by
printer searches, the thread then closes its CUPS connection, which holds the credentials
sent, and forgets a changed user name. The queue check before the job still refuses
password requests, as above, so the dialog comes when the job is sent.

Print to file reserves and checks the destination against the source and open tabs before
output begins. Mervin's own dialog writes a PDF. The Windows system dialog can also
request the printer driver's output with `FILE:`. Mervin asks for a `.prn` filename
before starting that job. Cancelling leaves the previous choices and file intact.
For both PDF and driver files, the worker checks the destination and reads
any existing contents before asking for overwrite confirmation. The default
answer is No. Mervin asks once, after the file picker closes.
No returns to the picker with the current print settings and filename.
Choosing a different filename starts a fresh check. Cancel ends the job.
The question follows the source tab when it moves between windows and
waits until that tab is visible and selected before appearing.
On Windows, if a pending job blocks another dialog in the printer setup queue
before the overwrite question appears, Mervin cancels that job. This applies
only to driver files and PDF output using stock Qt. Direct PDF output bypasses
the queue, so it keeps its pending question and never triggers this cancellation.
Cancellation leaves the file and saved print settings unchanged. When the source
tab is visible and selected, Mervin reports that the job could not start.
A question already on screen stays open.
If Mervin unloads the source while the question is pending, it reports
that the print job could not start.
The worker checks the resolved path and contents again under the write lock
before opening the output and just before committing it. For existing files
it compares file identity, size and timestamps across each read so another
save during the read can be detected. A changed destination or a symbolic
link stops replacement. The lock coordinates Mervin jobs. Another program
can still write between the last check and the final rename.
Both paths write to a private temporary file and close the printer before the worker
replaces the destination through DocumentOutput. Stop before the guarded replacement
keeps the destination's previous bytes.

Windows can finish the job before the driver releases its file. For driver output
the worker checks every 50 ms for up to 30 seconds. It needs a nonempty file
that stays unchanged for 250 ms and a handle that excludes writers through the
copy. This detects a file still being written, but cannot predict a driver
reopening a closed file after a longer pause. A timeout leaves the destination
untouched.

If a driver still has the file open at cleanup, Mervin retries in the background
for up to a minute. Windows startup also checks for abandoned jobs. An exclusive
marker tied to the temporary directory identifies the job and protects active
jobs. Mervin creates the directory and marker with the current user as owner,
giving access to that user and the Windows system account. This also applies
when Mervin runs as administrator. Mervin leaves files it cannot safely remove,
including links, in place.

Closing tabs or windows commits active editors and offers Save, Discard, or
Cancel for unsaved changes.

Split retains overwrite and password consent with its source tab until that tab
is selected in a visible, restored window. It never selects a background tab to
ask. Each retained command keeps a stable identity across retries and tab moves,
and checks its loaded-document identity, path and captured source version before
delivery. A new page-tool command supersedes older consent. Tab closure, source
replacement, Stop, declined consent and completion release retained choices and
passwords. Split's entered retry password is not copied into the tab's password cache.

Page deletion, extraction, merge, split, and rotation preserve editable measurement
metadata. Page numbers follow output order (including duplicates); rotation transforms
points and swaps anisotropic manual scales on quarter turns. Merged documents use the
display defaults of the first contributing measurement set.

Opening a document reads `/Mervin_Measurements` through the open MuPDF document
(`Document::mervinMeasurements`), and page operations read it with qpdf
(`measurementPages::read` through `measurementPages::decodeBlob`). Mervin writes the blob
as a stream with a single `/FlateDecode` and no `/DecodeParms`. Both readers accept only a
stream with no filter or that single `/FlateDecode`, given as a name or a one-element
array, and refuse anything else before decoding. A filter's parameters, such as a PNG
predictor's `/Columns`, size its buffers before any data is read, and chained Flate stages
can keep a core busy for a long time without producing output. Both also refuse `/F` and
`/DP`, MuPDF's abbreviations for `/Filter` and `/DecodeParms`, which qpdf ignores. Both
stop once the decoded data passes 16 MiB (`kMaxMeasurementBlobBytes`), since neither
library limits Flate output by default. Empty Flate blocks decode to nothing, so a stream
can hold far more encoded data than it decodes to. Before decoding, both readers count the
encoded bytes in a pass that keeps none of them, and refuse a blob with more than 16 MiB
and 64 KiB (`kMaxMeasurementBlobRawBytes`), which leaves room for Flate's own overhead.
The pass counts the bytes each library reads rather than trusting `/Length`, and stops
just past the limit. Both also treat a warning during the decode as a failure, because
MuPDF and qpdf return what they could decode from a Flate stream with a bad checksum or
missing data and only warn. The MuPDF reader flushes pending warnings and sets a warning
callback on the document's own `fz_context` for the read, then restores the previous one.
The qpdf reader compares the owning QPDF's `numWarnings()` before and after. qpdf accepts
a wrong Flate checksum without any warning, as other readers do, so the qpdf reader keeps
the last four encoded bytes from the counting pass and compares them with the Adler-32 of
the decoded data. A refused blob opens as no measurements and fails page operations with
Invalid measurement metadata. Both readers also refuse a blob that is not a stream, such
as a string, which no Mervin release writes. Every write of the blob goes through
`measurementPages::store`, from page operations by way of `measurementPages::write` and
from Save and copies by way of `MeasureExport::embedMervin`. It throws before the output
is written when the JSON passes the same 16 MiB, so Mervin never writes a blob its readers
would refuse, for example after a Merge combines the measurements of several files. Split
stores each part's measurements before that part's writer opens, so a refused part fails
the split and keeps the parts written before it. The operation fails with "The
measurements are too large to save." (`PageOps::measurementsTooLargeError`), which the
Merge dialog shows in place of its write-failure summary.

A document whose blob is present but unusable, because `mervinMeasurements` refused it or
`TabPage::readDocument` could not parse it, records that on the `Document`
(`measurementsUnreadable`). Its measurements would otherwise be lost silently, since the
viewer starts with none and every save writes the viewer's measurements. Save with edits,
the unload recovery copy and Save as copy then write through `MeasureExport::keepMervin`,
and a flattened export, which may replace its source, keeps the blob too. Both mark the
blob stream with qpdf's `setFilterOnWrite(false)`, so qpdf copies its stream data without
decoding it, whatever its size. MuPDF's own rewrite in `savePdfTo` copies a filtered
stream's raw bytes, so a Flate-encoded blob keeps its bytes exactly. An unfiltered blob
gets MuPDF's usual Flate compression, with the same decoded bytes. A string blob keeps its
value in both writers. The viewer refuses `setMeasureMode(true)`, calibration, Set Scale
and a resumed measure state for such a document, and the Measure action says why, so no
new measurements exist that a save would drop.

Opening in the viewer uses MuPDF. Security, page operations and measurement
exports also use qpdf, which can inflate a whole object stream when it resolves
one contained object. Mervin requires qpdf 11.10 or later and sets
`Pl_Flate::memory_limit` to 64 MiB before the first qpdf open. This global setting
limits cumulative decoded output per Flate decoder. It also refuses legitimate
Flate streams larger than the limit. It is not a total process memory limit and
does not bound other codecs, predictor allocations, object counts or aggregate
retained data. All qpdf document operations therefore run in a memory- and
CPU-limited helper, with at most two live helpers per application process and bounded IPC
and output. The GUI process retains output ownership and publication. See
[Bounded qpdf workers](QPDF-WORKERS.md) for exact limits, platform differences,
compatibility tradeoffs and the boundaries of this protection.

qpdf can turn a decoder exception into a warning, skip the affected object and
still produce output. `checkQpdfWarnings` therefore rejects its specific Flate-limit
warning after source processing and before atomic publication, checking copied
output objects too. Other repair warnings remain accepted. `QpdfReadState` also
retains source I/O failures that qpdf swallows. Every qpdf writer checks that state
before committing, and page operations retain the input filename for a deferred
read failure. Real padded required-object and optional-annotation fixtures verify
rejection without replacing the destination on qpdf 11.10 and current qpdf 12.

`AtomicPdfWriter` streams all qpdf output through the parent's `QSaveFile`, including page,
security and measurement operations. A failed write discards its temporary file;
only a complete write replaces the destination. A split commits each output file
individually. The worker's parent and `DocumentOutput::replace` hold the destination's
`job::DestinationLock` from opening the temporary file to the end of the commit, and
a stop before commit admission discards the temporary file. An admitted commit can
still finish after Stop (see Disk access off the UI thread). A split stopped part
way keeps its committed files. Flattening copies inherited resource/font
dictionaries and allocates a unique label font name, preserving existing page fonts and sibling resources.
The Rotate prompt uses the same validated page-range grammar as Print, Extract and
Delete.

`ZoomAnimation` owns visual interpolation state, timing and overlay transforms;
`ViewerWidget` captures viewport rectangles and coordinates layout and repainting.
Comfort workers reuse their region plan until an image rectangle starts or ends;
each worker has its own mutable cache. Rectangle priority and pixel treatments are
unchanged.

The October 2026 improvement pass covered lifetime/save correctness, asynchronous
search/OCR, indexed viewport lookup, settings persistence, component extraction,
and a source-wide comment audit. Validation combines required synthetic regression
tests on Linux/Windows, Linux ASan/UBSan, and explicit public-corpus profiling.
The benchmark procedure and its limits are recorded in `BUILDING.md`.

## Persistence

Primary application files live in one per-user directory:

- Windows: `%APPDATA%/MervinPDF`
- Linux: `$XDG_CONFIG_HOME/mervin-pdf`, normally `~/.config/mervin-pdf`

The files are:

| File or directory | Purpose |
| --- | --- |
| `config.toml` | settings and saved window state |
| `recent.json` | recent paths, timestamps, page counts, favourites, and per-file print settings |
| `viewstate.json` | page, zoom, rotation, and scroll state per path |
| `session.json` | currently open files, active document, and files kept while their drive is unavailable |
| `recovery/` | edited document snapshots and metadata for unloaded tabs and in-place Save |
| `tessdata/` | writable OCR language models |
| `downloads/` | PDF downloads when no normal download directory is available or a profile is active |

Paths are normalized before deduplication and lookup, with case folding on Windows.
Corrupt or missing state files fall back to defaults instead of blocking startup.

Each recent entry may contain a `print` object with the choices accepted by the
custom or native print dialog. Cancel does not replace them. The record keeps
printer identity, paper dimensions and key, orientation, page selection, copies,
scale mode and custom percentage, colour, quality, alignment and duplex binding mode.
For printer output, both dialogs also save the driver's paper name and Windows
paper ID when available. This includes Windows driver output to a `.prn` file.
PDF export omits these printer-specific details. Choosing a `.prn` file does
not make the next job export a PDF or send it to a file automatically.
The record never includes an output filename or a calculated automatic scale.
Reopening the document preserves these choices, and removing its history entry
removes them.
Restoration uses available printers and paper, clamps numeric page ranges to the
current document, and validates custom page selections without changing their order.
An invalid saved custom selection must be corrected before printing. Entries without
print settings retain the current printer and document defaults. WindowManager saves
changes through the existing background writer for `recent.json`.
Mervin saves custom metric dimensions alongside the size in points, so reopening
a document preserves fractions of a millimeter. Older records still use points.
Saved choices also replace the defaults used when opening the native print dialog.
On Windows this includes custom paper that the driver accepts by size but does
not list as a form. After a printer switch, the native dialog uses the newly
selected printer's default paper. If the printer reports no usable default,
the native dialog can keep the current size only if that printer accepts it.
The native dialog can also use the printer's default when a saved PDF size
is unavailable on that printer.
Windows can accept a PostScript sheet whose reported width or height falls
one point below the printer's rounded minimum. The current job keeps the
settings Windows accepted.
For another job on the same printer, Mervin can keep the paper it passed to
Windows if the accepted size cannot be reused. Qt must confirm that both
original dimensions fit the printer's limits and agree with the reported
points and physical pixels. Mervin checks the form name and Windows paper
ID before keeping that paper. This also applies to native `.prn` output and
when Print to file was checked in Mervin before opening the Windows dialog.
Without that confirmation, or for a usable size, another printer or PDF
output, Mervin saves the accepted paper. If that paper is unavailable next
time, the usual paper fallback applies.
If the native dialog returns an invalid layout, Mervin reports that it
could not start the job and keeps the previous saved choices.
The native dialog supports All, Current page and numeric ranges. A saved custom
page-order expression still belongs to the custom dialog and opens as All in the
native dialog. Two-sided printing retains the native automatic, long-edge or
short-edge choice even though the custom dialog shows it as a checkbox.

The saved print settings also include One per sheet or Repeat page, rows and
columns, and repeated-page orientation. One per sheet remains the default.
Repeat starts at 2 rows and 4 columns, with each dimension limited to 1–8.
Every selected source page gets its own sheet containing that page in each
equal cell of the printable area. The Copies count still belongs to the whole
job. The layout adds no extra margins or gaps. Actual size and Custom scale
clip within each cell, while Fit to cell calculates its percentage from cell
dimensions. Dashed cell guides appear only in the preview.

Repeated-page orientation is separate from sheet orientation. As shown retains
the viewer rotation. Portrait or Landscape adds a clockwise quarter turn when
the displayed source page has the opposite shape. Square pages keep their
rotation. The choice is applied per source page, including mixed-size documents,
and is inactive for One per sheet. Native printer selection retains the repeated
layout and content orientation while continuing to use its existing Fit and
centered placement defaults. Repeated rasters are prepared once per band and
drawn into each cell, preserving the existing bounded-memory print pipeline.

The directory can be on a network share, as with a roaming or redirected Windows
profile or a home folder on NFS. After startup, settings, store and recovery file
work runs in the background. Open from URL still creates and writes its download
directory on the UI thread, including when a profile or fallback places it here.
Startup reads the settings, the three stores and the recovery manifests before the
first window, which needs them; `ConfigPaths` creates the folders then, once. Later
`Settings::load()` returns the values in memory, and `appfiles::write`
(`io/AppFiles`) saves the settings and stores on a background thread through
`QSaveFile`, in the order asked. A newer write of a file drops a write of it that
has not started and that nobody waits for. Closing a tab removes its recovery files
the same way, the copy only once its document has closed on a background thread, and
tabs restored lazily adopt the recovery manifests startup found. Ordinary quitting waits up
to 5 s in all for those closes and then the writes before `WindowManager` lets go of
the single-instance lock, so the next copy reads them. With a profile folder that
stopped answering, the last writes land when it answers again or never, the process
says so on stderr, and a restart asked for (a new UI language) is skipped, as the
new copy would read the files without them. The Settings window and
the first-run window keep their question open when a save fails, so they wait up to
5 s for their own write, in its turn among the others. A write still waiting after
that lands later and counts as saved. The values in effect are the running
process's, so an edit made to `config.toml` by anything else while Mervin runs is
overwritten by its next save.

In-place Save and edited unload write their private PDF and version-1 manifest on
their worker. They set owner-only permissions and commit the manifest through
guarded `QSaveFile` before releasing the original document. These writes must
finish before adoption, so they do not use the application's serial background
write queue. The UI claims the manifest only after committing it. Stop or selection
before unload adoption schedules removal of the job's PDF and manifest after its
handles close. Committed recovery also waits for the session outcome and remains
discoverable after successful session end, as described above. After adoption, the
tab owns its recovery until Save succeeds or the user closes the tab, with the same
session outcome gate on removal. An abandoned loader
or an earlier stopped writer can still read a recovery input, so removal waits
for both readers and writers without blocking the UI. A superseded unload
checkpoint keeps its manifest until its readers close and its PDF is removed.

Settings saves merge only fields changed since that window's last load/save, preventing
stale windows from overwriting newer preferences, and commit through `QSaveFile`.
Every save writes all known keys and drops keys this version does not read. A default
that should also reach existing profiles therefore needs a new key, as `auto_update`
and `recent_keep_removed` have.
Closing a window batches view-state updates into one write.
Recent history kept (`recent_retention`) caps both stores. `RecentStore` keeps that
many of the newest entries that are not favourites, plus every favourite.
`ViewStateStore` keeps that many of the most recently updated view states of files
that are not favourites, plus every favourite's, which `WindowManager` marks
(`ViewStateStore::setKept`). A starred file therefore never loses its place or its
view to age. An entry that loses its star, and its view state, count again from
the next trim.
When the Recent setting to keep deleted or moved files is off, `WindowManager` has
`FileProbe` check the recent paths whenever the list is shown and drops entries
whose file is gone while its volume is attached (`FileFacts::removed`), together
with their view state, in one save. Clear missing files checks its entries again
first, so a file back in the meantime stays. The Recent page never touches the disk
itself. Its rows show the missing state and the file size from the probe's answers,
and a row shows no size and counts as there until its check answers. Rows are
checked again when listed after their answer is two seconds old. The Locate dialog
for a missing file starts in its folder only when a check found the folder.

On Windows the volume is the drive or UNC share. Elsewhere a GVFS path counts while
its share folder exists. Otherwise `RecentStore::isVolumeAttached` reads the mounted
file systems from `/proc/self/mountinfo` and the configured mount points from
`/etc/fstab`, and `mounts::holdingMount` (`recent/MountTable`) decides. The deepest
mounted file system above the path holds it and must answer `statvfs`, since a
network share can stay mounted after its server went away. The volume is away when
an fstab mount point or an automount (`autofs`) point lies between that file system
and the path, or when the path is under `/media`, `/run/media`, `/mnt` or `/net` with
nothing mounted below that folder. While such a volume is unmounted, Recent keeps
every file on it, and session restore keeps one in its top folder, where the empty
mount point is left behind. Recent and the session store canonical paths, and the
kernel lists mount points without links. The fstab folders are compared as written,
since resolving links in them would look inside other volumes and could mount an
unrelated automount point. A line written through a link, such as `/mnt/data` where
`/mnt` links to `/var/mnt`, is therefore not matched. The mount list is read as text
because `QStorageInfo::mountedVolumes()`, used only when mountinfo cannot be read,
queries every volume, which stalls on an offline share and mounts every automount
point.

The mount list cannot tell the empty folder of a share mounted by hand outside
fstab, such as an sshfs share, from a folder whose file was deleted. So when a file
is opened and is there, `WindowManager::recordOpen` stores the mount point of the
file system that holds it with its Recent entry (`RecentEntry::mount`, `"m"` in
`recent.json`), read from mountinfo only. A file opened while it is missing, such
as a crash recovery tab opened lazily, keeps the mount recorded before. For an entry
with a recorded mount, the volume is also away while another file system holds the
path and that folder still exists. A recorded mount never makes a volume attached
that the mount list calls away. A folder that went with its volume, as udisks and
per-login mounts such as KDE's kio-fuse leave it, falls back to the mount list.
Outside `/media`, `/run/media`, `/mnt` and `/net` that finds the file deleted, so
pruning drops it. Only the folder is recorded, so another volume mounted on the
same folder counts as the file's volume, unless that folder is `/media`,
`/run/media`, `/mnt` or `/net` itself.
`recordOpen` keeps the recorded mount at first and has `FileProbe` check the file;
the mount it is on now replaces it once the check finds the file there. An entry
without a recorded mount, such as one an older version wrote, gets the mount from
the first check of any kind that finds its file there, such as the Recent page's
own checks or a prune pass. `WindowManager::onFileChecked` collects those mounts.
It saves `recent.json` and announces the list once when the prune pass that found
them has its last answer, and otherwise `kMountSaveMs` (half a second) after the
first one, on a timer that later finds do not restart. `FileProbe` answers one file
at a time, so a pass on a slow share saves at most twice a second rather than once
per file. An ordinary quit saves the mounts still waiting, before the final write
of the app's files. Such a check never replaces a recorded mount.
`recordOpen` gives the mount to the session too, which saves it for each open or kept
document in `"mounts"` of `session.json`. Restore therefore still has it after Recent
trims or clears the file. For a session saved before that field existed, restore
takes the mount from Recent and keeps it from then on. A missing file under a
folder that is its recorded mount point, and is no longer used as one, stays listed
as away until it is cleared by hand or opened again. An entry from an older version
has no recorded mount until a check finds its file. Until then, a share mounted
outside fstab that holds the file is not recognised while it is unmounted.

`SettingsDialog` edits a copy of the settings. It emits a request for a manual update
check, and on Apply, or OK with changes pending, a request to apply the edited copy;
only its OCR language list changes files, through the OCR folder's thread. `MainWindow::applySettings` saves
that copy, re-applies viewing defaults to the open document only when they changed,
and broadcasts theme and annotation defaults through `WindowManager`.
The last update check's UTC timestamp and the pending download's version, path and
SHA-256 use `QSettings`; the downloads themselves live in a machine-local `updates/`
folder (`%LOCALAPPDATA%\MervinPDF` on Windows, `$XDG_CACHE_HOME/mervin-pdf` on Linux,
or inside the profile). Copies of different package kinds run by one user, such as an
AppImage beside the .deb install, share both, so each kind keeps its state under
`update/<kind>/` (for example `update/appimage/pendingFile`) and its downloads in
`updates/<kind>/`, named by `update::packageKindName`. A copy reads, installs and
deletes only its own kind's state and files. Earlier versions kept one shared
record under `update/` and the downloads in `updates/` itself. A copy still resumes
and cleans up such a record and such files when the file name is its kind's package
(`update::isPackageFileName`), leaves other kinds' alone, and uses the shared check
date until it has its own. Release assets and pending records require a 64-digit
SHA-256 digest. Hashless legacy pending records are discarded and force a fresh
HTTPS release check even when the last check is recent. Before installing, the
updater copies the package into independent private staging and verifies those
bytes against the expected digest. A mismatch discards the download and sets
`update/<kind>/checkDue`; the next completed check clears it. `Updater::install`
also refuses a file whose name is not this kind's package. Replacing the original
download after validation cannot change the staged installer. Arbitrary same-user
code that can alter the running process or its private staging is outside this
guarantee.

After a new automatic download and its pending record are saved, the updater waits
for other dialogs and asks whether to restart Now or Later. Later is the default;
Escape and closing the prompt also defer the update. No installer or AppImage
replacement runs before that choice. Later keeps the verified package for the next
application start, when automatic updates resume it without downloading it again or
asking the same question. Turning automatic updates off cancels pending automatic
work as before. Now follows the existing save prompts and close checks, and reports
installation errors as a manual request. A canceled save keeps the package for
retry. **Check for update** keeps its existing immediate installation flow.

AppImage replacement verifies a second staging file beside the destination before
atomic rename. The detached MSI helper removes its private package and directory
after the installer exits. Linux package-manager staging stays alive through the
`QProcess` result and is removed on success, failure or cancellation. Without a
supported package manager and `pkexec`, a manual check offers the existing download
page and retains the pending package for retry. A cached update resumed without
release metadata uses the official latest-release page. It does not hand a temporary file
to a desktop installer whose completion cannot be observed. At each start, also with automatic updates off, an installed
copy deletes its kind's downloads that are no longer newer than itself. A response
to the release check that is not a JSON object with a string `tag_name`, such as a
network filter's page sent with HTTP 200, does not count as a check. `Updater`
reads and writes this state and the downloads, streams a download to disk, and finds
the package manager or replaces the AppImage on one background thread, in the order
asked, and each step of a check, download or installation goes on when its disk work
answers. Pending-file availability checks also run on that worker before the UI
receives the validated record. A step whose operation ended meanwhile, as when automatic updates were
switched off, is dropped.
The last check date is read when the updater starts and kept in memory, so Settings
shows it without reading the profile. Handing off to the Windows installer consumes
the pending update first, then closes the windows, starts the installer and quits in
one step, as a quit that came later would let an open dialog's event loop delete the
closed windows under it. The handoff goes ahead only once the consumed state is
written. When the windows do not close, a manual installation that found Mervin busy
says so, and Cancel in a save prompt ends it without a message. Quitting waits for the updater's writes, such as an update put back after
the installer did not start, within the same 5 s it gives the app files. An automatic
installation checks again for other open dialogs after each disk step and waits for
them before it closes any window. Windows file-handler registration uses the per-user registry. A profile redirects the Qt
settings as well as the files above.

## Theme and icons

All themed application-chrome and viewer-surface colors are defined in
`src/ui/ThemeTokens.cpp`. `Theme` builds the application stylesheet from those
tokens and the selected system or custom accent. Colors written into PDF content and
the compile-time Comfort transform ramp are deliberate data-level exceptions.
Document color transforms are separate from application chrome so page appearance
can be changed independently. On Windows, the native title bar uses the system's
default caption and text colors in both UI themes.

The dark theme is "Nord", lifted blue-grey surfaces chosen for comfort in long
sessions: no near-black wells, body text at about 9.4:1 and a soft frost accent
that carries dark text. The light theme is "Cool slate", cool blue-grey bands with
white controls around the same slate canvas. Both themes install a matching
`QPalette` for native widgets, carrying the accent. Explicit dark and light
preferences take precedence even when the platform cannot force its colour
scheme. While the accent setting is "system", `Theme` reads the OS accent from
the platform palette in either theme,
and again whenever the platform reports a theme change or replaces the palette,
as Plasma does. Windows 11 reports a lighter shade of it in dark mode; Qt's GTK
theme and its built-in KDE theme report it only as the selection colour. A role
that still holds Fusion's #308cc6 came from Qt rather than the desktop, as on
Linux without a desktop platform theme, and counts as no accent. The OS accent
is lightened in dark or darkened in light, keeping its hue, until it reaches the
3:1 the design accents keep on the window and in the well. The design accents are
the fallback when the desktop reports no accent. The custom accent Reset value
is `#62c9ff` in both UI themes. Turning off the system accent keeps the resolved
system colour. Text on an accent fill is white or the theme's dark ink, whichever
has more contrast. The wait bar over a busy tab is pale yellow in light. In dark it
takes the popover surface with a yellow line along its bottom edge, so the page
under its veil stays easy to read.
`tst_theme` checks each theme's key text pairs against WCAG contrast targets.

The interface icons are [Lucide](https://lucide.dev) SVGs, vendored unmodified in
`resources/icons/lucide` and compiled into the `mervin_icons` library as a Qt
resource. `ui/Icons` renders them through Qt SVG in the theme's ink, so Windows and
Linux show identical artwork without depending on a platform icon font; the
stylesheet's check marks, close crosses and arrows are rendered from the same set.
Those are PNGs in memory, published as Qt resources (`io/MemoryFiles`) under a new
root for each theme, because the style sheet engine loads `image:url()` files on the
UI thread as it paints.
Icons use a 1.5-unit stroke on Lucide's 24-unit grid, which is one logical pixel in
the menus' 16 px icons. The toolbar's 20 px icons keep that one-pixel line, 1.2
units, so they match the menus at every display scale. Each icon is drawn from its
SVG at the exact device size it is shown at, so 125%, 150% and 175% scaling get
native renders rather than a larger render shrunk to fit. No render draws a line
thinner than about 1.07 device pixels. At one pixel or less Qt's raster engine uses
its hairline stroker, which drops the dots in icons such as Outline, About and
Keyboard shortcuts. A 16 px icon at 100% scaling therefore gets about 1.6 units,
and a 20 px one about 1.3. The Document menu's Split and Merge icons are Lucide's
split and merge turned a quarter clockwise, so their arrows point right.
Extract Pages mirrors Lucide's file-output horizontally, so its arrow points
right out of the document and its page fold moves to the upper-left corner.
Save Page As uses the same mirrored icon.

Fit page and Fit width have separate toolbar buttons, each selecting its mode
without toggling. Their icons overlay a centered directional arrow at 65% scale
inside Lucide's square, with the same stroke weight on both layers. Ctrl+1 selects
Fit page, Ctrl+2 selects Fit width, and Home continues to toggle between them,
selecting Fit page from custom zoom. The fit actions are disabled while the Recent
view is active or no document is open.

The Fill Forms button between Measure and Comment shares its action and Lucide
pencil-line icon with the page context menu. Ctrl+Shift+F toggles the same action.

The main menu button sits at the far end of the toolbar and uses Lucide's ellipsis
(⋯). It used to be a ☰ directly before Recent, whose list-clock icon also starts
with stacked lines. Qt opens a tool button's menu from the button's near edge, so
the window lines the menu's far edge up with the button instead, keeping it inside
a window that is not maximized. The menu leaves out commands with toolbar buttons.
Their shortcuts stay registered on the window, because a toolbar button passes on
its shortcut only while it is enabled, and Recent disables the document group. The
toolbar cannot be hidden, because it holds the main menu. The window's right-click
menu leaves out its entry, and a toolbar hidden by an earlier version shows again.
The main menu stays outside a horizontally scrollable command row. On compact
windows, file buttons use their icons and tooltips, and the row scrolls to expose
all remaining buttons and the page and zoom editors. Keyboard focus scrolls a
control into view; buttons accept tab focus and retain accessible names. This
uses `QScrollArea` because the ordinary toolbar menu overflow cannot host these
existing composite controls. The window's minimum width is 480 logical pixels
and no longer follows the full toolbar or a changing page count.

The application and packages share the repository's approved icon assets.

### Application icon

The default is [mervin-icon.ico](../resources/icons/mervin-icon.ico), with matching
[SVG](../resources/icons/mervin-icon.svg) and
[PNG](../resources/icons/mervin-icon.png) assets. This is the selected
`mervin-p06-raised-p` design, renamed for application use. It retains the folded
blue page and original gradient, with the longer P stem and raised letter. The
page fills the icon's full height.

The original gradient is used at every size. Qt windows, dialogs, the taskbar,
and Recent files use the approved PNG frames embedded in the application.
Windows executable resources, installers, shortcuts, and PDF associations use
the same ICO. The Microsoft Store package uses the same frames as unplated
target-size images, so its taskbar, Start menu and file icons match the other
builds. Linux packages and AppImages install the PNG frames and scalable SVG
under the existing `mervin-pdf` desktop icon name.

See the [icon asset notes](../resources/icons/README.md) for geometry, export
sizes, and verification.

## Platform integration and networking

Windows integration registers a per-user PDF handler and opens the system Default
Apps page; Windows still requires the user to confirm the association. Linux
packages install a desktop entry, MIME metadata, and icon, leaving the default-app
choice to the desktop environment.

Mervin sends no telemetry and does not upload documents for processing.
Web requests cover explicit URL opens and downloads, the OCR model catalog
and selected model downloads, and update checks and downloads.

On Windows and Linux, automatic printer discovery and preparation can cause
the operating system or drivers to contact printers or print services over
the network. Mervin sends no document contents and starts no print job as
part of these checks. Printing sends document contents to the selected printer
and print service.

## MuPDF patches

Mervin builds MuPDF 1.28.6 with the patches in `scripts/mupdf-patches`. Each patch
file starts with a note that says what it changes in MuPDF, why, and when Mervin
changed it. `scripts/build-mupdf-linux.sh` and `scripts/build-mupdf-windows.ps1`
apply the patches with `git apply` to the source release they download and verify,
and record the patch set's SHA-256 in `mervin-patch-set.sha256` beside the
libraries. `cmake/FindMuPDF.cmake` refuses libraries built without the current set,
and the CI cache keys use the same identity, so no build links an unpatched or
outdated MuPDF. `tst_mupdf_store` covers the store fixes and `tst_form_model`
covers saved list-field selections and raster differences. MuPDF 1.28.6 changes its
Brotli dependency but leaves the first five patch targets unchanged. Those patches
retain their original 1.28.5 provenance and apply unchanged to 1.28.6.

The first three patches are Artifex's fixes for MuPDF bug 709849. Artifex committed them to
MuPDF's master branch on 2026-10-20, but no release has them yet, so Mervin applies
them to 1.28.6. Each one makes the same
changes as its MuPDF commit. When MuPDF is updated, delete the patches whose fixes the
new release has, either as the master commit or as a backport with the same title.
Backports to a release branch get new commit IDs. Rework a remaining patch that no
longer applies, and keep a test for each one.

`0004-pdf-inherit-list-widget-options-and-top-index.patch` is a local fix for
MuPDF's list-field appearance writer. It reads inherited `/Opt` and `/TI`, as the
field enumerator already does, so a shared field's parent options do not become
blank appearances after editing. The patch preserves list type, parent hierarchy
and saved `/V`. Patch 0006 adds selected-row highlighting.
Remove this patch when the pinned upstream release includes the same inheritance fix.

`0005-fitz-account-for-explicit-store-removal.patch` subtracts an explicitly removed
entry's size while the store lock is held. Without it, `fz_remove_item` leaves the
byte count inflated and later inserts can evict live cache entries prematurely.
The regression covers hashed and scanned keys. Remove the patch when the pinned
release includes the same accounting fix.

`0006-pdf-highlight-selected-list-options.patch` paints selected options with white
text on blue in saved list appearances. It inherits `/V`, `/I`, `/Opt` and `/TI`,
matches export values and paints display labels. `/I` distinguishes duplicate export
values. It draws visible options as separate clipped rows, preserving Unicode font
resources and shaped text. The test inspects saved `/AP` streams before reopening and
compares actual selected and unselected pixels on shared widgets. The editor still
offers one choice at a time; existing multiselect values render without being flattened.
Combo appearances also show display labels instead of export values. `FormModel`
retains the selected option index alongside its display label. Editors pass that
index through queued edits, so equal labels can retain different export values
and equal export values can retain different indices. Choice edits update `/V`
and `/I`, and shared widgets regenerate together. Label-only model callers still
support label matching and custom text in editable combo fields. Remove the patch
when the pinned upstream release provides the same appearance behavior.

`0007-tesseract-update-runtime-to-5.5.4.patch` updates the bundled Tesseract
runtime sources, which matched upstream 5.5.2, to upstream 5.5.4. The MuPDF OCR
adapter, allocation hooks, disabled legacy engine and double-precision settings
remain unchanged. Both platform source lists drop the obsolete files removed
upstream. The Linux builder recreates its archives when the patch set changes,
because `ar cr` alone retains members whose source files have been removed.
`tst_tesseract_models` checks malformed dimensions, weights, layer relationships,
empty network stacks, null-character indices and recoder ranges. Valid controls
and `tst_ocr` also exercise real model loading and recognition.

`0008-mujs-update-to-1.3.11.patch` applies the complete MuJS release delta,
including regex positions beyond 64 KiB, numeric array keys and exception
cleanup. It also corrects the new upstream array-conversion rollback loop to
delete index `k` instead of repeatedly deleting index `i`. Otherwise allocation
failures retain migrated values after the application removes them from the array.
`tst_mujs` injects failures at successive allocations and checks collection of
removed values, preservation of other properties, and a successful retry. It
exercises the linked engine without enabling PDF JavaScript
in Mervin. Remove or refresh these dependency patches when MuPDF carries the
same fixed upstream sources. Keep both platform builds and the regression tests.

- `0001-fitz-read-found-store-values-under-the-lock.patch` is MuPDF commit
  `5ba5c97` and changes `source/fitz/store.c`. `fz_find_item` and the duplicate
  branch of `fz_store_item` read the found entry's value after they release the
  store lock. `fz_filter_store`, `fz_remove_item` and `fz_empty_store` free an entry
  whatever its reference count, and MuPDF calls `fz_filter_store` itself when a PDF
  closes. Render workers rasterise display lists after they release the document's
  lifetime gate, and the draw device looks up and stores the document's pattern
  tiles there, while `~Document` can close the document on another thread. Without
  the patch, a worker can read a freed entry and crash or corrupt the heap. The patch
  reads the value while the lock is held. Size-based eviction takes only entries that
  nothing else holds, but it frees them with the lock released, which opens the
  window that the third patch closes.
- `0002-pdf-avoid-pdf_objcmp-matching-across-documents.patch` is MuPDF commit
  `4ed1a6d` and changes `source/pdf/pdf-object.c`. MuPDF stores inline colour
  spaces, shadings, functions and fonts under the direct PDF object that defines
  them, and finds them with `pdf_objcmp`, which compared indirect references by
  number and generation but ignored the document. Two open documents with equal
  inline resources therefore shared one store entry. A document rendered with
  another document's palette when their inline `/Indexed` arrays named different
  objects with the same number, and the other document's close freed the shared
  entry. Comparing two equal inline dictionaries also read the other document's
  xref, which its close frees before it removes the document's store entries, and a
  lookup in that gap crashed. The patch makes `pdf_objcmp` treat indirect references
  and dictionaries of different documents as different, for every caller. Arrays
  still compare element by element, so an array without indirect references or
  dictionaries can still share an entry with an equal array of another document.
  That entry's value comes only from the array itself, and the first patch keeps a
  found value valid when the other document's close frees the entry.
- `0003-fitz-link-new-store-entries-before-making-room.patch` is MuPDF commit
  `299d846`. It changes `source/fitz/store.c` again and applies after the first
  patch. `fz_store_item` put a new entry into the hash table and only then made
  room, freeing evicted values with the store lock released, before it linked the
  entry into the store's list. Another thread could find the entry in that gap, link
  it and free it. Two render workers that draw the same pattern tile while its
  document closes could therefore leave the storing worker writing to freed memory.
  The patch counts the entry and links it into the list before the lock can be
  released, and `fz_store_item` does not touch it afterwards. Other threads can find
  the new entry, and even free it, while the store makes room.

The Windows script also adds `#define FZ_HIDE_INTERNAL_JPEG` to MuPDF's
`scripts/libjpeg/jconfig.h`, which renames MuPDF's bundled JPEG symbols (see
[BUILDING.md](BUILDING.md)).

## Build and verification

The project supports Windows x64 and Linux x86-64. CMake builds the targets; the
platform release pipeline adds a Windows MSI installer and Linux
AppImage/DEB/RPM artifacts. Release packages use official Qt 6.12.0 on both
platforms. Linux development builds still support Qt 6.9 or newer for the
translation toolchain. Bundled dependencies and accepted upstream gaps are
documented in [BUILDING.md](BUILDING.md#bundled-dependency-limits).
MuPDF 1.28.6 is built from source with OCR support and the patches described in
[MuPDF patches](#mupdf-patches).

QtTest targets cover the core stores, IPC, rendering helpers, document tools,
dialogs, layout, theme, and platform-sensitive behavior. Performance targets measure
rendering and startup separately. Windows contributor setup and exact commands live
in [BUILDING.md](BUILDING.md).


Required tests generate synthetic PDFs in the build directory. The optional photographic
reference corpus remains local and is labeled `optional-corpus`; CI excludes it and
fails on skips in every required target. A case that applies to one platform is
compiled out on the others instead of skipped. Linux Release and sanitizer jobs and Windows
Release jobs build and run the tests. `tst_perf_layout` compares indexed lookup against
a full scan on 10,000 pages and reports median and 95th-percentile lookup time.
