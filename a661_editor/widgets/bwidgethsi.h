#ifndef B_Hsi_H
#define B_Hsi_H

#include <QGraphicsView>
#include "a661_editor/bdrawgraphicview.h"

class QWidget;
class QResizeEvent;
class QGraphicsScene;
class QGraphicsSvgItem;

//---------------------------------------------------
// Class: Hsi
// Description: Horizontal Situation Indicator widget
//---------------------------------------------------
class BWidgetHsi : public GraphicsView
{
    Q_OBJECT

public:
    BWidgetHsi(QWidget* parent = nullptr);
    virtual ~BWidgetHsi();

    // reinitiates widget
    void reinit();

    // refreshes (redraws) widget
    void update();

    void setHeading(const float);

protected:
    void resizeEvent(QResizeEvent*);

private:
    void init();
    void reset();
    void updateView();

    QGraphicsScene* m_scene{};

    QGraphicsSvgItem* m_itemFace{};
    QGraphicsSvgItem* m_itemCase{};

    float m_heading{};

    float m_scaleX{1.0f};
    float m_scaleY{1.0f};

    const int m_originalHeight{240};
    const int m_originalWidth{240};

    QPointF m_originalHsiCtr{120.0f, 120.0f};

    const int m_faceZ{-20};
    const int m_caseZ{10};
};

#endif
