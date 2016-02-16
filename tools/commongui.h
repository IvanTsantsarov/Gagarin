#ifndef COMMONGUI_H
#define COMMONGUI_H

#include <QVariantList>
#include <QFile>
#include <QColor>
#include <QSize>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QPainter>
#include <QPropertyAnimation>

#define GREEN_DARK "#084638"
#define GREEN_LIGHT "#00724f"
#define GREEN_BACKGROUND "#ebf4f0"
#define GRAY_LIGHT "#e0e0e0"
#define WHITE "#ffffff"


#define VERTICAL_HEADER_FLAG '*'

// TODO: uncomment this row  and comment next row for
#define VERTICAL_HEADER_FLAG_STRING QString(VERTICAL_HEADER_FLAG)
//#define VERTICAL_HEADER_FLAG_STRING QString("")

#define LOG_FILE "log.txt"

class QTableWidget;
class QTableWidgetItem;
class QPushButton;
class QWidget;
class QPoint;
class QComboBox;
class QMainWindow;


struct RowStructItem
{
    QVariant item;
    bool isFormat;
};

struct RowStruct
{
    QList<RowStructItem> items;
    QVariantList data;
    bool isColor;
    QColor color;
    RowStruct()
    {
        isColor = false;
    }

    void appendItem(QVariant item, bool isFormat = false)
    {
        RowStructItem rsi;
        rsi.item = item;
        rsi.isFormat = isFormat;
        items.append(rsi);
    }

    void insert(int pos, QVariant item, bool isFormat = false) {
        RowStructItem rsi;
        rsi.item = item;
        rsi.isFormat = isFormat;
        items.insert(pos, rsi);
    }


    void appendData(QVariant value)
    {
        data.append(value);
    }
};


class CommonGUI
{
    QFile m_log;
    void print(const QString& str, bool isTimestamp = false);
public:
    CommonGUI();
    ~CommonGUI();

    static bool tableAdjustColumns(QTableWidget* table);
    static bool tableSetStyle(QTableWidget* table, int fontSize = 18, int fontSizeHeader = 16);
    static bool tableSetTextAligment(QTableWidget *table, int aligment = Qt::AlignVCenter|Qt::AlignLeft);
    static int tableFill(QTableWidget* table, QSqlQuery& q, int dataValuesCount = 0, QList<bool>* verticalHeaderMarks = NULL, bool isFormat = false);
    static int tableFill(QTableWidget* table, QList<RowStruct> &ls, QList<bool> *verticalHeaderMarks = NULL);
    static void tableClear(QTableWidget *table);
    static void tableUpdateRowFlag(QTableWidget* table, int dataColIndex);

    static bool tableSetItemData(QTableWidgetItem* item, QVariant value);
    static bool tableSetItemData(QTableWidget* table, int row, int col, QVariant value);


    static QVariant tableGetItemData(QTableWidgetItem* item);
    static QVariant tableGetItemData(QTableWidget* table, int row, int col);

    static void tableSetRowColor(QTableWidget *table, int row = 0, QColor color = QColor("#FFFFFF"));
    static QTableWidgetItem *tableAddItem(QTableWidget* table, QString text, int row, int col, bool isInsertRow = false, bool isFlags = true);
    static bool setButtonSyle(QPushButton* btn, int fontSize = 16, bool isStyleSheet = true, bool isSize = false, QSize size = QSize(0,0));
    static bool setTransparentSyle(QWidget* w);
    static bool setFont(QWidget* w, int pointSize = 16, bool isBold = false);

    static QString askForDir(QString dirStr, QString title = "Моля, изберете директория", QStandardPaths::StandardLocation dirType = QStandardPaths::DocumentsLocation);
    static QString askForPath(QString dirStr = "", QString fileNameFilter = "*.*", QString title = "Изберете име на файл", QString fileName = "");

    static int drawText(QPainter *painter, const QPointF offset, const int width, QString str, int border = 0);
    static void addVertionToTitle(QMainWindow* mainWindow);


    static int widgetGetCenterX(QWidget *w, QWidget *wDest);
    static int widgetGetCenterY(QWidget *w, QWidget *wDest);
    static QPoint widgetGetCenterPosition(QWidget *w, QWidget* wDest );

    static bool widgetFade(QWidget* w, bool isFadeIn = true, int durationMilisec = 200, const QEasingCurve& curve = QEasingCurve::Linear);

    static bool widgetSlide(QWidget* w, QPoint start, QPoint end, int durationMilisec = 200, const QEasingCurve& curve = QEasingCurve::OutCirc);
    static bool widgetSlideCenterBottom(QWidget* w, QWidget* wDest, bool isUp = false, int durationMilisec = 200, const QEasingCurve& curve = QEasingCurve::OutCirc);
    static bool widgetSlideBeneath(QWidget* w, QWidget* wDest, bool isCentered = true, int durationMilisec = 200, const QEasingCurve& curve = QEasingCurve::OutCirc);
    static bool tableCreateColumns(QTableWidget *table, QStringList names);
    static bool tableCreateColumns(QTableWidget *table, QString names, QChar separator = '|');

    static int comboFill(QComboBox *combo, QSqlQuery& q, int columnNames = 0, int columnData = -1, bool isClearCombo = true);


    static void showInfo(const QString infoString);
    static void showWarning(const QString warningString);
    static void showError(const QString errorString);
    static bool showQuestion(const QString questionString);

    static void processMessages(int msecWait = 0);
};


#endif // COMMONGUI_H
