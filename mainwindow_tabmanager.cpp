#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "simulation.h"
#include "statistics.h"
#include "tools/commongui.h"

void MainWindow::tabManager_init()
{
    mSimulation = new Simulation;
    mStat = new Statistics(ui->groupManagerPlot);

    ui->dtSimulationFrom->setDateTime(QDateTime::currentDateTime());
    ui->dtSimulationTo->setDateTime(QDateTime::currentDateTime().addDays(1));

    mPlotSelectAll = mSimulateSelectAll = false;
}

void MainWindow::tabManager_finish()
{
    if( mSimulation )
    {
        delete mSimulation;
        mSimulation = nullptr;
    }

    if( mStat )
    {
        delete mStat;
        mStat = nullptr;
    }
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

    if( CommonGUI::showQuestion("Желаете ли първо да инициалирате базите данни?") )
    {
        adminInitDB();
    }

    QDateTime from = ui->dtSimulationFrom->dateTime();
    QDateTime to = ui->dtSimulationTo->dateTime();

    if( from > to )
    {
        CommonGUI::showError("Невалидна дата на симулация!");
        return;
    }

    bool isOk = true;
    foreach(QTableWidgetItem* item, ls)
    {
        int id_machine = CommonGUI::tableGetItemData(item).toInt();
        if( !mSimulation->run(id_machine, from, to) )
        {
            isOk = false;
            break;
        }
    }

    if( isOk )
    {
        setStatusSuccess( QString("Симулацията от:%1 до:%2 завършена успешно!").arg(from.toString(DT_TABLEWIDGET_FORMAT)).arg(to.toString(DT_TABLEWIDGET_FORMAT)) );
        CommonGUI::showInfo("Симулацията приключена успешно!");
    }else
        CommonGUI::showInfo("Грeшка или принудително прекъсната симулация!");

}

void MainWindow::on_btnManagerPlotSelectAll_clicked()
{
    mPlotSelectAll = !mPlotSelectAll;

    if( mPlotSelectAll )
    {
        ui->tableManagerGraphics->selectAll();
        ui->btnManagerPlotSelectAll->setText("Премахни селекцията");
    }
    else
    {
        ui->tableManagerGraphics->clearSelection();
        ui->btnManagerPlotSelectAll->setText("Избери всички");
    }
}

void MainWindow::on_btnSimulateSelectAll_clicked()
{
    mSimulateSelectAll = !mSimulateSelectAll;
    if( mSimulateSelectAll)
    {
        ui->tableSimulationMachines->selectAll();
        ui->btnSimulateSelectAll->setText("Премахни селекцията");
    }
    else
    {
        ui->tableSimulationMachines->clearSelection();
        ui->btnSimulateSelectAll->setText("Избери всички");
    }
}

void MainWindow::on_btnManagerPlot_clicked()
{
    QDateTime from = ui->dtManagerFrom->dateTime();
    QDateTime to = ui->dtManagerTo->dateTime();

    if( !ui->radioManagerMachine->isChecked() && !ui->radioManagerWorker->isChecked() )
    {
        CommonGUI::showError("Избери режим на изчертаване!");
        return;
    }

    if( ui->radioManagerWorker->isChecked() )
    {
        QList<QTableWidgetItem*> items = ui->tableManagerGraphics->selectedItems();
        if(items.length() < 1)
        {
            CommonGUI::showError("Няма избрани служители!");
            return;
        }

        QStringList names;
        QList<int> ids;

        foreach(QTableWidgetItem* item, items )
        {
            ids.append(CommonGUI::tableGetItemData(item).toInt());
            names.append(item->text());
        }
        bool isLegend = ui->checkManagerLegend->isChecked();

        if( ui->radioGraphicsProduction->isChecked())
            mStat->plotWorkersProductivityBars(ids, from, to, names, isLegend);
        else
        if( ui->radioGraphicsTrendline->isChecked())
            mStat->plotWorkersProductivityTrend(ids, from, to, names, isLegend );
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

void MainWindow::on_checkManagerLegend_clicked()
{
    mStat->showPlotLegend(ui->checkManagerLegend->isChecked());
}

void MainWindow::on_radioGraphicsProduction_toggled(bool checked)
{
    ui->tableManagerGraphics->clearSelection();

    if( checked )
        ui->tableManagerGraphics->setSelectionMode(QAbstractItemView::MultiSelection);
    else
        ui->tableManagerGraphics->setSelectionMode(QAbstractItemView::SingleSelection);

    ui->btnManagerPlotSelectAll->setEnabled(checked);
}
