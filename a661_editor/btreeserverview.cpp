#include "btreeserverview.h"
#include "btreeservermodel.h"
#include <QDragEnterEvent>
#include <QTreeWidgetItem>
#include <QMimeData>
#include <QDrag>
BTreeServerView *BTreeServerView::theInstance_= nullptr;

BTreeServerView* BTreeServerView::getInstance()
{
    if (theInstance_ == nullptr)
    {
        theInstance_ = new BTreeServerView();
    }
    return theInstance_;
}

BTreeServerView::BTreeServerView(QWidget *parent) : QTreeView(parent)
{
    this->setSelectionBehavior(QAbstractItemView::SelectItems);
    this->setSelectionMode(QAbstractItemView::ExtendedSelection);
    this->setDragEnabled(true);
    this->setAcceptDrops(true);
    this->setDropIndicatorShown(true);
    this->setDragDropMode(QAbstractItemView::InternalMove);
    this->setDefaultDropAction(Qt::MoveAction);
    this->setEditTriggers(QAbstractItemView::NoEditTriggers);
    this->setStyleSheet(tr("QTreeView {background-color :white; color : black ;padding: 3px;}"));
    this->setContentsMargins(5,5,5,5);
}

void BTreeServerView::dataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight, const QVector<int> &roles)
{
    Q_UNUSED(topLeft)
    Q_UNUSED(bottomRight)
    Q_UNUSED(roles)
}

void BTreeServerView::dragEnterEvent(QDragEnterEvent *event)
{

    QTreeView::dragEnterEvent(event);
}

void BTreeServerView::dragMoveEvent(QDragMoveEvent *event)
{
    QTreeView::dragMoveEvent(event);
}

void BTreeServerView::dropEvent(QDropEvent *event)
{
    auto mimeData = event->mimeData();
    if(mimeData==nullptr)
        return;

    bool bAbove = false;

    auto dropIndicator = dropIndicatorPosition();
    auto dropIndex = indexAt(event->pos());
    if (dropIndex.row() != -1)
    {
        switch (dropIndicator)
        {
        case QAbstractItemView::AboveItem:
            // manage a boolean for the case when you are above an item
            bAbove = true;
            break;
        case QAbstractItemView::BelowItem:
            // something when being below an item
            break;
        case QAbstractItemView::OnItem:
            // you're on an item, maybe add the current one as a child
            break;
        case QAbstractItemView::OnViewport:
            // you are not on your tree
            break;
        }
    }

    if (mimeData->hasFormat("application/x-qabstractitemmodeldatalist"))
    {
        auto itemData = mimeData->data("application/x-qabstractitemmodeldatalist");
        QDataStream stream(&itemData, QIODevice::ReadOnly);
        int row, col;
        QMap<int, QVariant> valueMap;
        stream >> row >> col >> valueMap;
        auto itemName = BTreeServerModel::getInstance()->data(dropIndex).toString();
        if(!valueMap.isEmpty())
        {
            if(itemName == "WidgetSet1" && bAbove)
            {
                event->ignore();
            }
            else
            {
                 QTreeView::dropEvent(event);
            }
        }
    }
}
