#ifndef BWIDGETTRIANGLE_H
#define BWIDGETTRIANGLE_H

#include <QWidget>
#include <QPainterPath>
#include <QPoint>
#include <QVector>

class BWidgetTriangle : public QWidget
{
  Q_OBJECT

public:
  BWidgetTriangle(QWidget *parent = nullptr);
  ~BWidgetTriangle(){}

  void setColor(const QString &Color);
  void setFillColor(const QString &Fillcolor);
  void setFilled(bool Filled);

protected:
  void paintEvent(QPaintEvent *event) override;

private:
  bool filled_;
  QString color_;
  QString fillcolor_;
};

#endif // BWIDGETTRIANGLE_H
