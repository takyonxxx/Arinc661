#ifndef B_Vsi_H
#define B_Vsi_H

#include <QGraphicsView>
#include "a661_editor/bdrawgraphicview.h"

class QWidget;
class QResizeEvent;
class QGraphicsScene;
class QGraphicsSvgItem;

//---------------------------------------------------
// Class: Vsi
// Description: Vertical Speed Indicator widget
//---------------------------------------------------
class BWidgetVsi : public GraphicsView
{
    Q_OBJECT

public:
    BWidgetVsi(QWidget* parent = nullptr);
    virtual ~BWidgetVsi();

    // reinitiates widget
    void reinit();

    // refreshes (redraws) widget
    void update();

    // climb rate [ft/min]
    void setClimbRate(const float);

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

    float m_climbRate{};

    float m_scaleX{1.0f};
    float m_scaleY{1.0f};

    const int m_originalHeight{240};
    const int m_originalWidth{240};

    QPointF m_originalVsiCtr{120.0f, 120.0f};

    const int m_faceZ{-20};
    const int m_handZ{-10};
    const int m_caseZ{10};
};

#endif
