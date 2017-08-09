#ifndef GLOBALS
#define GLOBALS

#define CSV_DELIMETERS_COUNT 3
#define INI_FILE_PATH "settings.ini"
#define INI_FILE_PATH_RES ":/etc/settings.ini"

#define DT_TABLEWIDGET_FORMAT "dd.MM.yyyy HH:mm"
#define DATE_TABLEWIDGET_FORMAT    "dd.MM.yyyy"
#define TIME_TABLEWIDGET_FORMAT    "HH:mm"

#define VERSION_MAJOR 1
#define VERSION_MINOR "01"

class Sql;
extern Sql* gpSql;

class SqlTools;
extern SqlTools* gpSqlTools;

enum Event
{
    // common
    eNoEvent = 0,
    eStart = 1,
    eQuit = 2,
    eCrash = 3,
    eLogin = 4,
    eLogout = 5,
    eMsg = 6,
    eTaskAssigned = 7,
    eTaskStarted = 8,
    eTaskFinished = 9,
    eTaskCancel = 10,
    ePreparationStart = 11,
    ePreparationEnd = 12,
    eInterruptStart = 13,
    eInterruptEnd = 14,
    eMaterialIn = 15,
    eProductionOut = 16,
    eConnected = 17,
    eDisconnected = 18,
    eLast = 17
};

enum TaskStatus
{
    tDisabled = 0,
    tEnabled = 1,
    tActive = 2,
    tCancelled = 3,
    tFinished = 4
};

enum MachineType
{
    mtUnknown = 0,
    mtOffprint = 1,
    mtHotprint = 2,
    mtBonding = 3,
    mtPunching = 4,
    mtPacking = 5,
    mtStraight = 6,
    mtWindows = 7,
};

enum UserType
{
    uNobody = 0,
    uAdmin = 1,
    uConfig = 2,
    uManager = 3,
    uVisitor = 4,
    uSuper = 5
};

#endif // GLOBALS

