#ifndef BARCWIDGET_H
#define BARCWIDGET_H
#include <QWidget>
#include <QPainter>
#include <QPainterPath>
#include "a661_editor/barincconstants.h"

class BWidgetArc : public QWidget
{
    Q_OBJECT

public:
    explicit BWidgetArc(QWidget * parent = nullptr);

    int m_startAngle;
    int m_spanAngle;
    int radius_;
    bool filled_;
    QString color_;
    QString fillcolor_;

    void setStartAngle(float startAngle);
    void setSpanAngle(float spanAngle);
    void setColor(const QString &color);
    void setFillColor(const QString &fillcolor);
    void setFilled(bool filled);

protected:
    void paintEvent(QPaintEvent *event);
    void resizeEvent(QResizeEvent *event);
};

#endif // BARCWIDGET_H
