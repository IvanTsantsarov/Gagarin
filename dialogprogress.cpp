#include "dialogprogress.h"
#include "ui_dialogprogress.h"

#include "mainwindow.h"

DialogProgress::DialogProgress() :
    ui(new Ui::DialogProgress)
{
    setParent(gpMainWindow);
    ui->setupUi(this);
    mCancelPtr = NULL;
}

DialogProgress::~DialogProgress()
{
    delete ui;
}

void DialogProgress::run(QString title, int count, bool* cancelPtr)
{
    mCancelPtr = cancelPtr;

    ui->btnCancel->setVisible(mCancelPtr != NULL);
    ui->progressBar->setRange(0, count);
    setWindowTitle(title);
    show();
}

void DialogProgress::inc(int val, QString txt)
{
    int currentValue = ui->progressBar->value();
    ui->progressBar->setValue(currentValue + val);

    if( !txt.isEmpty() )
        ui->label->setText(txt);
}

void DialogProgress::on_btnCancel_clicked()
{
    if( mCancelPtr )
        *mCancelPtr = false;
    close();
}
