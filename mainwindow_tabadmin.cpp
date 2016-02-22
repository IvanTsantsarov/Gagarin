#include <QCryptographicHash>
#include <QTimer>
#include "ui_mainwindow.h"

#include "mainwindow.h"
#include "tools/common.h"
#include "tools/sql.h"
#include "tools/commongui.h"
#include "tools/timespan.h"
#include "highlighter.h"


void MainWindow::tabAdmin_init()
{
    mAdminIsTableFillingNow = false;
    mAdminIsTableResult = false;
    ui->btnAdminSaveTable->setEnabled(false);
    ui->listAdminTablesNames->clear();

    mSqlHighlite = new Highlighter();
    mSqlHighlite->setDocument(ui->editAdminQuerryDB->document());

    QFont fnt = ui->editSystemOutput->font();
    fnt.setPointSize(12);
    ui->editSystemOutput->setFont(fnt);


    QString cmd =
            "SELECT table_name "
            "FROM information_schema.tables "
            "WHERE table_schema='public' "
            "AND table_type='BASE TABLE'";

    SqlResult r = gpSql->queryFast(cmd);
    if( r.isError())
    {
        gpMainWindow->setStatusError("Базата данни не може да бъде прочетена!");
        return;
    }
    QStringList tableNames;

    do
    {
        QString tableName = r.getQuery().value(0).toString();
        tableNames.append(tableName);
        ui->listAdminTablesNames->addItem(tableName);
    }while(r.getQuery().next());

    mSqlHighlite->addKeywords(tableNames, QColor("#993399"), true);

    ui->editSettings->setPlainText( Common::fileReadAll(Common::getSettingsPath()) );

    ui->editAdminSoftwareDate->setReadOnly(true);

    ui->editQueryError->setVisible(false);

    adminUpdateSoftwareUpdated();


    // fill users combo
    SqlResult rUsers = gpSql->queryFast("SELECT \"name\", id FROM user_type ORDER BY id");
    CommonGUI::comboFill( ui->comboUsersType, rUsers.getQuery(), 0, -1, false );

    // fill machines table
    SqlResult rMachines = gpSql->queryFast("SELECT id, \"name\"  FROM machine ORDER BY id");
    CommonGUI::tableFill( ui->tableUsersMachines, rMachines.getQuery(), 1);
    rMachines.getQuery().first();
    CommonGUI::tableFill( ui->tableSimulationMachines, rMachines.getQuery(), 1);
    rMachines.getQuery().finish();

    adminMachinesUpdateTableIP();

    ui->widgetUsersEdit->setEnabled(false);

    ui->dtSimulationFrom->setDateTime(QDateTime::currentDateTime());
    ui->dtSimulationTo->setDateTime(QDateTime::currentDateTime().addDays(1));
}

void MainWindow::on_btnDBInit_clicked()
{
    if( !CommonGUI::showQuestion("Сигурни ли сте, че искате преинициализирате базата данни? ВНИМАНИЕ! Това ще унищожи всичката запазена информация!"))
        return;

    if( adminInitDB() )
        CommonGUI::showInfo("Базата данни е инициализирана успешно!");
}

void MainWindow::on_btnDBExec_clicked()
{
    QString cmd = ui->editAdminQuerryDB->toPlainText().trimmed();
    if( cmd.isEmpty())
    {
        CommonGUI::showError("Заявката е празна!");
        return;
    }
    mAdminIsTableResult = false;
    ui->btnAdminSaveTable->setEnabled(false);
    adminQuerry(cmd);
}

