#include "mainwindow.h"
#include <QApplication>


#include "tools/sql.h"

Sql gSql;
Sql* gpSql = &gSql;

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    return a.exec();
}
