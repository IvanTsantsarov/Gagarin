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

    bool eventFilter(QObject *obj, QEvent *ev) Q_DECL_OVERRIDE;
    void showCompletion(const QString &filter);
    bool mIsCompletion;

public:
    SuggestBox(QLineEdit *editBox, QStringList* strings);
    ~SuggestBox();
    void setStrings(QStringList* strings);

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