bool MainWindow::adminQuerry(QString cmd, bool isNewRow)
{
    adminSaveTable(true);

    mAdminTableChanges.clear();

    ui->tableAdminQuerryDB->setRowCount(0);
    ui->tableAdminQuerryDB->setColumnCount(0);

    mAdminSqlResult = gpSql->queryFast(cmd);
    bool isError = mAdminSqlResult.isError();

    ui->editQueryError->setVisible(isError);
    ui->tableAdminQuerryDB->setVisible(!isError);

    if( isError )
    {
        ui->editQueryError->setPlainText(mAdminSqlResult.errorString());
        mAdminSqlResult.getQuery().finish();
        mAdminIsTableResult = false;
        ui->btnAdminSaveTable->setEnabled(false);
        return false;
    }



    // fill record
    QSqlRecord rec =  mAdminSqlResult.getRecord();
    int colsCount = rec.count();

    ui->tableAdminQuerryDB->setColumnCount(colsCount);
    int rowCount = mAdminSqlResult.getQuery().size() + (int)isNewRow;
    ui->tableAdminQuerryDB->setRowCount(rowCount);

    mAdminIsTableFillingNow = true;
    for( int col = 0; col < colsCount; col ++)
    {
        QString colName = rec.fieldName(col);
        ui->tableAdminQuerryDB->setHorizontalHeaderItem(col, new QTableWidgetItem(colName));
    }

    // fill table
    int row = 0;
    do
    {
        for( int col = 0; col < colsCount; col ++)
        {
            QVariant val = mAdminSqlResult.getQuery().value(col);
            QString txt = Common::formatQVariant(val);
            ui->tableAdminQuerryDB->setItem(row, col, new QTableWidgetItem(txt));
        }

        row ++;
    }while(mAdminSqlResult.getQuery().next());

    if( isNewRow)
    {
        for( int col = 0; col < colsCount; col ++)
            ui->tableAdminQuerryDB->setItem(row, col, new QTableWidgetItem(""));
        ui->tableAdminQuerryDB->setVerticalHeaderItem(row, new QTableWidgetItem("*"));
    }

    ui->tableAdminQuerryDB->resizeColumnsToContents();

    mAdminSqlResult.getQuery().finish();

    mAdminIsTableFillingNow = false;

    if( cmd.length() > 20 )
        cmd = cmd.left(20).append("...");

    gpMainWindow->setStatusSuccess(QString("Заявката \"%1\" е изпълнена успешно!").arg(cmd) );

    return true;
}



void MainWindow::on_listAdminTablesNames_currentTextChanged(const QString &currentText)
{
    mAdminTableName = currentText;
    QString cmd = QString("SELECT * FROM \"%1\" ORDER BY id").arg(mAdminTableName);
    mAdminIsTableResult = true;
    adminQuerry(cmd, true);
}

void MainWindow::on_tableAdminQuerryDB_cellChanged(int row, int column)
{
    if( mAdminIsTableResult && !mAdminIsTableFillingNow )
    {
        mAdminTableChanges.append(QPoint(row, column));
        ui->btnAdminSaveTable->setEnabled(true);
    }
}

