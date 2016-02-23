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
        if( index++ < 2 || s.isEmpty() || (s.left(3) == "sda") )
            continue;
        ui->comboSD->addItem(s.toUpper());
    }

    ui->comboSD->setCurrentIndex(ui->comboSD->findText("SDC"));

    ui->editPass->setEchoMode(QLineEdit::Password);
    ui->editMAC->setInputMask("HH:HH:HH:HH:HH:HH;_");
    ui->progress->setFormat("Натиснете “Създай!“");
    QObject::connect(&mTimer, SIGNAL(timeout()), this, SLOT(on_timer_rw()) );
}

DialogCreateKiosk::~DialogCreateKiosk()
{
    QObject::disconnect(&mTimer, SLOT(timeout()) );
    delete ui;
}

void DialogCreateKiosk::on_btnQuit_clicked()
{
    close();
}

void DialogCreateKiosk::startProcessing(bool isStart)
{
    if( isStart )
    {
        mPathOF = QString("/dev/%1").arg(ui->comboSD->currentText().toLower());
        mPass = ui->editPass->text();

        // double protection
        if( !CommonGUI::showQuestion( QString("Сигурни ли сте, че искате да запишете имидж на у-во %1 ? При грешен избор на у-во, това може да УНИЩОЖИ текущият Ви дял!").arg(mPathOF) ))
            return;

        if( !CommonGUI::showQuestion( QString("Моля потвърдете презапис на у-во %1.. ").arg(mPathOF) ))
            return;


        if( ui->editPass->text().trimmed().isEmpty() )
        {
            CommonGUI::showError("Root паролата е задължителна!");
            ui->editPass->setFocus();
            return;
        }

        if( !Common::execRoot("umount " + mPathOF, mPass))
        {
            CommonGUI::showError("Неуспешно демонтиране на у-вото");
            return;
        }

        if( !Common::execRoot("chmod 777 " + mPathOF, mPass))
        {
            CommonGUI::showError("Неуспешно сменянето на правата на у-вото");
            return;
        }

        mOF.setFileName(mPathOF);
        if( !mOF.open(QIODevice::WriteOnly))
        {
            CommonGUI::showError("Неуспешно отваряне на у-вото за писане:" + mPathOF);
            return;
        }

        QString ifPath = "kiosk.img";
        mIF.setFileName(ifPath);
        if( !mIF.open(QIODevice::ReadOnly))
        {
            CommonGUI::showError("Неуспешно отваряне на у-вото за четене:" + ifPath);
            return;
        }

        ui->btnBuild->setText("Отказ");
        ui->progress->setValue(0);
        qint64 ifSize = Common::fileGetSize(ifPath);
        ui->progress->setRange(0, ifSize);
        ui->progress->setFormat("%v/" + QString::number(ifSize) );

        mFileBS = 512 * 1024;
        mFileSZ = 0;
        mFileBuffer.resize(mFileBS);
        mFileSZEnd = ifSize;

        mIsWorking = true;
        mTimer.start(1);
    }else
    {
        mIsWorking = false;
        mTimer.stop();
        mIF.close();
        mOF.close();
        ui->progress->setFormat("Натиснете “Създай!“");
        ui->progress->setRange(0, 100);
        ui->btnBuild->setText("Създай!");
    }

    ui->btnQuit->setEnabled(!mIsWorking);
    ui->widgetParams->setEnabled(!mIsWorking);
}


void DialogCreateKiosk::on_btnBuild_clicked()
{
    if( mIsWorking )
        startProcessing(false);
    else
    {
        startProcessing(true);
    }
}

bool DialogCreateKiosk::changeMAC()
{
    // set mac address
    QString str = Common::fileReadAll(":etc/boot/uEnv.txt");
    str = str.replace("00:00:00:00:00:00", ui->editMAC->text());

    if( !Common::exec("mkdir mnt"))
    {
        CommonGUI::showError("Възникна грешка при създаване на временна директория mnt!");
        return false;
    }

    if( !Common::execRoot(QString("mount -o umask=000,dmask=000 %1 mnt").arg(mPathOF), mPass))
    {
        CommonGUI::showError("Възникна грешка при монтирането на:" + mPathOF);
        return false;
    }

    if( !Common::fileWriteAll("mnt/uEnv.txt", str.toLatin1()) )
    {
        CommonGUI::showError("Възникна презаписването на файл: mnt/uEnv.txt");
        return false;
    }

    if( !Common::execRoot(QString("umount %1").arg(mPathOF), mPass))
    {
        CommonGUI::showError("Възникна грешка при демонтирането SD-картата");
        return false;
    }

    if( !Common::exec("rmdir mnt"))
    {
        CommonGUI::showError("Възникна грешка при изтриване на временната директория mnt");
        return false;
    }

    return true;
}

void DialogCreateKiosk::on_timer_rw()
{
    if( !mIsWorking)
        return;

    qint64 rsz = mIF.read(mFileBuffer.data(), mFileBS);
    mFileSZ += mOF.write(mFileBuffer.data(), rsz);
    ui->progress->setValue(mFileSZ);
    Common::messageLoop(1);

    if( mFileSZ >= mFileSZEnd )
    {
        mTimer.stop();
        ui->progress->setFormat("Финализиране...");
        ui->progress->setRange(0, 0);
        Common::messageLoop(3);
        startProcessing(false);

        if( changeMAC() )
            CommonGUI::showInfo("SD картата е инициализирана успешно!");
    }
}

void DialogCreateKiosk::on_btnChangeMac_clicked()
{

    mPathOF = QString("/dev/%1").arg(ui->comboSD->currentText().toLower());
    mPass = ui->editPass->text();

    if( !Common::execRoot("umount " + mPathOF, mPass))
    {
        CommonGUI::showError("Неуспешно демонтиране на у-вото");
        return;
    }

    if( changeMAC() )
        CommonGUI::showError("MAC адреса сменен успешно!");
}

void DialogCreateKiosk::on_checkShowPass_clicked()
{
    if( ui->checkShowPass->isChecked() )
    ui->editPass->setEchoMode(QLineEdit::Normal);
        else
    ui->editPass->setEchoMode(QLineEdit::Password);
}

void DialogCreateKiosk::on_btnMacGen_clicked()
{
    QString macAddr;
    // generate random mac
    for( int i = 0; i < 6; i ++)
    {
        QString sd = QString("%1").arg(Common::randInt(0, 255), 2, 16, QChar('0'));
        macAddr.append(sd.toUpper());
        if( i != 5)
            macAddr.append(":");
    }

    ui->editMAC->setText(macAddr);
}
