#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "dialoglogin.h"

#include "globals.h"
#include "sqltools.h"
#include "tools/sql.h"
#include "tools/commongui.h"
#include "tools/common.h"


MainWindow* gpMainWindow;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    gpMainWindow = this;

    ui->setupUi(this);

    DialogLogin dlg(this);

    CommonGUI::tableCreateColumns(ui->tableTasks, "Клиент|Артикул|Материал|Количество|Оставащо к-во|Забележка|Дата");

    if( dlg.exec() != QDialog::Accepted)
        close();

    if( !gpSql->openFromIniFile(INI_FILE_PATH))
    {
        Common::printError(QString("Opening file %1").arg(INI_FILE_PATH));
        CommonGUI::showError("При отваряне на файла с настройките.");
        return ;
    }

    fillMachines();
    fillConfigTables();

    ui->dateFilterFrom->setDate(QDate::currentDate());
    ui->dateFilterTo->setDate(QDate::currentDate().addDays(1));
}


MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    CommonGUI::tableAdjustColumns(ui->tableTasks);
}

void MainWindow::showEvent(QShowEvent *event)
{
    CommonGUI::tableAdjustColumns(ui->tableTasks);
}

