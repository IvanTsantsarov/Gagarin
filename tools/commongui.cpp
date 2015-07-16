#include <QTableWidgetItem>
#include <QMessageBox>
#include <QPushButton>
#include <QFontDatabase>
#include <QMessageBox>
#include <QFileDialog>
#include <QMainWindow>
#include <QHeaderView>
#include <QScrollBar>
#include <QComboBox>
#include <QDebug>
#include <QApplication>

#include "commongui.h"
#include "common.h"
#include "mainwindow.h"


CommonGUI::CommonGUI()
{
    m_log.setFileName(LOG_FILE);
    m_log.open(QIODevice::WriteOnly);
}

CommonGUI::~CommonGUI()
{

}

bool CommonGUI::tableAdjustColumns(QTableWidget *table)
{
    if( !table)
        return false;

    int realSize = 0;
    for( int col = 0; col < table->columnCount(); col ++)
        realSize += table->columnWidth(col);

    QScrollBar* scroll = table->verticalScrollBar();

    int frameWidth = table->frameWidth();
    int tableWidth = table->width();
    int scrollWidth = scroll && scroll->isVisible() ? scroll->width() : 0;
    int size = tableWidth - table->verticalHeader()->width() - 2*frameWidth - scrollWidth;

    for( int col = 0; col < table->columnCount(); col ++)
    {
        int newWidth = table->columnWidth(col) * size / realSize;
        table->setColumnWidth(col, newWidth);
    }

    return true;
}

bool CommonGUI::tableSetStyle(QTableWidget *table, int fontSize, int fontSizeHeader)
{
    if( !table)
        return false;

    CommonGUI::setFont( table, fontSize );
    CommonGUI::setFont( table->verticalHeader(), fontSizeHeader, true);
    CommonGUI::setFont( table->horizontalHeader(), fontSizeHeader, true );

    table->setStyleSheet( QString("background-image: url(:/etc/images/none.png); selection-color: white; selection-background-color: %1;").arg(GREEN_DARK) );

    table->verticalHeader()->setStyleSheet( QString("background-color: %1;").arg(GREEN_BACKGROUND) );
    table->horizontalHeader()->setStyleSheet( QString("background-color: %1;").arg(GREEN_BACKGROUND) );

    QPalette* palette = new QPalette();
    palette->setColor(QPalette::Text,GREEN_DARK);
    palette->setColor( QPalette::Highlight,GREEN_LIGHT);
    table->setPalette(*palette);

    table->setFrameShape(QFrame::NoFrame);
    table->setFrameShadow(QFrame::Plain);

    QHeaderView *verticalHeader = table->verticalHeader();
    if( verticalHeader )
    {
        verticalHeader->sectionResizeMode(QHeaderView::Fixed);
        verticalHeader->setDefaultSectionSize(48);
    }

    return true;
}

bool CommonGUI::tableSetTextAligment(QTableWidget *table, int aligment)
{
    if( !table)
        return false;

    for( int row = 0; row < table->rowCount(); row ++ )
        for( int col = 0; col < table->columnCount(); col ++ )
        {
            QTableWidgetItem* item = table->item(row, col);
            if( item )
                item->setTextAlignment(aligment);
        }

    return true;
}

bool CommonGUI::tableCreateColumns(QTableWidget* table, QStringList names)
{
    if( !table || !names.count())
        return false;

    table->setColumnCount(names.count());

    for( int col = 0; col < names.count(); col ++ )
    {
        QTableWidgetItem *item = table->horizontalHeaderItem(col);

        if( !item)
            item = new QTableWidgetItem();
        QString colName = names[col];
        item->setText(colName);
        table->setHorizontalHeaderItem(col, item);
    }

    table->resizeColumnsToContents();

    return true;
}

bool CommonGUI::tableCreateColumns(QTableWidget *table, QString names, QChar separator)
{
    return  CommonGUI::tableCreateColumns(table, names.split(separator));
}

int CommonGUI::comboFill(QComboBox *combo, QSqlQuery &q, int columnNames, int columnData, bool isClearCombo)
{
    if( !combo)
        return -1;

    if( isClearCombo )
        combo->clear();

    if( q.size() < 1)
        return 0;
    do
    {
        if( columnData >=0 )
            combo->addItem(q.value(columnNames).toString(), q.value(columnData));
        else
            combo->addItem(q.value(columnNames).toString());
    }while(q.next());


    return q.size();
}

void CommonGUI::showInfo(const QString infoString)
{
    QMessageBox::information(gpMainWindow, "Информация", infoString);
    gpMainWindow->setStatusInfo(infoString);
}

