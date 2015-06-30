#include <QSettings>
#include <QCheckBox>


#include "dialogprint.h"
#include "ui_dialogprint.h"
#include "tools/sql.h"
#include "tools/commongui.h"
#include "mainwindow.h"

#define DIALOGPRINT_SETTINGS "dlgprint.ini"

void DialogPrint::clearChecks()
{
    foreach( MachineCheck mc, mChecks)
        delete mc.mBox;

    mChecks.clear();
}

DialogPrint::DialogPrint(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogPrint)
{
    ui->setupUi(this);
    mIsPrint = false;
}

DialogPrint::~DialogPrint()
{
    delete ui;
}

QList<MachineCheckResult> DialogPrint::getMachines()
{
    QList<MachineCheckResult> machines;

    foreach( MachineCheck mc, mChecks)
    {
        if( mc.mBox->isChecked())
        {
            MachineCheckResult mcr;
            mcr.machineId = mc.machineId;
            mcr.mName = mc.mBox->text();
            machines.append(mcr);
        }
    }

    return machines;
}

bool DialogPrint::ask(QDate date)
{
    mIsPrint = false;

    QSettings s(DIALOGPRINT_SETTINGS, QSettings::IniFormat);
    ui->editHeader->setText(s.value("schedule/header").toString());
    ui->editFK->setText(s.value("schedule/fk").toString());
    ui->editVersion->setText(s.value("schedule/version").toString());
    ui->editAuthor->setText(s.value("schedule/author").toString());

    clearChecks();

    // select only machines that have tasks for specified date
    SqlResult r = gpSql->queryFast("SELECT m.id, m.name FROM machine AS m "
                                   "LEFT JOIN task AS t ON t.id_machine = m.id "
                                   "WHERE date(t.dt) = ? "
                                   "GROUP BY m.id", Sql::ARGS1(date));

    if( r.isError())
    {
        CommonGUI::showError("Няма връзка с базата данни! Моля опитайте отново или потърсете помощ от администратора");
        return false;
    }

    r.first();

    do
    {
        MachineCheck mc;
        mc.mBox = new QCheckBox(this);
        mc.mBox->setChecked(true);
        ui->layoutChecks->addWidget(mc.mBox);
        mc.machineId = r.byName("id", -1).toInt();
        mc.mBox->setText(r.byName("name", -1).toString());
        mChecks.append(mc);
    }while(r.next());

    exec();
    return mIsPrint;
}

void DialogPrint::on_btnCancel_clicked()
{
    close();
}

void DialogPrint::on_btnPrint_clicked()
{
    if(getMachines().count() < 1)
    {
        CommonGUI::showError("Няма селектирана машина");
        return;
    }

    mHeader = ui->editHeader->text();
    mFK = ui->editFK->text();
    mVersion = ui->editVersion->text();
    mAuthor = ui->editAuthor->text();
    mIsPrint =true;

    QSettings s(DIALOGPRINT_SETTINGS, QSettings::IniFormat);
    s.setValue("schedule/header", mHeader);
    s.setValue("schedule/fk", mFK);
    s.setValue("schedule/version", mVersion);
    s.setValue("schedule/author", mAuthor );

    close();
}
