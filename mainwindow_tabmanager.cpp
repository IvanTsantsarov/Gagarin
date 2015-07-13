#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "simulation.h"

void MainWindow::tabManager_init()
{
    mSimulation = new Simulation(ui->groupManagerGraphics);
}

void MainWindow::tabManager_finish()
{
    delete mSimulation;
}

void MainWindow::on_btnManagerPlot_clicked()
{
    mSimulation->run(1);
}
