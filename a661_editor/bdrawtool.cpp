#include "bdrawtool.h"
#include "bdrawobj.h"
#include "btreemodel.h"
#include "bpropertycontroller.h"
QList<DrawTool*> DrawTool::c_tools;
QPointF DrawTool::c_down;
QPointF DrawTool::c_last;
quint32 DrawTool::c_nDownFlags;

DrawShape DrawTool::c_drawShape = selection;

static SelectTool selectTool;
static WidgetTool   widgetTool(bwidget);
static RotationTool rotationTool;

static SelectMode selectMode = none;
static int nDragHandle = Handle_None;

static void setCursor(DrawScene * scene , const QCursor & cursor )
{
    QGraphicsView * view = scene->view();
    if (view)
        view->setCursor(cursor);
}

DrawTool::DrawTool(DrawShape shape)
{
    m_drawShape = shape ;
    m_hoverSizer = false;
    c_tools.push_back(this);
}

void DrawTool::mousePressEvent(QGraphicsSceneMouseEvent *event, DrawScene *scene)
{
    Q_UNUSED(scene)
    c_down = event->scenePos();
    c_last = event->scenePos();
}

void DrawTool::mouseMoveEvent(QGraphicsSceneMouseEvent *event, DrawScene *scene)
{
    Q_UNUSED(scene)
    c_last = event->scenePos();
}

void DrawTool::mouseReleaseEvent(QGraphicsSceneMouseEvent *event, DrawScene *scene)
{
    if (event->scenePos() == c_down )
        c_drawShape = selection;
    setCursor(scene,Qt::ArrowCursor);
}

void DrawTool::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event, DrawScene *scene)
{
    Q_UNUSED(event)
    Q_UNUSED(scene)
}

DrawTool *DrawTool::findTool(DrawShape drawShape)
{
    auto iter = c_tools.constBegin();
    for ( ; iter != c_tools.constEnd() ; ++iter ){
        if ((*iter)->m_drawShape == drawShape )
            return (*iter);
    }
    return nullptr;
}

SelectTool::SelectTool()
    :DrawTool(selection)
{
    dashRect = nullptr;
    selLayer = nullptr;
    opposite_ = QPointF();
}

void SelectTool::mousePressEvent(QGraphicsSceneMouseEvent *event, DrawScene *scene)
{
    DrawTool::mousePressEvent(event,scene);

    if ( event->button() != Qt::LeftButton ) return;

    if (!m_hoverSizer)
        scene->mouseEvent(event);

    scene->updateRelations();

    nDragHandle = Handle_None;
    selectMode = none;
    QList<QGraphicsItem *> items = scene->selectedItems();
    AbstractShape *item = nullptr;

    if ( items.count() == 1 )
        item = qgraphicsitem_cast<AbstractShape*>(items.first());

    if ( item != nullptr ){

        nDragHandle = item->collidesWithHandle(event->scenePos());
        if ( nDragHandle != Handle_None && nDragHandle <= Left )
            selectMode = size;
        else if ( nDragHandle > Left )
            selectMode = editor;
        else
            selectMode =  move;

        if ( nDragHandle!= Handle_None && nDragHandle <= Left ){
            opposite_ = item->opposite(nDragHandle);
            if( opposite_.x() == 0.0 )
                opposite_.setX(1);
            if (opposite_.y() == 0.0 )
                opposite_.setY(1);
        }
        setCursor(scene,Qt::ClosedHandCursor);

    }else if ( items.count() > 1 )
        selectMode =  move;

    if( selectMode == none ){
        selectMode = netSelect;
        if ( scene->view() ){
            QGraphicsView * view = scene->view();
            view->setDragMode(QGraphicsView::RubberBandDrag);
        }
#if 0
        if ( selLayer ){
            scene->destroyGroup(selLayer);
            selLayer = 0;
        }
#endif
    }

    if ( selectMode == move && items.count() == 1 ){

        if (dashRect ){
            scene->removeItem(dashRect);
            delete dashRect;
            dashRect = nullptr;
        }

        dashRect = new QGraphicsPathItem(item->shape());
        dashRect->setPen(Qt::DashLine);
        dashRect->setTransformOriginPoint(item->transformOriginPoint());
        dashRect->setTransform(item->transform());
        auto gItem = qgraphicsitem_cast<GraphicsItem*>(item);
        if(gItem  && gItem->getIsRotatable())
        {
            dashRect->setRotation(-1*gItem->proxy()->rotation());
        }
        else
            dashRect->setRotation(item->rotation());

        dashRect->setScale(item->scale());
        dashRect->setZValue(item->zValue());
        scene->addItem(dashRect);

        if (item && dashRect)
        {
            initialPositions = item->pos();

            if(item->parentItem())
                dashRect->setPos(item->parentItem()->scenePos() + item->pos());
            else
                dashRect->setPos(item->pos());
        }
    }
}

