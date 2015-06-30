#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "globals.h"
#include "sqltools.h"
#include "tools/sql.h"
#include "tools/commongui.h"
#include "tools/common.h"
#include "suggest.h"

void MainWindow::tabConfig_init()
{
    CommonGUI::tableCreateColumns(ui->tableTasks, "Клиент|Артикул|Материал|К-во|Ост. к-во|Дата|Експ.|Предх.|Следв.|Забележка");

    ui->tableTasks->hideColumn(9);

    fillMachines();
    fillConfigTables();

    ui->dateFilterFrom->setDate(QDate::currentDate());
    ui->dateFilterTo->setDate(QDate::currentDate().addDays(1));
    ui->listImages->setIconSize(QSize(256, 256));

}

void MainWindow::fillMachines()
{
    SqlResult r = gpSql->queryFast("SELECT id, \"name\" FROM machine");
    CommonGUI::comboFill(ui->comboMachine, r.getQuery(), 1, 0);
}

void MainWindow::fillConfigTables()
{
    mSuggests->append( ui->editClient, "client", "name", stClient );
    mSuggests->append( ui->editProduct, "task", "product", stProduct );
    mSuggests->append( ui->editMaterial, "material", "name", stMaterial );
    mSuggests->append( ui->editPrevOp, "operation", "name", stOperation );
    mSuggests->append( ui->editNextOp, "operation", "name", stOperation );


    // product types
    SqlResult r3 = gpSql->queryFast("SELECT id, \"name\" FROM product_type");
    CommonGUI::comboFill(ui->comboProductType, r3.getQuery(), 1, 0);

    // package types
    SqlResult r4 = gpSql->queryFast("SELECT id, \"name\" FROM package_type");
    CommonGUI::comboFill(ui->comboPackageType, r4.getQuery(), 1, 0);
}

int MainWindow::configInsertNewFieldInDB(QString tableName, QString columnName, QLineEdit* lineEdit)
{
    int id = -1;
    QString txt = lineEdit->text().trimmed();
    id = gpSql->insertIfNotExists(tableName, columnName, txt );
    if( id > 0 )
        lineEdit->setProperty("id", id);
    return id;
}

bool MainWindow::configInsertAllNewFieldsInDB()
{
    bool isOk = true;

    isOk &= -1 != configInsertNewFieldInDB("client", "name", ui->editClient) ;
    isOk &= -1 != configInsertNewFieldInDB("material", "name", ui->editMaterial);
    isOk &= -1 != configInsertNewFieldInDB("operation", "name", ui->editPrevOp);
    isOk &= -1 != configInsertNewFieldInDB("operation", "name", ui->editNextOp);

    return isOk;
}


bool MainWindow::checkConfigFields()
{
    if( ui->editProduct->text().isEmpty() )
    {
        CommonGUI::showError("Полето с Артикул не може да бъде празно!");
        ui->editProduct->setFocus();
        return false;
    }

    int quantity = ui->spinQuantity->value();
    int remains = ui->spinRemains->value();

    if( remains > quantity )
    {
        CommonGUI::showError("Количеството не може да е по-малко от оставащото количество!");
        ui->spinQuantity->setFocus();
        return false;
    }

    return true;
}


void MainWindow::fillTasks()
{
    int id_machine = ui->comboMachine->currentData().toInt();

    Common::setDateTimeFormat("dd.MM.yyyy");

    QString argFilter = ui->checkFilterDate->isChecked() ?
                QString("AND t.dt >= to_date('%1','DD.MM.YYYY') AND t.dt <= to_date('%2','DD.MM.YYYY')"  )
                .arg(ui->dateFilterFrom->date().toString("dd.MM.yyyy"))
                .arg(ui->dateFilterTo->date().toString("dd.MM.yyyy"))
                                                               : "";

    SqlTools::tableFill( ui->tableTasks,

              QString("SELECT t.id, c.id, m.id, t.quantity, t.remains, t.id_product_type, t.id_package_type, t.op_prev, t.op_next, c.name, t.product, m.name, t.quantity, t.remains, t.dt, t.dt_exped, opp.name, opn.name, t.note "
                      "FROM task as t "
                      "LEFT JOIN client as c ON t.id_client = c.id "
                      "LEFT JOIN material as m ON t.id_material = m.id "
                      "LEFT JOIN operation as opp ON t.op_prev = opp.id "
                      "LEFT JOIN operation as opn ON t.op_next = opn.id "
                      "WHERE t.id_machine = ? AND (t.status=1 OR t.status=2 OR t.status=3) %1 "
                      "ORDER by dt").arg(argFilter),
                       Sql::ARGS1(id_machine),
                       9, true );

    CommonGUI::tableAdjustColumns(ui->tableTasks);

    // ui->groupTask->setEnabled(false);
}



