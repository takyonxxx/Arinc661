#include "bwidgetasi.h"
#include <QGraphicsSvgItem>

BWidgetAsi::BWidgetAsi(QWidget* parent) : GraphicsView(parent)
{
    m_scene = new QGraphicsScene( this );
    setScene( m_scene );
    m_scene->clear();
    init();
}

BWidgetAsi::~BWidgetAsi()
{
    if (m_scene) {
        m_scene->clear();
        delete m_scene;
        m_scene = nullptr;
    }
    reset();
}

void BWidgetAsi::reinit()
{
    if (m_scene) {
        m_scene->clear();
        init();
    }
}

void BWidgetAsi::update()
{
    updateView();
}

void BWidgetAsi::setAirspeed(const float airspeed)
{
    m_airspeed = airspeed;

    if ( m_airspeed <   0.0f ) m_airspeed =   0.0f;
    if ( m_airspeed > 235.0f ) m_airspeed = 235.0f;
}

void BWidgetAsi::resizeEvent(QResizeEvent* event)
{
    QGraphicsView::resizeEvent( event );
    reinit();
}

void BWidgetAsi::init()
{
    m_scaleX = static_cast<float>(width())  / static_cast<float>(m_originalWidth);
    m_scaleY = static_cast<float>(height()) / static_cast<float>(m_originalHeight);

    reset();

    m_itemFace = new QGraphicsSvgItem( ":/icons/asi/asi_face.svg" );
    m_itemFace->setCacheMode( QGraphicsItem::NoCache );
    m_itemFace->setZValue( m_faceZ );
    m_itemFace->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_scene->addItem( m_itemFace );

    m_itemHand = new QGraphicsSvgItem( ":/icons/asi/asi_hand.svg" );
    m_itemHand->setCacheMode( QGraphicsItem::NoCache );
    m_itemHand->setZValue( m_handZ );
    m_itemHand->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_itemHand->setTransformOriginPoint( m_originalAsiCtr );
    m_scene->addItem( m_itemHand );

    m_itemCase = new QGraphicsSvgItem( ":/icons/asi/asi_case.svg" );
    m_itemCase->setCacheMode( QGraphicsItem::NoCache );
    m_itemCase->setZValue( m_caseZ );
    m_itemCase->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_scene->addItem( m_itemCase );

    centerOn( width() / 2.0f , height() / 2.0f );

    updateView();
}

void BWidgetAsi::reset()
{
    m_itemFace = nullptr;
    m_itemHand = nullptr;
    m_itemCase = nullptr;

    m_airspeed = 0.0f;
}

void BWidgetAsi::updateView()
{
    float angle{};

    if ( m_airspeed < 40.0f ) {
        angle = 0.9f * m_airspeed;
    } else if ( m_airspeed < 70.0f ) {
        angle = 36.0f + 1.8f * ( m_airspeed - 40.0f );
    } else if ( m_airspeed < 130.0f ) {
        angle = 90.0f + 2.0f * ( m_airspeed - 70.0f );
    } else if ( m_airspeed < 160.0f ) {
        angle = 210.0f + 1.8f * ( m_airspeed - 130.0f );
    } else {
        angle = 264.0f + 1.2f * ( m_airspeed - 160.0f );
    }

    m_itemHand->setRotation(angle);

    m_scene->update();
}

