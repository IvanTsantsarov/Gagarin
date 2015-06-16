#ifndef SUGGESTLIST_H
#define SUGGESTLIST_H

#include <QtWidgets>
#include <QObject>

class QLineEdit;
class QTimer;
class QTreeWidget;

class SuggestBox : public QObject
{
    Q_OBJECT

    QStringList* mStrings;
    QStringList mStringsInternal;
    int mMinCharsCount;

    bool eventFilter(QObject *obj, QEvent *ev) Q_DECL_OVERRIDE;
    void showCompletion(const QString &filter);
    bool mIsCompletion;

public:
    SuggestBox(QLineEdit *editBox = NULL, QStringList* strings = NULL);
    ~SuggestBox();
    void setEditBox(QLineEdit* editBox);

    void setStrings(QStringList* strings);
    bool setStrings(QString tableName, QString columnName);
    void setMinCharsCount(int minCharsCount = 2){ mMinCharsCount = minCharsCount; }

public slots:

    void doneCompletion();
    void preventSuggest();
    void autoSuggest();

private:
    QLineEdit *mEditor;
    QListWidget *mPopup;
    QTimer *timer;
};
#endif // SUGGESTLIST_H
