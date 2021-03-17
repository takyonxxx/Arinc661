#include "bdrawobj.h"
#include <QLinearGradient>
#include <QRadialGradient>
#include <QCursor>
#include <QDebug>
#include <QGraphicsEffect>
#include <QMatrix4x4>
#include <QGraphicsTransform>
#include <QStyle>
#include <QGraphicsView>
#include <QStyleOptionGraphicsItem>
#include "bdrawscene.h"
#include "bpropertycontroller.h"

int Indexer::currentRow{0};

int Indexer::generate()
{
    auto mDefinition = A661::Managers::A661Manager::getInstance()->getDefinition();
    auto doesIdExist = mDefinition->getLayerByIndex(0)->doesWidgetExist(QString::number(currentId));

    if(!doesIdExist)
    {
        return currentId;
    }

    currentId++;
    return generate();
}

int Indexer::reinstate()
{
    return currentId--;
}

ShapeMimeData::ShapeMimeData(QList<QGraphicsItem *> items)
{
    for (auto & item: items ) {
        auto sp = qgraphicsitem_cast<AbstractShape*>(item);
        m_items.append(sp);
    }
}
ShapeMimeData::~ShapeMimeData()
{
    m_items.clear();
}

QList<QGraphicsItem *> ShapeMimeData::items() const
{
    return m_items;
}

GraphicsItem::GraphicsItem(QGraphicsItem *parent)
    :AbstractShapeType<QGraphicsItem>(parent)
{
    /*QGraphicsDropShadowEffect *effect = new QGraphicsDropShadowEffect;
    effect->setBlurRadius(4);
    setGraphicsEffect(effect);*/

    setFlag(QGraphicsItem::ItemIsMovable, true);
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);
    this->setAcceptHoverEvents(true);

    // handles
    m_handles.reserve(Left);
    for (int i = LeftTop; i <= Left; ++i) {
        auto shr = new SizeHandleRect(this,i);
        m_handles.push_back(shr);
    }
}

bool GraphicsItem::getIsRotatable() const
{
    return isRotatable_;
}

void GraphicsItem::setIsRotatable(bool isRotatable)
{
    isRotatable_ = isRotatable;
}

void GraphicsItem::updatehandles()
{
    const QRectF &geom = this->boundingRect();
    
    auto hend =  m_handles.end();
    for (auto it = m_handles.begin(); it != hend; ++it) {
        SizeHandleRect *hndl = *it;;
        switch (hndl->dir()) {
        case LeftTop:
            hndl->move(geom.x() , geom.y() );
            break;
        case Top:
            hndl->move(geom.x() + geom.width() / 2 , geom.y() );
            break;
        case RightTop:
            hndl->move(geom.x() + geom.width() , geom.y() );
            break;
        case Right:
            hndl->move(geom.x() + geom.width() , geom.y() + geom.height() / 2 );
            break;
        case RightBottom:
            hndl->move(geom.x() + geom.width() , geom.y() + geom.height() );
            break;
        case Bottom:
            hndl->move(geom.x() + geom.width() / 2 , geom.y() + geom.height() );
            break;
        case LeftBottom:
            hndl->move(geom.x(), geom.y() + geom.height());
            break;
        case Left:
            hndl->move(geom.x(), geom.y() + geom.height() / 2);
            break;
        default:
            break;
        }
    }
}

void GraphicsItem::contextMenuEvent(QGraphicsSceneContextMenuEvent *event)
{
    Q_UNUSED(event);
}

QVariant GraphicsItem::itemChange(QGraphicsItem::GraphicsItemChange change, const QVariant &value)
{
    if ( change == QGraphicsItem::ItemSelectedHasChanged ) {
        auto g = dynamic_cast<QGraphicsItemGroup*>(parentItem());
        if (!g)
            setState(value.toBool() ? SelectionHandleActive : SelectionHandleOff);
        else{
            setSelected(false);
            return QVariant::fromValue<bool>(false);
        }
    }

    return QGraphicsItem::itemChange(change, value);
}

