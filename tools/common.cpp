#include <QDebug>
#include <QTime>
#include <QDate>
#include <QDir>
#include <QProcess>
#include <QApplication>
#include <QNetworkInterface>



#include <math.h>


#include "common.h"

#include "globals.h"

#ifdef __linux__
    #define NEW_LINE "\n"
#else
    #define NEW_LINE "\r\n"
#endif

Common g_common;

Common& Common::getObject(){ return g_common; }

QString gDateTimeFormat;
QString gTimeFormat;
QString gDateFormat;

Common::Common()
{
    mNotifier = NULL;
    m_log.setFileName(LOG_FILE);
    m_log.open(QIODevice::WriteOnly);
}

Common::~Common()
{
    m_log.close();
}


bool Common::m_isPrinting = false;

void Common::print(const QString str, bool isTimestamp)
{
    if( Common::m_isPrinting )
        return;

    Common::m_isPrinting = true;

    if( !isTimestamp )
        qDebug() << str;

    QString timeStamp = QTime::currentTime().toString("[HH:mm:ss:zzz]");
    QString dateStamp = QDate::currentDate().toString("[dd.MM.yyyy]");
    QString all = QString("%1%2%3\n").arg(dateStamp).arg(timeStamp).arg(str);

    if( isTimestamp )
        qDebug() << all;

    m_log.write(all.toLocal8Bit());
    m_log.flush();

    if( mNotifier )
        mNotifier->onPrint(str);

    Common::m_isPrinting = false;
}

void Common::printEmpty(const QString& str)
{
    g_common.print(str);
}

void Common::printInfo(const QString& infoString, bool isTimestamp)
{
    QString str( QString(">%1").arg(infoString));
    g_common.print(str, isTimestamp);
}

void Common::printWarning(const QString& warningString, bool isTimestamp)
{
    QString str( QString("Warning:%1").arg(warningString));
    g_common.print(str, isTimestamp);
}

void Common::printError(const QString &errorString, bool isTimestamp)
{
    QString str( QString("Error:%1").arg(errorString) );
    g_common.print(str, isTimestamp);
}

QString Common::formatFloat(float value)
{
    return QString("%L1").arg(value, 0, 'f', 2, '0');
}

QString Common::formatInt(int value)
{
    return QString("%L1").arg(value);
}

QString Common::formatValue(float value)
{
    if( (value - (int)value) < 0.0000001f )
        return formatInt((int)value);

    return formatFloat(value);
}

QString Common::formatQVariant(QVariant value)
{
    QString result;
    QVariant::Type type = value.type();
    switch(type)
    {
    case QMetaType::Float:
    case QVariant::Double:
        result = Common::formatValue(value.toFloat());
        break;
    case QVariant::Int:
    case QVariant::UInt:
    case QVariant::ULongLong :
        result = Common::formatInt(value.toInt());
        break;

    case QVariant::Date:
        result = value.toDate().toString(gDateFormat);
        break;
    case QVariant::Time:
        result = value.toDate().toString(gTimeFormat);
        break;

    case QVariant::DateTime:
        result = value.toDate().toString(gDateTimeFormat);
        break;

    default:
        result = value.toString();
    }

    return result;
}


QString Common::qvariantGetType(QVariant value)
{
    QString result;
    QVariant::Type type = value.type();

    switch(type)
    {
    case QMetaType::Bool:
        result = "boolean";
        break;
    case QMetaType::Float:
    case QVariant::Double:
        result = "float";
        break;
    case QVariant::Int:
    case QVariant::UInt:
    case QVariant::ULongLong :
        result = "integer";
        break;

    case QVariant::Date:
        result = "date";
        break;
    case QVariant::Time:
        result = "time";
        break;

    case QVariant::DateTime:
        result = "datetime";
        break;
    case QVariant::String:
        result = "string";
        break;
    case QVariant::BitArray:
        result = "binary";
        break;
    default:
        result = "unknown";
    }

    return result;
}



QString Common::chooseUniqueFileName(QDir dir, QString base, QString extension)
{
    if( !dir.exists())
        return QString();

    int index = 0;
    QString name;
    bool isExist = false;

    do
    {
        name = QString("%1%2.%3").arg(base).arg(index++).arg(extension);
        QString path = dir.absoluteFilePath(name);
        QFileInfo fi(path);
        isExist = fi.exists();
    }while(isExist);



    return name;
}



