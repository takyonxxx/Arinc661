#include "bgraphicslineitem.h"
#include "bpropertycontroller.h"
#include "btreemodel.h"
#include "bdrawscene.h"
#include <QPainter>
#include <QDebug>

BGraphicsLineItem::BGraphicsLineItem(QGraphicsItem *parent)
    :GraphicsPolygonItem(parent)
{
    mWidget = nullptr;
    m_pen = QPen(Qt::black);
    m_pen.setWidth(3);
    // handles
    m_handles.reserve(Left);

    auto hend =  m_handles.end();
    for (auto it = m_handles.begin(); it != hend; ++it)
        delete (*it);
    m_handles.clear();
}

void BGraphicsLineItem::setWidget(QGraphicsScene *scene, WidgetDefinition* widget)
{
    this->mWidget = widget;
}

QPainterPath BGraphicsLineItem::shape() const
{
    QPainterPath path;
    if ( m_points.size() > 1 ){
        path.moveTo(m_points.at(0));
        path.lineTo(m_points.at(1));
    }
    return qt_graphicsItem_shapeFromPath(path,pen());
}

QRectF BGraphicsLineItem::boundingRect() const
{
    QRectF rect = shape().controlPointRect();
    QRectF result =  QRectF(static_cast<int>(rect.x()),
                            static_cast<int>(rect.y()),
                            static_cast<int>(rect.width()),
                            static_cast<int>(rect.height()));

    return result;
}

QGraphicsItem *BGraphicsLineItem::duplicate() const
{
    auto drawScene = dynamic_cast<DrawScene*>(scene());

    auto arincLineItem = new BGraphicsLineItem();
    arincLineItem->m_width = width();
    arincLineItem->m_height = height();
    arincLineItem->m_points = m_points;
    arincLineItem->m_initialPoints = m_initialPoints;
    arincLineItem->setPos(pos().x(),pos().y());
    arincLineItem->setPen(pen());
    arincLineItem->setBrush(brush());
    arincLineItem->setTransform(transform());
    arincLineItem->setTransformOriginPoint(transformOriginPoint());
    arincLineItem->setRotation(rotation());
    arincLineItem->setScale(scale());
    arincLineItem->setZValue(zValue()+0.1);
    arincLineItem->updateCoordinate();
    arincLineItem->setWidget(drawScene, mWidget);
    return arincLineItem;
}

void BGraphicsLineItem::addPoint(const QPointF &point)
{
    m_points.append(mapFromScene(point));
    int dir = m_points.count();
    auto bDir = QRegExp(QString::number(dir), Qt::CaseInsensitive).exactMatch("1");
    auto shr = new SizeHandleRect(this, dir+Left, bDir);
    //shr->setState(SelectionHandleActive);
    m_handles.push_back(shr);
}


void BGraphicsLineItem::endPoint(const QPointF &point)
{
    Q_UNUSED(point);
    int nPoints = m_points.count();
    if( (nPoints > 2 && (m_points[nPoints-1] == m_points[nPoints-2] ||
                         static_cast<int>(m_points[nPoints-1].x() - 1) == static_cast<int>(m_points[nPoints-2].x() ))&&(
             static_cast<int>(m_points[nPoints-1].y()) == static_cast<int>(m_points[nPoints-2].y()))))
    {
        delete m_handles[static_cast<size_t>( nPoints-1)];
        m_points.remove(nPoints-1);
        m_handles.resize(static_cast<size_t>( nPoints-1));
    }
    m_initialPoints = m_points;
}

QPointF BGraphicsLineItem::opposite(int handle)
{
    QPointF pt;
    switch (handle) {
    case Right:
    case Left:
    case Top:
    case LeftTop:
    case RightTop:
        pt = m_handles[1]->pos();
        break;
    case RightBottom:
    case LeftBottom:
    case Bottom:
        pt = m_handles[0]->pos();
        break;
    }
    return pt;
}

void BGraphicsLineItem::stretch(int handle, double sx, double sy, const QPointF &origin)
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

void BGraphicsLineItem::updatehandles()
{
    for ( int i = 0 ; i < m_points.size() ; ++i ){
        m_handles[static_cast<size_t>(i)]->move(static_cast<qreal>(m_points[i].x()), static_cast<qreal>(m_points[i].y()));
    }
}

void BGraphicsLineItem::setColor(const QString &color)
{
    auto currentColor = color;
    m_pen.setColor(QColor(currentColor));
    update();
}

void BGraphicsLineItem::clearPoints()
{
    m_points.clear();
    auto hend =  m_handles.end();
    for (auto it = m_handles.begin(); it != hend; ++it)
        delete (*it);
    m_handles.clear();
}

WidgetDefinition *BGraphicsLineItem::getWidget() const
{
    return mWidget;
}

void BGraphicsLineItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);
    painter->setPen(pen());
    if ( m_points.size() > 1)
        painter->drawLine(m_points.at(0),m_points.at(1));
}

QVariant BGraphicsLineItem::itemChange(QGraphicsItem::GraphicsItemChange change, const QVariant &value)
{
    if(change == ItemSceneChange && scene())
    {
        auto defination = BTreeModel::getInstance()->getDefinition();
        if(mWidget)
        {
            auto layer = defination->getLayerByIndex(0);
            if(layer)
                layer->removeWidget(mWidget);
        }
    }

    return GraphicsItem::itemChange(change, value);
}

void BGraphicsLineItem::updateCoordinate()
{   
    auto m_Color   = getWidget()->getPropertyValueByName( A661_ColorIndex_TEXT);   
    setColor(m_Color);
    update();
}
