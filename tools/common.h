#ifndef COMMON_H
#define COMMON_H

#include <QFile>
#include <QDir>
#include <QTextStream>
#include <QString>
#include <QStringList>
#include <QDateTime>
#include <QSettings>
#include  <QTextTableFormat>

#define LOG_FILE "log.txt"

class QMainWindow;

class CommonNotifier
{
    friend class Common;
protected:
    virtual void onPrint(QString msg) = 0;
};

class Common
{
    QFile m_log;
    static bool m_isPrinting;
    CommonNotifier* mNotifier;

    void print(const QString str, bool isTimestamp = false);
public:
    Common();
    ~Common();

    static Common& getObject();

    void setNotifier(CommonNotifier* notifier){ mNotifier = notifier; }

    static void printEmpty(const QString& str);

    static void printInfo(const QString& infoString, bool isTimestamp=false);
    static void printInfo(const char* infoString, bool isTimestamp=false){ printInfo(QString::fromLatin1(infoString), isTimestamp); }

    static void printWarning(const QString& warningString, bool isTimestamp=false);
    static void printWarning(const char* infoString, bool isTimestamp=false){ printWarning(QString::fromLatin1(infoString), isTimestamp); }

    static void printError(const QString& errorString, bool isTimestamp=false);
    static void printError(const char* errorString, bool isTimestamp=false){ printError(QString::fromLatin1(errorString), isTimestamp); }
    static QString formatFloat(float value);
    static QString formatInt(int value);
    static QString formatValue(float value);
    static QString formatQVariant(QVariant value);
    static QString qvariantGetType(QVariant value);
    static QString chooseUniqueFileName(QDir dir, QString base = "noname", QString extension = "txt");
    static QString getVersionString();
    static QString fileReadAll(QString path);
    static QByteArray fileReadAllBin(QString path);
    static bool fileWriteAll(QString path, QByteArray data);
    static bool fileIsExist(QString path);
    static void setDateFormat(QString dateFormat);
    static void setTimeFormat(QString timeFormat);
    static void setDateTimeFormat(QString dateTimeFormat);

    static QString getCurrentIP();

    static QString getSettingsPath();

    static QTextCharFormat setQTextCharFormat(int pointSize, bool isBold = false, bool isItalic = false, bool isUnderline = false, QString family = QString());
    static qint64 fileGetSize(QString path);
    static void messageLoop(int count = 1);

    static bool exec(QString cmd, int msecTimeout = 5000);
    static bool execRoot(QString cmd, QString pass, int msecTimeout = 5000);

    static int randInt(int minValue, int maxValue);

};

#define GET_SETTINGS(__varname) QSettings __varname(Common::getSettingsPath(), QSettings::IniFormat)
#endif
