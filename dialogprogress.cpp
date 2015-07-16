#include "dialogprogress.h"
#include "ui_dialogprogress.h"

#include "mainwindow.h"
#include "tools/commongui.h"


DialogProgress::DialogProgress() :
    QDialog(gpMainWindow),
    ui(new Ui::DialogProgress)
{
    ui->setupUi(this);
    mCancelPtr = NULL;
}

DialogProgress::~DialogProgress()
{
    delete ui;
}

void DialogProgress::centerParent()
{
    QWidget *parent = parentWidget();
    int x = parent->pos().x() + ( parent->rect().width() -  rect().width() )/2;
    int y = parent->pos().y() + ( parent->rect().height() - rect().height())/2;
    move( QPoint(x, y) );
}

void DialogProgress::run(QString title, int count, bool* cancelPtr)
{
    mCancelPtr = cancelPtr;

    setParent(gpMainWindow);
    setWindowFlags(Qt::Popup| Qt::Dialog);
    centerParent();

    ui->btnCancel->setVisible(mCancelPtr != NULL);
    ui->progressBar->setRange(0, count);
    setWindowTitle(title);
    setWindowModality(Qt::ApplicationModal);
    show();

    CommonGUI::processMessages(100);
}

void DialogProgress::inc(int val, QString txt)
{
    int currentValue = ui->progressBar->value();
    ui->progressBar->setValue(currentValue + val);

    CommonGUI::processMessages(2);

    if( !txt.isEmpty() )
        ui->label->setText(txt);
}

void DialogProgress::setVal(int val, QString txt)
{
    ui->progressBar->setValue(val);

    CommonGUI::processMessages(2);

    if( !txt.isEmpty() )
        ui->label->setText(txt);
}

void DialogProgress::on_btnCancel_clicked()
{
    if( mCancelPtr )
        *mCancelPtr = true;
    close();
}
