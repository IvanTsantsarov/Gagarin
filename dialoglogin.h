#ifndef DIALOGLOGIN_H
#define DIALOGLOGIN_H

#include <QDialog>

namespace Ui {
class DialogLogin;
}

class DialogLogin : public QDialog
{
    Q_OBJECT

    int mUserType;
public:
    explicit DialogLogin(QWidget *parent = 0);
    ~DialogLogin();

private slots:
    void on_buttonBox_accepted();

    void on_buttonBox_rejected();

    void on_checkShowPass_toggled(bool checked);

private:
    Ui::DialogLogin *ui;
};

#endif // DIALOGLOGIN_H