void CommonGUI::showWarning(const QString warningString)
{
    QMessageBox::warning(gpMainWindow, "Внимание!", warningString);
    gpMainWindow->setStatusWarning(warningString);
}

void CommonGUI::showError(const QString errorString)
{
    QMessageBox::critical(gpMainWindow, "Грешка!", errorString);
    gpMainWindow->setStatusError(errorString);
}

bool CommonGUI::showQuestion(const QString questionString)
{
    if( QMessageBox::question(gpMainWindow, "Въпрос?", questionString, QMessageBox::Yes|QMessageBox::No|QMessageBox::Cancel) != QMessageBox::Yes)
        return false;
    return true;
}

void CommonGUI::processMessages(int msecWait)
{
    QApplication::processEvents(QEventLoop::AllEvents, msecWait);
}

int CommonGUI::tableFill(QTableWidget* table, QSqlQuery& q, int dataValuesCount,  QList<bool>* verticalHeaderMarks, bool isFormat)
{
    if( !table)
        return -1;

    table->clearContents();

    if( q.size() < 1)
    {
        table->setRowCount(0);
        return 0;
    }

    QList<RowStruct> ls;

    do
    {
        RowStruct rs;

        for( int di = 0; di < dataValuesCount; di ++)
            rs.appendData(q.value(di));

        for( int col = 0; col < table->columnCount(); col ++ )
            rs.appendItem(q.value(dataValuesCount + col), isFormat);


        ls.append(rs);
    }while(q.next());

    return CommonGUI::tableFill(table, ls, verticalHeaderMarks);
}

int CommonGUI::tableFill(QTableWidget* table, QList<RowStruct>& ls, QList<bool>* verticalHeaderMarks)
{
    int rowsCount = ls.count();

    table->clearContents();
    table->setRowCount(rowsCount);

    int colsCount = table->columnCount();
    int colsCountMax = 0;

    for( int row = 0; row < rowsCount; row ++)
    {
        RowStruct rs = ls.at(row);
        int colsCountWithText = 0;
        for( int i = 0; i < rs.items.count(); i ++)
        {
            if( !rs.items.at(i).item.toString().isEmpty() )
                colsCountWithText = i+1;
        }

        if( colsCountMax < colsCountWithText)
            colsCountMax = colsCountWithText;

        // put mark on vertical header item
        if(verticalHeaderMarks )
        {
            QTableWidgetItem * rowItem = table->verticalHeaderItem(row);
            if( rowItem)
                delete rowItem;

            bool isProcessed = verticalHeaderMarks->at(row);
            rowItem = new QTableWidgetItem(QString("%1 %2").arg(row+1).arg(isProcessed? VERTICAL_HEADER_FLAG_STRING : ""));
            table->setVerticalHeaderItem(row, rowItem);
        }


        // fill text and data
        int colsCountData = rs.data.count() < colsCount ? rs.data.count() : colsCount;
        for( int col = 0; col < colsCountMax; col ++)
        {
            const RowStructItem& rowStructItem = rs.items.at(col);
            QString itemText = rowStructItem.isFormat ? Common::formatQVariant(rowStructItem.item) : rowStructItem.item.toString();
            QTableWidgetItem* item = table->item(row, col);
            if( item)
                delete item;
            item = new QTableWidgetItem();
            item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
            item->setText(itemText);
            table->setItem(row, col, item);

            if( col < colsCountData)
                tableSetItemData(item, rs.data.at(col));
        }

        if( rs.isColor )
            tableSetRowColor(table, row, rs.color );
    }

    table->resizeColumnsToContents();

    return colsCountMax;
}

void CommonGUI::tableClear(QTableWidget *table)
{
    if( table == NULL )
        return;
    table->clearContents();
    table->setRowCount(0);
}

bool CommonGUI::tableSetItemData(QTableWidgetItem *item, QVariant value)
{
    if( !item) return false;
    item->setData(Qt::UserRole, value);
    return true;
}

bool CommonGUI::tableSetItemData(QTableWidget *table, int row, int col, QVariant value)
{
    if( !table)
        return false;
    return CommonGUI::tableSetItemData(table->item(row, col), value);
}

QVariant CommonGUI::tableGetItemData(QTableWidgetItem *item)
{
    if( !item) return QVariant();
    return item->data(Qt::UserRole);
}

QVariant CommonGUI::tableGetItemData(QTableWidget *table, int row, int col)
{
    if( !table)
        return QVariant();
    return tableGetItemData(table->item(row, col));
}

void CommonGUI::tableSetRowColor(QTableWidget *table, int row, QColor color)
{
    int colsCount = table->columnCount();
    for( int col = 0; col < colsCount; col ++ )
    {
        QTableWidgetItem* item = table->item(row, col);
        if( item )
            item->setBackgroundColor(color);
    }
}

