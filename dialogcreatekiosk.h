#ifndef DIALOGCREATEKIOSK_H
#define DIALOGCREATEKIOSK_H

#include <QDialog>
#include <QProcess>

namespace Ui {
class DialogCreateKiosk;
}

class DialogCreateKiosk : public QDialog
{
    Q_OBJECT

    QProcess mProcess;
    bool mIsWorking;
public:
    explicit DialogCreateKiosk(QWidget *parent = 0);
    ~DialogCreateKiosk();

private slots:
    void on_btnQuit_clicked();

    void on_btnBuild_clicked();

private:
    Ui::DialogCreateKiosk *ui;
};

#endif // DIALOGCREATEKIOSK_H
