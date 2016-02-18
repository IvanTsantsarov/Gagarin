#ifndef DIALOGLOGIN_H
#define DIALOGLOGIN_H

#include <QDialog>
#include "globals.h"

namespace Ui {
class DialogLogin;
}

class DialogLogin : public QDialog
{
    Q_OBJECT

    UserType mUserType;
    QString mUserName;

public:
    explicit DialogLogin(QWidget *parent = 0);
    ~DialogLogin();

    UserType login(QString name, QString pass);
    UserType loginDlg();
    UserType getUserType(){ return mUserType; }
    bool isLogged(){ return mUserType != uNobody; }
    void logout();

    QString getUserName(){ return mUserName; }


private slots:
    void on_buttonBox_accepted();

    void on_buttonBox_rejected();

    void on_checkShowPass_toggled(bool checked);

private:
    Ui::DialogLogin *ui;
};


#endif // DIALOGLOGIN_H