void MainWindow::adminSaveTable(bool isAsk)
{

    if( !mAdminIsTableResult || mAdminTableChanges.count() < 1 )
        return;

    if( isAsk && (mAdminTableChanges.count() > 0) )
    {
        if( !CommonGUI::showQuestion("Искате ли да запазите промените преди това?"))
            return;
    }

    int lastRowIndex = ui->tableAdminQuerryDB->rowCount() - 1;
    gpSql->transactionStart("Saving table...");
    QPoint pError(-1, -1);
    foreach(QPoint p, mAdminTableChanges )
    {

        // skip inserts
        if( p.x() == lastRowIndex)
            continue;

        QTableWidgetItem *firstItem = ui->tableAdminQuerryDB->item(p.x(), 0);
        if( !firstItem)
        {
            pError = p;
            break;
        }
        bool isOkInt = false;
        int id = QVariant(firstItem->text()).toInt(&isOkInt);
        if( !isOkInt)
        {
            pError = p;
            break;
        }


        QTableWidgetItem *item = ui->tableAdminQuerryDB->item(p.x(), p.y());
        if( !item)
        {
            pError = p;
            break;
        }


        QString valStr = item->text();
        QString colName = ui->tableAdminQuerryDB->horizontalHeaderItem(p.y())->text();

        SqlResult r =
                gpSql->queryFast( QString("UPDATE \"%1\" SET \"%2\" = '%3' WHERE id = %4")
                .arg(mAdminTableName)
                .arg(colName)
                .arg(valStr)
                .arg(id) );

        if( r.isError())
        {
            pError = p;
            break;
        }
    }

    // check for insert
    bool isInsert = false;
    for( int col = 0; col < ui->tableAdminQuerryDB->columnCount(); col ++ )
    {
        if( !ui->tableAdminQuerryDB->item(lastRowIndex, col)->text().trimmed().isEmpty())
        {
            isInsert = true;
            break;
        }
    }

    if( isInsert)
    {
        QString cmdInsert = QString( "INSERT INTO \"%1\"(" ).arg(mAdminTableName);
        int colsCount = ui->tableAdminQuerryDB->columnCount();
        for( int col = 0; col < colsCount; col ++ )
        {
            cmdInsert.append( ui->tableAdminQuerryDB->horizontalHeaderItem(col)->text() );
            if( col < (colsCount-1) )
                cmdInsert.append(",");
        }

        cmdInsert.append(") VALUES( ");

        for( int col = 0; col < colsCount; col ++ )
        {
            cmdInsert.append( QString("'%1'").arg(ui->tableAdminQuerryDB->item(lastRowIndex, col)->text()) );
            if( col < (colsCount-1) )
                cmdInsert.append(",");
        }

        cmdInsert.append(")");

        SqlResult r = gpSql->queryFast(cmdInsert);
        if( r.isError())
        {
            CommonGUI::showError( "Възникна грешка при въвеждането на нов ред в базата данни");
            gpSql->transactionRollback("Saving table...");
            return;
        }
    }

    if( pError.x() >= 0)
    {
        CommonGUI::showError( QString(" Възникна грешка при запазването на с-т в клетка (%1,%2)").arg(pError.x()).arg(pError.y()) );
        gpSql->transactionRollback("Saving table...");
        return;
    }

    gpSql->transactionCommit("Saving table...");
    gpMainWindow->setStatusSuccess(QString("Таблицата %1 е запазена успешно!").arg(mAdminTableName) );
    mAdminTableChanges.clear();
    ui->btnAdminSaveTable->setEnabled(false);
}


void MainWindow::on_btnAdminSaveTable_clicked()
{
    adminSaveTable(false);
}

void MainWindow::on_btnAdminDeleteRow_clicked()
{
    int row = ui->tableAdminQuerryDB->currentRow();
    if( row < 0)
    {
        CommonGUI::showWarning("Моля, изберете първо ред от таблицата!");
        return;
    }

    if( !CommonGUI::showQuestion( QString("Сигурни ли сте, че искате да изтриете ред %1 от таблицата?").arg(row+1)) )
        return;

    bool isOkInt = false;
    int id = QVariant(ui->tableAdminQuerryDB->item(row, 0)->text()).toInt(&isOkInt);

    if( !isOkInt )
    {
        CommonGUI::showError("Невалиден идентификатор на ред!");
        return;
    }
}


void MainWindow::on_btnSettingsInit_clicked()
{
    if( !CommonGUI::showQuestion( "Сигурни ли сте, че искате да върнете инициалните настройки?") )
        return;

    QFile::remove(INI_FILE_PATH);
    ui->editSettings->setPlainText( Common::fileReadAll(INI_FILE_PATH_RES) );
}

void MainWindow::on_btnSettingsLoad_clicked()
{
    ui->editSettings->setPlainText( Common::fileReadAll(Common::getSettingsPath()) );
}

void MainWindow::on_btnSettingsSave_clicked()
{
    QString txt = ui->editSettings->toPlainText();
    if( !Common::fileWriteAll(INI_FILE_PATH, txt.toUtf8()))
    {
        CommonGUI::showError("Грешка при запазване на настройките!");
    }
}

