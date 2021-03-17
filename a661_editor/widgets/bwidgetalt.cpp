#include "bwidgetalt.h"
#include <QGraphicsSvgItem>
#include <qmath.h>

BWidgetAlt::BWidgetAlt(QWidget* parent) : GraphicsView(parent)
{
    m_scene = new QGraphicsScene( this );
    setScene( m_scene );
    m_scene->clear();
    init();
}

BWidgetAlt::~BWidgetAlt()
{
    if (m_scene) {
        m_scene->clear();
        delete m_scene;
        m_scene = nullptr;
    }

    reset();
}

void BWidgetAlt::reinit()
{
    if (m_scene) {
        m_scene->clear();

        init();
    }
}

void BWidgetAlt::update()
{
    updateView();
}

void BWidgetAlt::setAltitude(const float altitude)
{
    m_altitude = altitude;
}

void BWidgetAlt::setPressure(const float pressure)
{
    m_pressure = pressure;

    if ( m_pressure < 28.0f ) m_pressure = 28.0f;
    if ( m_pressure > 31.5f ) m_pressure = 31.5f;
}

void BWidgetAlt::resizeEvent( QResizeEvent *event )
{
    QGraphicsView::resizeEvent( event );
    reinit();
}

void BWidgetAlt::init()
{
    m_scaleX = static_cast<float>(width())  / static_cast<float>(m_originalWidth);
    m_scaleY = static_cast<float>(height()) / static_cast<float>(m_originalHeight);

    reset();

    m_itemFace_1 = new QGraphicsSvgItem( ":/icons/alt/alt_face_1.svg" );
    m_itemFace_1->setCacheMode( QGraphicsItem::NoCache );
    m_itemFace_1->setZValue( m_face1Z );
    m_itemFace_1->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_itemFace_1->setTransformOriginPoint( m_originalAltCtr );
    m_scene->addItem( m_itemFace_1 );

    m_itemFace_2 = new QGraphicsSvgItem( ":/icons/alt/alt_face_2.svg" );
    m_itemFace_2->setCacheMode( QGraphicsItem::NoCache );
    m_itemFace_2->setZValue( m_face2Z );
    m_itemFace_2->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_scene->addItem( m_itemFace_2 );

    m_itemFace_3 = new QGraphicsSvgItem( ":/icons/alt/alt_face_3.svg" );
    m_itemFace_3->setCacheMode( QGraphicsItem::NoCache );
    m_itemFace_3->setZValue( m_face3Z );
    m_itemFace_3->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_itemFace_3->setTransformOriginPoint( m_originalAltCtr );
    m_scene->addItem( m_itemFace_3 );

    m_itemHand_1 = new QGraphicsSvgItem( ":/icons/alt/alt_hand_1.svg" );
    m_itemHand_1->setCacheMode( QGraphicsItem::NoCache );
    m_itemHand_1->setZValue( m_hand1Z );
    m_itemHand_1->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_itemHand_1->setTransformOriginPoint( m_originalAltCtr );
    m_scene->addItem( m_itemHand_1 );

    m_itemHand_2 = new QGraphicsSvgItem( ":/icons/alt/alt_hand_2.svg" );
    m_itemHand_2->setCacheMode( QGraphicsItem::NoCache );
    m_itemHand_2->setZValue( m_hand2Z );
    m_itemHand_2->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_itemHand_2->setTransformOriginPoint( m_originalAltCtr );
    m_scene->addItem( m_itemHand_2 );

    m_itemCase = new QGraphicsSvgItem( ":/icons/alt/alt_case.svg" );
    m_itemCase->setCacheMode( QGraphicsItem::NoCache );
    m_itemCase->setZValue( m_caseZ );
    m_itemCase->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_scene->addItem( m_itemCase );

    centerOn( width() / 2.0f , height() / 2.0f );

    updateView();
}

void BWidgetAlt::reset()
{
    m_itemFace_1 = nullptr;
    m_itemFace_2 = nullptr;
    m_itemFace_3 = nullptr;
    m_itemHand_1 = nullptr;
    m_itemHand_2 = nullptr;
    m_itemCase   = nullptr;

    m_altitude =  0.0f;
    m_pressure = 28.0f;
}

void BWidgetAlt::updateView()
{
    int altitude = std::ceil( m_altitude + 0.5 );

    float angleH1 = m_altitude * 0.036f;
    float angleH2 = ( altitude % 1000 ) * 0.36f;
    float angleF1 = ( m_pressure - 28.0f ) * 100.0f;
    float angleF3 = m_altitude * 0.0036f;

    m_itemHand_1->setRotation(   angleH1 );
    m_itemHand_2->setRotation(   angleH2 );
    m_itemFace_1->setRotation( - angleF1 );
    m_itemFace_3->setRotation(   angleF3 );

    m_scene->update();
}
