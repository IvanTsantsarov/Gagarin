#include "suggestbox.h"
#include "sql.h"
#include "globals.h"

SuggestBox::SuggestBox(QLineEdit *editBox, QStringList *strings): mEditor(editBox), mStrings(strings)
{
    mIsCompletion = false;

    mMinCharsCount = 2;

    mPopup = new QListWidget;
    mPopup->setWindowFlags(Qt::Popup);
    mPopup->setFocusPolicy(Qt::NoFocus);

    mPopup->setMouseTracking(true);

    // mPopup->setUniformRowHeights(true);
    // mPopup->setRootIsDecorated(false);
    mPopup->setEditTriggers(QTreeWidget::NoEditTriggers);
    mPopup->setSelectionBehavior(QTreeWidget::SelectRows);
    mPopup->setFrameStyle(QFrame::Box | QFrame::Plain);
    mPopup->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // mPopup->header()->hide();

    mPopup->installEventFilter(this);

    connect(mPopup, SIGNAL(itemClicked(QListWidgetItem*,int)),
            SLOT(doneCompletion()));

    timer = new QTimer(this);
    timer->setSingleShot(true);
    timer->setInterval(500);
    connect(timer, SIGNAL(timeout()), SLOT(autoSuggest()));

    if( editBox)
        setEditBox(editBox);

}

SuggestBox::~SuggestBox()
{
    mPopup->removeEventFilter(this);

    disconnect(SLOT(doneCompletion()));
    disconnect(SLOT(autoSuggest()));
    disconnect(timer, SLOT(start()));

    mPopup->close();
    delete mPopup;
}

void SuggestBox::setEditBox(QLineEdit *editBox)
{
    if( mEditor )
        disconnect(mEditor, SIGNAL(textChanged(QString)));

    mPopup->setFocusProxy(mEditor);

    mEditor = editBox;
    connect(mEditor, SIGNAL(textEdited(QString)), timer, SLOT(start()));
}

void SuggestBox::setStrings(QStringList *strings)
{
    mStrings = strings;
}

bool SuggestBox::setStrings(QString tableName, QString columnName)
{
    SqlResult r = gpSql->queryFast( QString("SELECT %1 FROM %2").arg(columnName).arg(tableName) );
    if( r.isError() )
        return false;

    mStringsInternal.clear();
    do
    {
        mStringsInternal.append(r.getQuery().value(0).toString());
    }while(r.getQuery().next());

    mStrings = &mStringsInternal;

    return true;
}

bool SuggestBox::eventFilter(QObject *obj, QEvent *ev)
{
    if( !mEditor)
        return false;

    if (obj != mPopup)
        return false;

    if (ev->type() == QEvent::MouseButtonPress) {
        mPopup->hide();
        mEditor->setFocus();
        return true;
    }

    if (ev->type() == QEvent::KeyPress) {

        bool consumed = false;
        int key = static_cast<QKeyEvent*>(ev)->key();
        switch (key) {
        case Qt::Key_Enter:
        case Qt::Key_Return:
            doneCompletion();
            consumed = true;

        case Qt::Key_Escape:
            mEditor->setFocus();
            mPopup->hide();
            consumed = true;

        case Qt::Key_Up:
        case Qt::Key_Down:
        case Qt::Key_Home:
        case Qt::Key_End:
        case Qt::Key_PageUp:
        case Qt::Key_PageDown:
            break;

        default:
            mEditor->setFocus();
            mEditor->event(ev);
            // mPopup->hide();
            break;
        }

        return consumed;
    }

    return false;
}

void SuggestBox::showCompletion(const QString& filter)
{
    if (mStrings == NULL || mStrings->isEmpty())
        return;

    const QPalette &pal = mEditor->palette();
    QColor color = pal.color(QPalette::Disabled, QPalette::WindowText);
    int visibleItemsCount = 0;

    //if( !mPopup->isVisible() )
    {
        mPopup->setUpdatesEnabled(false);
        mPopup->clear();


        for (int i = 0; i < mStrings->count(); ++i) {
            QString str = mStrings->at(i);

            if( str.indexOf(filter, 0, Qt::CaseInsensitive) < 0 )
                continue;

            visibleItemsCount ++;
            QListWidgetItem * item;
            item = new QListWidgetItem(mPopup);
            item->setText(str);
            item->setTextAlignment(Qt::AlignLeft);
            item->setTextColor(color);
        }

        if( visibleItemsCount < 1 )
        {
            mPopup->hide();
            return;
        }

        mPopup->setCurrentItem(mPopup->item(0));
        mPopup->adjustSize();
        mPopup->setUpdatesEnabled(true);
    }

    int h = mPopup->sizeHintForRow(0) * qMin(7, visibleItemsCount) + 3;
    mPopup->resize(mPopup->width(), h);

    mPopup->move(mEditor->mapToGlobal(QPoint(0, mEditor->height())));
    mPopup->setFocus();
    mPopup->show();
}

void SuggestBox::doneCompletion()
{
    if( !mEditor)
        return;

    timer->stop();
    mPopup->hide();
    mEditor->setFocus();
    QListWidgetItem *item = mPopup->currentItem();
    if (item) {
        mIsCompletion = true;
        mEditor->setText(item->text());
        QMetaObject::invokeMethod(mEditor, "returnPressed");
    }
}

void SuggestBox::autoSuggest()
{
    if( mIsCompletion )
    {
        mIsCompletion = false;
        return;
    }
    QString str = mEditor->text();
    if( str.length() < mMinCharsCount)
        return;

    showCompletion(str);
}

void SuggestBox::preventSuggest()
{
    timer->stop();
}

