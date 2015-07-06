#include "mainwindow.h"
#include <QApplication>


#include "tools/sql.h"


Sql* gpSql = NULL;

int main(int argc, char *argv[])
{
    Sql gSql;
    gpSql = &gSql;

    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    return a.exec();
}
