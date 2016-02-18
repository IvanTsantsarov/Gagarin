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
        QString worker_name;
        if( worker_id > 0)
        {
            worker_name = rMachines.byName("worker_name").toString();
            icon = iconOnline;
            itemText = QString("%1 (%2)").arg(rMachines.byName("name").toString()).arg(worker_name);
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

        item->setData(Qt::UserRole + 1, worker_id);
        item->setData(Qt::UserRole + 2, worker_name);
    }while(rMachines.next());

    updateChatNameAndSend();
}

void MainWindow::updateChatNameAndSend()
{
    QListWidgetItem *item = ui->listChatWorkers->currentItem();
    ui->btnChatSend->setEnabled(!ui->editChatMsg->toPlainText().trimmed().isEmpty() && item );
    ui->btnChatName->setEnabled(item && item->data(Qt::UserRole+1).toInt());

    if( ui->btnChatName->isEnabled() )
        ui->labelChatName->setText(item->data(Qt::UserRole+2).toString());
    else
        ui->labelChatName->setText("");
}

void MainWindow::on_editChatMsg_textChanged()
{
    QString str = ui->editChatMsg->toPlainText().trimmed();
    if( str.isEmpty() || (ui->listChatWorkers->currentItem() == NULL) )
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

void MainWindow::on_listChatWorkers_currentRowChanged(int )
{
    updateChatNameAndSend();
    updateChatHistory();
}

void MainWindow::updateChatHistory()
{
    ui->editChat->clear();
    // fill history
    QDateTime tmEnd = QDateTime::currentDateTime();
    QDateTime tmStart;

    switch(ui->comboChatHistory->currentIndex())
    {
    case 0: tmStart = tmEnd.addDays(-1); break;
    case 1: tmStart = tmEnd.addDays(-7); break;
    case 2: tmStart = tmEnd.addMonths(-1); break;
    case 3: tmStart = tmEnd.addMonths(-3); break;
    case 4: tmStart = tmEnd.addMonths(-6); break;
    case 5: tmStart = tmEnd.addYears(-1); break;
    default:
        tmStart = QDateTime::fromMSecsSinceEpoch(0); // 01.01.1970 - Thursday ;)
    }

    // todo update chat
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

    // TODO: add current worker id in machine table
    SqlResult r = gpSql->queryFast("INSERT INTO chat(machine_id, worker_id, status, time_send, text, sender) VALUES(?, ?, 0, current_timestamp, ?, ?)",
                                   Sql::ARGS4(item->data(Qt::UserRole).toInt(), item->data(Qt::UserRole + 1).toInt(), str, mLogin.getUserName()));
    if( r.isError() )
    {
        CommonGUI::showError("Грешка при изпращане на съобщението!");
        return;
    }

    ui->editChat->append(strFull);
    ui->editChatMsg->clear();
}
