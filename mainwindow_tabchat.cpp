#include <QTimer>
#include "mainwindow.h"
#include "tools/common.h"
#include "tools/sql.h"
#include "tools/commongui.h"
#include "ui_mainwindow.h"

void MainWindow::tabChat_init()
{
    mTimerChat = new QTimer;
    connect(mTimerChat, SIGNAL(timeout()), SLOT(updateChat()));
    mTimerChat->start(2000);
}

void MainWindow::updateChat()
{
    bool isFirstTime = ui->listChatWorkers->count() < 1;
    SqlResult rMachines = gpSql->queryFast("SELECT id, \"name\"  FROM machine ORDER BY id");
    rMachines.first();

    QIcon iconOnline = QIcon(QPixmap(":etc/images/online.png"));
    QIcon iconOffline = QIcon(QPixmap(":etc/images/offline.png"));

    int index = 0;
    do
    {
        QString machineName = rMachines.byName("name").toString();
        QListWidgetItem *item = NULL;
        if( isFirstTime )
        {
            item = new QListWidgetItem(iconOffline, machineName, ui->listChatWorkers);
            ui->listChatWorkers->addItem(item);
        }else
        {
            item = ui->listChatWorkers->item(index++);
        }
    }while(rMachines.next());
}

void MainWindow::on_editChatMsg_textChanged()
{
    QString str = ui->editChatMsg->toPlainText().trimmed();
    if( str.isEmpty() )
    {
        ui->btnChatSend->setEnabled(false);
        return;
    }

    ui->btnChatSend->setEnabled(true);

    QChar ch = str[str.length()-1];
    if( ch  == QChar('\n') )
    {
        if( ui->checkChatEnter->isChecked() )
            on_btnChatSend_clicked();
    }

}


void MainWindow::on_btnChatSend_clicked()
{
//    if( !ui->listChatWorkers->currentItem())
//        return;

    QString str = ui->editChatMsg->toPlainText();
    if( str.isEmpty() )
        return;

    QString strFull = QString("%1 %2").arg(QDateTime::currentDateTime().toString("[hh:mm:ss]")).arg(str);
    ui->editChat->append(strFull);
    ui->editChatMsg->clear();
}
