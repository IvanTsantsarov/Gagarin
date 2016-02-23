#ifndef DIALOGCREATEKIOSK_H
#define DIALOGCREATEKIOSK_H

#include <QDialog>
#include <QTimer>
#include <QFile>

namespace Ui {
class DialogCreateKiosk;
}

class DialogCreateKiosk : public QDialog
{
    Q_OBJECT

    QString mPathOF, mPass;
    QFile mIF, mOF;
    qint64 mFileBS;
    qint64 mFileSZ, mFileSZEnd;
    QByteArray mFileBuffer;


    QTimer mTimer;
    bool mIsWorking;

    void startProcessing(bool isStart = true);
    bool changeMAC();
public:
    explicit DialogCreateKiosk(QWidget *parent = 0);
    ~DialogCreateKiosk();

private slots:
    void on_btnQuit_clicked();
    void on_btnBuild_clicked();

    void on_timer_rw();

    void on_btnChangeMac_clicked();

    void on_checkShowPass_clicked();

    void on_btnMacGen_clicked();

private:
    Ui::DialogCreateKiosk *ui;
};

#endif // DIALOGCREATEKIOSK_H
