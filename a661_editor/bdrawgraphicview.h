#ifndef BDRAWGRAPHICVIEW_H
#define BDRAWGRAPHICVIEW_H
#include <QGraphicsView>

class GraphicsView : public QGraphicsView
{
    Q_OBJECT
public:
    GraphicsView(QWidget * parent ) : QGraphicsView{parent}
    {
        setDragMode(QGraphicsView::NoDrag);        
        setStyleSheet("background: transparent");
        setStyleSheet("border-width: 0px; border-style: solid");
        setContentsMargins(QMargins());
        setRenderHints(QPainter::Antialiasing);
        setRenderHints(QPainter::SmoothPixmapTransform);

        setVerticalScrollBarPolicy( Qt::ScrollBarAlwaysOff );
        setHorizontalScrollBarPolicy( Qt::ScrollBarAlwaysOff );
        setCacheMode(QGraphicsView::CacheBackground);
    }
    virtual void update(){}
protected:
    void wheelEvent(QWheelEvent*) override {}
    void keyPressEvent(QKeyEvent* e) override { QWidget::keyPressEvent(e); }
};
#endif // BDRAWGRAPHICVIEW_H