void MainWindow::on_btnAdminUpdateSoftware_clicked()
{
    QString whatsnew = ui->editAdminSoftwareUpdate->toPlainText();
    if( whatsnew.isEmpty())
    {
        CommonGUI::showError("Моля попълнете какво е новото във софтуера!");
        return;
    }

    int id_app = ui->comboAdminSoftware->currentIndex() + 1;
    int id_os = ui->comboAdminSoftwareOS->currentIndex() + 1;

    QString ext = id_os == 1 ? "" : "*.exe";

    QString path = CommonGUI::askForPath(mLastDir, ext, "Изберете изпълнимият файл на ");
    if( path.isEmpty())
        return;


    QFileInfo fi(path);
    mLastDir = fi.absoluteDir().absolutePath();

    QByteArray data = Common::fileReadAllBin(path);
    if( data.isEmpty())
    {
        CommonGUI::showError("Грешка при четенето на файла!");
        return;
    }


    SqlResult r =
            gpSql->queryFast( "UPDATE updates SET dt = ?, whatsnew = ?, data = ? WHERE id_app = ? AND  id_os = ?",
                                      Sql::ARGS5( QDateTime::currentDateTime(), whatsnew, data, id_app, id_os), false );

    if( r.isError())
    {
        CommonGUI::showError( QString("Възникна грешка при записването в Базата данни на новата версия на %1 за %2! Моля вижте лог-а за грешка..").arg(ui->comboAdminSoftware->currentText()).arg(ui->comboAdminSoftwareOS->currentText()) );
        return;
    }

    adminUpdateSoftwareUpdated();

    gpMainWindow->setStatusSuccess( QString("Софтуера %1 за %2 е качен успешно!").arg(ui->comboAdminSoftware->currentText()).arg(ui->comboAdminSoftwareOS->currentText()) );
}

void MainWindow::adminUpdateSoftwareUpdated()
{
    int id_app = ui->comboAdminSoftware->currentIndex() + 1;
    int id_os = ui->comboAdminSoftwareOS->currentIndex() + 1;

    SqlResult r = gpSql->queryFast( "SELECT whatsnew, dt FROM updates WHERE id_app = ? AND id_os = ?", Sql::ARGS2(id_app, id_os) );

    if( r.isError())
    {
        gpMainWindow->setStatusError( QString("Възникна грешка при четенето в Базата данни за %1 за %2! Моля вижте лог-а за грешка..").arg(ui->comboAdminSoftware->currentText()).arg(ui->comboAdminSoftwareOS->currentText()) );
        return;
    }

    if(!r.rowsCount())
    {
        gpMainWindow->setStatusWarning( QString("Няма данни за %1 за %2!").arg(ui->comboAdminSoftware->currentText()).arg(ui->comboAdminSoftwareOS->currentText()) );
        return;
    }

    QDateTime dt = r.byName("dt").toDateTime();
    QString dtStr = dt.toString("hh:mm:ss dd.MM.yyyy");
    QDateTime now = QDateTime::currentDateTime();
    TimeSpan ts(dt, now);
    QString addStr = " (преди ";

    if( ts.days() )
        addStr.append(QString("%1 %2").arg(ts.days()).arg(ts.days() == 1 ? "ден" : "дни"));
    else
    if( ts.hours() )
        addStr.append(QString(" %1 %2").arg(ts.hours()).arg(ts.hours() == 1 ? "час" : "часа"));
    else
    if( ts.minutes() )
        addStr.append(QString(" %1 %2").arg(ts.minutes()).arg(ts.minutes() == 1 ? "минута" : "минути"));
    else
        addStr.append(QString(" %1 %2").arg(ts.seconds()).arg(ts.seconds() == 1 ? "секунда" : "секунди"));

    addStr.append(")");


    ui->editAdminSoftwareDate->setText(dtStr.append(addStr));

    QString whatsnew = r.byName("whatsnew").toString();
    ui->editAdminSoftwareUpdate->setPlainText(whatsnew);
}


