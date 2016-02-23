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

class Notifier : public CommonNotifier
{
public:
    Notifier(){}

protected:
    void onPrint(QString msg)
    {
        QTextEdit* edit = gpMainWindow->getSystemOutput();

        QColor col = QColor(50, 50, 50);
        int removeLen;

        if( msg.left(1) == ">")
        {
            removeLen = 1;
            col = QColor(80, 80, 80);
        }
        else
        if( msg.left(7) == "Warning")
        {
            removeLen = 8;
            col = QColor(180, 120, 80);
        }
        else
        if( msg.left(5) == "Error")
        {
            removeLen = 6;
            col = QColor(200, 50, 50);
        }

        edit->setTextColor(col);


        msg = msg.right(msg.length()-removeLen);

        edit->append(QTime::currentTime().toString("[HH:mm:ss]").append(msg));
    }
};

static Notifier gNotifier;


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    mLogin(this),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    Common::getObject().setNotifier(&gNotifier);

    mStatusEdit = new QLineEdit;
    mStatusEdit->setReadOnly(true);
    mStatusEdit->setFocusPolicy(Qt::NoFocus);
    mStatusEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    statusBar()->addWidget(mStatusEdit);

    mSuggests = new SuggestList;

    gpMainWindow = this;

    logout();

    if( !gpSql->openFromIniFile(Common::getSettingsPath()))
    {
        Common::printError(QString("Opening file %1").arg(Common::getSettingsPath()));
        CommonGUI::showError("При отваряне на файла с настройките!");
        close();
        return;
    }

    if( !login())
    {
        // cancel login
        exit(2);
        return;
    }

    tabConfig_init();

    tabAdmin_init();

    tabManager_init();

    tabChat_init();

    bool isMinus = false;
    long double sum = 0.0;
    long double div = 1.0;
    quint64 i;
    for( i = 0; i < 1000000000; i ++)
    {
        sum += (isMinus ? -4/div : 4/div);
        div += 2.0;
        isMinus = !isMinus;
    }

    QString rs = QString("Pi for %1 = %2").arg(i).arg(sum, 1, 'g', 12);
    Common::printInfo(rs);

    // ui->groupTask->setEnabled(false);
}


