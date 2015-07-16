#ifndef DIALOGPROGRESS_H
#define DIALOGPROGRESS_H

#include <QDialog>

namespace Ui {
class DialogProgress;
}

class DialogProgress : public QDialog
{
    Q_OBJECT

    bool* mCancelPtr;

    void centerParent();
public:
    explicit DialogProgress();
    ~DialogProgress();

    void run(QString title, int count, bool *cancelPtr = NULL);
    void inc(int val = 1, QString txt = QString());
    void setVal(int val, QString txt = QString());


private slots:
    void on_btnCancel_clicked();

private:
    Ui::DialogProgress *ui;
};

#endif // DIALOGPROGRESS_H
