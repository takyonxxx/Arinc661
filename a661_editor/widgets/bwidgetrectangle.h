#ifndef BRECTANGLEWIDGET_H
#define BRECTANGLEWIDGET_H

#include <QWidget>
#include <QPainter>
#include "a661_editor/barincconstants.h"

class BWidgetRectangle : public QWidget
{
    Q_OBJECT

public:
    explicit BWidgetRectangle(QWidget * parent = nullptr);

    bool filled_;
    QString color_;
    QString fillcolor_;

    void setColor(const QString &color);
    void setFilled(bool filled);
    void setFillColor(const QString &fillcolor);

protected:
    void paintEvent(QPaintEvent *event);
    void resizeEvent(QResizeEvent *event);
};

#endif // BRECTANGLEWIDGET_H
