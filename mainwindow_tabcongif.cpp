#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "globals.h"
#include "sqltools.h"
#include "tools/sql.h"
#include "tools/commongui.h"
#include "tools/common.h"
#include "tools/suggestbox.h"

void MainWindow::fillMachines()
{
    SqlResult r = gpSql->queryFast("SELECT id, \"name\" FROM machine");
    CommonGUI::comboFill(ui->comboMachine, r.getQuery(), 1, 0);
}

void MainWindow::fillConfigTables()
{
    // clients
    if( mSuggestClient )
        delete mSuggestClient;
    mSuggestClient = new SuggestBox(ui->editClient);
    mSuggestClient->setStrings("client", "name");

    // products
    if( mSuggestProduct )
        delete mSuggestProduct;
    mSuggestProduct = new SuggestBox(ui->editProduct);
    mSuggestProduct->setStrings("task", "product");


    // materials
    if( mSuggestMaterial )
        delete mSuggestMaterial;
    mSuggestMaterial = new SuggestBox(ui->editMaterial);
    mSuggestMaterial->setStrings("material", "name");



    // product types
    SqlResult r3 = gpSql->queryFast("SELECT id, \"name\" FROM product_type");
    CommonGUI::comboFill(ui->comboProductType, r3.getQuery(), 1, 0);

    // package types
    SqlResult r4 = gpSql->queryFast("SELECT id, \"name\" FROM package_type");
    CommonGUI::comboFill(ui->comboPackageType, r4.getQuery(), 1, 0);
}

int MainWindow::configInsertClientMaterial()
{
    int id_client = gpSql->insertIfNotExists("client", "name", ui->editClient->text() );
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

              QString("SELECT t.id, c.id, m.id, t.quantity, t.remains, t.id_product_type, t.id_package_type, c.name, t.product, m.name, t.quantity, t.remains, t.note, t.dt "
                      "FROM task as t "
                      "LEFT JOIN client as c ON t.id_client = c.id "
                      "LEFT JOIN material as m ON t.id_material = m.id "
                      "WHERE t.id_machine = ? AND (t.status=1 OR t.status=2 OR t.status=3) %1 "
                      "ORDER by dt").arg(argFilter),
                       Sql::ARGS1(id_machine),
                       7, true );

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

    ui->spinQuantity->setValue(ui->tableTasks->item(row, 3)->data(Qt::UserRole).toInt());
    ui->spinRemains->setValue(ui->tableTasks->item(row, 4)->data(Qt::UserRole).toInt());
    ui->comboProductType->setCurrentIndex(ui->tableTasks->item(row, 5)->data(Qt::UserRole).toInt() - 1);
    ui->comboPackageType->setCurrentIndex(ui->tableTasks->item(row, 6)->data(Qt::UserRole).toInt() - 1);
    ui->editNote->setText(ui->tableTasks->item(row, 5)->text());
    ui->date->setDate(QDate::fromString(ui->tableTasks->item(row, 6)->text(), "dd.MM.yyyy"));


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



    SqlResult r = gpSql->queryFast("UPDATE task SET id_client=?, id_material=?, quantity=?, remains=?, product = ?, id_product_type = ?, id_package_type = ?, note = ?, dt = ? "
                                   "WHERE id = ?",
                                   Sql::ARGS10( ui->editClient->property("id"),     // id_client
                                               ui->editMaterial->property("id"),    // id_material
                                               ui->spinQuantity->value(),               // quantity
                                               ui->spinRemains->value(),                // remains
                                               ui->editProduct->text(),                 // product
                                               ui->comboProductType->currentData().toInt(), // id_product_type
                                               ui->comboPackageType->currentData().toInt(), // id_package_type
                                               ui->editNote->toPlainText(),                    // note
                                               ui->date->date(),                        // dt
                                               id_task));
    if( r.isError() )
    {
        CommonGUI::showError("Грешка при изтриването на селектираната задача!");
        Common::printEmpty("MainWindow::on_btnTastDelete_clicked()");
        return;
    }

    fillTasks();
}

void MainWindow::on_btnTaskAdd_clicked()
{
    if( !checkConfigFields())
        return;

    if( !CommonGUI::showQuestion("Желаете ли да добавите нова задача от текущите попълнени полета?") )
        return;

    SqlResult r = gpSql->queryFast("INSERT INTO "
                                   "task( id_client, id_material, quantity, remains, circulacions, status, product, id_product_type, id_package_type, note, dt) "
                                   "VALUES( ?, ?, ?, ?, ?, 1, ?, ?, ?, ?, ?) "
                                   "WHERE id_machine = ?",
                                   Sql::ARGS11( ui->editClient->property("id"), // id_client
                                               ui->editMaterial->property("id"),// id_material
                                               ui->spinQuantity->value(),               // quantity
                                               ui->spinRemains->value(),                // remains
                                               1,                                       // circulacions
                                               ui->editProduct->text(),                 // product
                                               ui->comboProductType->currentData().toInt(), // id_product_type
                                               ui->comboPackageType->currentData().toInt(), // id_package_type
                                               ui->editNote->toPlainText(),                 // note
                                               ui->date->date(),                        // dt
                                               ui->comboMachine->currentData().toInt()));// id_machine
    if( r.isError() )
    {
        CommonGUI::showError("Грешка при добавяне на задача!");
        Common::printEmpty("MainWindow::on_btnTastAddclicked()");
        return;
    }

    fillTasks();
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
