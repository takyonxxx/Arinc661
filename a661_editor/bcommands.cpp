#include "bcommands.h"
#include <QDebug>
MoveShapeCommand::MoveShapeCommand(QGraphicsScene *graphicsScene, const QPointF &delta, QUndoCommand *parent)
    : QUndoCommand(parent)
{
    myItem = nullptr;
    myItems = graphicsScene->selectedItems();
    myGraphicsScene = graphicsScene;
    myDelta = delta;
    bMoved = true;
}

MoveShapeCommand::MoveShapeCommand(QGraphicsItem * item, const QPointF &delta, QUndoCommand *parent)
    : QUndoCommand(parent)
{
    myGraphicsScene = item->scene();
    myItem = item;
    myDelta = delta;
    bMoved = true;
}

//! [2]
void MoveShapeCommand::undo()
{
    if ( myItem )
    {
        myItem->moveBy(-myDelta.x(),-myDelta.y());
        auto  gItem = qgraphicsitem_cast<GraphicsItem*>(myItem);
        if ( gItem )
        {
            gItem->updateCoordinate();
        }
    }
    else if( myItems.count() > 0 ){
        for (auto & item:  myItems) {
            item->moveBy(-myDelta.x(),-myDelta.y());
            auto  gItem = qgraphicsitem_cast<GraphicsItem*>(item);
            if ( gItem )
            {
                gItem->updateCoordinate();
            }
        }
    }

    auto scene = dynamic_cast<DrawScene*>(myGraphicsScene);
    if(scene)
    {
        scene->updateRelations();
    }

    setText(QObject::tr("Undo Move %1,%2")
            .arg(-myDelta.x()).arg(-myDelta.y()));
    bMoved = false;
}
//! [2]

//! [3]
void MoveShapeCommand::redo()
{
    if ( !bMoved ){
        if ( myItem ){
            myItem->moveBy(myDelta.x(),myDelta.y());
            auto  gItem = qgraphicsitem_cast<GraphicsItem*>(myItem);
            if ( gItem )
            {
                gItem->updateCoordinate();
            }
            myItem->scene()->update();
        }else if( myItems.count() > 0 ){
            for (auto & item: myItems) {
                item->moveBy(myDelta.x(),myDelta.y());
                auto  gItem = qgraphicsitem_cast<GraphicsItem*>(item);
                if ( gItem )
                {
                    gItem->updateCoordinate();
                }
            }
            myGraphicsScene->update();
        }
    }

    auto scene = dynamic_cast<DrawScene*>(myGraphicsScene);
    if(scene)
    {
        scene->updateRelations();
    }

    setText(QObject::tr("Redo Move %1,%2")
            .arg(myDelta.x()).arg(myDelta.y()));

}
//! [3]
//! [4]
RemoveShapeCommand::RemoveShapeCommand(QGraphicsScene *scene, QUndoCommand *parent)
    : QUndoCommand(parent)
{
    myGraphicsScene = scene;
    items = myGraphicsScene->selectedItems();
}

//! [5]
void RemoveShapeCommand::undo()
{
    for (auto & item: items) {
        auto  g = dynamic_cast<QGraphicsItemGroup*>(item->parentItem());
        if ( !g )
        {
            myGraphicsScene->addItem(item);

            auto  gItem = qgraphicsitem_cast<GraphicsItem*>(item);
            if ( gItem )
            {
                gItem->setWidget(myGraphicsScene, gItem->getWidget());
                gItem->updateCoordinate();
            }
        }
    }
    myGraphicsScene->update();

    auto scene = dynamic_cast<DrawScene*>(myGraphicsScene);
    if(scene)
    {
        scene->updateRelations();
    }
    setText(QObject::tr("Undo Delete %1").arg(items.count()));
}
//! [5]

//! [6]
void RemoveShapeCommand::redo()
{
    for (auto & item: items) {

        auto  g = dynamic_cast<QGraphicsItemGroup*>(item->parentItem());
        if ( !g )
        {
            auto  gItem = qgraphicsitem_cast<GraphicsItem*>(item);
            if ( gItem )
            {
                gItem->setWidget(myGraphicsScene, gItem->getWidget());
                gItem->updateCoordinate();
            }

            myGraphicsScene->removeItem(item);
        }

    }
    auto scene = dynamic_cast<DrawScene*>(myGraphicsScene);
    if(scene)
    {
        scene->updateRelations();
    }
    setText(QObject::tr("Redo Delete %1").arg(items.count()));
}
//! [6]