void SelectTool::mouseMoveEvent(QGraphicsSceneMouseEvent *event, DrawScene *scene)
{
    DrawTool::mouseMoveEvent(event,scene);
    QList<QGraphicsItem *> items = scene->selectedItems();
    AbstractShape* item = nullptr;
    if ( items.count() == 1 ){
        item = qgraphicsitem_cast<AbstractShape*>(items.first());
        if ( item != nullptr ){
            if ( nDragHandle != Handle_None && selectMode == size ){
                if (opposite_.isNull()){
                    opposite_ = item->opposite(nDragHandle);
                    if( opposite_.x() == 0.0 )
                        opposite_.setX(1);
                    if (opposite_.y() == 0.0 )
                        opposite_.setY(1);
                }

                QPointF new_delta = item->mapFromScene(c_last) - opposite_;
                QPointF initial_delta = item->mapFromScene(c_down) - opposite_;

                double sx = new_delta.x() / initial_delta.x();
                double sy = new_delta.y() / initial_delta.y();

                item->stretch(nDragHandle, sx , sy , opposite_);

                //emit scene->itemResize(item,nDragHandle,QPointF(sx,sy), false);

            } else if ( nDragHandle > Left  && selectMode == editor ){
                item->control(nDragHandle,c_last);
                emit scene->itemControl(item,nDragHandle,c_last,c_down);
            }
            else if(nDragHandle == Handle_None ){
                int handle = item->collidesWithHandle(event->scenePos());
                if ( handle != Handle_None){
                    setCursor(scene,Qt::OpenHandCursor);
                    m_hoverSizer = true;
                }else{
                    setCursor(scene,Qt::ArrowCursor);
                    m_hoverSizer = false;
                }
            }
        }
    }

    if ( selectMode == move ){
        setCursor(scene,Qt::ClosedHandCursor);

        if (item && dashRect)
        {
            QPointF pos = initialPositions + c_last - c_down;
            item->setPos(pos);

            if(item->parentItem())
                dashRect->setPos(item->parentItem()->scenePos() + item->pos());
            else
                dashRect->setPos(item->pos());
        }
    }

    if ( selectMode != size  && items.count() > 1)
    {
        scene->mouseEvent(event);
    }

}

void SelectTool::mouseReleaseEvent(QGraphicsSceneMouseEvent *event, DrawScene *scene)
{

    DrawTool::mouseReleaseEvent(event,scene);

    if ( event->button() != Qt::LeftButton ) return;

    QList<QGraphicsItem *> items = scene->selectedItems();
    if ( items.count() == 1 ){
        auto item = qgraphicsitem_cast<AbstractShape*>(items.first());
        if ( item != nullptr  && selectMode == move && c_last != c_down )
        {
            emit scene->itemMoved(item , c_last - c_down, false);
        }
        else if ( item !=nullptr && (selectMode == size || selectMode ==editor) && c_last != c_down ){

            item->updateCoordinate();
            auto gItem = dynamic_cast<GraphicsItem*>(item);
            if(gItem)
            {
                emit scene->itemUpdated(gItem , false);
            }
        }
    }else if ( items.count() > 1 && selectMode == move && c_last != c_down ){
        emit scene->itemMoved(nullptr , c_last - c_down, false);
    }

    if (selectMode == netSelect ){

        if ( scene->view() ){
            QGraphicsView * view = scene->view();
            view->setDragMode(QGraphicsView::NoDrag);
        }
#if 0
        if ( scene->selectedItems().count() > 1 ){
            selLayer = scene->createGroup(scene->selectedItems());
            selLayer->setSelected(true);
        }
#endif
    }
    if (dashRect ){
        scene->removeItem(dashRect);
        delete dashRect;
        dashRect = nullptr;
    }

    scene->updateRelations();

    selectMode = none;
    nDragHandle = Handle_None;
    m_hoverSizer = false;
    opposite_ = QPointF();
    scene->mouseEvent(event);
}