void MainWindow::on_comboAdminSoftware_currentIndexChanged(int index)
{
    adminUpdateSoftwareUpdated();
}

void MainWindow::on_comboAdminSoftwareOS_currentIndexChanged(int index)
{
    adminUpdateSoftwareUpdated();
}

bool MainWindow::adminUsersFillTable()
{
    bool isWorkers = ui->radioUsersWorkers->isChecked();
    if( !isWorkers && !ui->radioUsersUsers->isChecked())
        return false;

    ui->comboUsersType->setVisible(!isWorkers);
    ui->labelUserType->setVisible(!isWorkers);
    ui->labelUsersNumber->setVisible(isWorkers);
    ui->editUsersNumber->setVisible(isWorkers);
    ui->tableUsersMachines->setEnabled(isWorkers);

    if(isWorkers)
    {
        // workers
        CommonGUI::tableCreateColumns(ui->tableUsers, "Име|Номер");

        ui->labelUsersPass->setText("ПИН код:");
        ui->editUsersPass->setMaxLength(4);
        ui->editUsersPass->setInputMask("9999");

        SqlResult r = gpSql->queryFast("SELECT id, \"name\", id_internal FROM worker WHERE is_deleted = 'false' ORDER BY \"name\" ");

        CommonGUI::tableFill(ui->tableUsers, r.getQuery(), 1);
        CommonGUI::tableAdjustColumns(ui->tableUsersMachines);
    }else
    {
        // administration
        ui->labelUsersPass->setText("Парола:");
        ui->editUsersPass->setInputMask("");
        ui->editUsersPass->setMaxLength(20);

        CommonGUI::tableCreateColumns(ui->tableUsers, "Име|Тип");
        SqlResult r = gpSql->queryFast("SELECT u.id, u.name, ut.name, is_deleted FROM \"user\" AS u LEFT JOIN user_type AS ut ON u.id_user_type = ut.id WHERE is_deleted = 'false' ORDER BY u.name");
        CommonGUI::tableFill(ui->tableUsers, r.getQuery(), 1);

        ui->tableUsersMachines->clearSelection();
    }

    CommonGUI::tableAdjustColumns(ui->tableUsers);

    return true;
}

bool MainWindow::adminInitDB()
{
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

    return isOk;
}


QString MainWindow::adminUsersTableMachines()
{
    QList<QTableWidgetItem*> items = ui->tableUsersMachines->selectedItems();
    QString inside;

    bool isFirst = true;
    foreach( QTableWidgetItem* item, items)
    {
        if( isFirst ) isFirst = false;
        else inside.append(',');
        inside.append( CommonGUI::tableGetItemData(item).toString() );
    }

    return QString("{%1}").arg(inside);
}

void MainWindow::on_radioUsersWorkers_toggled(bool )
{
    adminUsersFillTable();
}

void MainWindow::on_tableUsers_currentCellChanged(int currentRow, int currentColumn, int previousRow, int previousColumn)
{
    // workers
    QTableWidgetItem * item = ui->tableUsers->item(currentRow, currentColumn);
    QTableWidgetItem * itemFirst = ui->tableUsers->item(currentRow, 0);


    if( !item || !itemFirst)
    {
        ui->widgetUsersEdit->setEnabled(false);
        return;
    }

    ui->widgetUsersEdit->setEnabled(true);

    int id = CommonGUI::tableGetItemData(itemFirst).toInt();

    if( ui->radioUsersWorkers->isChecked())
    {
        // workers
        SqlResult r = gpSql->queryFast("SELECT \"name\", id_internal, pin, machines FROM worker WHERE id = ?", Sql::ARGS1(id));
        ui->editUsersName->setText(r.byName("name").toString());
        ui->editUsersNumber->setText(r.byName("id_internal").toString());
        ui->editUsersPass->setText(r.byName("pin").toString());

        ui->tableUsersMachines->clearSelection();
        QStringList machines = r.byName("machines").toString().replace("{","" ).replace("}","" ).split(',');
        foreach( QString machineStr, machines)
        {
            int machineId = QVariant(machineStr).toInt();
            ui->tableUsersMachines->selectRow(machineId - 1);
        }

    }
    else if( ui->radioUsersUsers->isChecked())
    {
        // administration
        SqlResult r = gpSql->queryFast("SELECT \"name\", id_user_type FROM \"user\" WHERE id = ?", Sql::ARGS1(id));
        ui->comboUsersType->setCurrentIndex(r.byName("id_user_type").toInt() - 1);
        ui->editUsersName->setText(r.byName("name").toString());
        ui->editUsersPass->setText("");
    }else
        ui->widgetUsersEdit->setEnabled(false);
}