QTableWidgetItem* CommonGUI::tableAddItem(QTableWidget *table, QString text, int row, int col, bool isInsertRow, bool isFlags)
{
    if( row < 0 )
        row = table->rowCount();

    if( isInsertRow)
        table->insertRow(row);

    QTableWidgetItem* item = new QTableWidgetItem();
    if( isFlags )
        item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);

    item->setText(text);
    table->setItem(row, col, item);

    return item;
}

bool CommonGUI::setButtonSyle(QPushButton *btn, int fontSize, bool isStyleSheet, bool isSize, QSize size)
{
    if( !btn)
        return false;

    btn->setFlat(true);
    btn->setFocusPolicy(Qt::NoFocus);

    // someday when css3 is implemented we can add "text-shadow: 2px 2px #000000;" to stylesheet
    if( isStyleSheet)
        btn->setStyleSheet("background-image: url(:/etc/images/btn.png); color: #FFFFFF;");

    if( !size.width() )
        size.setWidth(148);

    if( !size.height() )
        size.setHeight(46);

    if( isSize)
    {
        btn->setMinimumWidth(size.width());
        btn->setMaximumWidth(size.width());
        btn->setMinimumHeight(size.height());
        btn->setMaximumHeight(size.height());
    }else
        btn->setMinimumHeight(size.height());

    CommonGUI::setFont(btn, fontSize);

    return true;
}

bool CommonGUI::setTransparentSyle(QWidget *w)
{
    if( !w)
        return false;
    w->setStyleSheet("background-image: url(:/etc/images/none.png);");

    return true;
}

bool CommonGUI::setFont(QWidget *w, int pointSize, bool isBold)
{
    if( !w)
        return false;

    QFontDatabase gFDB;
    QFont f = gFDB.font( "Kelson Sans BG", isBold ? "Regular" : "Light", pointSize );
    w->setFont(f);
    return true;
}

void CommonGUI::tableUpdateRowFlag(QTableWidget* table, int dataColIndex)
{
    if( !table || !table->verticalHeader())
        return;

    if( dataColIndex < 0 || dataColIndex >= table->columnCount())
    {
        Common::printError( QString("MainWindowWarehouse::updateTableVerticalHeaderFlag(..): Invalid dataColIndex (%1)").arg(dataColIndex) );
        return;
    }

    for( int row = 0; row < table->rowCount(); row ++ )
    {
        QTableWidgetItem* item = table->item(row, dataColIndex);
        Q_ASSERT(item);
        bool isFlag = tableGetItemData(item).toBool();
        QTableWidgetItem* headerItem = table->verticalHeaderItem(row);
        if( headerItem)
            headerItem->setText(QString("%1 %2").arg(row+1).arg(isFlag ? VERTICAL_HEADER_FLAG_STRING : ""));
    }
}

QString CommonGUI::askForDir(QString dirStr, QString title, QStandardPaths::StandardLocation dirType)
{
    if( dirStr.isEmpty() )
        dirStr = QStandardPaths::displayName(dirType);

    QFileDialog dialog;
    dialog.setFileMode(QFileDialog::Directory);
    dialog.setOption(QFileDialog::ShowDirsOnly);
    dialog.setDirectory(dirStr);

    dialog.setLabelText(QFileDialog::Accept, "Избери" );
    dialog.setLabelText(QFileDialog::Reject, "Отказ" );
    dialog.setWindowTitle(title);
    dialog.setLabelText(QFileDialog::FileName, "Име на файла:");

    if( !dialog.exec() )
        return QString();

    QStringList ls = dialog.selectedFiles();
    if( ls.count() < 1 )
        return QString();

    return ls.first();
}

// returns empty string if nothing is selected
// fileNameFilter is in form "*.exe;*.bin..."
QString CommonGUI::askForPath(QString dirStr, QString fileNameFilter, QString title, QString fileName)
{
    if( dirStr.isEmpty() )
        dirStr = QDir::home().absolutePath() + QDir::separator() + QStandardPaths::displayName(QStandardPaths::DocumentsLocation) + QDir::separator();

    QDir dir(dirStr);
    if( !dir.exists())
    {
        Common::printWarning( QString("CommonGUI::askForPath(): Directory \"%1\" not exists!").arg(dirStr) );
        return QString();
    }

    QFileDialog dialog;
    dialog.setFileMode(QFileDialog::AnyFile);
    dialog.setNameFilter(fileNameFilter);
    dialog.setDirectory(dirStr);
    dialog.setLabelText(QFileDialog::FileName, "Име на файла:");
    dialog.setLabelText(QFileDialog::Accept, "Избери" );
    dialog.setLabelText(QFileDialog::Reject, "Отказ" );
    dialog.setWindowTitle(title);

    // dialog.setLabelText(QFileDialog::LookIn,  );


    if( !dialog.exec() )
        return QString();

    QStringList ls = dialog.selectedFiles();
    if( ls.count() < 1 )
        return QString();

    return ls.first();
}