RotationTool::RotationTool()
    :DrawTool(rotation)
{
    lastAngle = 0;
    dashRect = nullptr;
}

void RotationTool::mousePressEvent(QGraphicsSceneMouseEvent *event, DrawScene *scene)
{
    DrawTool::mousePressEvent(event,scene);
    if ( event->button() != Qt::LeftButton ) return;

    if (!m_hoverSizer)
        scene->mouseEvent(event);

    scene->updateRelations();

    QList<QGraphicsItem *> items = scene->selectedItems();
    if ( items.count() == 1 ){
        auto item = qgraphicsitem_cast<AbstractShape*>(items.first());
        if ( item != nullptr){
            nDragHandle = item->collidesWithHandle(event->scenePos());
            if ( nDragHandle !=Handle_None)
            {
                QPointF origin = item->mapToScene(item->boundingRect().center());

                qreal len_y = c_last.y() - origin.y();
                qreal len_x = c_last.x() - origin.x();

                qreal angle = atan2(len_y,len_x)*180/M_PI;

                lastAngle = angle;
                selectMode = rotate;

                if (dashRect ){
                    scene->removeItem(dashRect);
                    delete dashRect;
                    dashRect = nullptr;
                }

                dashRect = new QGraphicsPathItem(item->shape());
                dashRect->setPen(Qt::DashLine);
                dashRect->setTransformOriginPoint(item->transformOriginPoint());
                dashRect->setTransform(item->transform());
                auto gItem = qgraphicsitem_cast<GraphicsItem*>(item);
                if(gItem && gItem->getIsRotatable())
                    dashRect->setRotation(-1*gItem->proxy()->rotation());

                dashRect->setScale(item->scale());
                dashRect->setZValue(item->zValue());
                scene->addItem(dashRect);
                if(item->parentItem())
                    dashRect->setPos(item->parentItem()->scenePos() + item->pos());
                else
                    dashRect->setPos(item->pos());
                setCursor(scene,QCursor((QPixmap(":/icons/rotate.png"))));
            }
            else{
                c_drawShape = selection;
                selectTool.mousePressEvent(event,scene);
            }
        }
    }
}

void RotationTool::mouseMoveEvent(QGraphicsSceneMouseEvent *event, DrawScene *scene)
{
    DrawTool::mouseMoveEvent(event,scene);
    QList<QGraphicsItem *> items = scene->selectedItems();
    if ( items.count() == 1 ){
        auto item = qgraphicsitem_cast<AbstractShape*>(items.first());
        if ( item != nullptr && nDragHandle !=Handle_None && selectMode == rotate ){

            QPointF origin = item->mapToScene(item->boundingRect().center());

            qreal len_y = c_last.y() - origin.y();
            qreal len_x = c_last.x() - origin.x();
            qreal angle = atan2(len_y,len_x)*180/M_PI;

            angle = item->rotation() + int(angle - lastAngle) ;

            if ( angle > 360 )
                angle -= 360;
            if ( angle < -360 )
                angle+=360;

            if ( dashRect ){
                auto gItem = qgraphicsitem_cast<GraphicsItem*>(item);
                if(gItem && gItem->getIsRotatable())
                    dashRect->setRotation( angle );
            }

            setCursor(scene,QCursor((QPixmap(":/icons/rotate.png"))));
        }
        else if ( item )
        {
            int handle = item->collidesWithHandle(event->scenePos());
            if ( handle != Handle_None){
                setCursor(scene,QCursor((QPixmap(":/icons/rotate.png"))));
                m_hoverSizer = true;
            }else{
                setCursor(scene,Qt::ArrowCursor);
                m_hoverSizer = false;
            }
        }
    }
    scene->mouseEvent(event);
}