int MainWindow::getSelectedTask(bool isMsgBox)
{
    QList<QTableWidgetItem*> ls = ui->tableTasks->selectedItems();
    if( ls.count() < 1)
    {
        if( isMsgBox)
            CommonGUI::showError("Няма селектирана задача!");
        return -1;
    }

    return CommonGUI::tableGetItemData(ls.first()).toInt();
}

void MainWindow::on_comboMachine_currentIndexChanged(int index)
{
    fillTasks();
}

void MainWindow::on_tableTasks_itemSelectionChanged()
{
    QList<QTableWidgetItem*> ls = ui->tableTasks->selectedItems();
    if( ls.count() < 1)
        return;

    configTaskSelected(ls.first());
}

void MainWindow::configTaskSelected(QTableWidgetItem *item)
{
    ui->editImageName->clear();

    if( !item)
    {
        // ui->groupTask->setEnabled(false);
        return;
    }

    int id_task = getSelectedTask();

    // ui->groupTask->setEnabled(true);

    int row = item->row();

    ui->editClient->setText(ui->tableTasks->item(row, 0)->text());
    ui->editClient->setProperty("id", CommonGUI::tableGetItemData(ui->tableTasks, row, 1));

    ui->editProduct->setText(ui->tableTasks->item(row, 1)->text());

    ui->editMaterial->setText(ui->tableTasks->item(row, 2)->text());
    ui->editMaterial->setProperty("id", CommonGUI::tableGetItemData(ui->tableTasks, row, 2));

    ui->spinQuantity->setValue(CommonGUI::tableGetItemData(ui->tableTasks, row, 3).toInt());
    ui->spinRemains->setValue(CommonGUI::tableGetItemData(ui->tableTasks, row, 4).toInt());

    ui->comboProductType->setCurrentIndex(CommonGUI::tableGetItemData(ui->tableTasks, row, 5).toInt() - 1);
    ui->comboPackageType->setCurrentIndex(CommonGUI::tableGetItemData(ui->tableTasks, row, 6).toInt() - 1);

    ui->date->setDate(QDate::fromString(ui->tableTasks->item(row, 5)->text(), "dd.MM.yyyy"));
    ui->dateExped->setDate(QDate::fromString(ui->tableTasks->item(row, 6)->text(), "dd.MM.yyyy"));

    ui->editPrevOp->setText(ui->tableTasks->item(row, 7)->text());
    ui->editPrevOp->setProperty("id", CommonGUI::tableGetItemData(ui->tableTasks, row, 7));

    ui->editNextOp->setText(ui->tableTasks->item(row, 8)->text());
    ui->editNextOp->setProperty("id", CommonGUI::tableGetItemData(ui->tableTasks, row, 8));

    ui->editNote->setText(ui->tableTasks->item(row, 9)->text());

    SqlResult r = gpSql->queryFast("SELECT id, title, data FROM image WHERE id_task=?", Sql::ARGS1(id_task));
    if( r.isError())
    {
        CommonGUI::showError("Грешка при четенето от базата данни!");
        return;
    }

    ui->listImages->clear();
    // fill images
    for( int row = 0; row < r.rowsCount(); row ++)
    {
        QPixmap pixmap;
        if(!pixmap.loadFromData(r.byName("data", row).toByteArray()))
        {
            CommonGUI::showError("Невалидно изображение!");
            return;
        }

        QIcon icon(pixmap);

        QListWidgetItem* item = new QListWidgetItem(icon, r.byName("title", row).toString() );
        item->setData(Qt::UserRole, r.byName("id", row).toInt());
        ui->listImages->addItem(item);
    }
}

