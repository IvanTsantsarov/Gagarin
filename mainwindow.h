#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
class QTableWidgetItem;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

    void fillMachines();
    void fillTasks();
public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();


protected:
    void resizeEvent(QResizeEvent * event);
    void showEvent(QShowEvent * event);

private slots:
    void on_comboMachine_currentIndexChanged(int index);

    void on_tableTasks_itemActivated(QTableWidgetItem *item);

    void on_checkFilterDate_toggled(bool);

    void on_dateFilterFrom_userDateChanged(const QDate &date);

    void on_dateFilterTo_userDateChanged(const QDate &date);

    void on_btnTastDelete_clicked();

    void on_btnTaskEdit_clicked();

    void on_btnTaskAdd_clicked();

private:
    Ui::MainWindow *ui;
};

extern MainWindow* gpMainWindow;

#endif // MAINWINDOW_H
