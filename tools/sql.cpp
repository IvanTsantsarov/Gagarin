#include <QStringList>
#include <QStringList>

#include <QDateTime>
#include <QFileInfo>
#include <QPluginLoader>
#include <QSettings>

#ifdef __linux__
    #include <dlfcn.h>
#endif


#include "sql.h"
#include "common.h"

#define SQL_ARG_PREFIX "__arg"

// show colums
//SELECT column_name FROM information_schema.columns WHERE table_name='client';

Sql::Sql()
{
}

void Sql::close()
{
    if( mDB.isOpen())
        mDB.close();
    mDB = QSqlDatabase();
    mDB.removeDatabase(SQL_CONNECTION_NAME);
}


Sql::~Sql()
{
    close();
}

bool Sql::checkError(QString text, QSqlQuery q)
{
    if( q.lastError().type() == QSqlError::NoError )
    {
        Common::printInfo( QString("Query \"%1\" is OK").arg(text) );
        return true;
    }

    Common::printError( QString("Query: %1%2").arg(text).arg(q.lastError().text()) );
    return false;
}

void Sql::printAllDrivers()
{
    QStringList drivers = QSqlDatabase::drivers();
    Common::printInfo("Available SQL DB drivers:");
    for( QStringList::const_iterator it = drivers.constBegin(); it != drivers.end(); it++ )
        Common::printInfo(*it);
}

bool Sql::openFromIniFile(QString iniFilePath)
{
    QFileInfo fi(iniFilePath);
    if( !fi.exists() )
    {
        Common::printError( QString("Sql::openFromIniFile(): Init file not exists: %1").arg(iniFilePath) );
        return false;
    }

    if( !fi.isReadable() )
    {
        Common::printError( QString("Sql::openFromIniFile(): Init file not readable: %1").arg(iniFilePath) );
        return false;
    }

    QSettings settings(iniFilePath, QSettings::IniFormat);
    QString host = settings.value("database/host").toString();
    QString db_name = settings.value("database/name").toString();
    int port = settings.value("database/port").toInt();
    QString user = settings.value("database/user").toString();
    QString pass = settings.value("database/pass").toString();

    return open(user, pass, host, port, db_name);
}

bool Sql::open(QString strUser, QString strPass, QString strHost, int portNum, QString strNameDB)
{
/*
    // Plugin test, when "Driver not loaded" appeared
#ifdef QT_DEBUG
    const char pluginPath[] = "/home/msd1/Qt5.4.1/5.4/gcc_64/plugins/sqldrivers/libqsqlpsql.so";

    QPluginLoader pluginLoader(pluginPath);
    if( !pluginLoader.load() )
    {
        Common::printInfo( QString("Ploading plugin:%1").arg(pluginLoader.errorString()) );

#ifdef __linux__
        void* pluginPtr = dlopen(pluginPath, RTLD_NOW);
        if(  pluginPtr == NULL )
        {
            Common::printInfo( QString("dlerror is:%1").arg(QString::fromLatin1(dlerror())) );
        }else
        {
            //dlclose(pluginPtr);
        }
#endif
    }
#endif // QT_DEBUG
*/

    Common::printInfo("Initializing DB...");

    if (QSqlDatabase::drivers().isEmpty())
    {
        Common::printError(QString("No database drivers found. Please check the documentation how to build the  Qt SQL plugins."));
        return false;
    }

    printAllDrivers();
    Common::printInfo("----------------");

    if(mDB.isOpen())
    {
        close();
    }

    Common::printInfo(QString("Using SQL driver \"%1\" and DB name \"%2\"").arg(SQL_DRIVER).arg(strNameDB));
    mDB = QSqlDatabase::addDatabase(SQL_DRIVER, SQL_CONNECTION_NAME);
    mDB.setDatabaseName(strNameDB);
    mDB.setHostName(strHost);
    mDB.setPort(portNum);


    QString pass_show = strPass;
    pass_show.fill('*', strPass.length());
    Common::printInfo( QString("User:%1,Pass:%2").arg(strUser).arg(pass_show));
    Common::printInfo(QString("Connecting Data base server at %1, port %2...").arg(strHost).arg(portNum));

    if (!mDB.open(strUser, strPass))
    {
        Common::printInfo("Failed!");
        mError = mDB.lastError();
        Common::printError(mError.text());
        mDB = QSqlDatabase();
        QSqlDatabase::removeDatabase(SQL_CONNECTION_NAME);
        return false;
    }

    Common::printInfo("Connected!");

    return true;
}