MainWindow::~MainWindow()
{
    statusBar()->removeWidget(mStatusEdit);
    tabManager_finish();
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
        case uManager: tab = ui->tabManager; title = "Мениджър";  break;
        case uVisitor: break;
        case uSuper:
            ui->tabMain->insertTab(0, ui->tabAdmin, "Админ");
            ui->tabMain->insertTab(1, ui->tabConfig, "Конфиг");
            ui->tabMain->insertTab(2, ui->tabManager, "Мениджър");
            ui->tabMain->insertTab(3, ui->tabChat, "Съобщения");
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
    if( !mDlgPrint.ask(ui->dateFilterFrom->date()))
        return;

    QPrinter printer(QPrinter::HighResolution);
    printer.setPaperSize(QPrinter::A4);
    printer.setOrientation(QPrinter::Portrait);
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
    QList<MachineCheckResult> machines = mDlgPrint.getMachines();
    if( machines.count() < 1)
    {
        return false;
    }

    QDate date = ui->dateFilterFrom->date();

    QString tableHeaderString = "Клиент|Асортимент|Материал|Тираж|Предх.|Посл.|Експед.";
    QStringList tableHeaderStrings = tableHeaderString.split('|');
    int colsCount = tableHeaderStrings.count();

    QString tableColsString = "n_client|note|n_material|quantity|n_prev|n_next|dt_exped";
    QStringList tableColNames = tableColsString.split('|');


    QTextTableFormat tableFormat;
    tableFormat.setCellPadding(2);
    tableFormat.setHeaderRowCount(1);
    tableFormat.setBorderStyle(QTextFrameFormat::BorderStyle_Solid);
    tableFormat.setBorder(5);
    tableFormat.setCellSpacing(0);
    tableFormat.setAlignment(Qt::AlignLeft | Qt::AlignVCenter);


    QTextBrowser* tb = new QTextBrowser(this);
    QTextCursor cursor = tb->textCursor();
    cursor.movePosition(QTextCursor::Start);

    // formats
    QTextCharFormat titleFormat = Common::setQTextCharFormat(14, true, false, false, "Times New Roman");
    QTextCharFormat titleFormat2 = Common::setQTextCharFormat(12, false, false, false, "Times New Roman");
    QTextCharFormat dateFormat = Common::setQTextCharFormat(14, false, true, false, "Times New Roman");
    QTextCharFormat cellFormat = Common::setQTextCharFormat(10, false, false, false, "Ariel");
    QTextCharFormat cellFormatBold = Common::setQTextCharFormat(10, true, false, false, "Ariel");
    QTextCharFormat machineFormat = Common::setQTextCharFormat(16, true, false, false, "Ariel");
    QTextCharFormat authorFormat = Common::setQTextCharFormat(14, false, false, false, "Ariel");

    QTextBlockFormat centerAlignment;
    centerAlignment.setAlignment(Qt::AlignHCenter);

    QTextBlockFormat leftAlignment;
    leftAlignment.setAlignment(Qt::AlignLeft);


    // print header
/*
    QTextFrameFormat titleFrameFormat;
    titleFrameFormat.setBorder(4);
    QFontMetrics fm(titleFormat.font());
    QString titleString = QString("\"ЮРИЙ ГАГАРИН\" АД               ФК:%1").arg(mDlgPrint.getFK());
    QRect titleRect = fm.boundingRect(titleString);
    titleFrameFormat.setHeight(titleRect.height());
    titleFrameFormat.setWidth(titleRect.width());
    QTextFrame* titleFrame = cursor.insertFrame(titleFrameFormat);
    QTextCursor titleCursor = titleFrame->firstCursorPosition();
    titleCursor.setCharFormat(titleFormat);
    titleCursor.insertText(titleString);
    QTextBlockFormat titleBlockFormat = cursor.blockFormat();
    titleBlockFormat.setAlignment(Qt::AlignCenter);
    cursor.setBlockFormat(titleBlockFormat);
    titleFrame->document()->print(printer);
*/


    // print header
    cursor.insertBlock();
    QTextBlockFormat titleBlockFormat = cursor.blockFormat();
    titleBlockFormat.setAlignment(Qt::AlignCenter);
    cursor.setBlockFormat(titleBlockFormat);
    cursor.setCharFormat(titleFormat);
    QString titleString = QString("\"ЮРИЙ ГАГАРИН\" АД               ФК:%1\n\n").arg(mDlgPrint.getFK());
    cursor.insertText(titleString);

    // print second header
    cursor.setCharFormat(titleFormat2);
    cursor.insertText(mDlgPrint.getHeader().append("\n"));


    // print date
    cursor.insertBlock();
    QString dateStr = date.toString("dd.MM.yyyy");
    cursor.setCharFormat(dateFormat);
    cursor.insertText(QString("Дата: %1\n").arg(dateStr));
    cursor.setCharFormat(titleFormat);


    bool isFirstMachine = true;
    int machinesScheduleCount = 0;
    foreach(MachineCheckResult cr, machines)
    {

        SqlResult r = gpSql->queryFast(
            "SELECT t.id, c.name AS n_client, t.note, m.name AS n_material, t.quantity, opp.name AS n_prev, opn.name AS n_next, t.dt_exped "
            "FROM task as t "
            "LEFT JOIN client as c ON t.id_client = c.id "
            "LEFT JOIN material as m ON t.id_material = m.id "
            "LEFT JOIN operation as opp ON t.op_prev = opp.id "
            "LEFT JOIN operation as opn ON t.op_next = opn.id "
            "WHERE (t.status=1 OR t.status=2 OR t.status=3) AND t.id_machine = ? AND date(t.dt) = ?",
            Sql::ARGS2(cr.machineId, date) );

        if( r.isError() )
        {
            CommonGUI::showError("При връзка с базата данни. Моля, опитайте отново или потърсете помощ от администратора");
            return false;
        }


        int rowsCount = r.rowsCount();
        if( rowsCount < 1)
            continue;

        machinesScheduleCount ++;

        // print machine
        cursor.insertBlock();
        cursor.setBlockFormat(leftAlignment);
        cursor.setCharFormat(machineFormat);
        cursor.insertText(QString("%1").arg(cr.mName) );

        QTextTable* table = cursor.insertTable(rowsCount + (int)isFirstMachine, colsCount,  tableFormat);


        if( isFirstMachine )
        {
            // print header
            int idx = 0;
            foreach( QString headerStr, tableHeaderStrings)
            {
                QTextTableCell cell = table->cellAt(0, idx);
                cell.setFormat(cellFormatBold);
                cell.firstCursorPosition().setBlockFormat(centerAlignment);
                cell.firstCursorPosition().insertText(headerStr);
                idx ++;
            }
        }


        // print table
        for( int row = 0; row < rowsCount; row ++)
        {
            for( int col = 0; col < colsCount; col ++)
            {
                QTextTableCell cell = table->cellAt(row+(int)isFirstMachine, col);
                cell.firstCursorPosition().setBlockFormat(centerAlignment);
                QString colName = tableColNames.at(col);
                if( colName == "quantity")
                    cell.setFormat(cellFormatBold);
                else
                    cell.setFormat(cellFormat);

                if( colName == "dt_exped")
                    cell.firstCursorPosition().insertText(r.byName(colName).toDate().toString(DATE_TABLEWIDGET_FORMAT));
                else
                    cell.firstCursorPosition().insertText(r.byName(colName).toString());
            }

            r.next();
        }

        table->document()->print(printer);

        cursor.movePosition(QTextCursor::End);

        isFirstMachine = false;
    }

    // print author
    QTextBlockFormat authorBlockFormat = cursor.blockFormat();
    authorBlockFormat.setAlignment(Qt::AlignRight);
    cursor.setBlockFormat(authorBlockFormat);
    cursor.setCharFormat(authorFormat);
    cursor.insertText(QString("\n\n%1").arg(mDlgPrint.getAuthor()));

    tb->document()->print(printer);

    delete tb;

    if( machinesScheduleCount  < 0)
        return false;

    return true;
}

void MainWindow::on_tabMain_currentChanged(int )
{
    if(!mLogin.isLogged())
        return;

    QWidget* widget = ui->tabMain->currentWidget();
    if( widget == ui->tabConfig )
    {
        CommonGUI::tableAdjustColumns(ui->tableTasks);
        fillConfigTables();
    }
}



void MainWindow::on_btnChatName_clicked()
{
    if( ui->listChatWorkers->currentItem() )
        ui->editChatMsg->insertPlainText(ui->listChatWorkers->currentItem()->data(Qt::UserRole+2).toString());
}
