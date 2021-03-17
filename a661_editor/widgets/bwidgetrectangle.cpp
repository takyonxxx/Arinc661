#include "bwidgetrectangle.h"

BWidgetRectangle::BWidgetRectangle(QWidget *parent)
    : QWidget( parent )
{   
    filled_     = false;//m_propertyController->getItemPropertyValue(m_sItem, A661_Filled_TEXT) == "1" ? true : false;
    fillcolor_  = A661_ColorDEFAULT_INDEX;//m_propertyController->getItemPropertyValue(m_sItem, A661_FillIndex_TEXT);
    color_      = A661_ColorDEFAULT_INDEX;//m_propertyController->getItemPropertyValue(m_sItem, A661_ColorIndex_TEXT);
}

void BWidgetRectangle::setFillColor(const QString &fillcolor)
{
    fillcolor_ = fillcolor;
    repaint();
}

void BWidgetRectangle::setFilled(bool filled)
{
    filled_ = filled;
    repaint();
}

void BWidgetRectangle::setColor(const QString &color)
{
    color_ = color;
    repaint();
}

void BWidgetRectangle::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event)
    repaint();
}

void BWidgetRectangle::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int penWidth = 5;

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

    QRectF rectangle(rect());
    painter.drawRect(rectangle);
    /*QString text = "Some foo goes here";
    QFontMetrics metrics(painter.font());
    resize(metrics.size(0, text));
    painter.drawText(rect(), Qt::AlignCenter, text);*/
}
