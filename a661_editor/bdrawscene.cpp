#include "bdrawscene.h"
#include<QGraphicsSceneMouseEvent>
#include<QGraphicsRectItem>
#include <QKeyEvent>
#include <vector>
#include <QPainter>
#include <algorithm>
#include "bdrawobj.h"
#include "bpropertycontroller.h"
#include "bdrawtool.h"
#include "btreeview.h"
#include "bdrawview.h"
#include "btreeservermodel.h"

GridTool::GridTool(const QSize & grid , const QSize & space )
    :m_sizeGrid(grid)
    ,m_sizeGridSpace(20,20)
{
    Q_UNUSED(space)
}


void GridTool::paintGrid(QPainter *painter, const QRect &rect)
{
    QColor BackGridColor = QColor(245, 245, 245);
    QColor CoarseGridColor = QColor(235, 235, 180);

    painter->save();
    painter->setRenderHints(QPainter::Antialiasing, true);

    painter->fillRect(rect, BackGridColor);

    auto drawGrid = [&](double gridStep){

        QRect tWindowRect = rect;
        QPointF tTopLeft = mapToScene(tWindowRect.topLeft());
        QPointF tBottomRight = mapToScene(tWindowRect.bottomRight());

        double tleft =      qFloor(tTopLeft.x()/gridStep + 0.5);
        double tRight =     qFloor(tBottomRight.x()/gridStep + 0.5);
        double tBottom =    qFloor(tTopLeft.y()/gridStep + 0.5);
        double  tTop =      qFloor(tBottomRight.y()/gridStep + 0.5);

        //vertical lines
        for (int i = static_cast<int>(tleft); i <= static_cast<int>(tRight) ; i+=static_cast<int>(m_sizeGridSpace.width()))
        {
            QLineF lineF(
                        i*gridStep, tBottom * gridStep,
                        i*gridStep,tTop*gridStep
                        );
            painter->drawLine(lineF);
            //painter->drawLine(i,rect.top(),i,rect.bottom());
        }

        //horizontal Liness
        for (int j = static_cast<int>(tBottom); j <= static_cast<int>(tTop) ; j+=static_cast<int>(m_sizeGridSpace.height()))
        {
            QLineF lineF(
                        tleft*gridStep, j* gridStep,
                        tRight*gridStep,j*gridStep
                        );
            painter->drawLine(lineF);
            //painter->drawLine(rect.left(),j,rect.right(),j);
        }
    };

    QPen p1(Qt::darkCyan, 1.0);
    p1.setStyle(Qt::DashLine);
    p1.setWidthF(0.2);
    painter->setPen(p1);
    drawGrid(1);

    QPen p2(CoarseGridColor,2.0);
    painter->setPen(p2);
    drawGrid(4);

    //draw shadow
    /*QColor c1(Qt::black);
        painter->fillRect(QRect(rect.right()+1,rect.top()+2,2,rect.height()),c1.dark(200));
        painter->fillRect(QRect(rect.left()+2,rect.bottom()+2,rect.width(),2),c1.dark(200));*/

    painter->restore();
}

class BBoxSort
{
public:
    BBoxSort( QGraphicsItem * item , const QRectF & rect , AlignType alignType )
        :item_(item),box(rect),align(alignType)
    {
        //topLeft
        min_ = alignType == HORZEVEN_ALIGN ? box.topLeft().x() : box.topLeft().y();
        //bottomRight
        max_ = alignType == HORZEVEN_ALIGN ? box.bottomRight().x() : box.bottomRight().y();
        //width or height
        extent_ = alignType == HORZEVEN_ALIGN ? box.width() : box.height();
        anchor =  min_*0.5 + max_ * 0.5;
    }
    qreal min() { return min_;}
    qreal max() { return max_;}
    qreal extent() { return extent_;}
    QGraphicsItem * item_;
    qreal anchor;
    qreal min_;
    qreal max_;
    qreal extent_;
    QRectF box;
    AlignType align ;
};

bool operator< (const BBoxSort &a, const BBoxSort &b)
{
    return (a.anchor < b.anchor);
}

DrawScene::DrawScene(QObject *parent)
    : DrawScene{ Indexer() , parent }
{
    m_view = nullptr;
    m_dx=m_dy=0;
    m_grid = new GridTool();
    m_moved = false;
}

DrawScene::DrawScene(Indexer indexer, QObject *parent)
    : QGraphicsScene(parent) ,
      mIndexer { indexer }
{
    m_view = nullptr;
    m_dx=m_dy=0;
    m_grid = new GridTool();
    m_moved = false;
}

