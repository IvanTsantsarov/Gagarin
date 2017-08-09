#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "dialoglogin.h"
#include "tools/sql.h"
#include "dialogprint.h"

class QTableWidgetItem;
class QListWidgetItem;
class QLineEdit;
class SuggestList;
class QPrinter;
class Simulation;
class Statistics;
class QTextEdit;
class QTimer;

namespace Ui {
class MainWindow;
}

class Highlighter;

class MainWindow : public QMainWindow
{
    Q_OBJECT

    DialogPrint mDlgPrint;

    bool mAdminIsTableResult;
    bool mAdminIsTableFillingNow;
    QList<QPoint> mAdminTableChanges;
    SqlResult mAdminSqlResult;
    QString mAdminTableName;
    QString mLastDir;

    DialogLogin mLogin;
    QString mIconPath;
    SuggestList* mSuggests = nullptr;
    Highlighter* mSqlHighlite = nullptr;
    QLineEdit* mStatusEdit = nullptr;
    Simulation* mSimulation = nullptr;
    Statistics* mStat = nullptr;
    QTimer* mTimerChat = nullptr;

    bool mPlotSelectAll, mSimulateSelectAll;


    void adminSaveTable(bool isAsk);
    void adminUpdateSoftwareUpdated();

    void fillMachines();
    bool checkConfigFields();
    void fillConfigTables();

    int configInsertNewFieldInDB(QString tableName, QString columnName, QLineEdit *lineEdit);
    bool configInsertAllNewFieldsInDB();


    void fillTasks();
    int getSelectedTask(bool isMsgBox = true);
    void configTaskSelected(QTableWidgetItem *item);

    void tabAdmin_init();
    void tabConfig_init();
    void tabManager_init();
    void tabChat_init();

    void tabManager_finish();

    bool adminQuerry(QString cmd, bool isNewRow = false);
    bool adminUsersCheckFields(bool isPasswordRequired);
    bool adminUsersFillTable();
    bool adminInitDB();
    QString adminUsersTableMachines();

    void adminMachinesUpdateTableIP();

    void setStatusTimeMsg(QString msg);

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

    bool login();
    void logout();

    void setStatusInfo(QString msg);
    void setStatusError(QString msg);
    void setStatusSuccess(QString msg);
    void setStatusWarning(QString msg);

    bool printTaskList(QPrinter* printer);

    QTextEdit* getSystemOutput();

protected:
    void resizeEvent(QResizeEvent * event);
    void showEvent(QShowEvent * event);

    void updateChatHistory();
    void updateChatNameAndSend();
    void addChatItem(QString text_send, QString text_reply, int message_id);
    void addChatItemDate(QDate date);

private slots:

    void printTaskListSlot(QPrinter* printer);

    void updateChat();

    void on_comboMachine_currentIndexChanged(int index);

    void on_checkFilterDate_toggled(bool);

    void on_dateFilterFrom_userDateChanged(const QDate &date);

    void on_dateFilterTo_userDateChanged(const QDate &date);

    void on_btnTastDelete_clicked();

    void on_btnTaskEdit_clicked();

    void on_btnTaskAdd_clicked();

    void on_spinQuantity_valueChanged(int arg1);

    void on_action_triggered();

    void on_action_3_triggered();

    void on_btnDBInit_clicked();

    void on_btnPrint_clicked();

    void on_btnConfigImageAdd_clicked();

    void on_btnConfigImageDelete_clicked();

    void on_tableTasks_itemSelectionChanged();

    void on_tabMain_currentChanged(int);

    void on_btnImageRename_clicked();

    void on_listImages_currentItemChanged(QListWidgetItem *current, QListWidgetItem *previous);

    void on_btnSetSameDate_clicked();

    void on_btnDBExec_clicked();

    void on_listAdminTablesNames_currentTextChanged(const QString &currentText);


    void on_tableAdminQuerryDB_cellChanged(int row, int column);

    void on_btnAdminSaveTable_clicked();

    void on_btnAdminDeleteRow_clicked();

    void on_btnSettingsInit_clicked();

    void on_btnSettingsLoad_clicked();

    void on_btnSettingsSave_clicked();

    void on_btnAdminUpdateSoftware_clicked();

    void on_comboAdminSoftware_currentIndexChanged(int index);

    void on_comboAdminSoftwareOS_currentIndexChanged(int index);

    void on_radioUsersWorkers_toggled(bool);

    void on_tableUsers_currentCellChanged(int currentRow, int currentColumn, int previousRow, int previousColumn);

    void on_btnUsersEdit_clicked();

    void on_btnUsersNew_clicked();

    void on_btnUsersDelete_clicked();

    void on_btnMachinesEdit_clicked();

    void on_tableMachinesMachines_currentCellChanged(int currentRow, int currentColumn, int, int);

    void on_btnAdminStatistics1_clicked();

    void on_btnAdminStatistics2_clicked();

    void on_btnManagerPlot_clicked();

    void on_btnSimulate_clicked();

    void on_dtSimulationFrom_dateTimeChanged(const QDateTime &dateTime);

    void on_dtSimulationTo_dateTimeChanged(const QDateTime &dateTime);

    void on_radioManagerMachine_toggled(bool checked);

    void on_radioManagerWorker_toggled(bool checked);

    void on_btnManagerPlotSelectAll_clicked();

    void on_btnSimulateSelectAll_clicked();

    void on_checkManagerLegend_clicked();

    void on_editUsersPassGenerate_clicked();

    void on_radioGraphicsProduction_toggled(bool checked);

    void on_btnChatSend_clicked();

    void on_editChatMsg_textChanged();

    void on_listChatWorkers_currentRowChanged(int);

    void on_btnChatName_clicked();

    void on_comboChatHistory_currentIndexChanged(int);

    void on_btnAdminRefreshDB_clicked();

    void on_btnAdminInitKioskImage_clicked();

private:
    Ui::MainWindow *ui;
};

extern MainWindow* gpMainWindow;

#endif // MAINWINDOW_H
