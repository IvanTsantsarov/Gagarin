#include <QCryptographicHash>
#include "dialoglogin.h"
#include "tools/common.h"
#include "tools/commongui.h"
#include "ui_dialoglogin.h"
#include "tools/sql.h"


DialogLogin::DialogLogin(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogLogin)
{
    mUserType = uNobody;
    ui->setupUi(this);
    ui->editPass->setEchoMode(QLineEdit::Password);
}

DialogLogin::~DialogLogin()
{
    delete ui;
}

void DialogLogin::on_buttonBox_accepted()
{

}

void DialogLogin::on_buttonBox_rejected()
{

}

UserType DialogLogin::login(QString name, QString pass)
{
    // linux generator of md5 hash in terminal:
    //echo -n password | md5sum
    QString passHash = QString( QCryptographicHash::hash(pass.toUtf8(), QCryptographicHash::Md5).toHex() );
    SqlResult r = gpSql->queryFast( "SELECT id_user_type, is_deleted FROM \"user\" WHERE name=? AND pass=?", Sql::ARGS2(name, passHash) );
    if( r.isError() )
    {
        CommonGUI::showError("Възникна грешка при достъпа до базите данни. Моля опитайте отново или поискайте помощ от Администратора.");
        return uNobody;
    }

    if( r.rowsCount() < 1)
    {
        CommonGUI::showError("Грешно име и/или парола!");
        return uNobody;
    }

    if( r.byName("is_deleted").toBool() )
    {
        CommonGUI::showError("Този потребител е изтрит от базата данни!");
        return uNobody;
    }

    mUserType = (UserType)r.byIndex(0).toInt();
    mUserName = name;
    return mUserType;
}

UserType DialogLogin::loginDlg()
{
    ui->checkShowPass->setChecked(false);

#ifdef QT_DEBUG
    ui->editName->setText("super");
    ui->editPass->setText("781216");
#endif

    if( exec() != QDialog::Accepted)
        return uNobody;

    return login(ui->editName->text(), ui->editPass->text());
}


void DialogLogin::on_checkShowPass_toggled(bool checked)
{
    ui->editPass->setEchoMode(checked ? QLineEdit::Normal : QLineEdit::Password);
}

void DialogLogin::logout()
{
    mUserType = uNobody;
    ui->checkShowPass->setChecked(false);
    ui->editPass->clear();
    ui->editName->clear();
}
