#ifndef DIALOGWAIT_H
#define DIALOGWAIT_H

#include <QDialog>

namespace Ui {
class DialogWait;
}

class DialogWait : public QDialog
{
    Q_OBJECT

    int mValue;
public:
    explicit DialogWait(QWidget *parent = 0);
    ~DialogWait();

    void showProgress();
    void setMessage(const QString &message);
    void setMax(int maxValue);
    void step(QString title = QString(), int step = 1);

private:
    Ui::DialogWait *ui;
};

#endif // DIALOGWAIT_H