//! [7]
AddShapeCommand::AddShapeCommand(QGraphicsItem *item,
                                 QGraphicsScene *scene, QUndoCommand *parent)
    : QUndoCommand(parent)
{
    static int itemCount = 0;

    myGraphicsScene = scene;
    myDiagramItem = item;
    if(item->parentItem())
        initialPosition = item->parentItem()->scenePos() + item->pos();
    else
        initialPosition = item->pos();

    ++itemCount;
}
//! [7]

AddShapeCommand::~AddShapeCommand()
{
    if (!myDiagramItem->scene())
        delete myDiagramItem;
}

//! [8]
void AddShapeCommand::undo()
{
    myGraphicsScene->removeItem(myDiagramItem);
    myGraphicsScene->update();
    auto scene = dynamic_cast<DrawScene*>(myGraphicsScene);
    if(scene)
    {
        scene->updateRelations();
    }
    setText(QObject::tr("Undo Add %1")
            .arg(createCommandString(myDiagramItem, initialPosition)));

}
//! [8]

//! [9]
void AddShapeCommand::redo()
{
    if ( myDiagramItem->scene() == nullptr )
    {
        myGraphicsScene->addItem(myDiagramItem);
        myDiagramItem->setPos(initialPosition);

        auto  gItem = qgraphicsitem_cast<GraphicsItem*>(myDiagramItem);
        if ( gItem )
        {
            gItem->setWidget(myDiagramItem->scene(), gItem->getWidget());
            gItem->updateCoordinate();
        }
    }

    myGraphicsScene->update();
    auto scene = dynamic_cast<DrawScene*>(myGraphicsScene);
    if(scene)
    {
        scene->updateRelations();
    }

    setText(QObject::tr("Redo Add %1")
            .arg(createCommandString(myDiagramItem, initialPosition)));

}

QString createCommandString(QGraphicsItem *item, const QPointF &pos)
{
    Q_UNUSED(item)
    return QObject::tr("Item at (%1, %2)")
            .arg(pos.x()).arg(pos.y());
}


RotateShapeCommand::RotateShapeCommand(QGraphicsItem *item, const qreal oldAngle, QUndoCommand *parent)
    :QUndoCommand(parent)
{
    myItem = item;
    myOldAngle = oldAngle;
    newAngle = item->rotation();

}

void RotateShapeCommand::undo()
{
    myItem->setRotation(myOldAngle);
    auto  gItem = qgraphicsitem_cast<GraphicsItem*>(myItem);
    if(gItem)
    {
        gItem->updateCoordinate();
        gItem->setProxyRotation(myOldAngle);
    }
    myItem->scene()->update();
    auto scene = dynamic_cast<DrawScene*>(myItem->scene());
    if(scene)
    {
        scene->updateRelations();
    }
    setText(QObject::tr("Undo Rotate %1").arg(newAngle));
}

void RotateShapeCommand::redo()
{
    myItem->setRotation(newAngle);
    auto  gItem = qgraphicsitem_cast<GraphicsItem*>(myItem);
    if(gItem)
    {
        gItem->updateCoordinate();
        gItem->setProxyRotation(newAngle);
    }
    myItem->update();
    auto scene = dynamic_cast<DrawScene*>(myItem->scene());
    if(scene)
    {
        scene->updateRelations();
    }
    setText(QObject::tr("Redo Rotate %1").arg(newAngle));
}


GroupShapeCommand::GroupShapeCommand(QGraphicsItemGroup * group,
                                     QGraphicsScene *graphicsScene,
                                     QUndoCommand *parent)
    : QUndoCommand(parent)
{
    myGraphicsScene = graphicsScene;
    myGroup = group;
    items = group->childItems();
    b_undo = false;
}

