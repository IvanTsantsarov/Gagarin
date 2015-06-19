#ifndef SUGGEST_H
#define SUGGEST_H

#include <QString>
#include <QList>

class SuggestBox;
class QLineEdit;

enum SuggestType
{
    stNone = 0,
    stClient = 1,
    stProduct = 2,
    stMaterial = 3,
    stOperation = 4

};

class Suggest
{
    friend class SuggestList;

    SuggestBox* mBox;
    QString mTableName;
    QString mColumnName;
    SuggestType mType;

public:
    Suggest(QLineEdit* editBox, QString tableName, QString columnName, SuggestType type);
    bool update();
};

class SuggestList
{
    QList<Suggest*> mList;
public:
    SuggestList();
    ~SuggestList();
    bool append(QLineEdit* editBox, QString tableName, QString columnName, SuggestType type);
    bool update(SuggestType type = stNone);

};

#endif // SUGGEST_H
