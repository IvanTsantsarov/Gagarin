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

    adminUpdateSoftwareUpdated();
}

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
    if( mAdminSqlResult.isError())
    {
        gpMainWindow->setStatusError(mAdminSqlResult.errorString());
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
                gpSql->queryFast( QString("UPDATE %1 SET \"%2\" = '%3' WHERE id = %4")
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
        QString cmdInsert = QString( "INSERT INTO %1(" ).arg(mAdminTableName);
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