void GroupShapeCommand::undo()
{
    myGroup->setSelected(false);
    QList<QGraphicsItem*> plist = myGroup->childItems();
    for (auto & item: plist){
        item->setSelected(true);

        auto  gItem = qgraphicsitem_cast<GraphicsItem*>(item);
        if ( gItem )gItem->updateCoordinate();

        myGroup->removeFromGroup(item);
    }
    myGraphicsScene->removeItem(myGroup);
    myGraphicsScene->update();
    b_undo = true;

    auto scene = dynamic_cast<DrawScene*>(myGraphicsScene);
    if(scene)
    {
        scene->updateRelations();
    }

    setText(QObject::tr("Undo Group %1").arg(items.count()));

}

void GroupShapeCommand::redo()
{
    if (b_undo){
        for (auto & item: items){
            item->setSelected(false);

            auto  g = dynamic_cast<QGraphicsItemGroup*>(item->parentItem());
            if ( !g )
            {
                myGroup->addToGroup(item);

                auto  gItem = qgraphicsitem_cast<GraphicsItem*>(item);
                if ( gItem )
                {
                    gItem->setWidget(myGraphicsScene, gItem->getWidget());
                    gItem->updateCoordinate();
                }
            }
        }
    }
    myGroup->setSelected(true);
    if ( myGroup->scene() == nullptr )
        myGraphicsScene->addItem(myGroup);
    myGraphicsScene->update();

    auto scene = dynamic_cast<DrawScene*>(myGraphicsScene);
    if(scene)
    {
        scene->updateRelations();
    }

    setText(QObject::tr("Redo Group %1").arg(items.count()));

}


UnGroupShapeCommand::UnGroupShapeCommand(QGraphicsItemGroup *group,
                                         QGraphicsScene *graphicsScene,
                                         QUndoCommand *parent)
    :QUndoCommand(parent)
{
    myGraphicsScene = graphicsScene;
    myGroup = group;
    items = group->childItems();
}

void UnGroupShapeCommand::undo()
{
    for (auto & item: items){
        item->setSelected(false);
        auto  g = dynamic_cast<QGraphicsItemGroup*>(item->parentItem());
        if ( !g )
        {
            myGroup->addToGroup(item);

            auto  gItem = qgraphicsitem_cast<GraphicsItem*>(item);
            if ( gItem )gItem->updateCoordinate();
        }
    }
    myGroup->setSelected(true);
    if ( myGroup->scene() == nullptr )
        myGraphicsScene->addItem(myGroup);
    myGraphicsScene->update();
    auto scene = dynamic_cast<DrawScene*>(myGraphicsScene);
    if(scene)
    {
        scene->updateRelations();
    }
    setText(QObject::tr("Undo UnGroup %1").arg(items.count()));

}

void UnGroupShapeCommand::redo()
{
    myGroup->setSelected(false);
    for (auto & item: myGroup->childItems()){
        item->setSelected(true);
        myGroup->removeFromGroup(item);
        auto  gItem = qgraphicsitem_cast<GraphicsItem*>(item);
        if ( gItem )gItem->updateCoordinate();
    }
    myGraphicsScene->removeItem(myGroup);
    myGraphicsScene->update();
    auto scene = dynamic_cast<DrawScene*>(myGraphicsScene);
    if(scene)
    {
        scene->updateRelations();
    }
    setText(QObject::tr("Redo UnGroup %1").arg(items.count()));

}


ResizeShapeCommand::ResizeShapeCommand(QGraphicsItem *item,
                                       int handle,
                                       const QPointF& scale,
                                       QUndoCommand *parent)
{
    Q_UNUSED(parent)
    myItem = item;
    handle_ = handle;
    scale_  = QPointF(scale) ;
    opposite_ = Handle_None;
    bResized = true;
}

void ResizeShapeCommand::undo()
{

    int handle = handle_;

    auto  gItem = qgraphicsitem_cast<GraphicsItem*>(myItem);
    if ( gItem ){
        if ( Handle_None != opposite_ ){
            handle = opposite_;
        }

        gItem->stretch(handle,1./scale_.x(),1./scale_.y(),gItem->opposite(handle));
        gItem->updateCoordinate();
        gItem->update();
    }
    bResized = false;
    auto scene = dynamic_cast<DrawScene*>(myItem->scene());
    if(scene)
    {
        scene->updateRelations();
    }
    setText(QObject::tr("Undo Resize %1,%2 ,handle:%3")
            .arg(1./scale_.x(),8,'f',2).arg(1./scale_.y(),8,'f',2).arg(handle));

}

