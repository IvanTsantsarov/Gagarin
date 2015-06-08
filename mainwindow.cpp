#include <QSettings>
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
    ui->dateFilterFrom->setDate(QDate::currentDate());
    ui->dateFilterTo->setDate(QDate::currentDate().addDays(1));
}

void MainWindow::fillMachines()
{
    SqlResult r = gpSql->queryFast("SELECT id, \"name\" FROM machine");
    CommonGUI::comboFill(ui->comboMachine, r.getQuery(), 1, 0);
}

void MainWindow::fillTasks()
{
    int id_machine = ui->comboMachine->currentData().toInt();

    Common::setDateTimeFormat("dd.MM.yyyy");

    QString argFilter = ui->checkFilterDate->isChecked() ?
                QString("AND t.dt >= to_date('%1','DD.MM.YYYY') AND t.dt <= to_date('%2','DD.MM.YYYY')"  )
                .arg(ui->dateFilterFrom->date().toString("dd.MM.yyyy"))
                .arg(ui->dateFilterTo->date().toString("dd.MM.yyyy"))
                                                               : "";

    SqlTools::tableFill( ui->tableTasks,

              QString("SELECT t.id, c.name, t.product, m.name, t.quantity, t.remains, t.note, t.dt "
                      "FROM task as t "
                      "LEFT JOIN client as c ON t.id_client = c.id "
                      "LEFT JOIN material as m ON t.id_material = m.id "
                      "WHERE t.id_machine = ? AND t.status = 1 %1 "
                      "ORDER by dt").arg(argFilter),
                       Sql::ARGS1(id_machine),
                       1, true );
    CommonGUI::tableAdjustColumns(ui->tableTasks);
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

void MainWindow::on_comboMachine_currentIndexChanged(int index)
{
    fillTasks();
}

void MainWindow::on_tableTasks_itemActivated(QTableWidgetItem *item)
{
    if( !item)
        return;

    int row = item->row();

    ui->editClient->setText(ui->tableTasks->item(row, 0)->text());
    ui->editProduct->setText(ui->tableTasks->item(row, 1)->text());
    ui->editMaterial->setText(ui->tableTasks->item(row, 2)->text());
    ui->spinQuantity->setValue(QVariant(ui->tableTasks->item(row, 3)->text()).toInt());
    ui->spinRemains->setValue(QVariant(ui->tableTasks->item(row, 4)->text()).toInt());
    ui->editNote->setText(ui->tableTasks->item(row, 5)->text());
    ui->date->setDate(QDate::fromString(ui->tableTasks->item(row, 6)->text(), "dd.MM.yyyy"));
}

void MainWindow::on_checkFilterDate_toggled(bool )
{
    fillTasks();
}

void MainWindow::on_dateFilterFrom_userDateChanged(const QDate &date)
{
    fillTasks();
}

void MainWindow::on_dateFilterTo_userDateChanged(const QDate &date)
{
    fillTasks();
}

void MainWindow::on_btnTastDelete_clicked()
{
    if( !CommonGUI::showQuestion("Желаете ли да изтриете текущата избрана задача?") )
        return;

}

void MainWindow::on_btnTaskEdit_clicked()
{
    if( !CommonGUI::showQuestion("Желаете ли да промените текущата избрана задача?") )
        return;
}

void MainWindow::on_btnTaskAdd_clicked()
{
    if( !CommonGUI::showQuestion("Желаете ли да добавите нова задача от текущите попълнени полета?") )
        return;

}