QString Common::getVersionString()
{
    return QString("%1.%2").arg(VERSION_MAJOR).arg(VERSION_MINOR);
}

QString Common::fileReadAll(QString path)
{
    QFile f(path);
    if(!f.open(QFile::ReadOnly | QFile::Text))
    {
        Common::printError( QString("Common::fileReadAll: Opening file: %1").arg(path) );
        return QString();
    }

    QTextStream in(&f);
    QString text = in.readAll();
    f.close();

    return text;
}

qint64 Common::fileGetSize(QString path)
{
    QFile f(path);
    return f.size();
}

void Common::messageLoop(int count)
{
    for( int i = 0; i < count; i ++)
        QApplication::processEvents();
}

bool Common::exec(QString cmd, int msecTimeout)
{
    QProcess process;
    process.start(cmd);
    if( !process.waitForFinished(msecTimeout))
        return false;
    return true;

}

bool Common::execRoot(QString cmd, QString pass, int msecTimeout)
{
    QProcess process1;
    QProcess process2;

    process1.setStandardOutputProcess(&process2);

    process1.start("echo " + pass);
    process2.start("sudo -S " + cmd);
    process2.setProcessChannelMode(QProcess::ForwardedChannels);

    // Wait for it to start
    if(!process1.waitForStarted())
        return 0;

    bool result = false;
    QByteArray buffer;
    // To be fair: you only need to wait here for a bit with shutdown,
    // but I will still leave the rest here for a generic solution
    while( (result = process2.waitForFinished()) );

    buffer.append(process2.readAll());

    if( !result )
    {
        qDebug() << "Process 2 error:" << process2.errorString();
        // return false;
    }


    qDebug() << QString::fromLatin1(buffer) << "Process 2 error:" << process2.errorString();

    return true;
}

bool Common::fileIsExist(QString path)
{
    QFile f(path);
    return f.exists();
}

bool Common::fileWriteAll(QString path, QByteArray data)
{
    QFile f(path);
    if(!f.open(QFile::WriteOnly))
    {
        Common::printError( QString("Common::writeReadAll: Opening file: %1").arg(path) );
        return false;
    }

    QFileInfo fi(path);
    return f.write(data) == data.size();
}


QByteArray Common::fileReadAllBin(QString path)
{
    QFile f(path);
    if(!f.open(QFile::ReadOnly))
    {
        Common::printError( QString("Common::fileReadAll: Opening file: %1").arg(path) );
        return QByteArray();
    }

    return f.readAll();
}


void Common::setDateFormat(QString dateFormat)
{
      gDateFormat = dateFormat;
}

void Common::setTimeFormat(QString timeFormat)
{
    gTimeFormat = timeFormat;
}

void Common::setDateTimeFormat(QString dateTimeFormat)
{
    gDateTimeFormat = dateTimeFormat;
}

QString Common::getCurrentIP()
{
    QList<QHostAddress> list = QNetworkInterface::allAddresses();
    QString sIP;

    for(int nIter=0; nIter<list.count(); nIter++)
    {
      if(!list[nIter].isLoopback() && list[nIter].protocol() == QAbstractSocket::IPv4Protocol )
      {
        sIP = list[nIter].toString();
        break;
      }
      if( !sIP.isEmpty())
          break;
    }

    return sIP;
}

QString Common::getSettingsPath()
{
    if( QFile::exists(INI_FILE_PATH) )
        return INI_FILE_PATH;
    else
        return INI_FILE_PATH_RES;
}

QTextCharFormat Common::setQTextCharFormat(int pointSize, bool isBold, bool isItalic, bool isUnderline, QString family)
{
    QTextCharFormat fmt;
    QFont fmtFont(fmt.font());
    fmtFont.setPointSize(pointSize);
    fmtFont.setBold(isBold);
    fmtFont.setUnderline(isUnderline);
    fmtFont.setItalic(isItalic);

    if( !family.isEmpty())
        fmtFont.setFamily(family);

    fmt.setFont(fmtFont);

    return fmt;
}


int Common::randInt(int minValue, int maxValue)
{
    float randVal = rand();
    return (maxValue - minValue) * randVal / RAND_MAX + minValue;
}
