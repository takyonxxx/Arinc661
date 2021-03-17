#include "bdrawview.h"

#include <QSvgGenerator>
#include <QXmlStreamWriter>
#include <QXmlStreamReader>

DrawView::DrawView(DrawScene *scene, bool hideRuler)
    :QGraphicsView(scene),
      m_scene(scene)
{
    setRenderHints(QPainter::Antialiasing);
    setRenderHints(QPainter::SmoothPixmapTransform);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    currentRow = 0;

    m_treeModel = BTreeModel::getInstance();
    mA661Manager = A661::Managers::A661Manager::getInstance();   

    m_hruler = new QtRuleBar(Qt::Horizontal,this,this);
    m_vruler = new QtRuleBar(Qt::Vertical,this,this);
    box = new QtCornerBox(this);
    isServer_ = hideRuler;

    if(isServer_)
    {
        m_hruler->setHidden(true);
        m_vruler->setHidden(true);
        box->setHidden(true);
    }

    setViewport(new QWidget);

    setAttribute(Qt::WA_DeleteOnClose);
    isUntitled_ = true;

    setTransform(transform().scale(1,-1));
    isModified_ = false;
}

void DrawView::zoomIn()
{
    scale(1.05, 1.05);
    updateRuler();
}

void DrawView::zoomOut()
{
    scale(1 / 1.05, 1 / 1.05);
    updateRuler();
}

int DrawView::newFile()
{
    static int sequenceNumber = 1;

    isUntitled_ = true;
    curFile_ = tr("ARINC_WidgetSet%1.xml").arg(sequenceNumber++);
    setWindowTitle(curFile_ + "[*]");
    return sequenceNumber - 1;
}

bool DrawView::loadXmlFile(const QString &fileName)
{
    mA661Manager->setDefinition(nullptr);

    if(!m_scene)
        return false;

    BDrawManager *drawManager = new BDrawManager(m_scene);
    if(!drawManager)return false;

    const bool succeeded = mA661Manager->readDfFile(fileName);
    if(succeeded)
    {
        setCurrentFile(fileName);
        m_treeModel->reset();

        auto defination = mA661Manager->getDefinition();
        if(!defination)return false;

        m_treeModel->setDefinition(defination);

        QStringList headers;
        headers << defination->getName();
        m_treeModel->setHorizontalHeaderLabels(headers);

        if(m_treeModel && !m_treeModel->hasChildren())
        {
            m_treeModel->insertRootItem(defination->getLayerByIndex(0)->getName());
        }        

        auto lSize =  defination->getLayerSize();
        for (int i = 0; i< lSize; ++i)
        {
            auto layer = defination->getLayerByIndex(i);
            drawLayerItems(drawManager, layer);
        }
    }
    m_scene->updateRelations();
    return succeeded;
}

void DrawView::drawLayerItems(BDrawManager *drawManager, Layer* layer)
{
    auto wSize =  layer->getWidgetSize();

    for (int i = 0; i< wSize; i++)
    {
        auto widget = layer->getWidgetByIndex(i);
        drawWidgetItems(drawManager, widget);
    }
}

void DrawView::drawWidgetItems(BDrawManager *drawManager, WidgetDefinition* widget)
{
    if(!widget)return;

    drawManager->drawGraphicItem(widget, true);

    auto cwSize =  widget->getChildrenSize();
    for (int i = 0; i< cwSize; i++)
    {
        auto cWidget = widget->getChildByIndex(i);
        cWidget->setParent(widget);
        drawWidgetItems(drawManager, cWidget);
    }
}

bool DrawView::saveXml()
{
    if (isUntitled_) {
        return saveXmlAs();
    }
    return saveXmlFile(curFile_);
}

bool DrawView::saveXmlAs()
{
    auto fileName = QFileDialog::getSaveFileName(this, tr("Save As"), curFile_);
    if (fileName.isEmpty())
        return false;

    return saveXmlFile(fileName);
}

bool DrawView::saveXmlFile(const QString &fileName)
{
    isModified_ = false;
    setCurrentFile(fileName);

    return  mA661Manager->writeDfFile(fileName);
}

QString DrawView::userFriendlyCurrentFile()
{
    return strippedName(curFile_);
}

void DrawView::closeEvent(QCloseEvent *event)
{    
    if (maybeSave()) {
        event->accept();
    } else {
        event->ignore();
    }
}

void DrawView::mouseMoveEvent(QMouseEvent *event)
{
    if(isServer_)return;

    auto pt =mapToScene(event->pos());
    m_hruler->updatePosition(event->pos());
    m_vruler->updatePosition(event->pos());
    emit positionChanged( static_cast<int>(pt.x()) , static_cast<int>(pt.y()));
    QGraphicsView::mouseMoveEvent(event);
}

void DrawView::resizeEvent(QResizeEvent *event)
{
    QGraphicsView::resizeEvent(event);

    if(isServer_)return;

    this->setViewportMargins(RULER_SIZE-1,RULER_SIZE-1,0,0);
    m_hruler->resize(this->size().width()- RULER_SIZE - 1,RULER_SIZE);
    m_hruler->move(RULER_SIZE,0);
    m_vruler->resize(RULER_SIZE,this->size().height() - RULER_SIZE - 1);
    m_vruler->move(0,RULER_SIZE);

    box->resize(RULER_SIZE,RULER_SIZE);
    box->move(0,0);
    updateRuler();
}

void DrawView::scrollContentsBy(int dx, int dy)
{
    QGraphicsView::scrollContentsBy(dx,dy);
    updateRuler();
}

void DrawView::updateRuler()
{
    if ( scene() == nullptr) return;
    auto viewbox = this->rect();
    auto offset = mapFromScene(scene()->sceneRect().topLeft());
    auto factor =  1./transform().m11();
    auto lower_x = factor * ( viewbox.left()  - offset.x() );
    auto upper_x = factor * ( viewbox.right() -RULER_SIZE- offset.x()  );
    m_hruler->setRange(lower_x,upper_x,upper_x - lower_x );
    m_hruler->update();

    auto lower_y = factor * ( viewbox.top() - offset.y()) * -1;
    auto upper_y = factor * ( viewbox.bottom() - RULER_SIZE - offset.y() ) * -1;

    m_vruler->setRange(lower_y,upper_y,upper_y - lower_y );
    m_vruler->update();
}

bool DrawView::maybeSave()
{
    if (isModified()) {
        QMessageBox::StandardButton ret;
        ret = QMessageBox::warning(this, tr("MDI"),
                                   tr("'%1' has been modified.\n"
                                      "Do you want to save your changes?")
                                   .arg(userFriendlyCurrentFile()),
                                   QMessageBox::Save | QMessageBox::Discard
                                   | QMessageBox::Cancel);
        if (ret == QMessageBox::Save)
            return saveXml();
    }

    return true;
}

void DrawView::setCurrentFile(const QString &fileName)
{
    curFile_ = QFileInfo(fileName).canonicalFilePath();
    isUntitled_ = false;
    setModified(false);
    setWindowModified(false);
    setWindowTitle(userFriendlyCurrentFile() + "[*]");
}

QString DrawView::strippedName(const QString &fullFileName)
{
    return QFileInfo(fullFileName).fileName();

}

bool DrawView::isServer() const
{
    return isServer_;
}