bool Sql::isOpened()
{
    return mDB.isOpen();
}


bool Sql::execString(QString text)
{
    QSqlQuery q(mDB);
    text = text.simplified();
    QStringList ls = text.split(';');
    bool result = true;
    for(QStringList::iterator sli = ls.begin(); sli != ls.end(); ++sli)
    {
        QString script = *sli;
        if( script.isEmpty())
            continue;
        if( !q.exec(script))
        {
            checkError(QString("Sql::execFile():QSqlQuery::exec(): %1: \n").arg(script), q);
            result = false;
        }
    }

    return result;
}

bool Sql::execFile(QString path)
{
    //QTextStream stream( &file );
    QString text = Common::fileReadAll(path);

    if( !execString(text))
    {
        Common::printError(QString("Sql::execFile():: %1: \n").arg(path));
        return false;
    }

    return true;
}


QSqlQuery Sql::queryPrepare(QString command)
{
    QSqlQuery q(mDB);
    if( !q.prepare(command))
        Sql::checkError("QSqlQuery::queryPrepare();", q);

    return q;
}

bool Sql::queryExec(QSqlQuery& q, bool isReturnValues)
{
    bool result = q.exec();
    if( !result )
        Sql::checkError("Sql::queryExec()", q);
    else
    {
        if( isReturnValues)
            q.first();
    }

    return result;
}

bool Sql::isOK(const QSqlQuery& q)
{
    bool isValid = q.isValid();
    QSqlError::ErrorType type = q.lastError().type();
    return  isValid && (type == QSqlError::NoError);
}

bool Sql::isError(const QSqlQuery& q)
{
    return  q.lastError().type() != QSqlError::NoError;
}


QSqlQuery Sql::query(const QString cmd, const QVariantList args, bool isReturnValues)
{
    QSqlQuery q(mDB);
    QString newCmd = cmd;

    int marksCount = cmd.count('?');
    if( marksCount > args.size() )
    {
        Sql::checkError("Sql::query(): not enought arguments in the list!", q);
        return q;
    }else
    if( marksCount < args.size() )
    {
        Sql::checkError("Sql::query(): too many arguments in the list!", q);
        return q;
    }


    // prevent attack by argument preffix
    newCmd.replace(SQL_ARG_PREFIX, "");

    // place all arguments in string
    QStringList argNames;
    int index = 0;
    for( QVariantList::const_iterator it = args.begin(); it != args.end(); ++it )
    {
        QString argName = QString(":%1%2").arg(SQL_ARG_PREFIX).arg(index++);
        newCmd = newCmd.replace(newCmd.indexOf('?'), 1, argName );
        argNames.append(argName);
    }

    if( !q.prepare(newCmd))
    {
        Sql::checkError("Sql::query(): QSqlQuery::queryPrepare();", q);
        return q;
    }

    index = 0;
    QStringList::iterator itNames = argNames.begin();
    for( QVariantList::const_iterator it = args.begin(); it != args.end(); ++it )
    {
        QVariant arg = *it;
        switch(arg.type())
        {
        case QVariant::String:
            q.bindValue(*itNames, arg.toString().trimmed());
            break;
        default:
            q.bindValue(*itNames, arg);
        }

        ++itNames;
    }

    queryExec(q, isReturnValues);

    return q;
}

SqlResult Sql::queryFast(const QString cmd, const QVariantList args, bool isReturnValues)
{
    SqlResult r;
    r.mQuery = query(cmd, args, isReturnValues);
    return r;
}

bool Sql::transactionStart(QString title)
{
    QSqlQuery q(mDB);
    bool result = q.exec("START TRANSACTION");
    if( !result )
        Sql::checkError(QString("Sql::transactionStart():%1").arg(title), q);
//    else
//        Common::printInfo( QString("Transaction START:%1").arg(title) );

    return result;
}

bool Sql::transactionCommit(QString title)
{
    QSqlQuery q(mDB);
    bool result = q.exec("COMMIT");
    if( !result )
        Sql::checkError(QString("Sql::transactionCommit():%1").arg(title), q);
//    else
//        Common::printInfo( QString("Transaction COMMIT:%1").arg(title) );
    return result;
}