void MainWindow::on_checkFilterDate_toggled(bool )
{
    fillTasks();
}

void MainWindow::on_dateFilterFrom_userDateChanged(const QDate &date)
{
    fillTasks();
}

void MainWindow::on_dateFilterTo_userDateChanged(const QDate &date)
{
    fillTasks();
}

void MainWindow::on_btnTastDelete_clicked()
{
    int id_task = getSelectedTask();
    if( id_task < 0)
        return;

    if( !CommonGUI::showQuestion("Желаете ли да изтриете текущата избрана задача?") )
        return;

    SqlResult r = gpSql->queryFast("UPDATE task SET status = 0 WHERE id = ?", Sql::ARGS1(id_task));
    if( r.isError() )
    {
        CommonGUI::showError("Грешка при изтриването на селектираната задача!");
        Common::printEmpty("MainWindow::on_btnTastDelete_clicked()");
        return;
    }

    fillTasks();

    setStatusSuccess("Задачата е изтрита успешно!");
}

void MainWindow::on_btnTaskEdit_clicked()
{
    int id_task = getSelectedTask();
    if( id_task < 0)
        return;

    if( !checkConfigFields())
        return ;

    if( !CommonGUI::showQuestion("Желаете ли да промените текущата избрана задача?") )
        return;


    if( !configInsertAllNewFieldsInDB() )
    {
        CommonGUI::showError("Грешка при въвеждането в базата данни! МОля опитайте отново след малко или потърсете помощ от Администратора");
        return;
    }

    SqlResult r = gpSql->queryFast("UPDATE task SET id_client=?, id_material=?, quantity=?, remains=?, product = ?, id_product_type = ?, id_package_type = ?, note = ?, dt = ?, dt_exped = ?, op_prev = ?, op_next = ? "
                                   "WHERE id = ?",
                                   Sql::ARGS13( ui->editClient->property("id"),     // id_client
                                               ui->editMaterial->property("id"),    // id_material
                                               ui->spinQuantity->value(),               // quantity
                                               ui->spinRemains->value(),                // remains
                                               ui->editProduct->text(),                 // product
                                               ui->comboProductType->currentData().toInt(), // id_product_type
                                               ui->comboPackageType->currentData().toInt(), // id_package_type
                                               ui->editNote->toPlainText(),             // note
                                               ui->date->date(),                        // dt
                                               ui->dateExped->date(),                   // dt_exped
                                               ui->editPrevOp->property("id"),          // op_prev
                                               ui->editNextOp->property("id"),          // op_next
                                               id_task));
    if( r.isError() )
    {
        CommonGUI::showError("Грешка при изтриването на селектираната задача!");
        Common::printEmpty("MainWindow::on_btnTastDelete_clicked()");
        return;
    }

    setStatusSuccess("Задачата е редактирана успешно!");

    fillTasks();
}

void MainWindow::on_btnTaskAdd_clicked()
{
    if( !checkConfigFields())
        return;

    if( !CommonGUI::showQuestion("Желаете ли да добавите нова задача от текущите попълнени полета?") )
        return;

    if( !configInsertAllNewFieldsInDB() )
    {
        CommonGUI::showError("Грешка при въвеждането в базата данни! МОля опитайте отново след малко или потърсете помощ от Администратора");
        return;
    }

    SqlResult r = gpSql->queryFast(
                "INSERT INTO "
                "task( id_client, id_material, id_machine, quantity, remains, circulacions, status, product, id_product_type, id_package_type, note, dt, dt_exped, op_prev, op_next) "
                "VALUES( ?, ?, ?, ?, ?, '1', '1', ?, ?, ?, ?, ?, ?, ?, ?) ",
                                   Sql::ARGS13( ui->editClient->property("id"),         // id_client
                                               ui->editMaterial->property("id"),        // id_material
                                               ui->comboMachine->currentData().toInt(), // id_machine
                                               ui->spinQuantity->value(),               // quantity
                                               ui->spinRemains->value(),                // remains
                                               ui->editProduct->text(),                 // product
                                               ui->comboProductType->currentData().toInt(), // id_product_type
                                               ui->comboPackageType->currentData().toInt(), // id_package_type
                                               ui->editNote->toPlainText(),             // note
                                               ui->date->date(),                        // dt
                                               ui->dateExped->date(),                   // dt_exped
                                               ui->editPrevOp->property("id"),          // op_prev
                                               ui->editNextOp->property("id")) );        // op_next


    if( r.isError() )
    {
        CommonGUI::showError("Грешка при добавяне на задача!");
        Common::printEmpty("MainWindow::on_btnTastAddclicked()");
        return;
    }

    fillTasks();

    setStatusSuccess("Задачата е добавена успешно!");
}