DrawScene::~DrawScene()
{
    delete m_grid;
}

void DrawScene::sceneChanged(const QList<QRectF> &region)
{
    Q_UNUSED(region)
}

void DrawScene::align(AlignType alignType)
{
    auto firstItem = qgraphicsitem_cast<GraphicsItem*>(selectedItems().first());
    if ( !firstItem ) return;
    auto rectref = firstItem->mapRectToScene(firstItem->boundingRect());
    int nLeft, nRight, nTop, nBottom;
    auto width = firstItem->width();
    auto height = firstItem->height();

    nLeft = nRight  = static_cast<int>(rectref.center().x());
    nTop  = nBottom = static_cast<int>(rectref.center().y());
    auto pt = rectref.center();
    if ( alignType == HORZEVEN_ALIGN || alignType == VERTEVEN_ALIGN ){
        std::vector< BBoxSort  > sorted;
        for (auto & item : selectedItems()) {
            auto g = qgraphicsitem_cast<QGraphicsItemGroup*>(item->parentItem());
            if ( g )
                continue;
            sorted.emplace_back(BBoxSort(item,item->mapRectToScene(item->boundingRect()),alignType));
        }
        //sort bbox by anchors
        std::sort(sorted.begin(), sorted.end());

        auto len = static_cast<unsigned int>(sorted.size());

        //overall bboxes span
        auto dist = static_cast<float>((sorted.back().max()-sorted.front().min()));
        //space eaten by bboxes
        float span = 0;
        for (unsigned int i = 0; i < len; i++)
        {
            span += static_cast<float>(sorted[i].extent());
        }
        //new distance between each bbox
        float step = (dist - span) / (len - 1);
        auto pos = static_cast<float>(sorted.front().min());
        for (auto it (sorted.begin()); it < sorted.end(); ++it )
        {
            {
                QPointF t;
                if ( alignType == HORZEVEN_ALIGN )
                    t.setX(static_cast<qreal>(pos) - it->min());
                else
                    t.setY(static_cast<qreal>(pos) - it->min());
                it->item_->moveBy(t.x(),t.y());
                emit itemMoved(qgraphicsitem_cast<GraphicsItem*>(it->item_),t);
                qgraphicsitem_cast<GraphicsItem*>(it->item_)->updateWidget();
            }
            pos += static_cast<float>(it->extent());
            pos += step;
        }

        return;
    }

    int i = 0;
    for (auto & item : selectedItems()) {
        auto g = qgraphicsitem_cast<QGraphicsItemGroup*>(item->parentItem());
        if ( g )
            continue;
        auto rectItem = item->mapRectToScene( item->boundingRect() );
        auto ptNew = rectItem.center();
        switch ( alignType ){
        case UP_ALIGN:
            ptNew.setY(nTop + (rectItem.height()-rectref.height())/2);
            break;
        case HORZ_ALIGN:
            ptNew.setY(pt.y());
            break;
        case VERT_ALIGN:
            ptNew.setX(pt.x());
            break;
        case DOWN_ALIGN:
            ptNew.setY(nBottom-(rectItem.height()-rectref.height())/2);
            break;
        case LEFT_ALIGN:
            ptNew.setX(nLeft-(rectref.width()-rectItem.width())/2);
            break;
        case RIGHT_ALIGN:
            ptNew.setX(nRight+(rectref.width()-rectItem.width())/2);
            break;
        case CENTER_ALIGN:
            ptNew=pt;
            break;
        case HORZEVEN_ALIGN:
            break;
        case VERTEVEN_ALIGN:
            break;
        case ALL_ALIGN:
        {
            auto aitem = qgraphicsitem_cast<GraphicsItem*>(item);
            if ( aitem ){
                qreal fx = width / aitem->width();
                qreal fy = height / aitem->height();
                if ( fx == 1.0 && fy == 1.0 ) break;
                aitem->stretch(RightBottom,fx,fy,aitem->opposite(RightBottom));
                aitem->updateCoordinate();
                emit itemResize(aitem,RightBottom,QPointF(fx,fy));
            }
        }
            break;
        case WIDTH_ALIGN:
        {
            auto aitem = qgraphicsitem_cast<GraphicsItem*>(item);
            if ( aitem ){
                qreal fx = width / aitem->width();
                if ( fx == 1.0 ) break;
                aitem->stretch(Right,fx,1,aitem->opposite(Right));
                aitem->updateCoordinate();
                emit itemResize(aitem,Right,QPointF(fx,1));
            }
        }
            break;

        case HEIGHT_ALIGN:
        {
            auto aitem = qgraphicsitem_cast<GraphicsItem*>(item);
            if ( aitem ){

                qreal fy = height / aitem->height();
                if (fy == 1.0 ) break ;
                aitem->stretch(Bottom,1,fy,aitem->opposite(Bottom));
                aitem->updateCoordinate();
                emit itemResize(aitem,Bottom,QPointF(1,fy));
            }
        }
            break;
        }
        auto ptLast= rectItem.center();
        auto ptMove = ptNew - ptLast;
        if ( !ptMove.isNull()){
            item->moveBy(ptMove.x(),ptMove.y());
            emit itemMoved(qgraphicsitem_cast<GraphicsItem*>(item),ptMove);
            qgraphicsitem_cast<GraphicsItem*>(item)->updateCoordinate();
        }
        i++;
    }
}

