#include  <QTextTableFormat>
#include  <QPrinter>
#include  <QPrintDialog>
#include  <QTextTable>
#include  <QTextBrowser>
#include  <QAbstractTextDocumentLayout>
#include  <QTextCursor>
#include  <QRect>
#include "mainwindow.h"
#include "ui_mainwindow.h"


#include "globals.h"
#include "sqltools.h"
#include "tools/sql.h"
#include "tools/commongui.h"
#include "tools/common.h"
#include "suggest.h"



MainWindow* gpMainWindow;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    mLogin(this),
    ui(new Ui::MainWindow)
{
    gpMainWindow = this;
    mSuggests = new SuggestList;

    ui->setupUi(this);

    logout();


    CommonGUI::tableCreateColumns(ui->tableTasks, "Клиент|Артикул|Материал|Количество|Оставащо к-во|Дата|Експедиция|Предх. оп.|Следв. оп.|Забележка");

    if( !gpSql->openFromIniFile(INI_FILE_PATH))
    {
        Common::printError(QString("Opening file %1").arg(INI_FILE_PATH));
        CommonGUI::showError("При отваряне на файла с настройките.");
        close();
        return;
    }

    login();

    fillMachines();
    fillConfigTables();

    ui->dateFilterFrom->setDate(QDate::currentDate());
    ui->dateFilterTo->setDate(QDate::currentDate().addDays(1));
    ui->listImages->setIconSize(QSize(256, 256));

    mStatusEdit = new QLineEdit;
    mStatusEdit->setReadOnly(true);
    mStatusEdit->setFocusPolicy(Qt::NoFocus);

    statusBar()->addWidget(mStatusEdit);

    // ui->groupTask->setEnabled(false);
}


MainWindow::~MainWindow()
{
    statusBar()->removeWidget(mStatusEdit);
    delete mStatusEdit;

    delete mSuggests;
    delete ui;
}

void MainWindow::setStatusInfo(QString msg)
{
    mStatusEdit->setText(msg);
    mStatusEdit->setStyleSheet("color:black");
}

void MainWindow::setStatusError(QString msg)
{
    mStatusEdit->setText(msg);
    mStatusEdit->setStyleSheet("color:red");
}

void MainWindow::setStatusSuccess(QString msg)
{
    mStatusEdit->setText(msg);
    mStatusEdit->setStyleSheet("color:green");
}

bool MainWindow::login()
{
    if( mLogin.isLogged() )
    {
        if( !CommonGUI::showQuestion("Сигурни ли сте, че искате да се входирате с друг потребител?"))
            return true;
        logout();
    }

    UserType userType = mLogin.loginDlg();
    if( userType == uNobody)
        return false;

    QWidget* tab = NULL;
    QString title;
    switch(userType)
    {
        case uAdmin: tab = ui->tabAdmin; title = "Администратор"; break;
        case uConfig: tab = ui->tabConfig; title = "Конфигуратор";  break;
        case uManager: break;
        case uVisitor: break;
        case uSuper:
            ui->tabMain->insertTab(0, ui->tabAdmin, "Админ");
            ui->tabMain->insertTab(1, ui->tabConfig, "Конфиг");
        return true;
    }

    if( tab)
    {
        ui->tabMain->insertTab(0, tab, title);
        return true;
    }


    Common::printError( QString("MainWindow::login(): return UserType (%1) is uknown! Check DB!").arg(userType));
    CommonGUI::showError("Базата данни е невалидна! Моля свържете се с Администратора!");
    return false;
}

void MainWindow::logout()
{
    int count = ui->tabMain->count();
    for( int i = 0; i < count; i ++)
        ui->tabMain->removeTab(0);

    mLogin.logout();
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    CommonGUI::tableAdjustColumns(ui->tableTasks);
}

void MainWindow::showEvent(QShowEvent *event)
{
    CommonGUI::tableAdjustColumns(ui->tableTasks);
}


void MainWindow::on_action_triggered()
{
    login();
}

void MainWindow::on_action_3_triggered()
{
    if( !CommonGUI::showQuestion("Сигурни ли сте, че искате да се затворите програмата?"))
        return;

    close();
}


void MainWindow::on_btnPrint_clicked()
{
    QPrinter printer(QPrinter::HighResolution);
    printer.setPaperSize(QPrinter::A4);
    printer.setOrientation(QPrinter::Landscape);
    printer.newPage();

    QPrintDialog dlg(&printer);
    dlg.setWindowTitle("Принтиране на наряд");
    if( dlg.exec() != QDialog::Accepted)
        return;

    QTextTableFormat tableFormat;
    tableFormat.setCellPadding(2);
    tableFormat.setHeaderRowCount(1);
    tableFormat.setBorderStyle(QTextFrameFormat::BorderStyle_Solid);
    tableFormat.setBorder(1);

    QTextBrowser* tb = new QTextBrowser(this);
    QTextCursor cursor = tb->textCursor();
    cursor.movePosition(QTextCursor::Start);

    // title format
    QTextCharFormat charFormat;
    QFont titleFont(charFormat.font());
    titleFont.setPointSize(26);
    charFormat.setFont(titleFont);

    // cell char format
    QTextCharFormat cellFormat;
    QFont cellFont(cellFormat.font());
    cellFont.setPointSize(14);
    cellFormat.setFont(cellFont);


    cursor.setCharFormat(charFormat);
    QString dateStr = ui->dateFilterFrom->date().toString("dd.MM.yyyy");
    cursor.insertText(QString("Наряд за %1, %2\n\n").arg(dateStr).arg(ui->comboMachine->currentText()) );

    QTextTable* table = cursor.insertTable(ui->tableTasks->rowCount(), ui->tableTasks->columnCount());
    table->setFormat(tableFormat);

    for( int row = 0; row < ui->tableTasks->rowCount(); row ++)
    {
        for( int col = 0; col < ui->tableTasks->columnCount(); col ++)
        {
            QTextTableCell cell = table->cellAt(row, col);
            cell.setFormat(cellFormat);
            cell.firstCursorPosition().insertText(ui->tableTasks->item(row, col)->text());
        }
    }

    table->document()->print(&printer);

    delete tb;
}

void MainWindow::on_tabMain_currentChanged(int index)
{
    QWidget* widget = ui->tabMain->currentWidget();
    if( widget == ui->tabConfig )
    {
        CommonGUI::tableAdjustColumns(ui->tableTasks);
        fillConfigTables();
    }
}

