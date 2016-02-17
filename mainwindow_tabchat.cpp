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
    SqlResult rMachines = gpSql->queryFast("SELECT m.id, m.name, m.worker_id, w.name AS worker_name FROM machine AS m "
                                           "LEFT JOIN worker AS w ON m.worker_id = w.id "
                                           "ORDER BY id" );
    rMachines.first();

    QIcon iconOnline = QIcon(QPixmap(":etc/images/online.png"));
    QIcon iconOffline = QIcon(QPixmap(":etc/images/offline.png"));

    int index = 0;
    do
    {
        int id = rMachines.byName("id").toInt();
        int worker_id = rMachines.byName("worker_id").toInt();
        QString itemText;

        QIcon icon;
        if( worker_id > 0)
        {
            icon = iconOnline;
            itemText = QString("%1 (%2)").arg(rMachines.byName("name").toString()).arg(rMachines.byName("worker_name").toString());
        }else
        {
             icon = iconOffline;
             itemText = QString("%1").arg(rMachines.byName("name").toString());
        }

        QListWidgetItem *item = NULL;
        if( isFirstTime )
        {
            item = new QListWidgetItem(icon, itemText, ui->listChatWorkers);
            item->setData(Qt::UserRole, id);
            ui->listChatWorkers->addItem(item);
        }else
        {
            item = ui->listChatWorkers->item(index++);
            item->setIcon(icon);
            if( item->text() != itemText )
                item->setText(itemText);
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
    QListWidgetItem* item = ui->listChatWorkers->currentItem();
    if( !item)
        return;

    QString str = ui->editChatMsg->toPlainText();
    if( str.isEmpty() )
        return;

    QString strFull = QString("%1 %2").arg(QDateTime::currentDateTime().toString("[hh:mm:ss]")).arg(str);
    SqlResult rWorker = gpSql->queryFast("SELECT worker_id FROM machine WHERE id=", Sql::ARGS1(item->data(Qt::UserRole).toInt()));
    int worker_id = rWorker.byName("worker_id").toInt();

    // TODO: add current worker id in machine table
    SqlResult r = gpSql->queryFast("INSERT INTO(machine_id, when, text, worker_id, status) chat VALUES(?, current_timestamp(), ?, ?, 0",
                                   Sql::ARGS3(item->data(Qt::UserRole).toInt(), str,  worker_id));
    if( r.isError() )
    {
        return;
    }

    ui->editChat->append(strFull);
    ui->editChatMsg->clear();
}
