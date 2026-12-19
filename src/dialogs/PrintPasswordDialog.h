#pragma once

#include "print/PrintServer.h"

#include <QDialog>

class QLabel;
class QLineEdit;

namespace mervin {

// Asks for the user name and password a print server wants before it takes a print job.
class PrintPasswordDialog : public QDialog
{
    Q_OBJECT

public:
    PrintPasswordDialog(const QString &printer, const printing::PasswordRequest &request,
                        QWidget *parent = nullptr);

    // Valid after exec() == Accepted. Takes the typed password out of the dialog.
    printing::Credentials takeCredentials();

private:
    QLineEdit *user_ = nullptr;
    QLineEdit *password_ = nullptr;
};

} // namespace mervin
