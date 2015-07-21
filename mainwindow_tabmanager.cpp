#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "simulation.h"
#include "tools/qcustomplot.h"
#include "tools/commongui.h"
#include "plot.h"

void MainWindow::tabManager_init()
{
    mSimulation = new Simulation;
    mPlot = new Plot(ui->groupManagerPlot);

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
    ui->tableManagerGraphics->selectAll();
}

void MainWindow::on_btnSimulateSelectAll_clicked()
{
    ui->tableSimulationMachines->selectAll();
}

void MainWindow::on_btnManagerPlot_clicked()
{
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

        QDateTime from = ui->dtManagerFrom->dateTime();
        QDateTime to = ui->dtManagerTo->dateTime();

        QList< QVector<double> > ampl;
        QVector<double> vals0;
        QVector<double> vals1;
        QVector<double> vals2;
        QVector<double> vals3;

        QStringList names;

        foreach(QTableWidgetItem* item, items )
        {
            int id_worker = CommonGUI::tableGetItemData(item).toInt();
            names.append(item->text());

            SqlResult rProduction = gpSql->queryFast( QString("SELECT SUM(quantity_out), SUM(waste_out), SUM(waste_recycled), SUM(control) FROM production WHERE id_worker = %1 AND dt >= ? AND dt <= ?").arg(id_worker),
                                                      Sql::ARGS2(from, to) );
            if( rProduction.isError())
            {
                CommonGUI::showError("Грешка при достъпа до базата данни!");
                return;
            }

            vals0.append(rProduction.byIndex(0).toDouble());
            vals1.append(rProduction.byIndex(1).toDouble());
            vals2.append(rProduction.byIndex(2).toDouble());
            vals3.append(rProduction.byIndex(3).toDouble());
        }

        ampl.append(vals0);
        ampl.append(vals1);
        ampl.append(vals2);
        ampl.append(vals3);

        QList<QBrush> brushes;
        QList<QPen> pens;

        brushes.append(QColor(0, 180, 0, 50));
        pens.append(QColor(0, 100, 0));

        brushes.append(QColor(255, 0, 0, 50));
        pens.append(QColor(255, 0, 0));

        brushes.append(QColor(180, 00, 120, 50));
        pens.append(QColor(180, 00, 120));

        brushes.append(QColor(220, 160, 0, 50));
        pens.append(QColor(220, 160, 0));

        mPlot->drawBarsGroups( ampl, items.count(), 0.08f, brushes, pens, QString("Произведено|Загуби|Макалатури|Контролни").split('|'), names, ui->checkManagerLegend->isChecked() );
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
    mPlot->showLegend( ui->checkManagerLegend->isChecked() );
}
