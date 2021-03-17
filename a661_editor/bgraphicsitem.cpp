#include "bgraphicsitem.h"
#include "bpropertycontroller.h"
#include "btreemodel.h"
#include "bgraphicslineitem.h"
#include "bdrawview.h"

#include <QFormLayout>

BGraphicsItem::BGraphicsItem(QGraphicsItem *parent)
    :GraphicsItem(parent)
    ,m_fRatioX(1/10.0)
    ,m_fRatioY(1/3.0)
    ,proxy_(nullptr)
    ,mGraphicWidget(nullptr)
    ,handle_(0)
    ,mWidget(nullptr)
{
    QRect rect(1,1,1,1);
    prepareGeometryChange();

    m_width = rect.width();
    m_height = rect.height();
    m_initialRect = rect;
    m_localRect = rect;
    m_originPoint = QPointF(0,0);

    updatehandles();

    installEventFilter(this);
}

void BGraphicsItem::setWidget(QGraphicsScene *scene, WidgetDefinition* widget)
{
    this->mWidget = widget;

    if(proxy_)
    {
        scene->removeItem(proxy_);
        proxy_->deleteLater();
        proxy_ = nullptr;
    }

    mGraphicWidget = new BWidgetArinc();
    mGraphicWidget->setParent(this);

    mGraphicWidget->setWidget(widget->getTypeId(), widget->getName());

    scene->addWidget(mGraphicWidget);

    proxy_ = proxy_->createProxyForChildWidget(mGraphicWidget);
    proxy_->setAcceptHoverEvents(true);
    proxy_->setParent(this);
    proxy_->setZValue(this->zValue() - 0.1);
    proxy_->setTransform(transform().scale(1,-1));
}

void BGraphicsItem::setSize(const QSize &size)
{
    if(mGraphicWidget != nullptr)
    {
        mGraphicWidget->setSize(size);
        this->setWidth(size.width());
        this->setHeight(size.height());
    }
}

QGraphicsItem *BGraphicsItem::duplicate() const
{
    auto drawScene = dynamic_cast<DrawScene*>(scene());
    auto item = new BGraphicsItem();
    item->m_width = m_width;
    item->m_height = m_height;
    item->setSize(QSize(static_cast<int>(m_width),static_cast<int>(m_height)));
    item->setPos(pos());
    item->setPen(pen());
    item->setBrush(brush());
    item->setTransform(transform());
    item->setTransformOriginPoint(transformOriginPoint());
    item->setRotation(rotation());
    item->setScale(scale());
    item->setZValue(zValue());
    item->m_fRatioY = m_fRatioY;
    item->m_fRatioX = m_fRatioX;
    item->setWidget(scene(), mWidget);

    item->updateCoordinate();
    return item;
}

QRectF BGraphicsItem::boundingRect() const
{
    return m_localRect;
}

QPainterPath BGraphicsItem::shape() const
{
    QPainterPath path;
    double rx,ry;
    if(m_fRatioX<=0)
        rx=0;
    else {
        rx = m_width * m_fRatioX + 0.5;
    }
    if ( m_fRatioY <=0 )
        ry = 0;
    else
        ry = m_height * m_fRatioY + 0.5;

    path.addRect(rect());
    return path;
}

void BGraphicsItem::control(int dir, const QPointF & delta)
{
    auto local = mapFromParent(delta);
    switch (dir) {
    case 9:
    {
        auto delta1 = rect();
        int y = static_cast<int>(local.y());
        if(y> delta1.center().y() )
            y = static_cast<int>(delta1.center().y());
        if(y<delta1.top())
            y= static_cast<int>(delta1.top());
        int H= static_cast<int>(delta1.height());
        if(H==0)
            H=1;
        m_fRatioY = std::abs((static_cast<qreal>((delta1.top()-y))))/H;
    }
        break;
    case 10:
    {
        auto delta1 = rect();
        int x = static_cast<int>(local.x());
        if(x < delta1.center().x() )
            x = static_cast<int>(delta1.center().x());
        if(x>delta1.right())
            x= static_cast<int>(delta1.right());
        int W= static_cast<int>(delta1.width());
        if(W==0)
            W=1;
        m_fRatioX = std::abs((static_cast<qreal>((delta1.right()-x))))/W;
        break;
    }
    case 11:
    {
        m_originPoint = local;
    }
        break;
    default:
        break;
    }
    prepareGeometryChange();
    updatehandles();
}

