#ifndef B_Asi_H
#define B_Asi_H

#include <QGraphicsView>
#include "a661_editor/bdrawgraphicview.h"

class QWidget;
class QResizeEvent;
class QGraphicsScene;
class QGraphicsSvgItem;

//---------------------------------------------------
// Class: Asi
// Description: Airspeed Indicator
//---------------------------------------------------
class BWidgetAsi : public GraphicsView
{
    Q_OBJECT

public:
    BWidgetAsi(QWidget* parent = nullptr);
    virtual ~BWidgetAsi();

    // reinitiates widget
    void reinit();

    // refreshes (redraws) widget
    void update();

    void setAirspeed(const float);

protected:
    void resizeEvent(QResizeEvent*);

private:
    void init();
    void reset();
    void updateView();

    QGraphicsScene* m_scene{};

    QGraphicsSvgItem* m_itemFace{};
    QGraphicsSvgItem* m_itemHand{};
    QGraphicsSvgItem* m_itemCase{};

    float m_airspeed{};

    float m_scaleX{1.0f};
    float m_scaleY{1.0f};

    const int m_originalHeight{240};
    const int m_originalWidth{240};

    QPointF m_originalAsiCtr{120.0f, 120.0f};

    const int m_faceZ{-20};
    const int m_handZ{-10};
    const int m_caseZ{10};
};

#endif
