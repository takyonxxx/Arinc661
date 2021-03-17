#include "bwidgettemp.h"
#include <QPainter>

BWidgetTemp::BWidgetTemp(QWidget *parent)
    : QWidget(parent)
{    
}

void BWidgetTemp::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    int side = qMin(width(), height());

    painter.setViewport((width() - side) / 2, (height() - side) / 2,side, side);
    painter.setWindow(-50, -50, 100, 100);
}