GraphicsItemGroup::GraphicsItemGroup(QGraphicsItem *parent)
    :AbstractShapeType <QGraphicsItemGroup>(parent),
      m_parent(parent)
{
    itemsBoundingRect = QRectF();
    // handles
    m_handles.reserve(Left);
    for (int i = LeftTop; i <= Left; ++i) {
        auto shr = new SizeHandleRect(this, i);
        m_handles.push_back(shr);
    }
}


QRectF GraphicsItemGroup::boundingRect() const
{
    return itemsBoundingRect;
}

void GraphicsItemGroup::setProxyRotation(qreal rotation)
{
    for (auto & item: childItems()) {
        auto ab = qgraphicsitem_cast<GraphicsItem*>(item);
        if (ab && !qgraphicsitem_cast<SizeHandleRect*>(ab))
        {
            ab->setProxyRotation(-1*rotation);
        }
    }
}

QGraphicsItem *GraphicsItemGroup::duplicate() const
{
    GraphicsItemGroup *item = nullptr;
    QList<QGraphicsItem*> copylist = duplicateItems();
    item = createGroup(copylist);
    item->setPos(pos().x(),pos().y());
    item->setPen(pen());
    item->setBrush(brush());
    item->setTransform(transform());
    item->setTransformOriginPoint(transformOriginPoint());
    item->setRotation(rotation());
    item->setScale(scale());
    item->setZValue(zValue()+0.1);
    item->updateCoordinate();
    item->m_width = m_width;
    item->m_height = m_height;
    return item;
}

void GraphicsItemGroup::control(int dir, const QPointF &delta)
{
    Q_UNUSED(delta)
    //QPointF local = mapFromParent(delta);
    if ( dir < Left ) return ;
    if ( dir == 9 ) {

    }
    updatehandles();
}

void GraphicsItemGroup::stretch(int handle, double sx, double sy, const QPointF &origin)
{
    QTransform trans ;
    switch (handle) {
    case Right:
    case Left:
        sy = 1;
        break;
    case Top:
    case Bottom:
        sx = 1;
        break;
    default:
        break;
    }

    for (auto & item: childItems()) {
        auto ab = qgraphicsitem_cast<GraphicsItem*>(item);
        if (ab && !qgraphicsitem_cast<SizeHandleRect*>(ab))
        {
            ab->stretch(handle,sx,sy,ab->mapFromParent(origin));
            ab->updateWidget();
        }
    }

    trans.translate(origin.x(),origin.y());
    trans.scale(sx,sy);
    trans.translate(-origin.x(),-origin.y());

    prepareGeometryChange();
    itemsBoundingRect = trans.mapRect(m_initialRect);
    m_width = itemsBoundingRect.width();
    m_height = itemsBoundingRect.height();
    updatehandles();
}

void GraphicsItemGroup::updateCoordinate()
{
    QPointF pt1,pt2,delta;
    if (itemsBoundingRect.isNull() )
        itemsBoundingRect = QGraphicsItemGroup::boundingRect();

    pt1 = mapToScene(transformOriginPoint());
    pt2 = mapToScene(itemsBoundingRect.center());
    delta = pt1 - pt2;
    m_initialRect = itemsBoundingRect;
    m_width = itemsBoundingRect.width();
    m_height = itemsBoundingRect.height();
    setTransform(transform().translate(delta.x(),delta.y()));
    setTransformOriginPoint(itemsBoundingRect.center());
    moveBy(-delta.x(),-delta.y());

    for (auto & item: childItems()) {
        auto ab = qgraphicsitem_cast<GraphicsItem*>(item);
        if (ab && !qgraphicsitem_cast<SizeHandleRect*>(ab))
        {
            ab->updateCoordinate();
            ab->setProxyRotation(rotation());
        }
    }
    updatehandles();
}

GraphicsItemGroup *GraphicsItemGroup::createGroup(const QList<QGraphicsItem *> &items) const
{
    // Build a list of the first item's ancestors
    QList<QGraphicsItem *> ancestors;
    int n = 0;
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
            auto parent = items.at(n++);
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
    for (auto & item: items){
        item->setSelected(false);
        auto g = dynamic_cast<QGraphicsItemGroup*>(item->parentItem());
        if ( !g )
            group->addToGroup(item);
    }

    return group;
}

