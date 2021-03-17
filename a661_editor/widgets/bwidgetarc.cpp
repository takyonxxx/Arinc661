#include "bwidgetarc.h"
#include <QDebug>

BWidgetArc::BWidgetArc(QWidget *parent)
    : QWidget( parent )
{

    filled_     = false;
    fillcolor_  = A661_ColorDEFAULT_INDEX;
    color_      = A661_ColorDEFAULT_INDEX;
    m_startAngle = 16 * 0;
    m_spanAngle = 16 * 360;
    radius_ = 0;
}

void BWidgetArc::setFilled(bool filled)
{
    filled_ = filled;
    repaint();
}

void BWidgetArc::setFillColor(const QString &fillcolor)
{
    fillcolor_ = fillcolor;
    repaint();
}

void BWidgetArc::setColor(const QString &color)
{
    color_ = color;
    repaint();
}

void BWidgetArc::setSpanAngle(float spanAngle)
{
    m_spanAngle = static_cast<int>(16 * spanAngle);
    repaint();
}

void BWidgetArc::setStartAngle(float startAngle)
{
    m_startAngle = static_cast<int>(16 * startAngle);
    repaint();
}

void BWidgetArc::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event)
    repaint();
}

void BWidgetArc::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    auto geom = rect();

    radius_  = static_cast<int>((geom.width() + geom.height()) / 4);

    int penWidth = 3;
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

    QRectF rectangle(0,0,2*radius_,2*radius_);

    painter.drawArc(rectangle, m_startAngle, m_spanAngle);

    if(filled_)
    {
        if( fillcolor_ == A661_ColorDEFAULT_INDEX)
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

        QPainterPath myPath;
        myPath.moveTo(rectangle.width(),rectangle.height()/2);
        myPath.arcTo(rectangle, static_cast<qreal>(m_startAngle / 16.0), static_cast<qreal>(m_spanAngle / 16.0));
        painter.drawPath(myPath);
    }
}
