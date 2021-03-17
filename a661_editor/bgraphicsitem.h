#ifndef BARINCGRAPHICITEM_H
#define BARINCGRAPHICITEM_H

#include "bdrawobj.h"

class BTreeModel;
class BPropertyController;
class BArincLineItem;

class BGraphicsItem : public GraphicsItem
{
public:
    BGraphicsItem(QGraphicsItem * parent = nullptr );
    virtual ~BGraphicsItem() override{delete mWidget; delete proxy_; delete mGraphicWidget;}

    void setWidget(QGraphicsScene* , WidgetDefinition* getGraphicWidget ) Q_DECL_OVERRIDE;
    WidgetDefinition *getWidget() const Q_DECL_OVERRIDE;

    QPainterPath shape() const Q_DECL_OVERRIDE;
    virtual QRectF boundingRect() const Q_DECL_OVERRIDE;
    void control(int , const QPointF & ) Q_DECL_OVERRIDE;
    void stretch(int  , double  , double  , const QPointF & ) Q_DECL_OVERRIDE;
    void updateCoordinate() Q_DECL_OVERRIDE;   

    void setSize(const QSize &) Q_DECL_OVERRIDE;
    QGraphicsItem *duplicate() const Q_DECL_OVERRIDE;    
    BWidgetArinc *getGraphicWidget() const Q_DECL_OVERRIDE;
    QGraphicsProxyWidget *proxy() const Q_DECL_OVERRIDE;
    void updateWidget() override;
    void setProxyRotation(qreal )Q_DECL_OVERRIDE;
    void setProxyZValue(qreal )Q_DECL_OVERRIDE;

protected:
    void updatehandles() Q_DECL_OVERRIDE;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)  Q_DECL_OVERRIDE;
    QVariant itemChange(QGraphicsItem::GraphicsItemChange , const QVariant &)Q_DECL_OVERRIDE;

    qreal m_fRatioX{};
    qreal m_fRatioY{};
    QRectF m_initialRect{};
    QPointF opposite_{};
    QPointF m_originPoint{};

private:    
    QGraphicsProxyWidget *proxy_{};
    BWidgetArinc *mGraphicWidget{};
    int handle_{};
    WidgetDefinition* mWidget;
};


#endif // BARINCGRAPHICITEM_H