bool MainWindow::adminUsersCheckFields(bool isPasswordRequired)
{
    bool isWorkers = ui->radioUsersWorkers->isChecked();
    if( !isWorkers && !ui->radioUsersUsers->isChecked())
        return false;

    if( ui->editUsersName->text().isEmpty())
    {
        CommonGUI::showError("Името е празно!");
        ui->editUsersName->setFocus();
        return false;
    }


    if( isWorkers)
    {
        if( ui->editUsersPass->text().isEmpty())
        {
            CommonGUI::showError("ПИН кода е празен!");
            ui->editUsersPass->setFocus();
            return false;
        }

        if( ui->editUsersPass->text().length() < 4 )
        {
            CommonGUI::showError( "ПИН кода е по-малък от 4 символа!");
            ui->editUsersPass->setFocus();
            return false;
        }

        // workers
        if( ui->editUsersNumber->text().isEmpty())
        {
            CommonGUI::showError("Номера на служителя е празен!");
            ui->editUsersNumber->setFocus();
            return false;
        }
    }else
    {
        // administration
        if( isPasswordRequired)
        {

            if( ui->editUsersPass->text().isEmpty())
            {
                CommonGUI::showError("Паролата е празна!");
                ui->editUsersPass->setFocus();
                return false;
            }

            if( ui->editUsersPass->text().length() < 4 )
            {
                CommonGUI::showError( "Паролата е по-малка от 4 символа!");
                ui->editUsersPass->setFocus();
                return false;
            }
        }
    }

    return true;
}

void MainWindow::on_btnUsersEdit_clicked()
{
    if( !adminUsersCheckFields(false) )
        return;

    QTableWidgetItem * item = ui->tableUsers->currentItem();

    if( !item)
        return;

    QTableWidgetItem * itemFirst = ui->tableUsers->item(item->row(), 0);
    if( !itemFirst)
        return;

    int id = CommonGUI::tableGetItemData(itemFirst).toInt();

    SqlResult r;

    if( !CommonGUI::showQuestion(QString("Редактиране на потребител?\nИме:%1").arg(ui->editUsersName->text())) )
        return;

    if(ui->radioUsersWorkers->isChecked())
    {
        // workers
        QString machines = adminUsersTableMachines();
        r = gpSql->queryFast( QString("UPDATE worker SET \"name\" = ?, id_internal = ?, pin = ?, machines = ? WHERE id = ?"),
                          Sql::ARGS5(ui->editUsersName->text(), ui->editUsersNumber->text(), ui->editUsersPass->text(), machines, id), false );

    }else
    {
        // adminstration
        QString pass = ui->editUsersPass->text();
        if( pass.isEmpty())
        {
            r = gpSql->queryFast( QString("UPDATE \"user\" SET \"name\" = ?, id_user_type = ? WHERE id = ?"),
                              Sql::ARGS3(ui->editUsersName->text(), ui->comboUsersType->currentIndex() + 1, id), false );
        }else
        {
            QString passHash = QString( QCryptographicHash::hash(pass.toUtf8(), QCryptographicHash::Md5).toHex() );
            r = gpSql->queryFast( QString("UPDATE \"user\" SET \"name\" = ?, pass = ?, id_user_type = ? WHERE id = ?"),
                              Sql::ARGS4(ui->editUsersName->text(), passHash, ui->comboUsersType->currentIndex() + 1, id), false );
        }
    }

    if( r.isError())
    {
        CommonGUI::showError("Грешка при работа с базата данни! Моля, опитайте отново или потърсете помощ от Администратора!");
        return;
    }

    CommonGUI::showInfo("Служителят е редактиран успешно!");
    adminUsersFillTable();
}

