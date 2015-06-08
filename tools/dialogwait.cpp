#include "dialogwait.h"
#include "ui_dialogwait.h"

DialogWait::DialogWait(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogWait)
{
    ui->setupUi(this);
    mValue = 0.0f;
}

DialogWait::~DialogWait()
{
    delete ui;
}

void DialogWait::showProgress()
{
    QWidget *parent = parentWidget();

    setWindowFlags(Qt::Popup);
    int x = parent->pos().x() + ( parent->rect().width() -  rect().width() )/2;
    int y = parent->pos().y() + ( parent->rect().height() - rect().height())/2;
    move( QPoint(x, y) );

    show();
}

void DialogWait::setMessage(const QString &message)
{
    ui->label->setText(message);
}

void DialogWait::setMax(int maxValue)
{
    mValue = 0;
    ui->progressBar->setMaximum(maxValue);
    ui->progressBar->setMinimum(0);
}

void DialogWait::step(QString title, int step)
{
    mValue += step;
    ui->progressBar->setValue(mValue);
    ui->label->setText(title);
    QApplication::processEvents();
}