void RotationTool::mouseReleaseEvent(QGraphicsSceneMouseEvent *event, DrawScene *scene)
{
    DrawTool::mouseReleaseEvent(event,scene);
    if ( event->button() != Qt::LeftButton ) return;

    QList<QGraphicsItem *> items = scene->selectedItems();
    if ( items.count() == 1 ){
        auto item = qgraphicsitem_cast<AbstractShape*>(items.first());
        if ( item != nullptr  &&  nDragHandle !=Handle_None && selectMode == rotate ){

            QPointF origin = item->mapToScene(item->boundingRect().center());
            //QPointF delta = c_last - origin ;
            qreal len_y = c_last.y() - origin.y();
            qreal len_x = c_last.x() - origin.x();
            qreal angle = atan2(len_y,len_x)*180/M_PI,oldAngle = item->rotation();
            angle = item->rotation() + int(angle - lastAngle) ;

            if ( angle > 360 )
                angle -= 360;
            if ( angle < -360 )
                angle+=360;

            auto gItem = qgraphicsitem_cast<GraphicsItem*>(item);
            if(gItem && gItem->getIsRotatable())
            {
                gItem->setRotation(angle);
                gItem->setProxyRotation(angle);
            }

            emit scene->itemRotate(item , oldAngle,false);
        }
    }

    setCursor(scene,Qt::ArrowCursor);
    scene->updateRelations();

    selectMode = none;
    nDragHandle = Handle_None;
    lastAngle = 0;
    m_hoverSizer = false;
    if (dashRect ){
        scene->removeItem(dashRect);
        delete dashRect;
        dashRect = nullptr;
    }
    scene->mouseEvent(event);
}

WidgetTool::WidgetTool(DrawShape drawShape)
    :DrawTool(drawShape)
{
    lineItem_ = nullptr;
    type_ = A661Constant16Bit::A661_NULL;
    m_nPoints = 0;
    graphicItem_ = nullptr;
}

