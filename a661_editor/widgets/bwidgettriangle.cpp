#include "bwidgettriangle.h"
#include <QPainter>
#include <QPoint>
#include <QPainterPath>
#include <QBrush>
#include <QPolygon>
#include <QVector>
#include <QDebug>
#include "a661_editor/bpropertycontroller.h"

BWidgetTriangle::BWidgetTriangle(QWidget *parent)
    : QWidget(parent)
{
    filled_     = false;
    fillcolor_  = A661_ColorDEFAULT_INDEX;
    color_      = A661_ColorDEFAULT_INDEX;
}

void BWidgetTriangle::setFilled(bool Filled)
{
    filled_ = Filled;
    repaint();
}

void BWidgetTriangle::setFillColor(const QString &Fillcolor)
{
    fillcolor_ = Fillcolor;
    repaint();
}

void BWidgetTriangle::setColor(const QString &Color)
{
    color_ = Color;
    repaint();
}

void BWidgetTriangle::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);

    const QRectF &geom = rect();

    QVector<QPoint> points;
    points.append(QPoint(static_cast<int>(geom.width()/2), 0));
    points.append(QPoint(0, static_cast<int>(geom.height())));
    points.append(QPoint(static_cast<int>(geom.width()), static_cast<int>(geom.height())));

    auto penWidth = 4;
    QPen pen;
    pen.setJoinStyle(Qt::MiterJoin);
    pen.setWidth(penWidth);    

    if(color_ == A661_ColorDEFAULT_INDEX)
        pen.setColor(QColor(Qt::black));
    else if(color_ == A661_ColorBLACK_INDEX)
        pen.setColor(QColor(Qt::black));
    else if(color_ == A661_ColorBLUE_INDEX)
        pen.setColor(QColor(Qt::blue));
    else if(color_ == A661_ColorDARKGREEN_INDEX)
        pen.setColor(QColor(Qt::darkGreen));
    else if(color_ == A661_ColorGREEN_INDEX)
        pen.setColor(QColor(Qt::green));
    else if(color_ == A661_ColorORANGE_INDEX)
        pen.setColor(QColor(255,165,0));
    else if(color_ == A661_ColorRED_INDEX)
        pen.setColor(QColor(Qt::red));
    else if(color_ == A661_ColorWHITE_INDEX)
        pen.setColor(QColor(Qt::white));
    else if(color_ == A661_ColorYELLOW_INDEX)
        pen.setColor(QColor(Qt::yellow));

    painter.setPen(pen);

    if(filled_)
    {
        if(fillcolor_ == A661_ColorDEFAULT_INDEX)
            painter.setBrush(QBrush(Qt::lightGray));
        else if(fillcolor_ == A661_ColorBLACK_INDEX)
            painter.setBrush(QBrush(Qt::black));
        else if(fillcolor_ == A661_ColorBLUE_INDEX)
            painter.setBrush(QBrush(Qt::blue));
        else if(fillcolor_ == A661_ColorDARKGREEN_INDEX)
            painter.setBrush(QBrush(Qt::darkGreen));
        else if(fillcolor_ == A661_ColorGREEN_INDEX)
            painter.setBrush(QBrush(Qt::green));
        else if(fillcolor_ == A661_ColorORANGE_INDEX)
            painter.setBrush(QBrush(QColor(255,165,0)));
        else if(fillcolor_ == A661_ColorRED_INDEX)
            painter.setBrush(QBrush(Qt::red));
        else if(fillcolor_ == A661_ColorWHITE_INDEX)
            painter.setBrush(QBrush(Qt::white));
        else if(fillcolor_ == A661_ColorYELLOW_INDEX)
            painter.setBrush(QBrush(Qt::yellow));
    }

    QPolygon polygon;
    polygon << points[0] << points[1] << points[2];
    painter.drawPolygon(polygon);  // Draw a triangle on a polygonal model*/
}
