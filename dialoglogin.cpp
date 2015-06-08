#include "dialoglogin.h"
#include "ui_dialoglogin.h"

DialogLogin::DialogLogin(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogLogin)
{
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

void DialogLogin::on_checkShowPass_toggled(bool checked)
{
    ui->editPass->setEchoMode(checked ? QLineEdit::Normal : QLineEdit::Password);
}
