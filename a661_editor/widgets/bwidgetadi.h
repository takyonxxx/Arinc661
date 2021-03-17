#ifndef B_Adi_H
#define B_Adi_H

#include <QGraphicsView>
#include "a661_editor/bdrawgraphicview.h"

class QWidget;
class QResizeEvent;
class QGraphicsScene;
class QGraphicsSvgItem;

//---------------------------------------------------
// Class: Adi
// Description: Attitude Director Indicator
//---------------------------------------------------
class BWidgetAdi : public GraphicsView
{
    Q_OBJECT

public:
    BWidgetAdi(QWidget* parent = nullptr);
    virtual ~BWidgetAdi();

    // reinitiates widget
    void reinit();

    // refreshes (redraws) widget
    void update();

    void setRoll(const float);
    void setPitch(const float);

protected:
    void resizeEvent(QResizeEvent*);

private:
    void init();
    void reset();
    void updateView();

    QGraphicsScene* m_scene{};

    QGraphicsSvgItem* m_itemBack{};
    QGraphicsSvgItem* m_itemFace{};
    QGraphicsSvgItem* m_itemRing{};
    QGraphicsSvgItem* m_itemCase{};

    float m_roll{};
    float m_pitch{};

    float m_faceDeltaX_new{};
    float m_faceDeltaX_old{};
    float m_faceDeltaY_new{};
    float m_faceDeltaY_old{};

    float m_scaleX{1.0f};
    float m_scaleY{1.0f};

    const int m_originalHeight{240};
    const int m_originalWidth{240};

    const float m_originalPixPerDeg{1.7f};

    QPointF m_originalAdiCtr{120.0f, 120.0f};

    const int m_backZ{-30};
    const int m_faceZ{-20};
    const int m_ringZ{-10};
    const int m_caseZ{10};
};

#endif
