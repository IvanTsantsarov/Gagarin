#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "simulation.h"
#include "tools/qcustomplot.h"
#include "tools/commongui.h"

void MainWindow::tabManager_init()
{
    mSimulation = new Simulation;

    mPlot = new QCustomPlot(ui->groupManagerPlot);
    ui->groupManagerPlot->layout()->addWidget(mPlot);

    ui->dtSimulationFrom->setDateTime(QDateTime::currentDateTime());
    ui->dtSimulationTo->setDateTime(QDateTime::currentDateTime().addDays(1));
}

void MainWindow::tabManager_finish()
{
    delete mSimulation;
    mSimulation = NULL;

    delete mPlot;
    mPlot = NULL;
}

void MainWindow::on_radioManagerMachine_toggled(bool checked)
{
    if( !checked)
        return;

    CommonGUI::tableCreateColumns(ui->tableManagerGraphics, "Машини");
    SqlResult rMachines = gpSql->queryFast("SELECT id, \"name\"  FROM machine ORDER BY id");
    CommonGUI::tableFill( ui->tableManagerGraphics, rMachines.getQuery(), 1);
    CommonGUI::tableAdjustColumns(ui->tableManagerGraphics);

}

void MainWindow::on_radioManagerWorker_toggled(bool checked)
{
    if( !checked)
        return;

    CommonGUI::tableCreateColumns(ui->tableManagerGraphics, "Служители");
    SqlResult rWorkers = gpSql->queryFast("SELECT id, \"name\"  FROM worker ORDER BY id");
    CommonGUI::tableFill( ui->tableManagerGraphics, rWorkers.getQuery(), 1);
    CommonGUI::tableAdjustColumns(ui->tableManagerGraphics);
}

void MainWindow::on_btnSimulate_clicked()
{
    QList<QTableWidgetItem*> ls = ui->tableSimulationMachines->selectedItems();

    if( ls.length() < 1 )
    {
        CommonGUI::showError("Няма избрани машини");
        return;
    }

    QDateTime from = ui->dtSimulationFrom->dateTime();
    QDateTime to = ui->dtSimulationTo->dateTime();

    if( from > to )
    {
        CommonGUI::showError("Невалидна дата на симулация!");
        return;
    }

    foreach(QTableWidgetItem* item, ls)
    {
        int id_machine = CommonGUI::tableGetItemData(item).toInt();
        mSimulation->run(id_machine, from, to);
    }
}

void MainWindow::on_btnManagerPlotSelectAll_clicked()
{
    ui->tableManagerGraphics->selectAll();
}

void MainWindow::on_btnSimulateSelectAll_clicked()
{
    ui->tableSimulationMachines->selectAll();
}

void MainWindow::on_btnManagerPlot_clicked()
{
    if( !ui->radioManagerMachine->isChecked() || ui->radioManagerWorker->isChecked() )
    {
        CommonGUI::showError("Избери режим на изчертаване!");
        return;
    }

    if( ui->radioManagerWorker->isChecked() )
    {

    }
}


void MainWindow::on_dtSimulationFrom_dateTimeChanged(const QDateTime &dateTime)
{
    ui->dtManagerFrom->setDateTime(dateTime);
}

void MainWindow::on_dtSimulationTo_dateTimeChanged(const QDateTime &dateTime)
{
    ui->dtManagerTo->setDateTime(dateTime);
}
