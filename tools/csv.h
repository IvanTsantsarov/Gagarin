#ifndef CSV_H
#define CSV_H

#include <QStringList>
#include <QVariant>

#define CSV_DELIMETERS_COUNT 3
extern QString gCSVDelimeters[CSV_DELIMETERS_COUNT];
extern QString CSV_DELIMETER_IMPORT;
extern QString CSV_DELIMETER_EXPORT;

#define CSV_ENCODING

class QTableWidget;

class Csv
{
    QStringList mHeader;
    QList<QStringList> mValues;
    QStringList mFilePaths;

    int mColsCount;
    int mImportCol, mImportRow;
    QStringList mImportRowValues;

public:
    Csv();
    ~Csv();
    static void readSettings();

    // get parameters
    int colsCount();
    int rowsCount();
    QString header(int col);
    QVariant value(int row, int col);
    QString filePath(int row);

    // create new
    void init(int cols);
    void appendValue(QVariant value = QVariant());

    // read/write from file
    bool read(QString path, const char *codecName = "cp1251", bool append = false, int expectedColumns = -1);
    bool write(QString path, bool isWriteHeader = true, const char *codecName = "cp1251");

    // read/write from table widget
    bool read(QTableWidget* table);
    bool write(QTableWidget* table, bool isOverwriteHeaders = false, bool isEditable = false);
};

#endif // CSV_H