void MainWindow::on_spinQuantity_valueChanged(int arg1)
{
    ui->spinRemains->setValue(arg1);
}

void MainWindow::on_btnConfigImageAdd_clicked()
{
    int id_task = getSelectedTask();
    if( id_task < 0)
        return;

    mIconPath = CommonGUI::askForPath(mIconPath, "*.jpg *.png");
    if( mIconPath.isEmpty())
        return;

    QByteArray data = Common::fileReadAllBin(mIconPath);
    QFileInfo fi(mIconPath);


    QPixmap pixmap;
    if(!pixmap.loadFromData(data, fi.suffix().toUpper().toLatin1()) )
    {
        mIconPath = fi.dir().path();
        CommonGUI::showError("Невалидно изображение!");
        return;
    }

    QIcon icon(pixmap);

    SqlResult r = gpSql->queryFast("INSERT INTO image(id_task, title, data) VALUES(?, ?, ?) RETURNING id", Sql::ARGS3(id_task, fi.baseName(), data));
    if( r.isError())
    {
        mIconPath = fi.dir().path();
        CommonGUI::showError("Възникна грешка при добавяне на изображението към базата данни! Моля, опитайте след малко пак или се свържете с Администратора.");
        return;
    }

    mIconPath = fi.dir().path();

    QListWidgetItem* item = new QListWidgetItem(icon, fi.baseName() );
    item->setData(Qt::UserRole, r.byIndex(0));
    ui->listImages->addItem(item);
}

void MainWindow::on_btnConfigImageDelete_clicked()
{
    QListWidgetItem* item = ui->listImages->currentItem();
    if( !item)
    {
        CommonGUI::showError("Моля изберете изображение!");
        return;
    }

    if( !CommonGUI::showQuestion("Желаете ли да изтриете избраното изображение?") )
        return;

   int id_image = item->data(Qt::UserRole).toInt();

   SqlResult r = gpSql->queryFast("DELETE FROM image WHERE id=?", Sql::ARGS1(id_image));
   if( r.isError())
   {
       CommonGUI::showError("Възникна грешка при изтриване на изображението от базата данни! Моля, опитайте след малко пак или се свържете с Администратора.");
       return;
   }

   ui->listImages->removeItemWidget(item);
   delete item;
}

void MainWindow::on_listImages_currentItemChanged(QListWidgetItem *current, QListWidgetItem *previous)
{
    if( !current)
        return;

    ui->editImageName->setText(current->text());
}

void MainWindow::on_btnImageRename_clicked()
{
    QListWidgetItem* current = ui->listImages->currentItem();
    if( !current)
    {
        CommonGUI::showError("Няма селектирано изображение!");
        return;
    }

    QString newName = ui->editImageName->text();
    if( !CommonGUI::showQuestion( QString("Желаете ли да преименувате избраното изображение от \"%1\" на \"%2\" ?").arg(current->text()).arg(newName)) )
        return;

    int id_image = current->data(Qt::UserRole).toInt();
    SqlResult r = gpSql->queryFast("UPDATE image SET title = ? WHERE id=?", Sql::ARGS2(newName, id_image));
    if( r.isError())
    {
        CommonGUI::showError("Възникна грешка при преименуване на изображението от базата данни! Моля, опитайте след малко пак или се свържете с Администратора.");
        return;
    }

    current->setText(newName);
}

void MainWindow::on_btnSetSameDate_clicked()
{
    ui->dateFilterTo->setDate(ui->dateFilterFrom->date());
    fillTasks();
}