bool Sql::transactionRollback(QString title)
{
    QSqlQuery q(mDB);
    bool result = q.exec("ROLLBACK");
    if( !result )
        Sql::checkError(QString("Sql::transactionRollback():%1").arg(title), q);
    else
        Common::printInfo( QString("Transaction ROLLBACK:%1").arg(title) );

    return result;
}

QVariantList Sql::ARGS1( QVariant a1 )
{
    QVariantList vl;
    vl.append(a1);
    return vl;
}

QVariantList Sql::ARGS2(QVariant a1, QVariant a2)
{
    QVariantList vl;
    vl.append(a1); vl.append(a2);
    return vl;
}

QVariantList Sql::ARGS3(QVariant a1, QVariant a2, QVariant a3)
{
    QVariantList vl;
    vl.append(a1); vl.append(a2);vl.append(a3);
    return vl;
}

QVariantList Sql::ARGS4(QVariant a1, QVariant a2, QVariant a3, QVariant a4)
{
    QVariantList vl;
    vl.append(a1); vl.append(a2);vl.append(a3);vl.append(a4);
    return vl;
}

QVariantList Sql::ARGS5(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5)
{
    QVariantList vl;
    vl.append(a1); vl.append(a2);vl.append(a3);vl.append(a4);vl.append(a5);
    return vl;
}

QVariantList Sql::ARGS6(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6)
{
    QVariantList vl;
    vl.append(a1); vl.append(a2);vl.append(a3);vl.append(a4);vl.append(a5);vl.append(a6);
    return vl;
}

QVariantList Sql::ARGS7(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7)
{
    QVariantList vl;
    vl.append(a1); vl.append(a2);vl.append(a3);vl.append(a4);vl.append(a5);vl.append(a6);vl.append(a7);
    return vl;
}

QVariantList Sql::ARGS8(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7, QVariant a8)
{
    QVariantList vl;
    vl.append(a1); vl.append(a2);vl.append(a3);vl.append(a4);vl.append(a5);vl.append(a6);vl.append(a7);vl.append(a8);
    return vl;
}

QVariantList Sql::ARGS9(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7, QVariant a8, QVariant a9)
{
    QVariantList vl;
    vl.append(a1); vl.append(a2);vl.append(a3);vl.append(a4);vl.append(a5);vl.append(a6);vl.append(a7);vl.append(a8);vl.append(a9);
    return vl;
}

QVariantList Sql::ARGS10(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7, QVariant a8, QVariant a9, QVariant a10)
{
    QVariantList vl;
    vl.append(a1); vl.append(a2);vl.append(a3);vl.append(a4);vl.append(a5);vl.append(a6);vl.append(a7);vl.append(a8);vl.append(a9);vl.append(a10);
    return vl;
}

QVariantList Sql::ARGS11(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7, QVariant a8, QVariant a9, QVariant a10, QVariant a11)
{
    QVariantList vl;
    vl.append(a1); vl.append(a2);vl.append(a3);vl.append(a4);vl.append(a5);vl.append(a6);vl.append(a7);vl.append(a8);vl.append(a9);vl.append(a10);vl.append(a11);
    return vl;
}

QVariantList Sql::ARGS12(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7, QVariant a8, QVariant a9, QVariant a10, QVariant a11, QVariant a12)
{
    QVariantList vl;
    vl.append(a1); vl.append(a2);vl.append(a3);vl.append(a4);vl.append(a5);vl.append(a6);vl.append(a7);vl.append(a8);vl.append(a9);vl.append(a10);vl.append(a11);vl.append(a12);
    return vl;
}

QVariantList Sql::ARGS13(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7, QVariant a8, QVariant a9, QVariant a10, QVariant a11, QVariant a12, QVariant a13)
{
    QVariantList vl;
    vl.append(a1); vl.append(a2);vl.append(a3);vl.append(a4);vl.append(a5);vl.append(a6);vl.append(a7);vl.append(a8);vl.append(a9);vl.append(a10);vl.append(a11);vl.append(a12);vl.append(a13);
    return vl;
}

