#include "bwidgethsi.h"
#include <QGraphicsSvgItem>

BWidgetHsi::BWidgetHsi(QWidget* parent) : GraphicsView(parent)
{
    m_scene = new QGraphicsScene( this );
    setScene( m_scene );
    m_scene->clear();
    init();
}

BWidgetHsi::~BWidgetHsi()
{
    if (m_scene) {
        m_scene->clear();
        delete m_scene;
        m_scene = nullptr;
    }
}

void BWidgetHsi::reinit()
{
    if (m_scene) {
        m_scene->clear();
        init();
    }
}

void BWidgetHsi::update()
{
    updateView();
}

void BWidgetHsi::setHeading(const float heading)
{
    m_heading = heading;
}

void BWidgetHsi::resizeEvent( QResizeEvent *event )
{
    QGraphicsView::resizeEvent( event );
    reinit();
}

void BWidgetHsi::init()
{
    m_scaleX = static_cast<float>(width())  / static_cast<float>(m_originalWidth);
    m_scaleY = static_cast<float>(height()) / static_cast<float>(m_originalHeight);

    reset();

    m_itemFace = new QGraphicsSvgItem( ":/icons/hsi/hsi_face.svg" );
    m_itemFace->setCacheMode( QGraphicsItem::NoCache );
    m_itemFace->setZValue( m_faceZ );
    m_itemFace->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_itemFace->setTransformOriginPoint( m_originalHsiCtr );
    m_scene->addItem( m_itemFace );

    m_itemCase = new QGraphicsSvgItem( ":/icons/hsi/hsi_case.svg" );
    m_itemCase->setCacheMode( QGraphicsItem::NoCache );
    m_itemCase->setZValue( m_caseZ );
    m_itemCase->setTransform( QTransform::fromScale( m_scaleX, m_scaleY ), true );
    m_scene->addItem( m_itemCase );

    centerOn(width() / 2.0f , height() / 2.0f);

    updateView();
}

void BWidgetHsi::reset()
{
    m_itemFace = nullptr;
    m_itemCase = nullptr;

    m_heading = 0.0f;
}

void BWidgetHsi::updateView()
{
    m_itemFace->setRotation(-m_heading);
    m_scene->update();
}
