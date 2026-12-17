#include "benchmark_print.h"
#include "dialogs/PrintDialog.h"
#include "print/PrintPreviewWidget.h"
#include "ui/MainWindow.h"

#include <QApplication>
#include <QComboBox>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QPointer>
#include <QPushButton>
#include <QTest>
#include <QTimer>
#include <stdexcept>

namespace {

class PrintRun : public QEventLoop
{
public:
    QJsonObject measure(MainWindow &window)
    {
        window.activateWindow();
        if (!QTest::qWaitForWindowActive(&window, 5000))
            throw std::runtime_error("Could not activate the document window for Ctrl+P");

        qApp->installEventFilter(this);
        QTimer::singleShot(60000, this, [this] {
            fail("Timed out waiting for the print dialog and previews");
            QCoreApplication::exit(1);
        });
        QTimer::singleShot(0, this, [this, &window] {
            clock_.start();
            QTest::keyClick(&window, Qt::Key_P, Qt::ControlModifier);
        });
        exec();
        qApp->removeEventFilter(this);
        if (error_)
            throw std::runtime_error(error_);
        if (dialogNs_ <= 0 || firstNs_ < dialogNs_ || redrawNs_ <= 0)
            throw std::runtime_error("Print dialog closed before both previews were painted");
        return {{"print_dialog_ms", dialogNs_ / 1e6},
                {"print_preview_ms", (firstNs_ - dialogNs_) / 1e6},
                {"print_total_ms", firstNs_ / 1e6},
                {"print_redraw_ms", redrawNs_ / 1e6}};
    }

private:
    void fail(const char *reason)
    {
        error_ = reason;
        if (dialog_)
            dialog_->reject();
        quit();
    }

    void watch(PrintDialog *dialog)
    {
        dialog_ = dialog;
        connect(dialog, &QDialog::finished, this, &QEventLoop::quit);
        preview_ = dialog->findChild<mervin::PrintPreviewWidget *>();
        colour_ = dialog->findChild<QComboBox *>("printColour");
        confirm_ = dialog->findChild<QPushButton *>("printConfirm");
        if (!preview_ || !colour_ || !confirm_) {
            QTimer::singleShot(0, this, [this] { fail("Missing print preview controls"); });
            return;
        }
        connect(preview_, &mervin::PrintPreviewWidget::previewReady, this, [this] {
            if (!preview_->isReady()) {
                fail("Could not render the print preview");
                return;
            }
            if (confirm_->isEnabled())
                conversionsAtReady_ = preview_->conversions();
        });
    }

    bool eventFilter(QObject *object, QEvent *event) override
    {
        if (!dialog_ && event->type() == QEvent::Show) {
            if (auto *dialog = qobject_cast<PrintDialog *>(object))
                watch(dialog);
        }
        if (event->type() != QEvent::Paint)
            return false;
        if (object == dialog_ && !dialogNs_) {
            QTimer::singleShot(0, this, [this] {
                if (!dialogNs_ && dialog_ && dialog_->isVisible())
                    dialogNs_ = clock_.nsecsElapsed();
            });
        } else if (object == preview_ && conversionsAtReady_ >= 0) {
            QTimer::singleShot(0, this, [this, before = conversionsAtReady_] {
                const qint64 now = clock_.nsecsElapsed();
                if (!preview_ || !preview_->isVisible() || !preview_->isReady()
                    || before != conversionsAtReady_ || preview_->conversions() <= before)
                    return;
                conversionsAtReady_ = -1;
                if (!firstNs_) {
                    firstNs_ = now;
                    changeColour();
                } else {
                    redrawNs_ = now - changeNs_;
                    dialog_->reject();
                }
            });
        }
        return false;
    }

    void changeColour()
    {
        const auto mode = mervin::printing::ColourMode::BlackAndWhite;
        const int index = colour_->findData(static_cast<int>(mode));
        if (index < 0 || !colour_->isEnabled() || colour_->currentIndex() == index) {
            fail("Black and white is unavailable or already selected");
            return;
        }
        changeNs_ = clock_.nsecsElapsed();
        colour_->setCurrentIndex(index);
        if (dialog_->printSettings().colourMode != mode)
            fail("Could not change the print colour mode");
    }

    QPointer<PrintDialog> dialog_;
    QPointer<mervin::PrintPreviewWidget> preview_;
    QPointer<QComboBox> colour_;
    QPointer<QPushButton> confirm_;
    QElapsedTimer clock_;
    const char *error_ = nullptr;
    int conversionsAtReady_ = -1;
    qint64 dialogNs_ = 0;
    qint64 firstNs_ = 0;
    qint64 changeNs_ = 0;
    qint64 redrawNs_ = 0;
};

}

QJsonObject benchmarkPrint(MainWindow &window)
{
    return PrintRun().measure(window);
}
