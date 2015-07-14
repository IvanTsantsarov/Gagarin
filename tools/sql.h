#ifndef SQL_H
#define SQL_H

#include <QtSql/QSql>
#include <QtSql/QSqlRecord>
#include <QtSql/QSqlError>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlResult>

#define SQL_DRIVER "QPSQL"
#define SQL_CONNECTION_NAME "herti"

class SqlResult
{
    QSqlQuery mQuery;

    friend class Sql;

public:
    QVariant byName(QString name, int row = -1)
    {
        if( row >= 0)
            mQuery.seek(row, false);
        else
        if( rowsCount() == 1 )
            mQuery.seek(0, false);


        return mQuery.value(name);
    }

    QVariant byIndex(int col = 0, int row = -1)
    {
        if( row >= 0)
            mQuery.seek(row, false);
        else
        if( rowsCount() == 1 )
            mQuery.seek(0, false);
        return mQuery.value(col);
    }

    int rowsCount()
    {
        return mQuery.size();
    }

    bool isError()
    {
        return  mQuery.lastError().type() != QSqlError::NoError;
    }

    QString errorString()
    {
        return  mQuery.lastError().text();
    }


    inline QSqlQuery& getQuery() { return mQuery; }
    QSqlRecord getRecord(){ return mQuery.record(); }
    bool next(){ return mQuery.next();}
    bool first(){ return mQuery.first();}
};


class Sql
{
//    friend class Dialog_Main;

//    int mSID_JUDGE;
//    int mSID_COURT;
//    int mCOURT_CODE;
//    QString mEGN;


protected:

    QSqlError mError;
    QSqlDatabase mDB;

    static bool checkError(QString text, QSqlQuery q);
    QSqlQuery queryPrepare(QString command );
    bool queryExec(QSqlQuery& q, bool isReturnValues = true);

public:

    Sql();
    ~Sql();
    bool open(QString strUser, QString strPass, QString strHost, int portNum, QString strNameDB);
    bool openFromIniFile(QString iniFilePath);
    void close();
    bool isOpened();
    void printAllDrivers();

    bool execString(QString text);
    bool execFile(QString path);

    static bool isOK(const QSqlQuery &q);
    static bool isError(const QSqlQuery& q);

    QSqlQuery query(const QString cmd, const QVariantList args = QVariantList(), bool isReturnValues = true);
    SqlResult queryFast(const QString cmd, const QVariantList args = QVariantList(), bool isReturnValues = true);
    bool transactionStart(QString title = QString());
    bool transactionCommit(QString title = QString());
    bool transactionRollback(QString title = QString());

    bool insertIDifNotExists(const QString tableName, int id, QStringList colums, QVariantList values );
    int insertIfNotExists(const QString tableName, const QString columnName, const QString columnValue, const QStringList names = QStringList() , const QVariantList values = QVariantList() , bool *isInserted = NULL);

    QStringList getColumnStrings(const QString tableName, const QString columnName);

    static QVariantList ARGS1( QVariant a1 );
    static QVariantList ARGS2( QVariant a1 ,QVariant a2);
    static QVariantList ARGS3( QVariant a1 ,QVariant a2, QVariant a3);
    static QVariantList ARGS4( QVariant a1 ,QVariant a2, QVariant a3, QVariant a4);
    static QVariantList ARGS5( QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5 );
    static QVariantList ARGS6( QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6 );
    static QVariantList ARGS7( QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7 );
    static QVariantList ARGS8( QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7, QVariant a8 );
    static QVariantList ARGS9( QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7, QVariant a8, QVariant a9);
    static QVariantList ARGS10(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7, QVariant a8, QVariant a9, QVariant a10);
    static QVariantList ARGS11(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7, QVariant a8, QVariant a9, QVariant a10, QVariant a11);
    static QVariantList ARGS12(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7, QVariant a8, QVariant a9, QVariant a10, QVariant a11, QVariant a12);
    static QVariantList ARGS13(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7, QVariant a8, QVariant a9, QVariant a10, QVariant a11, QVariant a12, QVariant a13);
    static QVariantList ARGS14(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7, QVariant a8, QVariant a9, QVariant a10, QVariant a11, QVariant a12, QVariant a13, QVariant a14);

};

#endif // SQL_H
