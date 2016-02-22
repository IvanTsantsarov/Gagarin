#include "tools/commongui.h"
#include "dialogcreatekiosk.h"
#include "ui_dialogcreatekiosk.h"
#include "tools/common.h"
#include <QFile>

DialogCreateKiosk::DialogCreateKiosk(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogCreateKiosk)
{
    mIsWorking = false;
    ui->setupUi(this);

    QString strPart = Common::fileReadAll("/proc/partitions");
    QStringList lsPart = strPart.split('\n');
    int index = 0;
    foreach (QString s, lsPart)
    {
        s = s.mid(s.indexOf('s'));
        if( index++ < 2 || s.isEmpty() )
            continue;
        ui->comboSD->addItem(s.toUpper());
    }

    ui->comboSD->setCurrentIndex(ui->comboSD->findText("SDC"));

    ui->editPass->setEchoMode(QLineEdit::Password);
    ui->editMAC->setInputMask("HH:HH:HH:HH:HH:HH;_");
    ui->progress->setFormat("Натиснете “Създай!“");
}

DialogCreateKiosk::~DialogCreateKiosk()
{
    delete ui;
}

void DialogCreateKiosk::on_btnQuit_clicked()
{
    close();
}

void DialogCreateKiosk::on_btnBuild_clicked()
{
    if( !mIsWorking )
    {
        if( ui->editPass->text().trimmed().isEmpty() )
        {
            CommonGUI::showError("Root паролата е задължителна!");
            return;
        }

        QString ofPath = QString("/dev/%1").arg(ui->comboSD->currentText().toLower());


        QString cmd = QString("echo %1 | sudo -S chmod 777 %2").arg(ui->editPass->text().toLower()).arg(ofPath);

        mProcess.start(cmd);
        if( !mProcess.waitForFinished(50000))
        {
            CommonGUI::showError("Неуспешно сменянето на правата на у-вото");
            return;
        }

        QFile ofile(ofPath);
        if( !ofile.open(QIODevice::WriteOnly))
        {
            CommonGUI::showError("Неуспешно отваряне на у-вото за писане:" + ofPath);
            return;
        }

        QString ifPath = "etc/boot/kiosk.img";
        QFile ifile(ifPath);
        if( !ifile.open(QIODevice::ReadOnly))
        {
            CommonGUI::showError("Неуспешно отваряне на у-вото за четене:" + ifPath);
            return;
        }


        QString str = Common::fileReadAll(":etc/boot/uEnv.txt");
        str.replace("BB:AA:DD:CC:00:FE", ui->editPass->text());

        ui->btnBuild->setText("Отказ");
        ui->progress->setValue(0);
        ui->progress->setRange(0, 0);
        ui->progress->setFormat("Записване...");

        mIsWorking = true;

    }else
    {
        ui->progress->setFormat("Натиснете \“Създай!“");
        ui->progress->setRange(0, 100);
        ui->btnBuild->setText("Създай!");
        mIsWorking = false;
    }

    ui->btnQuit->setEnabled(!mIsWorking);
    ui->widgetParams->setEnabled(!mIsWorking);
}