void MainWindow::on_btnUsersNew_clicked()
{
    if( !adminUsersCheckFields(true) )
        return;

    if( !CommonGUI::showQuestion(QString("Създаване на потребител?\nИме:%1").arg(ui->editUsersName->text())) )
        return;

    SqlResult r;

    if(ui->radioUsersWorkers->isChecked())
    {
        // workers
        QString machines = adminUsersTableMachines();
        r = gpSql->queryFast( QString("INSERT INTO worker(\"name\", id_internal, pin, machines, is_deleted) VALUES (?, ?, ?, ?, 'false')"),
                          Sql::ARGS4(ui->editUsersName->text(), ui->editUsersNumber->text(), ui->editUsersPass->text(), machines), false );
    }else
    {
        // adminstration
        QString pass = ui->editUsersPass->text();
        QString passHash = QString( QCryptographicHash::hash(pass.toUtf8(), QCryptographicHash::Md5).toHex() );
        r = gpSql->queryFast( QString("INSERT INTO \"user\"(\"name\", pass, id_user_type, is_deleted) VALUES(?, ?, ?, 'false')"),
                          Sql::ARGS3(ui->editUsersName->text(), passHash, ui->comboUsersType->currentIndex() + 1), false );
    }

    if( r.isError())
    {
        CommonGUI::showError("Грешка при работа с базата данни! Моля, опитайте отново или потърсете помощ от Администратора!");
        return;
    }

    CommonGUI::showInfo("Служителят е добавен успешно!");
    adminUsersFillTable();
}

void MainWindow::on_btnUsersDelete_clicked()
{
    QString name = ui->editUsersName->text();
    if( !CommonGUI::showQuestion(QString("Изтриване на потребител?\nИме:%1").arg(name)) )
        return;

    QTableWidgetItem * item = ui->tableUsers->currentItem();

    if( !item)
        return;

    QTableWidgetItem * itemFirst = ui->tableUsers->item(item->row(), 0);
    if( !itemFirst)
        return;

    int id = CommonGUI::tableGetItemData(itemFirst).toInt();

    SqlResult r = gpSql->queryFast( QString("UPDATE %1 SET \"name\" = ?, id_internal = ?, pin = ? WHERE id = ?").arg(ui->radioUsersWorkers->isChecked() ? "worker" : "\"user\""),
                      Sql::ARGS4(name, ui->editUsersNumber->text(), ui->editUsersPass->text(), id), false );


    if( r.isError())
    {
        CommonGUI::showError("Грешка при работа с базата данни! Моля, опитайте отново или потърсете помощ от Администратора!");
        return;
    }

    CommonGUI::showInfo(QString("Служителят \"%1\"е изтрит успешно!").arg(name) );
    adminUsersFillTable();
}



void MainWindow::on_tableMachinesMachines_currentCellChanged(int currentRow, int currentColumn, int , int )
{
    QTableWidgetItem * firstItem = ui->tableMachinesMachines->item(currentRow, 0);
    if( !firstItem)
        return;

    ui->widgetMachines->setEnabled(true);

    int id = CommonGUI::tableGetItemData(firstItem).toInt();

    SqlResult rMachines = gpSql->queryFast("SELECT id, \"name\", ip  FROM machine WHERE id = ?", Sql::ARGS1(id));
    ui->labelMachinesSelected->setText( rMachines.byName("name").toString() );
    ui->editMachinesIP->setText( rMachines.byName("ip").toString() );
}


