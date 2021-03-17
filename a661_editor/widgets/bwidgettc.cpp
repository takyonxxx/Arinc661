#include "bwidgettc.h"
#include <QGraphicsSvgItem>

BWidgetTc::BWidgetTc(QWidget* parent) : GraphicsView(parent)
{
    m_scene = new QGraphicsScene(this);
    setScene( m_scene );
    m_scene->clear();
    init();
}

BWidgetTc::~BWidgetTc()
{
    if (m_scene) {
        m_scene->clear();
        delete m_scene;
        m_scene = nullptr;
    }

    reset();
}

void BWidgetTc::reinit()
{
    if (m_scene) {
        m_scene->clear();
        init();
    }
}

void BWidgetTc::update()
{
    updateView();
}

void BWidgetTc::setTurnRate(const float turnRate)
{
    m_turnRate = turnRate * 2.4f;

    if ( m_turnRate < -6.0f ) m_turnRate = -6.0f;
    if ( m_turnRate >  6.0f ) m_turnRate =  6.0f;
}

void BWidgetTc::setSlipSkid(const float slipSkid)
{
    m_slipSkid = slipSkid * 15.0f;

    if ( m_slipSkid < -15.0f ) m_slipSkid = -15.0f;
    if ( m_slipSkid >  15.0f ) m_slipSkid =  15.0f;
}

void BWidgetTc::resizeEvent(QResizeEvent *event)
{
    QGraphicsView::resizeEvent( event );
    reinit();
}

void BWidgetTc::init()
{
    m_scaleX = static_cast<float>(width())  / static_cast<float>(m_originalWidth);
    m_scaleY = static_cast<float>(height()) / static_cast<float>(m_originalHeight);

    reset();

    m_itemBack = new QGraphicsSvgItem( ":/icons/tc/tc_back.svg" );
    m_itemBack->setCacheMode( QGraphicsItem::NoCache );
    m_itemBack->setZValue( m_backZ );
    m_itemBack->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_scene->addItem( m_itemBack );

    m_itemBall = new QGraphicsSvgItem( ":/icons/tc/tc_ball.svg" );
    m_itemBall->setCacheMode( QGraphicsItem::NoCache );
    m_itemBall->setZValue( m_ballZ );
    m_itemBall->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_itemBall->setTransformOriginPoint( m_originalBallCtr );
    m_scene->addItem( m_itemBall );

    m_itemFace_1 = new QGraphicsSvgItem( ":/icons/tc/tc_face_1.svg" );
    m_itemFace_1->setCacheMode( QGraphicsItem::NoCache );
    m_itemFace_1->setZValue( m_face1Z );
    m_itemFace_1->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_scene->addItem( m_itemFace_1 );

    m_itemFace_2 = new QGraphicsSvgItem( ":/icons/tc/tc_face_2.svg" );
    m_itemFace_2->setCacheMode( QGraphicsItem::NoCache );
    m_itemFace_2->setZValue( m_face2Z );
    m_itemFace_2->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_scene->addItem( m_itemFace_2 );

    m_itemMark = new QGraphicsSvgItem( ":/icons/tc/tc_mark.svg" );
    m_itemMark->setCacheMode( QGraphicsItem::NoCache );
    m_itemMark->setZValue( m_markZ );
    m_itemMark->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_itemMark->setTransformOriginPoint( m_originalMarkCtr );
    m_scene->addItem( m_itemMark );

    m_itemCase = new QGraphicsSvgItem( ":/icons/tc/tc_case.svg" );
    m_itemCase->setCacheMode( QGraphicsItem::NoCache );
    m_itemCase->setZValue( m_caseZ );
    m_itemCase->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_scene->addItem( m_itemCase );

    centerOn( width() / 2.0f , height() / 2.0f );

    updateView();
}

void BWidgetTc::reset()
{
    m_itemCase = nullptr;

    m_turnRate = 0.0f;
    m_slipSkid = 0.0f;
}

void BWidgetTc::updateView()
{
    m_scaleX = static_cast<float>(width())  / static_cast<float>(m_originalWidth);
    m_scaleY = static_cast<float>(height()) / static_cast<float>(m_originalHeight);

    m_itemBall->setRotation( -m_slipSkid );

    const float angle = ( m_turnRate / 3.0f ) * 20.0f;
    m_itemMark->setRotation( angle );
    m_scene->update();
}
