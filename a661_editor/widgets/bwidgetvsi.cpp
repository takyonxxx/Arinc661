#include "bwidgetvsi.h"
#include <QGraphicsSvgItem>

BWidgetVsi::BWidgetVsi(QWidget* parent) : GraphicsView(parent)
{
    m_scene = new QGraphicsScene(this);
    setScene(m_scene);
    m_scene->clear();
    init();
}

BWidgetVsi::~BWidgetVsi()
{
    if (m_scene) {
        m_scene->clear();
        delete m_scene;
        m_scene = nullptr;
    }

    reset();
}

void BWidgetVsi::reinit()
{
    if (m_scene) {
        m_scene->clear();
        init();
    }
}

void BWidgetVsi::update()
{
    updateView();
}

void BWidgetVsi::setClimbRate(const float climbRate)
{
    m_climbRate = climbRate * 100.0f;

    if ( m_climbRate < -2000.0f ) m_climbRate = -2000.0f;
    if ( m_climbRate >  2000.0f ) m_climbRate =  2000.0f;
}

void BWidgetVsi::resizeEvent(QResizeEvent* event)
{
    QGraphicsView::resizeEvent( event );
    reinit();
}

void BWidgetVsi::init()
{
    m_scaleX = static_cast<float>(width())  / static_cast<float>(m_originalWidth);
    m_scaleY = static_cast<float>(height()) / static_cast<float>(m_originalHeight);

    reset();

    m_itemFace = new QGraphicsSvgItem( ":/icons/vsi/vsi_face.svg" );
    m_itemFace->setCacheMode( QGraphicsItem::NoCache );
    m_itemFace->setZValue( m_faceZ );
    m_itemFace->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_scene->addItem( m_itemFace );

    m_itemHand = new QGraphicsSvgItem( ":/icons/vsi/vsi_hand.svg" );
    m_itemHand->setCacheMode( QGraphicsItem::NoCache );
    m_itemHand->setZValue( m_handZ );
    m_itemHand->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_itemHand->setTransformOriginPoint( m_originalVsiCtr );
    m_scene->addItem( m_itemHand );

    m_itemCase = new QGraphicsSvgItem( ":/icons/vsi/vsi_case.svg" );
    m_itemCase->setCacheMode( QGraphicsItem::NoCache );
    m_itemCase->setZValue( m_caseZ );
    m_itemCase->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_scene->addItem( m_itemCase );

    centerOn( width() / 2.0f , height() / 2.0f );

    updateView();
}

void BWidgetVsi::reset()
{
    m_itemFace = nullptr;
    m_itemHand = nullptr;
    m_itemCase = nullptr;

    m_climbRate = 0.0f;
}

void BWidgetVsi::updateView()
{
    m_itemHand->setRotation(m_climbRate * 0.086f);
    m_scene->update();
}