void WidgetTool::mousePressEvent(QGraphicsSceneMouseEvent *event, DrawScene *scene)
{
    if ( event->button() != Qt::LeftButton ) return;

    scene->clearSelection();

    DrawTool::mousePressEvent(event,scene);
    auto widget = A661::Managers::A661Manager::getInstance()->getCurrentWidget();
    if(!widget)return;

    auto type_Id = widget->getTypeId();
    auto type_Name = widget->getType();

    auto newId = QString::number(scene->generateId());

    QString name;
    name.append(widget->getName());
    name.append("_" + newId);
    name = name.remove("A661_").toLower();
    bool rotatable = true;

    widget->setName(name);

    A661::Managers::A661Manager::getInstance()->addProperty(widget, A661_WidgetIdent_TEXT, newId);
    A661::Managers::A661Manager::getInstance()->addDefaultPropertiesToWidget(widget);

    if(type_Id == static_cast<int>(A661Constant16Bit::A661_GP_LINE))
    {
        if ( lineItem_ == nullptr )
        {
            lineItem_ = new BGraphicsLineItem(nullptr);
            lineItem_->setWidget(scene, widget);
            lineItem_->setIsRotatable(false);
            scene->addItem(lineItem_);
            lineItem_->setPos(event->scenePos());
            lineItem_->addPoint(c_down);
            lineItem_->setSelected(true);
            m_nPoints++;

        }
        lineItem_->addPoint(c_down + QPoint(1,0));
        m_nPoints++;
        selectMode = size ;
        nDragHandle = lineItem_->handleCount();
    }
    else
    {
        graphicItem_ = new BGraphicsItem();
        scene->addItem(graphicItem_);

        graphicItem_->setWidget(scene, widget);
        graphicItem_->setIsRotatable(rotatable);
        graphicItem_->setSelected(true);
        graphicItem_->setPos(event->scenePos());
        graphicItem_->setProxyZValue(graphicItem_->zValue() - .1);

        if(type_Id == static_cast<int>(A661Constant16Bit::A661_COMBO_BOX))
        {
            widget->addArrayValue(A661_EntryList_TEXT, "ONE");
            widget->addArrayValue(A661_EntryList_TEXT, "TWO");
            widget->addArrayValue(A661_EntryList_TEXT, "THREE");
            A661::Managers::A661Manager::getInstance()->updateProperty(widget, A661_NumberOfEntries_TEXT, "3");
            A661::Managers::A661Manager::getInstance()->updateProperty(widget, A661_SelectedEntry_TEXT, "1");
            auto combo = dynamic_cast<QComboBox*>(graphicItem_->getGraphicWidget()->currentWidget_);
            if(combo)
            {
                QStringList list;
                list.append("ONE");
                list.append("TWO");
                list.append("THREE");

                combo->clear();
                combo->addItems(list);
                auto selectedEntry = 1;
                combo->setCurrentIndex(selectedEntry - 1);
            }
        }
        else if(type_Id == static_cast<int>(A661Constant16Bit::A661_SCROLL_LIST))
        {
            widget->addArrayValue(A661_LabelStringArray_TEXT, "ONE");
            widget->addArrayValue(A661_LabelStringArray_TEXT, "TWO");
            widget->addArrayValue(A661_LabelStringArray_TEXT, "THREE");
            A661::Managers::A661Manager::getInstance()->updateProperty(widget, A661_NumberOfEntries_TEXT, "3");
            A661::Managers::A661Manager::getInstance()->updateProperty(widget, A661_SelectedEntry_TEXT, "1");
            auto listWidget = dynamic_cast<QListWidget*>(graphicItem_->getGraphicWidget()->currentWidget_);
            if(listWidget)
            {
                QStringList list;
                list.append("ONE");
                list.append("TWO");
                list.append("THREE");

                listWidget->clear();
                listWidget->addItems(list);
                auto selectedEntry = 1;
                listWidget->setCurrentRow(selectedEntry - 1);
            }
        }

        c_down += QPoint(2,2);
        selectMode = size;
        nDragHandle = RightBottom;
    }
}

void WidgetTool::mouseMoveEvent(QGraphicsSceneMouseEvent *event, DrawScene *scene)
{
    auto widget = A661::Managers::A661Manager::getInstance()->getCurrentWidget();
    if(!widget)return;

    auto type = widget->getTypeId();

    if(type == static_cast<int>(A661Constant16Bit::A661_GP_LINE))
    {
        DrawTool::mouseMoveEvent(event,scene);
        setCursor(scene,Qt::CrossCursor);
        if ( lineItem_ != nullptr ){
            if ( nDragHandle != Handle_None && selectMode == size ){
                lineItem_->control(nDragHandle,c_last);
            }
        }
    }
    else
    {
        setCursor(scene,Qt::CrossCursor);
        selectTool.mouseMoveEvent(event,scene);
    }
}

void WidgetTool::mouseReleaseEvent(QGraphicsSceneMouseEvent *event, DrawScene *scene)
{
    auto widget = A661::Managers::A661Manager::getInstance()->getCurrentWidget();
    if(!widget)return;

    auto type = widget->getTypeId();

    if(type == static_cast<int>(A661Constant16Bit::A661_GP_LINE))
    {
        DrawTool::mousePressEvent(event,scene);

        lineItem_->endPoint(event->scenePos());
        lineItem_->updateCoordinate();
        emit scene->itemAdded( lineItem_ );
        lineItem_ = nullptr;
        selectMode = none;
        c_drawShape = selection;
        m_nPoints = 0;
    }
    else
    {
        selectTool.mouseReleaseEvent(event,scene);

        if ( event->scenePos() == (c_down-QPoint(2,2))){

            if ( graphicItem_ != nullptr){
                graphicItem_->setSelected(false);
                scene->removeItem(graphicItem_);
                scene->reinstateId();
                delete graphicItem_ ;
                graphicItem_ = nullptr;
            }
        }else if( graphicItem_ ){
            emit scene->itemAdded( graphicItem_ );
        }
        c_drawShape = selection;
    }
}