QList<QGraphicsItem *> GraphicsItemGroup::duplicateItems() const
{
    QList<QGraphicsItem*> copylist ;
    for (auto & shape : childItems() ) {
        auto ab = qgraphicsitem_cast<GraphicsItem*>(shape);
        if ( ab && !qgraphicsitem_cast<SizeHandleRect*>(ab)){
            auto cp = ab->duplicate();
            copylist.append(cp);
        }
    }
    return copylist;
}

void GraphicsItemGroup::updatehandles()
{
    const QRectF &geom = this->boundingRect();

    auto hend =  m_handles.end();
    for (auto it = m_handles.begin(); it != hend; ++it) {
        SizeHandleRect *hndl = *it;
        switch (hndl->dir()) {
        case LeftTop:
            hndl->move(geom.x() , geom.y() );
            break;
        case Top:
            hndl->move(geom.x() + geom.width() / 2 , geom.y() );
            break;
        case RightTop:
            hndl->move(geom.x() + geom.width() , geom.y() );
            break;
        case Right:
            hndl->move(geom.x() + geom.width() , geom.y() + geom.height() / 2 );
            break;
        case RightBottom:
            hndl->move(geom.x() + geom.width() , geom.y() + geom.height() );
            break;
        case Bottom:
            hndl->move(geom.x() + geom.width() / 2 , geom.y() + geom.height() );
            break;
        case LeftBottom:
            hndl->move(geom.x(), geom.y() + geom.height());
            break;
        case Left:
            hndl->move(geom.x(), geom.y() + geom.height() / 2);
            break;
        case 9:
            hndl->move(transformOriginPoint().x(),transformOriginPoint().y());
            break;
        default:
            break;
        }
    }
}

QVariant GraphicsItemGroup::itemChange(QGraphicsItem::GraphicsItemChange change, const QVariant &value)
{
    if ( change == QGraphicsItem::ItemSelectedHasChanged ) {
        auto g = dynamic_cast<QGraphicsItemGroup*>(parentItem());
        if (!g)
            setState(value.toBool() ? SelectionHandleActive : SelectionHandleOff);
        else{
            setSelected(false);
            return QVariant::fromValue<bool>(false);
        }
        if( value.toBool()){
            updateCoordinate();
        }
    }

    return QGraphicsItemGroup::itemChange(change, value);
}

void GraphicsItemGroup::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(widget);

    if (option->state & QStyle::State_Selected)
        qt_graphicsItem_highlightSelected(this, painter, option);
}

GraphicsPolygonItem::GraphicsPolygonItem(QGraphicsItem *parent)
    :GraphicsItem(parent)
{
    // handles
    m_points.clear();
    m_pen = QPen(Qt::black);
}

QRectF GraphicsPolygonItem::boundingRect() const
{
    return shape().controlPointRect();
}

QPainterPath GraphicsPolygonItem::shape() const
{
    QPainterPath path;
    path.addPolygon(m_points);
    path.closeSubpath();
    return qt_graphicsItem_shapeFromPath(path,pen());
}

void GraphicsPolygonItem::addPoint(const QPointF &point)
{
    m_points.append(mapFromScene(point));
    int dir = m_points.count();
    auto shr = new SizeHandleRect(this, dir+Left, true);
    shr->setState(SelectionHandleActive);
    m_handles.push_back(shr);
}

void GraphicsPolygonItem::control(int dir, const QPointF &delta)
{
    QPointF pt = mapFromScene(delta);
    if ( dir <= Left ) return ;
    m_points[dir - Left -1] = pt;
    prepareGeometryChange();
    m_localRect = m_points.boundingRect();
    m_width = m_localRect.width();
    m_height = m_localRect.height();
    m_initialPoints = m_points;
    updatehandles();
}

void GraphicsPolygonItem::controlProperty(int dir, const QPointF &delta)
{
    auto pt = mapFromScene(delta);
    m_points[dir] = pt;
    prepareGeometryChange();
    m_localRect = m_points.boundingRect();
    m_width = m_localRect.width();
    m_height = m_localRect.height();
    m_initialPoints = m_points;
    updatehandles();
}