void DrawScene::mouseEvent(QGraphicsSceneMouseEvent *mouseEvent)
{
    switch( mouseEvent->type() )
    {
    case QEvent::GraphicsSceneMousePress:
        QGraphicsScene::mousePressEvent(mouseEvent);
        break;
    case QEvent::GraphicsSceneMouseMove:
        QGraphicsScene::mouseMoveEvent(mouseEvent);
        break;
    case QEvent::GraphicsSceneMouseRelease:
        QGraphicsScene::mouseReleaseEvent(mouseEvent);
        break;
    default:break;
    }
}

GraphicsItemGroup *DrawScene::createGroup(const QList<QGraphicsItem *> &items,bool isAdd)
{
    // Build a list of the first item's ancestors
    QList<QGraphicsItem *> ancestors;
    int n = 0;
    //QPointF pt = items.first()->pos();
    if (!items.isEmpty()) {
        QGraphicsItem *parent = items.at(n++);
        while ((parent = parent->parentItem()))
            ancestors.append(parent);
    }

    // Find the common ancestor for all items
    QGraphicsItem *commonAncestor = nullptr;
    if (!ancestors.isEmpty()) {
        while (n < items.size()) {
            int commonIndex = -1;
            QGraphicsItem *parent = items.at(n++);
            do {
                int index = ancestors.indexOf(parent, qMax(0, commonIndex));
                if (index != -1) {
                    commonIndex = index;
                    break;
                }
            } while ((parent = parent->parentItem()));

            if (commonIndex == -1) {
                commonAncestor = nullptr;
                break;
            }

            commonAncestor = ancestors.at(commonIndex);
        }
    }

    // Create a new group at that level
    auto group = new GraphicsItemGroup(commonAncestor);
    if(!group)return nullptr;

    group->setFlag(QGraphicsItem::ItemIsMovable, true);
    group->setFlag(QGraphicsItem::ItemIsSelectable, true);
    group->setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);
    group->setAcceptHoverEvents(true);

    if (!commonAncestor && isAdd )
        addItem(group);

    for (auto & item: items){
        item->setSelected(false);
        auto g = dynamic_cast<QGraphicsItemGroup*>(item->parentItem());
        if ( !g && !item->parentItem())
            group->addToGroup(item);
    }

    return group;
}

void DrawScene::destroyGroup(QGraphicsItemGroup *group)
{
    group->setSelected(false);
    for (auto & item: group->childItems()){
        item->setSelected(true);
        group->removeFromGroup(item);
    }
    removeItem(group);
    delete group;
}

int DrawScene::generateId()
{
    return mIndexer.generate();
}

int DrawScene::reinstateId()
{
    return mIndexer.reinstate();
}

void DrawScene::drawBackground(QPainter *painter, const QRectF &rect)
{   
    QGraphicsScene::drawBackground(painter,rect);
    painter->fillRect(sceneRect(),Qt::white);
    if( m_grid ){
        m_grid->paintGrid(painter,sceneRect().toRect());
    }

    if(m_Root)
    {
        auto mRect = sceneRect();
        m_Root->setSize(mRect.size().toSize());
    }
}

void DrawScene::mousePressEvent(QGraphicsSceneMouseEvent *mouseEvent)
{

    auto tool = DrawTool::findTool( DrawTool::c_drawShape );
    if ( tool )
        tool->mousePressEvent(mouseEvent,this);
}

void DrawScene::mouseMoveEvent(QGraphicsSceneMouseEvent *mouseEvent)
{
    auto tool = DrawTool::findTool( DrawTool::c_drawShape );
    if ( tool )
        tool->mouseMoveEvent(mouseEvent,this);
}

