#ifndef B_Tc_H
#define B_Tc_H

#include <QGraphicsView>
#include "a661_editor/bdrawgraphicview.h"

class QWidget;
class QResizeEvent;
class QGraphicsScene;
class QGraphicsSvgItem;

//---------------------------------------------------
// Class: Tc
// Description: Turn Coordinator
//---------------------------------------------------
class BWidgetTc : public GraphicsView
{
    Q_OBJECT

public:
    BWidgetTc(QWidget* parent = nullptr);
    virtual ~BWidgetTc();

    // reinitiates widget
    void reinit();

    // refreshes (redraws) widget
    void update();

    // turn rate [deg/s]
    void setTurnRate(const float);

    // slip/skid ball angle [deg]
    void setSlipSkid(const float);

protected:
    void resizeEvent(QResizeEvent*);

private:
    void init();
    void reset();
    void updateView();

    QGraphicsScene* m_scene{};

    QGraphicsSvgItem* m_itemBack{};
    QGraphicsSvgItem* m_itemBall{};
    QGraphicsSvgItem* m_itemFace_1{};
    QGraphicsSvgItem* m_itemFace_2{};
    QGraphicsSvgItem* m_itemMark{};
    QGraphicsSvgItem* m_itemCase{};

    float m_turnRate{};
    float m_slipSkid{};

    float m_scaleX{1.0f};
    float m_scaleY{1.0f};

    const int m_originalHeight{240};
    const int m_originalWidth{240};

    QPointF m_originalMarkCtr{120.0f, 120.0f};
    QPointF m_originalBallCtr{120.0f, -36.0f};

    const int m_backZ{-70};
    const int m_ballZ{-60};
    const int m_face1Z{-50};
    const int m_face2Z{-40};
    const int m_markZ{-30};
    const int m_caseZ{10};
};

#endif
