#ifndef SQLTOOLS_H
#define SQLTOOLS_H

#include <QString>
#include "globals.h"

class QTableWidget;

class SqlTools
{
    Sql& mSql;
public:
    SqlTools(Sql &sql);
    ~SqlTools();

//    bool log(Event e, int id_extra = 0, QString desc = "");
//    int production(bool isSummary, int circulation, float waste_in, float waste_out, float waste_recycled, float control = 0, float quantity_in = 0, float quantity_out = 0, int ctrlMessage = 0);
    static int tableFill(QTableWidget* table, QString qString, QVariantList args, int dataValuesCount, bool isFormat = false);

};

#endif // SQLTOOLS_H
