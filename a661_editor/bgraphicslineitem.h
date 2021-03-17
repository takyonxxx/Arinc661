#ifndef BGRAPHICSLINEITEM_H
#define BGRAPHICSLINEITEM_H
#include "bdrawobj.h"

class BTreeModel;
class BGraphicsLineItem : public GraphicsPolygonItem
{
public:
    BGraphicsLineItem(QGraphicsItem * parent = nullptr);
    virtual ~BGraphicsLineItem() override{delete mWidget;}

    void setWidget(QGraphicsScene* , WidgetDefinition* getGraphicWidget ) Q_DECL_OVERRIDE;
    WidgetDefinition *getWidget() const Q_DECL_OVERRIDE;

    QRectF boundingRect() const Q_DECL_OVERRIDE;
    QPainterPath shape() const Q_DECL_OVERRIDE;
    QGraphicsItem *duplicate() const Q_DECL_OVERRIDE;
    void addPoint( const QPointF &  ) Q_DECL_OVERRIDE;
    void endPoint(const QPointF &  )Q_DECL_OVERRIDE;
    virtual QPointF opposite( int  )Q_DECL_OVERRIDE;
    void updateCoordinate() Q_DECL_OVERRIDE;
    int handleCount() const Q_DECL_OVERRIDE{ return static_cast<int>(m_handles.size() + Left);}
    void stretch ( int  , double  , double  , const QPointF &  )Q_DECL_OVERRIDE;
    QString displayName() const Q_DECL_OVERRIDE{ return tr("line"); }
    void setColor(const QString &);
    void clearPoints();

private:
    WidgetDefinition* mWidget;

protected:
    void updatehandles() Q_DECL_OVERRIDE;
    void paint(QPainter *, const QStyleOptionGraphicsItem *, QWidget *) Q_DECL_OVERRIDE;
     QVariant itemChange(QGraphicsItem::GraphicsItemChange , const QVariant &)Q_DECL_OVERRIDE;

};
#endif // BGRAPHICSLINEITEM_H