int CommonGUI::drawText(QPainter *painter, const QPointF offset, const int width, QString str, int border)
{
    if( !painter)
        return -1;

    QFontMetrics fm(painter->font());

    // draw line
    if( fm.width(str) <= width )
    {
        painter->drawText(offset, str );
        return fm.height();
    }

    // draw multiline
    int strLen = str.length();
    int lastSpace = -1;
    bool isWidthEnd = false;
    QString strDraw = str;
    int offsetY = offset.y();

    for( int i = 0; i < strLen; i ++)
    {
        if( strDraw[i].isSpace() )
            lastSpace = i;


        if( !isWidthEnd )
        {
            QString strCut = strDraw.left(i);
            if( fm.width(strCut) > width )
                isWidthEnd = true;
        }

        if( isWidthEnd && lastSpace >= 0)
        {
            painter->drawText(QPointF(offset.x(), offsetY), strDraw.left(lastSpace).trimmed());
            offsetY += fm.height() + border;

            strLen -= lastSpace;
            strDraw = str.right(strLen);
            i = 0;
            lastSpace = -1;

        }
    }

    painter->drawText(QPointF(offset.x(), offsetY), strDraw.trimmed() );
    offsetY += fm.height() + border;

    return offsetY - offset.y();
}


int CommonGUI::widgetGetCenterX(QWidget *w, QWidget *wDest)
{
    if( !w || !wDest)
        return 0;
    return wDest->pos().x() + (wDest->width() - w->width()) / 2;
}

int CommonGUI::widgetGetCenterY(QWidget *w, QWidget *wDest)
{
    if( !w || !wDest)
        return 0;
    return wDest->pos().y() + (wDest->height() - w->height()) / 2;
}

QPoint CommonGUI::widgetGetCenterPosition(QWidget *w, QWidget *wDest)
{
    if( !w || !wDest)
        return QPoint(0, 0);

    return QPoint( widgetGetCenterX(w, wDest), widgetGetCenterY(w, wDest));
}

bool CommonGUI::widgetFade(QWidget *w, bool isFadeIn, int durationMilisec, const QEasingCurve &curve)
{
    if( !w)
        return false;

    QPropertyAnimation *anim = new QPropertyAnimation(w, "windowOpacity");
    anim->setDuration(durationMilisec);
    if( isFadeIn)
    {
        anim->setStartValue(0.0);
        anim->setEndValue(1.0);
    }else
    {
        anim->setStartValue(1.0);
        anim->setEndValue(0.0);
    }

    anim->setEasingCurve(curve);
    anim->start(QAbstractAnimation::DeleteWhenStopped);
    return true;
}

bool CommonGUI::widgetSlide(QWidget *w, QPoint start, QPoint end, int durationMilisec, const QEasingCurve& curve )
{
    if( !w)
        return false;

    QSize sz = w->size();

    QPropertyAnimation* anim = new QPropertyAnimation(w, "geometry");
    anim->setDuration(durationMilisec);// chose the value that fits you
    anim->setStartValue(QRect( start, sz) );
    anim->setEasingCurve(curve);
    anim->setEndValue(QRect( end, sz) );
    anim->start(QPropertyAnimation::DeleteWhenStopped);

    return true;
}

bool CommonGUI::widgetSlideCenterBottom(QWidget *w, QWidget *wDest, bool isUp, int durationMilisec, const QEasingCurve &curve)
{
    if( !w || !wDest)
        return false;

    QPoint p1( CommonGUI::widgetGetCenterX(w, wDest), wDest->rect().bottom());
    QPoint p2( p1.x(), CommonGUI::widgetGetCenterY(w, wDest));

    if( isUp )
        CommonGUI::widgetSlide(w, p1, p2, durationMilisec, curve);
    else
        CommonGUI::widgetSlide(w, p2, p1, durationMilisec, curve);

    return true;
}

bool CommonGUI::widgetSlideBeneath(QWidget *w, QWidget *wDest, bool isCentered, int durationMilisec, const QEasingCurve &curve)
{
    if( !w || !wDest)
        return false;
    QPoint p1 = w->pos();
    QPoint p2 = wDest->mapToGlobal(QPoint(isCentered ? (wDest->width()-w->width()) / 2:0, wDest->height()));
    CommonGUI::widgetSlide(w, p1, p2, durationMilisec, curve);
    return true;
}
