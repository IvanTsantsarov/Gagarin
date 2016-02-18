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
        int worker_id = rMachines.byName("worker_id").toInt();
        int machine_id = rMachines.byName("id").toInt();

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
            item->setData(Qt::UserRole, machine_id);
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


    QListWidgetItem *item = ui->listChatWorkers->currentItem();
    if( !item)
        return;

    int machine_id = item->data(Qt::UserRole).toInt();
    int worker_id = item->data(Qt::UserRole+1).toInt();

    SqlResult r = gpSql->queryFast("SELECT id, text_replied, time_replied FROM chat "
                                   "WHERE status=2 AND worker_id=? AND machine_id=? ORDER BY id",
                                   Sql::ARGS2(worker_id, machine_id) );
    if( r.isError() || !r.rowsCount() )
        return;

    QStringList listRepliedMsg;
    do
    {
        int message_id = r.byName("id").toInt();

        for( int row = 0; row < ui->listChat->count(); row++)
        {
            if( ui->listChat->item(row)->data(Qt::UserRole).toInt() == message_id )
            {
                QString fullReply = QString("%1 %2").arg(QDateTime::currentDateTime().toString("[hh:mm:ss]")).arg(r.byName("text_replied").toString());
                ui->listChat->item(++row)->setText(fullReply);
                listRepliedMsg.append(QString::number(message_id));
            }
        }
    }while(r.next());


    if( listRepliedMsg.count() )
    {
        QString strRepliedMsd = listRepliedMsg.join(',');
        gpSql->queryFast( QString("UPDATE chat SET status=3 WHERE id IN (%1)").arg(strRepliedMsd) );
    }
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
    ui->listChat->clear();

    QListWidgetItem *item = ui->listChatWorkers->currentItem();
    if( !item)
        return;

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

    int machine_id = item->data(Qt::UserRole).toInt();
    int worker_id = item->data(Qt::UserRole+1).toInt();

    SqlResult r = gpSql->queryFast("SELECT time_send, text_send, time_replied, text_replied, id, status FROM chat "
                                   "WHERE worker_id=? AND machine_id=? AND time_send > ? AND time_send < ? ORDER BY id",
                                   Sql::ARGS4(worker_id, machine_id, tmStart, tmEnd) );
    if( r.isError() || !r.rowsCount() )
        return;

    addChatItemDate(r.byIndex(0).toDate());
    QDateTime timeSend = r.byIndex(0).toDateTime();

    do
    {
        QString addDateToReply;

        QDate dateReplied = r.byIndex(2).toDateTime().date();
        if( timeSend.date() != dateReplied )
            addDateToReply = dateReplied.toString("dd.MMM.yyyy, ");

        if( timeSend.date() != r.byIndex(0).toDateTime().date())
            addChatItemDate(r.byIndex(0).toDateTime().date());

        timeSend = r.byIndex(0).toDateTime();
        QDateTime timeReplied = r.byIndex(2).toDateTime();

        int message_id = r.byIndex(4).toInt();
        int status = r.byIndex(5).toInt();

        QString strSend = timeSend.toString( QString("[%1hh:mm:ss]").arg(addDateToReply)) + r.byIndex(1).toString();

        switch(status)
        {
            case 0:
            case 1:
                addChatItem(strSend, "<Изчакване на отговор...>", message_id );
            break;
            default:
                addChatItem(strSend, timeReplied.toString("[hh:mm:ss]") + r.byIndex(3).toString(), message_id );
            break;
        }
    }while(r.next());
}

void MainWindow::addChatItem(QString text_send, QString text_reply, int message_id)
{
    QListWidgetItem* item = new QListWidgetItem(text_send);
    item->setData(Qt::UserRole, message_id);
    item->setBackgroundColor(QColor(255, 230, 230));
    ui->listChat->addItem(item);

    item = new QListWidgetItem(text_reply);
    item->setData(Qt::UserRole, message_id);

    ui->listChat->addItem(item);
}

void MainWindow::addChatItemDate(QDate date)
{
    QString dateStr = date.toString(" ___________ dd MMM yyyy ___________");
    QListWidgetItem* item = new QListWidgetItem(dateStr);
    item->setData(Qt::UserRole, -1);
    item->setBackgroundColor(QColor(255, 255, 230));
    ui->listChat->addItem(item);
}

void MainWindow::on_btnChatSend_clicked()
{
    QListWidgetItem* item = ui->listChatWorkers->currentItem();
    if( !item)
        return;

    QString str = ui->editChatMsg->toPlainText();
    if( str.isEmpty() )
        return;

    // TODO: add current worker id in machine table
    SqlResult r = gpSql->queryFast("INSERT INTO chat(status, machine_id, worker_id, sender, time_send, text_send)"
                                        "VALUES(0, ?, ?, ?, current_timestamp, ?) RETURNING id",
                                   Sql::ARGS4(item->data(Qt::UserRole).toInt(), item->data(Qt::UserRole + 1).toInt(), mLogin.getUserName(), str));
    if( r.isError() )
    {
        CommonGUI::showError("Грешка при изпращане на съобщението!");
        return;
    }

    int message_id = r.byName("id").toInt();

    QString strSend = QString("%1 %2").arg(QDateTime::currentDateTime().toString("[hh:mm:ss]")).arg(str);
    addChatItem( strSend, "<Изчакване на отговор...>", message_id );

    ui->editChatMsg->clear();
}

void MainWindow::on_comboChatHistory_currentIndexChanged(int )
{
    updateChatHistory();
}
