#include "mainwindow.h"
#include "tools/sql.h"
#include "tools/commongui.h"

void MainWindow::on_btnDBInit_clicked()
{
    if( !CommonGUI::showQuestion("Сигурни ли сте, че искате преинициализирате базата данни? ВНИМАНИЕ! Това ще унищожи всичката запазена информация!"))
        return;

    bool isOk = true;
    if( !gpSql->execFile(":etc/db/init.sql") )
    {
        CommonGUI::showError("Грешка при инициализирането на базата данни!");
        isOk = false;
    }

    if( !gpSql->execFile(":etc/db/fill.sql") )
    {
        CommonGUI::showError("Грешка при попълването на базата данни!");
        isOk = false;
    }

    if( isOk )
        CommonGUI::showInfo("Базата данни е инициализирана успешно!");
}