QVariantList Sql::ARGS14(QVariant a1, QVariant a2, QVariant a3, QVariant a4, QVariant a5, QVariant a6, QVariant a7, QVariant a8, QVariant a9, QVariant a10, QVariant a11, QVariant a12, QVariant a13, QVariant a14)
{
    QVariantList vl;
    vl.append(a1); vl.append(a2);vl.append(a3);vl.append(a4);vl.append(a5);vl.append(a6);vl.append(a7);vl.append(a8);vl.append(a9);vl.append(a10);vl.append(a11);vl.append(a12);vl.append(a13);vl.append(a14);
    return vl;
}



bool Sql::insertIDifNotExists(const QString tableName, int id, QStringList colums, QVariantList values )
{
    QString columsStr;

    foreach (QString col, colums)
    {
       columsStr.append( QString("%1,").arg(col));
    }
    columsStr.replace( columsStr.lastIndexOf(','), 1, QString());

    QString valuesStr;
    foreach (QVariant val, values)
    {
        valuesStr.append(QString("'%1',").arg(val.toString()));
    }
    valuesStr.replace( valuesStr.lastIndexOf(','), 1, QString());

    QString cmd = QString( "INSERT INTO %1(id, %2) SELECT %3, %4 WHERE NOT EXISTS ( SELECT id FROM %1 WHERE id = %3)" )
            .arg(tableName)
            .arg(columsStr)
            .arg(id)
            .arg(valuesStr);

    QSqlQuery q(mDB);

    if( !q.prepare(cmd))
    {
        Sql::checkError("Sql::insertIfNotExists(): QSqlQuery::prepare();", q);
        return false;
    }

    return queryExec(q, false);
}

// Inserts values into tables only when value (columnValue) from specified column (columnName) does not exist in table
// and returs id of the row. Table must have 'id' named column
int Sql::insertIfNotExists(const QString tableName, const QString columnName, const QString columnValue, const QStringList names, const QVariantList values, bool* isInserted )
{
    QString cmd;

    if( names.count() > 0 )
    {

        QString namesStr;
        foreach (QString col, names)
        {
           namesStr.append( QString("%1,").arg(col));
        }
        namesStr.replace( namesStr.lastIndexOf(','), 1, QString());

        QString valuesStr;
        foreach (QVariant val, values)
        {
            valuesStr.append(QString("'%1',").arg(val.toString()));
        }
        valuesStr.replace( valuesStr.lastIndexOf(','), 1, QString());

        cmd = QString( "INSERT INTO %1(\"%2\", %3) SELECT '%5', %3 WHERE NOT EXISTS ( SELECT \"%2\" FROM %1 WHERE \"%2\" = '%5'') RETURNING id" )
                .arg(tableName)
                .arg(columnName)
                .arg(namesStr)
                .arg(valuesStr)
                .arg(columnValue);
    }else
    {
        cmd = QString( "INSERT INTO %1(\"%2\") SELECT '%3' WHERE NOT EXISTS ( SELECT \"%2\" FROM %1 WHERE \"%2\" = '%3') RETURNING id" )
                .arg(tableName)
                .arg(columnName)
                .arg(columnValue);
    }



    SqlResult r = queryFast(cmd);

    if( r.isError())
        return -1;

    int id = r.byIndex(0).toInt();

    if( !id )
    {
        if( isInserted)
            *isInserted = false;

        SqlResult r2 = queryFast( QString("SELECT id FROM %1 WHERE \"%2\" = '%3' ").arg(tableName).arg(columnName).arg(columnValue) );

        if( r2.isError())
            return -1;

        id = r2.byIndex(0).toInt();
    }else
    {
        if( isInserted)
            *isInserted = true;
    }

    return id;
}


QStringList Sql::getColumnStrings(const QString tableName, const QString columnName)
{
    QString cmd = QString("SELECT %1 FROM %2").arg(columnName).arg(tableName);

    QSqlQuery q(mDB);

    if( !q.prepare(cmd))
    {
        Sql::checkError("Sql::getColumnStrings(): QSqlQuery::prepare();", q);
        return QStringList();
    }

    if( !queryExec(q, false))
    {
        Sql::checkError("Sql::getColumnStrings(): QSqlQuery::prepare();", q);
        return QStringList();
    }

    if( q.size() < 1)
        return QStringList();

    QStringList result;
    do
    {
        result.append(q.value(0).toString());
    }while(q.next());

    return result;
}
