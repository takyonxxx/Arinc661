#include "btreemodel.h"
#include "bdrawscene.h"
#include "bpropertycontroller.h"
#include "btreeview.h"

BTreeModel *BTreeModel::theInstance_= nullptr;
static  QDomDocument doc;

BTreeModel::BTreeModel(QObject *parent) :
    QStandardItemModel(parent)
{   
    m_scene = nullptr;
}

BTreeModel* BTreeModel::getInstance()
{
    if (theInstance_ == nullptr)
    {
        theInstance_ = new BTreeModel();
    }
    return theInstance_;
}

DrawScene *BTreeModel::getScene() const
{
    return m_scene;
}

void BTreeModel::setScene(DrawScene *scene)
{
    m_scene = scene;
}

void BTreeModel::appendItem(QStandardItem* sItem, QStandardItem* parentItem)
{
    if(!sItem)return;
    if(!parentItem)return;
    parentItem->appendRow(sItem);
}

void BTreeModel::reset()
{
    clear();
}

void BTreeModel::removeItem(const QModelIndex &index)
{
    void *ip_mom = nullptr;
    int row_mom = -1;
    if ((ip_mom != index.internalPointer()) || (row_mom != index.row()))
    {
        if(index.isValid())
        {
            ip_mom = index.internalPointer();
            row_mom = index.row();
            removeRows(row_mom,1,index.parent());
        }
    }
}

void BTreeModel::getEachChilderen(const QModelIndex& parent, int ptab, QList<QModelIndex> &indexList, QList<int> &tabList)
{
    indexList.append(parent);
    tabList.append(ptab);

    ptab++;

    for(int i = 0 ; i < rowCount(parent); i++)
    {
        getEachChilderen(parent.model()->index(i, 0, parent), ptab, indexList, tabList);
    }
}

QStandardItem* BTreeModel::getItem(const QString &itemName)
{
    auto items = QStandardItemModel::findItems(itemName,Qt::MatchRecursive, 0);
    for(auto &item: items)
    {
        if(data(item->index()).toString() == itemName)
        {
            return item;
        }
    }
    return nullptr;
}

GraphicsItem* BTreeModel::getGraphicItem(const QString &itemName)
{

    if(!m_scene)
        return nullptr;

    for(auto &item : m_scene->items())
    {
        if(typeid(*item) != typeid (GraphicsItemGroup) &&
                item->type() != GraphicsItem::Type)
            continue;

        if(item->parentItem() && typeid (item->parentItem()) == typeid(GraphicsItemGroup))
            continue;

        auto graphicItem = qgraphicsitem_cast<GraphicsItem*>(item);
        if(graphicItem && graphicItem->getWidget()->getName() == itemName)
        {
            return graphicItem;
        }
    }

    return nullptr;
}

QStandardItem* BTreeModel::setRootItem(const QDomElement &elm)
{
    if(elm.attribute("name").isEmpty()) return nullptr;

    auto sItem = new QStandardItem(elm.attribute("name"));
    if(!sItem)return nullptr;

    setItem(0, 0, sItem);
    return sItem;
}


QStandardItem* BTreeModel::insertRootItem(const QString& itemName)
{
    auto sItem = new QStandardItem(itemName);
    setItem(0, 0, sItem);
    return sItem;
}

void BTreeModel::updateTree(QList<QGraphicsItem*> items)
{     
    std::vector<QGraphicsItem*> gRootItems(static_cast<std::size_t>(items.count()));
    
    auto it = std::copy_if(items.begin() , items.end() , gRootItems.begin(), checkWhetherRoot);

    gRootItems.resize(static_cast<std::size_t>(std::distance(gRootItems.begin(),it)));  // shrink container to new size

    QStandardItem *layer = item(0, 0);
    if(!layer)
        return;

    auto lSize =  mDefinition->getLayerSize();
    for (int i = 0; i< lSize; ++i)
    {
        auto layer = mDefinition->getLayerByIndex(i);
        if(layer)
        layer->clear();
    }    

    QString rootName = data(layer->index()).toString();

    clear();

    QStringList headers;
    headers << getDefinition()->getName();
    setHorizontalHeaderLabels(headers);

    insertRootItem(rootName);   

    for(auto &gRoot : gRootItems)
    {
        auto state = QString(".");
        auto rootItem = item(0, 0);
        GraphicsItem* gParentItem = nullptr;
        addRecursively(gRoot , gParentItem, rootItem);
    }   

    if(m_scene->selectedItems().count() == 1)
    {
        auto item = m_scene->selectedItems().first();
        auto gItem = qgraphicsitem_cast<GraphicsItem*>(item);
        if(gItem)
        {
            QStandardItem *sItem = getItem(gItem->getWidget()->getName());
            if(sItem)
            {
                BTreeView::getInstance()->setCurrentIndex(sItem->index());
            }
        }
    }

}

bool BTreeModel::checkWhetherRoot(QGraphicsItem* item)
{
    return !item->parentItem() && typeid (*item) != typeid(GraphicsItemGroup) && item->type() == GraphicsItem::Type &&
            typeid(*item) != typeid(SizeHandleRect);
}

bool BTreeModel::checkWhetherTraversable(QGraphicsItem* item)
{
    return typeid (*item) != typeid(GraphicsItemGroup) && item->type() == GraphicsItem::Type &&
            typeid(*item) != typeid(SizeHandleRect);
}

Definition *BTreeModel::getDefinition() const
{
    return mDefinition;
}

void BTreeModel::setDefinition(Definition *Definition)
{
    mDefinition = Definition;
}

void BTreeModel::appendWidget(WidgetDefinition* widget, GraphicsItem* gParentItem)
{
    if(gParentItem)
    {
        auto pWidget = gParentItem->getWidget();
        if(!pWidget)return;

        if(!mDefinition->getLayerByIndex(0)->doesWidgetExist(widget->getIdent()))
        {
            widget->setParent(pWidget);
            pWidget->addChildWidget(widget);
        }
    }
    else
    {
        if(!mDefinition->getLayerByIndex(0)->doesWidgetExist(widget->getIdent()))
        {
            widget->setParent(nullptr);
            mDefinition->getLayerByIndex(0)->addWidget(widget);
        }
    }
}

void BTreeModel::addRecursively(QGraphicsItem* item , QGraphicsItem* gParent , QStandardItem* parent)
{
    auto gItem = qgraphicsitem_cast<GraphicsItem*>(item);
    if(!gItem)return;

    auto sItem = new QStandardItem(gItem->getWidget()->getName());
    appendItem(sItem, parent);    

    WidgetDefinition *widget = gItem->getWidget();
    if(!widget)return;

    auto gParentItem = dynamic_cast<GraphicsItem*>(gParent);

    appendWidget(widget, gParentItem);

    for(auto &child : gItem->childItems())
    {
        //Ignore
        if(!checkWhetherTraversable(child))
            continue;        

        addRecursively(child , gItem, sItem);
    }
}

