#ifndef BWIDGETTEMP_H
#define BWIDGETTEMP_H

#include <Qt>
#include <QWidget>

class BWidgetTemp : public QWidget
{
public:   
    BWidgetTemp(QWidget *parent = nullptr);
    ~BWidgetTemp(){}

protected:   
    void paintEvent(QPaintEvent *event);
};
#endif