void MainWindow::on_btnMachinesEdit_clicked()
{
    QTableWidgetItem * item = ui->tableMachinesMachines->item( ui->tableMachinesMachines->currentRow(), 0 );
    if( !item)
        return;


    int id = CommonGUI::tableGetItemData(item).toInt();
    QString name = ui->labelMachinesSelected->text();
    QString newIP = ui->editMachinesIP->text();
    QStringList nums = newIP.split('.');

    bool isOkIP = true;
    for( int i = 0; i < 4; i++ )
    {
        if( QVariant(nums[i]).toInt() > 255 )
        {
            nums[i] = "255";
            isOkIP = false;
        }
    }

    if( !isOkIP)
    {
        newIP = QString("%1.%2.%3.%4").arg(nums[0]).arg(nums[1]).arg(nums[2]).arg(nums[3]);
        ui->editMachinesIP->setText(newIP);
    }

    if( !CommonGUI::showQuestion(QString("Смяна на IP на таблет за машина \"%1\" на \"%2\"?").arg(name).arg(newIP)) )
        return;


    SqlResult r = gpSql->queryFast( "UPDATE machine SET ip = ? WHERE id = ?", Sql::ARGS2(newIP, id), false);

    if( r.isError())
    {
        CommonGUI::showError("Грешка при работа с базата данни! Моля, опитайте отново или потърсете помощ от Администратора!");
        return;
    }

    CommonGUI::showInfo(QString("IP na таблет на машина \"%1\"е сменен на %2!").arg(name).arg(newIP) );
    adminMachinesUpdateTableIP();
}

void MainWindow::adminMachinesUpdateTableIP()
{
    SqlResult rMachines = gpSql->queryFast("SELECT id, \"name\", ip, \"mac\" FROM machine ORDER BY id");
    CommonGUI::tableFill( ui->tableMachinesMachines, rMachines.getQuery(), 1);
    CommonGUI::tableAdjustColumns(ui->tableUsersMachines);
    ui->widgetMachines->setEnabled(false);
}


void MainWindow::on_btnAdminRefreshDB_clicked()
{
    adminMachinesUpdateTableIP();
}


void MainWindow::on_btnAdminStatistics1_clicked()
{
    adminQuerry(
             "SELECT relname, heap_blks_read, heap_blks_hit, "
             "round(heap_blks_hit::numeric/(heap_blks_hit + heap_blks_read),3) "
             " FROM pg_statio_user_tables "
             " WHERE heap_blks_read > 0 "
             " ORDER BY 4 "
             " LIMIT 25 " );
}

void MainWindow::on_btnAdminStatistics2_clicked()
{
    adminQuerry( "SELECT 'cache hit rate' AS name, "
                 " sum(heap_blks_hit) / (sum(heap_blks_hit) + sum(heap_blks_read)) AS ratio "
                 " FROM pg_statio_user_tables;" );
}



QTextEdit* MainWindow::getSystemOutput()
{
    return ui->editSystemOutput;
}

#include "simulation.h"

void MainWindow::on_editUsersPassGenerate_clicked()
{
    QString pass;

    if( ui->radioUsersWorkers->isChecked() )
    {
        pass.reserve(4);
        // pin
        for(int i = 0; i < 4; i ++)
        {
            pass.append( i ? Simulation::getRandomIndex('0', '9') : Simulation::getRandomIndex('1', '9') );
        }
    }else
    {
        pass.reserve(6);
        // pass
        for(int i = 0; i < 4; i ++)
        {
            pass.append( Simulation::getRandomEvent() ? Simulation::getRandomIndex('A', 'Z') : Simulation::getRandomIndex('a', 'z') );
        }

        for(int i = 0; i < 2; i ++)
        {
            pass.append( Simulation::getRandomIndex('1', '9'));
        }
    }

    ui->editUsersPass->setText(pass);
}


#include "dialogcreatekiosk.h"
void MainWindow::on_btnAdminInitKioskImage_clicked()
{
    DialogCreateKiosk dlg(this);
    dlg.exec();
}