void DrawScene::mouseReleaseEvent(QGraphicsSceneMouseEvent *mouseEvent)
{
    auto tool = DrawTool::findTool( DrawTool::c_drawShape );
    if ( tool )
        tool->mouseReleaseEvent(mouseEvent,this);
}

void DrawScene::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *mouseEvet)
{
    auto tool = DrawTool::findTool( DrawTool::c_drawShape );
    if ( tool )
        tool->mouseDoubleClickEvent(mouseEvet,this);

}

void DrawScene::keyPressEvent(QKeyEvent *e)
{
    qreal dx=0,dy=0;
    m_moved = false;

    switch( e->key())
    {
    case Qt::Key_Up:
        dx = 0;
        dy = -1;
        m_moved = true;
        break;
    case Qt::Key_Down:
        dx = 0;
        dy = 1;
        m_moved = true;
        break;
    case Qt::Key_Left:
        dx = -1;
        dy = 0;
        m_moved = true;
        break;
    case Qt::Key_Right:
        dx = 1;
        dy = 0;
        m_moved = true;
        break;
    }
    m_dx += dx;
    m_dy += dy;
    if ( m_moved )
        for (auto & item: selectedItems()) {
            item->moveBy(dx,-dy);
            auto gItem = qgraphicsitem_cast<GraphicsItem*>(item);
            if(gItem)
            {
                gItem->updateWidget();
            }
        }

    updateRelations();
    emit updateScene();

    QGraphicsScene::keyPressEvent(e);
}

void DrawScene::keyReleaseEvent(QKeyEvent *e)
{
    if (m_moved && selectedItems().count()>0)
        emit itemMoved(nullptr,QPointF(m_dx,-m_dy));
    m_dx=m_dy=0;
    QGraphicsScene::keyReleaseEvent(e);
}

void DrawScene::updateRelations()
{
    for(auto &item : items())
    {
        if(typeid(*item) != typeid (GraphicsItemGroup) && item->type() != GraphicsItem::Type)
            continue;

        if(item->parentItem() && typeid (item->parentItem()) == typeid(GraphicsItemGroup))
            continue;

        auto lastSize = QSizeF(INT_MAX , INT_MAX);

        QGraphicsItem* parentItem = nullptr;

        for(auto &parent : item->collidingItems(Qt::ContainsItemBoundingRect))
        {
            if(item == parent)
                continue;

            if(parent->type() != GraphicsItem::Type)
                continue;

            /*auto gParent = dynamic_cast<GraphicsItem*>(parent);
            if(gParent)
            {
                auto pWidget = A661::Managers::A661Manager::getInstance()->getDefinition()->getLayerByIndex(0)->getWidgetByIndent(gParent->getWidget()->getIdent());
                if(pWidget)
                {
                    if(!pWidget->getIsContainer())
                        continue;
                }
            }*/

            auto parentRect = parent->boundingRect();

            auto parentArea = parentRect.width() * parentRect.height();
            auto lastSizeArea = lastSize.width() * lastSize.height();

            if(parentArea < lastSizeArea)
            {
                parentItem = parent;
                lastSize = parentRect.size();
            }
        }

        auto groupParent = false;
        if(item->parentItem() && typeid(*item->parentItem()) == typeid(GraphicsItemGroup))
        {
            groupParent = true;
        }

        if(!groupParent && parentItem != item->parentItem())
        {
            if(parentItem == nullptr)
            {
                if(typeid(*item) == typeid(GraphicsItemGroup))
                    item->setPos(item->pos() + item->parentItem()->pos());
                else
                    item->setPos(item->scenePos());
            }
            else
            {
                if(typeid(*item) == typeid(GraphicsItemGroup))
                    item->setPos(item->pos() - parentItem->pos());
                else
                    item->setPos(item->scenePos() - parentItem->scenePos());
            }
            item->setParentItem(parentItem);
        }


        auto groupItem = qgraphicsitem_cast<GraphicsItemGroup*>(item);
        if(groupItem)
        {
            groupItem->updateCoordinate();
        }

        auto graphicItem = qgraphicsitem_cast<GraphicsItem*>(item);
        if(graphicItem)
        {
            graphicItem->updateCoordinate();
        }
    }

    auto drawView = dynamic_cast<DrawView*>(this->view());
    if(drawView)
    {
        if(drawView->isServer())
            BTreeServerModel::getInstance()->updateTree(items());
        else
            BTreeModel::getInstance()->updateTree(items());

        emit updateScene();
    }
}
