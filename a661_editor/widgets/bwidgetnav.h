#ifndef B_Nav_H
#define B_Nav_H

#include <QGraphicsView>
#include "a661_editor/bdrawgraphicview.h"

class QWidget;
class QResizeEvent;
class QGraphicsScene;
class QGraphicsSvgItem;
//---------------------------------------------------
// Class: Nav
// Description: Navigation Display
//---------------------------------------------------
class BWidgetNav : public GraphicsView
{
    Q_OBJECT

public:
    explicit BWidgetNav(QWidget* parent = nullptr);
    virtual ~BWidgetNav();

    // reinitiates widget
    void reinit();

    // refreshes (redraws) widget
    void update();

    void setHeading(const float);
    void setHeadingBug(const float);
    void setCourse(const float);
    void setBearing(const float bearing, const bool visible = true);
    void setDeviation(const float deviation, const bool visible = true);
    void setDistance(const float distance, const bool visible = true);

protected:
    void resizeEvent(QResizeEvent*);

private:
    void init();
    void reset();
    void updateView();

    QGraphicsScene* m_scene{};            ///< graphics scene

    QGraphicsSvgItem* m_itemBack{};       ///< NAV background
    QGraphicsSvgItem* m_itemMask{};       ///< NAV mask
    QGraphicsSvgItem* m_itemMark{};

    QGraphicsSvgItem* m_itemBrgArrow{};
    QGraphicsSvgItem* m_itemCrsArrow{};
    QGraphicsSvgItem* m_itemDevBar{};
    QGraphicsSvgItem* m_itemDevScale{};
    QGraphicsSvgItem* m_itemHdgBug{};
    QGraphicsSvgItem* m_itemHdgScale{};

    QGraphicsTextItem* m_itemCrsText{};
    QGraphicsTextItem* m_itemHdgText{};
    QGraphicsTextItem* m_itemDmeText{};

    QColor m_crsTextColor{  0, 255,   0};
    QColor m_hdgTextColor{255,   0, 255};
    QColor m_dmeTextColor{255, 255, 255};

    QFont m_crsTextFont;
    QFont m_hdgTextFont;
    QFont m_dmeTextFont;

    float m_heading{};                    ///< [deg]
    float m_headingBug{};                 ///< [deg]
    float m_course{};
    float m_bearing{};
    float m_deviation{};
    float m_distance{};

    bool m_bearingVisible{true};
    bool m_deviationVisible{true};
    bool m_distanceVisible{true};

    float m_devBarDeltaX_new{};
    float m_devBarDeltaX_old{};
    float m_devBarDeltaY_new{};
    float m_devBarDeltaY_old{};

    float m_scaleX{1.0f};
    float m_scaleY{1.0f};

    float m_originalPixPerDev{52.5f};

    QPointF m_originalNavCtr{150.0f, 150.0f};

    QPointF m_originalCrsTextCtr{ 50.0f,  25.0f};
    QPointF m_originalHdgTextCtr{250.0f,  25.0f};
    QPointF m_originalDmeTextCtr{250.0f, 275.0f};

    const int m_originalHeight{300};         ///< [px]
    const int m_originalWidth{300};          ///< [px]

    const int m_backZ{};
    const int m_maskZ{100};
    const int m_markZ{200};

    const int m_brgArrowZ{60};
    const int m_crsArrowZ{70};
    const int m_crsTextZ{130};
    const int m_devBarZ{50};
    const int m_devScaleZ{10};
    const int m_hdgBugZ{120};
    const int m_hdgScaleZ{110};
    const int m_hdgTextZ{130};
    const int m_dmeTextZ{130};
};

#endif
