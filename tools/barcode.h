#ifndef BARCODE_H
#define BARCODE_H

#include <QSize>
#include <QString>

class QPainter;

class Barcode
{
public:
    Barcode();
    ~Barcode();

    static bool print39(const QString str, const QSize sz, const QSize offset, QPainter &painter, bool isPrintChars = false, QSize *resultSize = NULL);
};

#endif // BARCODE_H