void ResizeShapeCommand::redo()
{
    int handle = handle_;
    if ( !bResized ){
        auto  gItem = qgraphicsitem_cast<GraphicsItem*>(myItem);
        if ( gItem ){
            gItem->stretch(handle,scale_.x(),scale_.y(),gItem->opposite(handle));
            gItem->updateCoordinate();
            gItem->update();
            auto scene = dynamic_cast<DrawScene*>(gItem);
            if(scene)
            {
                scene->updateRelations();
            }
        }
    }

    setText(QObject::tr("Redo Resize %1,%2 ,handle:%3")
            .arg(scale_.x(),8,'f',2).arg(scale_.y(),8,'f',2).arg(handle));

}
bool ResizeShapeCommand::mergeWith(const QUndoCommand *command)
{
    if (command->id() != ResizeShapeCommand::Id )
        return false;

    auto cmd = dynamic_cast<const ResizeShapeCommand *>(command);
    if(!cmd)return false;

    auto item = cmd->myItem;

    if (myItem != item)
        return false;

    if ( cmd->handle_ != handle_ )
        return false;

    auto ab = qgraphicsitem_cast<GraphicsItem*>(item);

    opposite_ = ab->swapHandle(cmd->handle_,cmd->scale_);

    handle_ = cmd->handle_;
    scale_ = cmd->scale_;
    auto scene = dynamic_cast<DrawScene*>(item);
    if(scene)
    {
        scene->updateRelations();
    }
    setText(QObject::tr(" mergeWith Resize %1,%2,%3,%4")
            .arg(scale_.x(),8,'f',2).arg(scale_.y() ,8,'f',2).arg(handle_).arg(opposite_));

    return true;
}

ControlShapeCommand::ControlShapeCommand(QGraphicsItem *item,
                                         int handle,
                                         const QPointF& newPos,
                                         const QPointF& lastPos,
                                         QUndoCommand *parent)
{
    Q_UNUSED(parent)
    myItem = item;
    handle_ = handle;
    lastPos_  = QPointF(lastPos) ;
    newPos_ = QPointF(newPos);
    bControled = true;
}

void ControlShapeCommand::undo()
{

    auto  gItem = qgraphicsitem_cast<GraphicsItem*>(myItem);
    if ( gItem ){
        gItem->control(handle_,lastPos_);
        gItem->updateCoordinate();
        gItem->update();
    }
    bControled = false;
    auto scene = dynamic_cast<DrawScene*>(gItem);
    if(scene)
    {
        scene->updateRelations();
    }
    setText(QObject::tr("Undo Control %1,%2")
            .arg(lastPos_.x()).arg(lastPos_.y()));

}

void ControlShapeCommand::redo()
{
    if ( !bControled ){
        auto  gItem = qgraphicsitem_cast<GraphicsItem*>(myItem);
        if ( gItem ){
            gItem->control(handle_,newPos_);
            gItem->updateCoordinate();
            gItem->update();

            auto scene = dynamic_cast<DrawScene*>(gItem);
            if(scene)
            {
                scene->updateRelations();
            }
        }
    }

    setText(QObject::tr("Redo Control %1,%2")
            .arg(newPos_.x()).arg(newPos_.y()));

}
bool ControlShapeCommand::mergeWith(const QUndoCommand *command)
{
    if (command->id() != ControlShapeCommand::Id )
        return false;

    auto cmd = dynamic_cast<const ControlShapeCommand *>(command);
    if(!cmd) return false;

    auto item = cmd->myItem;

    if (myItem != item )
        return false;
    if ( cmd->handle_ != handle_ )
        return false;
    handle_ = cmd->handle_;
    lastPos_ = cmd->lastPos_;
    newPos_  = cmd->newPos_;
    auto scene = dynamic_cast<DrawScene*>(item);
    if(scene)
    {
        scene->updateRelations();
    }
    setText(QObject::tr(" mergeWith Control %1,%2,%3")
            .arg(newPos_.x()).arg(newPos_.y()).arg(handle_));

    return true;
}
