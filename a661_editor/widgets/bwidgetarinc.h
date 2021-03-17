#ifndef WIDGET_H
#define WIDGET_H

#include <QMouseEvent>
#include <QWidget>
#include <QQuickWidget>
#include <QQuickItem>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQmlEngine>
#include <QStandardItemModel>
#include <QGraphicsScene>
#include <QVBoxLayout>
#include <QGraphicsColorizeEffect>

#include <QPushButton>
#include <QLabel>
#include <QGraphicsView>
#include <QGraphicsTextItem>
#include <QLineEdit>
#include <QListWidget>
#include <QLine>
#include <QCheckBox>
#include <QComboBox>
#include <QMap>
#include <utility>
#include <QDebug>

#include "a661_editor/widgets/bwidgetarc.h"
#include "a661_editor/widgets/bwidgetrectangle.h"
#include "a661_editor/widgets/bwidgettriangle.h"
#include "a661_editor/widgets/bwidgettemp.h"
#include "a661_editor/widgets/bwidgetpfd.h"
#include "a661_editor/widgets/bwidgetnav.h"
#include "a661_editor/widgets/bwidgetadi.h"
#include "a661_editor/widgets/bwidgetalt.h"
#include "a661_editor/widgets/bwidgetasi.h"
#include "a661_editor/widgets/bwidgethsi.h"
#include "a661_editor/widgets/bwidgettc.h"
#include "a661_editor/widgets/bwidgetvsi.h"
#include "a661_editor/barincconstants.h"

class BTreeModel;
class BPropertyController;
class BGraphicsItem;

#define FONT_PRECISION (0.5)

class BWidgetArinc : public QWidget
{
    Q_OBJECT

public:
    explicit BWidgetArinc(QWidget * parent = nullptr);
    static BWidgetArinc* getInstance();

    QWidget  *currentWidget_;
    BGraphicsItem *parent_;
    int type_{};
    QSize size_;
    QString m_labelText;
    QString m_entryText;
    BPropertyController *m_propertyController;
    BTreeModel *m_treeModel;
    QString color_;
    QString fillcolor_;
    QStandardItem *m_sItem{nullptr};
    bool filled_;
    bool serverEnabled_{false};

    void setWidget(int type, const QString & text);
    void setText(const QString &LabelText);
    void setSelectedEntry(const QString &EntryText);
    void setColor(const QString &color);
    void setFillColor(const QString &color);
    void setCheckButtonState(const QString &state);
    void setStyle();

    qreal getWidgetMaximumFontSize(QWidget *widget, const QString &text);

    void setMapCoordinates(float lat, float lng);
    void setMapRotation(float angle);

    void setPos(const QPoint &pos);
    void setFilled(const bool& Filled);
    void setFlightPathMarker(const float &alpha, const float &beta, bool update = true);
    void setRoll(const float &value, bool update = true);
    void setPitch(const float &value, bool update = true);
    void setSlipSkid(const float &value, bool update = true);
    void setTurnRate(const float &value, bool update = true);
    void setDevH(const float &value, bool update = true);
    void setDevV(const float &value, bool update = true);
    void setHeading(const float &value, bool update = true);
    void setAirspeed(const float &value, bool update = true);
    void setMachNo(const float &value, bool update = true);
    void setAltitude(const float &value, bool update = true);
    void setPressure(const float &value, bool update = true);
    void setClimbRate(const float &value, bool update = true);    
    void setHeadingBug(const float &value, bool update = true);
    void setCourse(const float &value, bool update = true);
    void setBearing(const float &value, bool update = true);
    void setDistance(const float &value, bool update = true);

    int getType() const;

    QSize getSize() const;
    void setSize(const QSize &size);

    BGraphicsItem *getParent() const;
    void setParent(BGraphicsItem *parent);

public slots:
    void wgPressed();
    void wgReleased();
    void wgValueChanged(const QString & value);
    void wgIndexChanged(int index);
    void wgToggled(bool checked);
    void deleteWidget();

Q_SIGNALS:
    void emitWgPressed(bool);
    void emitWgValueChanged(const QString &);
    void emitWgIndexChanged(int);

protected:   
    void resizeEvent(QResizeEvent *event) Q_DECL_OVERRIDE;
    void paintEvent(QPaintEvent *event) Q_DECL_OVERRIDE;

private:
    static BWidgetArinc *theInstance_;
};

#endif // WIDGET_H
