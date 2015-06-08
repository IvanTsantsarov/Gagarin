#include "csv.h"
#include "common.h"
#include "globals.h"

#include <QFile>
#include <QSettings>
#include <QTextCodec>
#include <QRegularExpression>
#include <QTableWidget>

QString gCSVDelimeters[CSV_DELIMETERS_COUNT] = { "|", ";", "," };
QString CSV_DELIMETER_IMPORT, CSV_DELIMETER_EXPORT;

void Csv::readSettings()
{
    QSettings settings(INI_FILE_PATH, QSettings::IniFormat);
    int index;

    index = settings.value("warehouse_import/delimeter_index").toInt();
    if( index < 0 || index > CSV_DELIMETERS_COUNT )
        index = 0;
    CSV_DELIMETER_IMPORT = gCSVDelimeters[index];

    if( index < 0 || index > CSV_DELIMETERS_COUNT )
        index = 0;
    index = settings.value("warehouse_export/delimeter_index").toInt();
    CSV_DELIMETER_EXPORT = gCSVDelimeters[index];
}

Csv::Csv()
{
    mColsCount = 0;
}

Csv::~Csv()
{

}

int Csv::colsCount()
{
    return mColsCount;
}

int Csv::rowsCount()
{
    return mValues.size();
}

QString Csv::header(int col)
{
    return mHeader.at(col);
}


QVariant Csv::value(int row, int col)
{
    if( mValues.count() <= row )
        return QVariant();

    if( mValues.at(row).count() <= col )
        return QVariant();

    return QVariant( mValues.at(row).at(col) );
}

QString Csv::filePath(int row)
{
    if( mFilePaths.count() <= row )
        return "";

    return mFilePaths[row];
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Create
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void Csv::init(int cols)
{
    mColsCount = cols;
    mImportCol = 0;
    mImportRow = 0;
    mHeader.clear();
    mValues.clear();
    mFilePaths.clear();
    mImportRowValues.clear();
}

void Csv::appendValue(QVariant value)
{
    mImportRowValues.append(value.toString());
    mImportCol ++;

    if( mImportCol >= mColsCount )
    {
        mValues.append(mImportRowValues);
        mImportRowValues.clear();
        mImportCol = 0;
        mImportRow ++;
    }
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// File
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool Csv::read(QString path, const char* codecName, bool append, int expectedColumns)
{
    QTextCodec *codec = QTextCodec::codecForName(codecName);
    if(codec == 0)
    {
        Common::printError( QString("Csv::read():Undefined codec %1").arg(codecName) );
        return false;
    }

    QFile f(path);
    if( !f.open(QIODevice::ReadOnly))
    {
        Common::printError( QString("Csv::read():Cannot read file:%1").arg(path) );
        return false;
    }

    mColsCount = 0;
    mHeader.clear();
    if(!append) {
        mValues.clear();
        mFilePaths.clear();
    }

    QByteArray ba = f.readAll();

    QString s = codec->toUnicode(ba).replace('\r', "");
    QStringList rows = s.split('\n');

    if( rows.size() < 2 )
    {
        Common::printError("Csv::parse(): Rows count < 2");
        return false;
    }

    mHeader = rows.at(0).split(CSV_DELIMETER_IMPORT);
    mColsCount = mHeader.size();
    if( mColsCount < 1 || mColsCount < expectedColumns )
    {
        Common::printError("Csv::parse(): mColsCount < expectedColumns");
        return false;
    }


    for( int row = 1; row < rows.size(); row ++ )
    {
        mFilePaths << path;
        QStringList rowStrings = rows.at(row).split(CSV_DELIMETER_IMPORT);
        if( rowStrings.size() == mColsCount)
            mValues.append( rowStrings );

        else
        {
            Common::printWarning(QString("Csv::parse(): Row %1 mismach columns count %2 (%3)").arg(row).arg(rowStrings.size()).arg(mColsCount) );
        }
    }

    return true;
}


bool Csv::write(QString path, bool isWriteHeader, const char* codecName)
{
    QTextCodec *codec = QTextCodec::codecForName(codecName);
    if(codec == 0)
    {
        Common::printError( QString("Csv::write():Undefined codec %1").arg(codecName) );
        return false;
    }


    QFile f(path);
    if( !f.open(QIODevice::WriteOnly))
    {
        Common::printError( QString("Csv::write():Cannot create file:%1").arg(path) );
        return false;
    }

    // export header
    QString s;
    if( isWriteHeader && mHeader.count() == mColsCount )
    {
        for( int row = 0; row < mColsCount; row ++ )
        {
            s.append( mHeader[row] );
            s.append(CSV_DELIMETER_EXPORT);
        }
        s.append('\n');
    }

    // export rows
    for( int row = 0; row < mValues.count(); row ++ )
    {
        for( int col = 0; col < mColsCount; col ++ )
        {
            s.append( value(row, col).toString() );
            if( col < (mColsCount-1))
                s.append(CSV_DELIMETER_EXPORT);
        }

        s.append('\n');
    }

    QByteArray fileBuffer = codec->fromUnicode(s);
    quint64 bytesWritten = f.write(fileBuffer);
    quint64 bufferSize = fileBuffer.size();
    if( bytesWritten  != bufferSize )
    {
        Common::printError( QString("Csv::write():Written %1 of %1 bytes in file:%1").arg(bytesWritten).arg(bufferSize).arg(path) );
        return false;
    }
    f.close();

    return true;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Table
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool Csv::read(QTableWidget *table)
{
    if( !table)
        return false;

    init(table->columnCount());

    // read header
    for( int col = 0; col < mColsCount; col ++ )
    {
        QTableWidgetItem *headerItem = table->horizontalHeaderItem(col);
        if( !headerItem)
            mHeader.append("");
        else
            mHeader.append(headerItem->text());
    }

    // read values
    for( int row = 0; row < table->rowCount(); row ++ )
    {
        QStringList rowStr;
        for( int col = 0; col < mColsCount; col ++ )
        {
            QTableWidgetItem *item = table->item(row, col);
            if( !item)
                rowStr.append("");
            else
                rowStr.append(item->text());
        }

        mValues.append(rowStr);
    }

    return true;
}


bool Csv::write(QTableWidget *table, bool isOverwriteHeaders, bool isEditable)
{
    if(!table)
        return false;

    table->clear();
    if( isOverwriteHeaders)
        table->setColumnCount(0);

    for( int col = 0; col < colsCount(); col ++ )
    {
        table->insertColumn(col);
        if( isOverwriteHeaders )
        {
            QTableWidgetItem *headerItem = new QTableWidgetItem(header(col));
            table->setHorizontalHeaderItem(col, headerItem);
        }
    }

    for( int row = 0; row < rowsCount(); row ++ )
    {
        table->insertRow(row);
        for( int col = 0; col < colsCount(); col ++ )
        {
            QTableWidgetItem* item = new QTableWidgetItem( Common::formatQVariant(value(row, col)) );
            item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | (isEditable ? Qt::ItemIsEditable : Qt::NoItemFlags));
            table->setItem(row, col, item);
        }
    }


    table->resizeColumnsToContents();

    return true;
}

