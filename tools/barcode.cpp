#include "barcode.h"
#include "common.h"
#include <QPainter>

Barcode::Barcode()
{

}

Barcode::~Barcode()
{

}



bool Barcode::print39(const QString str, const QSize sz, const QSize offset, QPainter& painter, bool isPrintChars, QSize* resultSize)
{
    QString strUpper = "*" + str.toUpper() + "*";

    int strLen = strUpper.length();

    // change paramers to adjust bars width
    float kW = 2.5f; // must be between 2.0f and 3.0f
    float ks = 1.5f; // must be between 1.0f and 2.0f
    float minW = 1.0f; // minimum bar width (depending on printer)
    int maxFontSize = 20;

    // calculate sizes
    float wN = (float)sz.width() / ((3 * kW+6)*strLen + (strLen-1)* ks);
    if( wN < minW )
        wN = minW;
    float wS = ks * wN;
    float wW = kW * wN;

    float px = offset.width();
    float py = offset.height();
    float h = sz.height();

    QBrush brushBlack = QBrush( QColor(0, 0, 0, 255) );
    QBrush brushWhite = QBrush( QColor(255, 255, 255, 255) );

    // clear barcode space
    painter.fillRect(QRect(px, py, sz.width(), sz.height() ), brushWhite);

    // set pen and brush
    painter.setBrush(brushBlack);
    QPen pen(Qt::NoPen);
    pen.setWidth(0);
    painter.setPen(pen);

    // print barcode
    for( int charIndex = 0; charIndex < strLen; charIndex ++ )
    {
        QChar ch = strUpper[charIndex];
        QString pattern;

        // gather symbol bars pattern
        switch(ch.toLatin1())
        {
        case '*': pattern = "NWNNWNWNN"; break;// (start and stop character)N/A
        case '0': pattern = "NNNWWNWNN"; break;//0
        case '1': pattern = "WNNWNNNNW"; break;//1
        case '2': pattern = "NNWWNNNNW"; break;//2
        case '3': pattern = "WNWWNNNNN"; break;//3
        case '4': pattern = "NNNWWNNNW"; break;//4
        case '5': pattern = "WNNWWNNNN"; break;//5
        case '6': pattern = "NNWWWNNNN"; break;//6
        case '7': pattern = "NNNWNNWNW"; break;//7
        case '8': pattern = "WNNWNNWNN"; break;//8
        case '9': pattern = "NNWWNNWNN"; break;//9
        case 'A': pattern = "WNNNNWNNW"; break;//10
        case 'B': pattern = "NNWNNWNNW"; break;//11
        case 'C': pattern = "WNWNNWNNN"; break;//12
        case 'D': pattern = "NNNNWWNNW"; break;//13
        case 'E': pattern = "WNNNWWNNN"; break;//14
        case 'F': pattern = "NNWNWWNNN"; break;//15
        case 'G': pattern = "NNNNNWWNW"; break;//16
        case 'H': pattern = "WNNNNWWNN"; break;//17
        case 'I': pattern = "NNWNNWWNN"; break;//18
        case 'J': pattern = "NNNNWWWNN"; break;//19
        case 'K': pattern = "WNNNNNNWW"; break;//20
        case 'L': pattern = "NNWNNNNWW"; break;//21
        case 'M': pattern = "WNWNNNNWN"; break;//22
        case 'N': pattern = "NNNNWNNWW"; break;//23
        case 'O': pattern = "WNNNWNNWN"; break;//24
        case 'P': pattern = "NNWNWNNWN"; break;//25
        case 'Q': pattern = "NNNNNNWWW"; break;//26
        case 'R': pattern = "WNNNNNWWN"; break;//27
        case 'S': pattern = "NNWNNNWWN"; break;//28
        case 'T': pattern = "NNNNWNWWN"; break;//29
        case 'U': pattern = "WWNNNNNNW"; break;//30
        case 'V': pattern = "NWWNNNNNW"; break;//31
        case 'W': pattern = "WWWNNNNNN"; break;//32
        case 'X': pattern = "NWNNWNNNW"; break;//33
        case 'Y': pattern = "WWNNWNNNN"; break;//34
        case 'Z': pattern = "NWWNWNNNN"; break;//35
        case '-': pattern = "NWNNNNWNW"; break;//36
        case '.': pattern = "WWNNNNWNN"; break;//37
        case ' ': pattern = "NWWNNNWNN"; break;//38
        case '$': pattern = "NWNWNWNNN"; break;//39
        case '/': pattern = "NWNWNNNWN"; break;//40
        case '+': pattern = "NWNNNWNWN"; break;//41
        case '%': pattern = "NNNWNWNWN"; break;//42
        default:
            Common::printError(QString("Barcode::print39():Invalid character (%1)").arg(ch));
            return false;
        }

        // print symbol
        int barsCount = pattern.length();
        bool isSpace = false;
        for( int barIndex = 0; barIndex < barsCount; barIndex ++ )
        {
            float w;
            switch(pattern[barIndex].toLatin1())
            {
                case 'W': w = wW; break;
                case 'N': w = wN; break;
            }

            if( !isSpace )
            {
                painter.drawRect(QRectF(px, py, w, h));
            }

            px += w;
            isSpace = !isSpace;
        }

        // add space
        px += wS;
    }

    float wAll = px - offset.width();

    // print barcode characters
    if( isPrintChars)
    {

        QString strPrint = str.toUpper();

        // adjust font size
        QFont font = painter.font();
        int fontH = h / 3;
        if( fontH > maxFontSize )
            fontH = maxFontSize;
        font.setPixelSize( fontH  );
        painter.setFont( font );

        // measure string size in pixels
        QFontMetrics fm(painter.font());
        QRect rectStr = fm.tightBoundingRect(strPrint);

        // adjust string in vertical lowest and horizontaly centered position
        int strX = (wAll - rectStr.width()) / 2 + offset.width();
        int strY = (h - rectStr.height()) + offset.height();

        float border = wW;
        QRect rectFill = QRect(strX - border, strY - border, rectStr.width() + 2*border, rectStr.height() + 2*border);
        painter.fillRect(rectFill, brushWhite);
        painter.setPen(QPen(QColor(0, 0, 0, 255)));
        painter.drawText(strX, strY + rectStr.height(), strPrint);
    }

    if( resultSize)
    {
        resultSize->setHeight(h);
        resultSize->setWidth(wAll);
    }

    return true;
}

