#include "dialogs/PrintPasswordDialog.h"

#include "ui/TextLayout.h"

#include <QCoreApplication>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

#include <algorithm>

namespace mervin {

namespace {
// The sentence wraps at this width, and a printer name, which has no spaces to wrap at,
// is shortened to it.
constexpr int kTextWidth = 360;
} // namespace

PrintPasswordDialog::PrintPasswordDialog(const QString &printer,
                                         const printing::PasswordRequest &request,
                                         QWidget *parent)
    : QDialog(parent)
{
    setObjectName(QStringLiteral("printPassword"));
    setWindowTitle(QCoreApplication::translate("MainWindow", "Password required"));
    ensurePolished();
    auto *layout = new QVBoxLayout(this);
    // Sized to its text, with the wrapped sentence at its height for that width.
    layout->setSizeConstraint(QLayout::SetFixedSize);
    const QString name = elidedLabelText(fontMetrics(), printer, Qt::ElideMiddle, kTextWidth);
    //: Asked when Print sends a job to a printer whose print server, such as CUPS,
    //: wants a user name and password first. %1 is the printer's name. Nothing has
    //: printed yet, and Cancel ends the print job.
    auto *text = new QLabel(tr("The print server asks for a user name and password to print on %1.")
                                .arg(QChar(0x2068) + name + QChar(0x2069)), this);
    text->setWordWrap(true);
    text->setTextFormat(Qt::PlainText);
    text->setMinimumWidth(kTextWidth);
    layout->addWidget(text);
    if (request.insecure) {
        //: Shown below the request when the password would go to the print server on
        //: another computer without encryption, so someone on the network could read it.
        //: The user can still give it.
        auto *insecure = new QLabel(
            tr("The connection is not encrypted, so others on the network could read the password."),
            this);
        insecure->setObjectName(QStringLiteral("printPasswordInsecure"));
        insecure->setWordWrap(true);
        layout->addWidget(insecure);
    }
    auto *form = new QFormLayout;
    user_ = new QLineEdit(request.user, this);
    user_->setObjectName(QStringLiteral("printPasswordUser"));
    //: The account name the print server knows the user by.
    form->addRow(tr("&User name:"), user_);
    password_ = new QLineEdit(this);
    password_->setObjectName(QStringLiteral("printPasswordField"));
    password_->setEchoMode(QLineEdit::Password);
    form->addRow(tr("&Password:"), password_);
    if (request.again) {
        //: Shown below the password field when the print server refused the user name
        //: and password given before for this print job.
        auto *refused = new QLabel(tr("The print server did not accept that user name and password."),
                                   this);
        refused->setObjectName(QStringLiteral("printPasswordRefused"));
        refused->setWordWrap(true);
        form->addRow(QString(), refused);
    }
    layout->addLayout(form);
    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    QPushButton *ok = buttons->button(QDialogButtonBox::Ok);
    // CUPS takes an empty password as a refusal.
    ok->setEnabled(false);
    connect(password_, &QLineEdit::textChanged, ok,
            [ok](const QString &text) { ok->setEnabled(!text.isEmpty()); });
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);
    password_->setFocus();
}

printing::Credentials PrintPasswordDialog::takeCredentials()
{
    QString typed = password_->text();
    printing::Credentials credentials{user_->text(), typed.toLocal8Bit()};
    std::fill(typed.begin(), typed.end(), QChar());
    password_->clear();
    return credentials;
}

} // namespace mervin
