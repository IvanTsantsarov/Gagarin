#include "suggest.h"
#include "tools/suggestbox.h"
#include "globals.h"

Suggest::Suggest(QLineEdit *editBox, QString tableName, QString columnName, SuggestType type)
{
    mBox = new SuggestBox(editBox);
    mTableName = tableName;
    mColumnName = columnName;
    mType = type;
}

bool Suggest::update()
{
    if( !mBox)
        return false;

    return mBox->setStrings(mTableName, mColumnName);
}

SuggestList::SuggestList()
{

}

SuggestList::~SuggestList()
{

}

bool SuggestList::append(QLineEdit *editBox, QString tableName, QString columnName, SuggestType type)
{
    Suggest* s = new Suggest(editBox, tableName, columnName, type);
    mList.append(s);
    return s->update();
}

bool SuggestList::update(SuggestType type)
{
    bool isOk = true;
    foreach( Suggest* s, mList)
    {
        if( type == stNone)
        {
            if( !s->update() )
                isOk = false;
        }
        else
        {
            if( s->mType == type )
                return s->update();
        }
    }

    return isOk;
}
