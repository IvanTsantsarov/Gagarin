#ifndef DIALOGPRINT_H
#define DIALOGPRINT_H

#include <QDialog>
#include <QDate>

namespace Ui {
class DialogPrint;
}

class QCheckBox;

struct MachineCheck
{
    QCheckBox* mBox;
    int machineId;
};

struct MachineCheckResult
{
    QString mName;
    int machineId;
};

class DialogPrint : protected QDialog
{
    Q_OBJECT
    QString mHeader, mFK, mVersion, mAuthor;
    bool mIsPrint;

    QList<MachineCheck> mChecks;
    void clearChecks();

public:
    explicit DialogPrint(QWidget *parent = 0);
    ~DialogPrint();

    QString getHeader(){ return mHeader; }
    QString getFK(){ return mFK; }
    QString getVersion(){ return mVersion; }
    QString getAuthor(){ return mAuthor; }
    QList<MachineCheckResult> getMachines();


    bool ask(QDate date);


private slots:
    void on_btnCancel_clicked();

    void on_btnPrint_clicked();

private:
    Ui::DialogPrint *ui;
};

#endif // DIALOGPRINT_H