void BGraphicsItem::stretch(int handle , double sx, double sy, const QPointF & origin)
{
    QTransform trans  ;
    handle_= handle;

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

    opposite_ = origin;

    trans.translate(origin.x(),origin.y());
    trans.scale(sx,sy);
    trans.translate(-origin.x(),-origin.y());

    prepareGeometryChange();

    m_localRect = trans.mapRect(m_initialRect);
    m_width = m_localRect.width();
    m_height = m_localRect.height();
    updatehandles();
    updateWidget();
}

void BGraphicsItem::updateCoordinate()
{
    QPointF pt1,pt2,delta;

    pt1 = mapToScene(transformOriginPoint());
    pt2 = mapToScene(m_localRect.center());
    delta = pt1 - pt2;

    prepareGeometryChange();
    m_localRect = QRectF(-m_width/2,-m_height/2,m_width,m_height);
    m_width = m_localRect.width();
    m_height = m_localRect.height();
    setTransform(transform().translate(delta.x(),delta.y()));
    setTransformOriginPoint(m_localRect.center());
    moveBy(-delta.x(),-delta.y());
    setTransform(transform().translate(-delta.x(),-delta.y()));
    opposite_ = QPointF(1,1);

    updatehandles();
    updateWidget();

    m_initialRect = m_localRect;
}

void BGraphicsItem::updateWidget()
{
    if(mGraphicWidget && proxy_)
    {
        QSize currentsize = QSize(static_cast<int>(m_width), static_cast<int>(m_height));
        mGraphicWidget->setSize(currentsize);

        QPointF pos = mapToScene(m_localRect.bottomLeft()).toPoint();
        int x = static_cast<int>(pos.x());
        int y = static_cast<int>(pos.y());
        mGraphicWidget->move(x, y);
    }
}

void BGraphicsItem::setProxyZValue(qreal zValue)
{
    if(mGraphicWidget && proxy_)
    {
        proxy_->setZValue(zValue);
    }
}

void BGraphicsItem::setProxyRotation(qreal rotation)
{
    if(mGraphicWidget && proxy_)
    {
        proxy_->setRotation(-1*rotation);
    }
}

void BGraphicsItem::updatehandles()
{
    const QRectF &geom = this->boundingRect();

    auto hend =  m_handles.end();
    for (auto it = m_handles.begin(); it != hend; ++it) {
        SizeHandleRect *hndl = *it;
        hndl->setZValue(zValue());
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
            hndl->move(geom.x() + geom.width(), geom.y() + geom.height());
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

BWidgetArinc *BGraphicsItem::getGraphicWidget() const
{
    return mGraphicWidget;
}


QVariant BGraphicsItem::itemChange(QGraphicsItem::GraphicsItemChange change, const QVariant &value)
{  
    if(change == ItemSceneChange && scene())
    {
        if(proxy_)
        {
            auto gItem = dynamic_cast<GraphicsItem*>(proxy_->parent());
            if(gItem)
            {
                auto defination = BTreeModel::getInstance()->getDefinition();
                if(mWidget)
                {
                    auto layer = defination->getLayerByIndex(0);
                    if(layer)
                        layer->removeWidget(mWidget);
                }
            }
            scene()->removeItem(proxy_);
        }
    }

    return GraphicsItem::itemChange(change, value);
}

WidgetDefinition *BGraphicsItem::getWidget() const
{
    return mWidget;
}

QGraphicsProxyWidget *BGraphicsItem::proxy() const
{
    return proxy_;
}

void BGraphicsItem::paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*)
{

    painter->setPen(Qt::blue);
    painter->drawLine(QLine(QPoint(static_cast<int>(opposite_.x()-6), static_cast<int>(opposite_.y())),
                            QPoint(static_cast<int>(opposite_.x()+6), static_cast<int>(opposite_.y()))));

    painter->drawLine(QLine(QPoint(static_cast<int>(opposite_.x()), static_cast<int>(opposite_.y()-6)),
                            QPoint(static_cast<int>(opposite_.x()), static_cast<int>(opposite_.y()+6))));
}