void GraphicsPolygonItem::stretch(int handle, double sx, double sy, const QPointF &origin)
{
    QTransform trans;
    switch (handle) {
    case Right:
    case Left:
        sy = 1;
        break;
    case Top:
    case Bottom:
        sx = 1;
        break;
    default:
        break;
    }
    trans.translate(origin.x(),origin.y());
    trans.scale(sx,sy);
    trans.translate(-origin.x(),-origin.y());

    prepareGeometryChange();
    m_points = trans.map(m_initialPoints);
    m_localRect = m_points.boundingRect();
    m_width = m_localRect.width();
    m_height = m_localRect.height();
    updatehandles();
}

void GraphicsPolygonItem::updateCoordinate()
{

    QPointF pt1,pt2,delta;
    auto pts = mapToScene(m_points);
    if (parentItem() == nullptr)
    {
        pt1 = mapToScene(transformOriginPoint());
        pt2 = mapToScene(boundingRect().center());
        delta = pt1 - pt2;

        for (int i = 0; i < pts.count() ; ++i )
            pts[i]+=delta;

        prepareGeometryChange();

        m_points = mapFromScene(pts);
        m_localRect = m_points.boundingRect();
        m_width = m_localRect.width();
        m_height = m_localRect.height();

        setTransform(transform().translate(delta.x(),delta.y()));
        //setTransformOriginPoint(boundingRect().center());
        moveBy(-delta.x(),-delta.y());
        setTransform(transform().translate(-delta.x(),-delta.y()));
        updatehandles();
    }
    m_initialPoints = m_points;

}

void GraphicsPolygonItem::endPoint(const QPointF & point)
{
    Q_UNUSED(point);
    int nPoints = m_points.count();
    if( nPoints > 2 && (m_points[nPoints-1] == m_points[nPoints-2] ||
                        (static_cast<size_t>(m_points[nPoints-1].x() - 1 )== static_cast<size_t>(m_points[nPoints-2].x()) &&
                         static_cast<size_t>(m_points[nPoints-1].y()) == static_cast<size_t>(m_points[nPoints-2].y())))){
        delete m_handles[static_cast<size_t>(Left + nPoints-1)];
        m_points.remove(nPoints-1);
        m_handles.resize(static_cast<size_t>(Left + nPoints-1));
    }
    m_initialPoints = m_points;
}

QGraphicsItem *GraphicsPolygonItem::duplicate() const
{
    auto item = new GraphicsPolygonItem( );
    item->m_width = width();
    item->m_height = height();
    item->m_points = m_points;

    for ( int i = 0 ; i < m_points.size() ; ++i ){
        item->m_handles.push_back(new SizeHandleRect(item,Left+i+1,true));
    }

    item->setPos(pos().x(),pos().y());
    item->setPen(pen());
    item->setBrush(brush());
    item->setTransform(transform());
    item->setTransformOriginPoint(transformOriginPoint());
    item->setRotation(rotation());
    item->setScale(scale());
    item->setZValue(zValue()+0.1);
    item->updateCoordinate();
    return item;
}

void GraphicsPolygonItem::updatehandles()
{
    GraphicsItem::updatehandles();

    for ( int i = 0 ; i < m_points.size() ; ++i ){
        m_handles[static_cast<int>(Left+i)]->move(m_points[i].x() ,m_points[i].y() );
    }
}

void GraphicsPolygonItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    auto c = brushColor();
    QLinearGradient result(boundingRect().topLeft(), boundingRect().topRight());
    result.setColorAt(0, c.dark(150));
    result.setColorAt(0.5, c.light(200));
    result.setColorAt(1, c.dark(150));
    painter->setBrush(result);

    painter->setPen(pen());
    painter->drawPolygon(m_points);

    if (option->state & QStyle::State_Selected)
        qt_graphicsItem_highlightSelected(this, painter, option);
}

QPolygonF GraphicsPolygonItem::points() const
{
    return m_points;
}

