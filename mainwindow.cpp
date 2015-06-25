#include  <QTextTableFormat>
#include  <QPrinter>
#include  <QPrintDialog>
#include  <QPrintPreviewDialog>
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
    ui->setupUi(this);


    mStatusEdit = new QLineEdit;
    mStatusEdit->setReadOnly(true);
    mStatusEdit->setFocusPolicy(Qt::NoFocus);
    mStatusEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    statusBar()->addWidget(mStatusEdit);

    mSuggests = new SuggestList;

    gpMainWindow = this;

    logout();


    CommonGUI::tableCreateColumns(ui->tableTasks, "Клиент|Артикул|Материал|Количество|Оставащо к-во|Дата|Експедиция|Предх. оп.|Следв. оп.|Забележка");

    if( !gpSql->openFromIniFile(Common::getSettingsPath()))
    {
        Common::printError(QString("Opening file %1").arg(Common::getSettingsPath()));
        CommonGUI::showError("При отваряне на файла с настройките!");
        close();
        return;
    }

    login();

    fillMachines();
    fillConfigTables();

    ui->dateFilterFrom->setDate(QDate::currentDate());
    ui->dateFilterTo->setDate(QDate::currentDate().addDays(1));
    ui->listImages->setIconSize(QSize(256, 256));



    tabAdmin_init();

    // ui->groupTask->setEnabled(false);
}


MainWindow::~MainWindow()
{
    statusBar()->removeWidget(mStatusEdit);
    delete mStatusEdit;

    delete mSuggests;
    delete ui;
}

void MainWindow::setStatusTimeMsg(QString msg)
{
    mStatusEdit->setText( QString("[%1] %2").arg(QTime::currentTime().toString("hh:mm:ss")).arg(msg) );
}

void MainWindow::setStatusInfo(QString msg)
{
    setStatusTimeMsg(msg);
    mStatusEdit->setStyleSheet("color:black");
}

void MainWindow::setStatusError(QString msg)
{
    setStatusTimeMsg(msg);
    mStatusEdit->setStyleSheet("color:red");
}

void MainWindow::setStatusSuccess(QString msg)
{
    setStatusTimeMsg(msg);
    mStatusEdit->setStyleSheet("color:green");
}

void MainWindow::setStatusWarning(QString msg)
{
    setStatusTimeMsg(msg);
    mStatusEdit->setStyleSheet("color:orange");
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

    QPrintPreviewDialog ppd(&printer, this);
    connect( &ppd, SIGNAL(paintRequested(QPrinter*)), this, SLOT(printTaskListSlot(QPrinter*)) );
    // ppd.setWindowState(ppd.windowState() | Qt::WindowMaximized);
    ppd.exec();
    disconnect(this, SLOT(printTaskListSlot(QPrinter*)));
}

void MainWindow::printTaskListSlot(QPrinter* printer)
{
    printTaskList(printer);
}

bool MainWindow::printTaskList(QPrinter* printer)
{
    bool isOneDay = ui->dateFilterFrom->date() == ui->dateFilterTo->date();

    QTextTableFormat tableFormat;
    tableFormat.setCellPadding(2);
    tableFormat.setHeaderRowCount(1);
    tableFormat.setBorderStyle(QTextFrameFormat::BorderStyle_Solid);
    tableFormat.setBorder(5);
    tableFormat.setCellSpacing(0);
    tableFormat.setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);


    QTextBrowser* tb = new QTextBrowser(this);
    QTextCursor cursor = tb->textCursor();
    cursor.movePosition(QTextCursor::Start);

    // title format
    QTextCharFormat titleFormat;
    QFont titleFont(titleFormat.font());
    titleFont.setPointSize(14);
    titleFont.setBold(true);
    titleFormat.setFont(titleFont);

    // cell char format
    QTextCharFormat cellFormat;
    QFont cellFont(cellFormat.font());
    cellFont.setPointSize(14);
    cellFormat.setFont(cellFont);

    cursor.setCharFormat(titleFormat);
    QString dateStr = ui->dateFilterFrom->date().toString("dd.MM.yyyy");

    if( !isOneDay )
        dateStr.append(ui->dateFilterTo->date().toString(" - dd.MM.yyyy"));

    cursor.insertText(QString("Наряд за %1, %2\n\n").arg(dateStr).arg(ui->comboMachine->currentText()) );


    QList<int> colsIdx;
    colsIdx.append(0);
    colsIdx.append(1);
    colsIdx.append(2);
    colsIdx.append(3);
    if( !isOneDay)
        colsIdx.append(5);
    colsIdx.append(6);
    colsIdx.append(7);
    colsIdx.append(8);
    colsIdx.append(9);


    QTextTable* table = cursor.insertTable(ui->tableTasks->rowCount() + 1, colsIdx.count() );
    table->setFormat(tableFormat);

    QTextBlockFormat centerAlignment;
    centerAlignment.setAlignment(Qt::AlignHCenter);

    int idx = 0;
    foreach( int col, colsIdx)
    {
        QTextTableCell cell = table->cellAt(0, idx);
        cell.setFormat(titleFormat);
        cell.firstCursorPosition().setBlockFormat(centerAlignment);
        cell.firstCursorPosition().insertText(ui->tableTasks->horizontalHeaderItem(col)->text());
        idx ++;
    }


    for( int row = 0; row < ui->tableTasks->rowCount(); row ++)
    {
        int idx = 0;
        foreach( int col, colsIdx)
        {
            QTextTableCell cell = table->cellAt(row+1, idx);
            cell.setFormat(cellFormat);
            cell.firstCursorPosition().setBlockFormat(centerAlignment);
            cell.firstCursorPosition().insertText(ui->tableTasks->item(row, col)->text());
            idx ++;
        }
    }

    table->document()->print(printer);

    delete tb;

    return true;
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


