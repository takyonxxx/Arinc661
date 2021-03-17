#ifndef BTREEDRAW_H
#define BTREEDRAW_H

#include <QObject>
#include "bdrawscene.h"
#include "a661_manager/Managers/A661Manager.h"

class BDrawManager: public QObject
{
    Q_OBJECT

public:
    BDrawManager(DrawScene* scene);
    ~BDrawManager(){}

    GraphicsItem* drawGraphicItem(WidgetDefinition*, bool fromFile = false);
    void setItemGeometryFromFile(GraphicsItem *, int );
    void setItemGeometryFromProperty(GraphicsItem *, int );   
    void setItemWidgetProperties(GraphicsItem *, int );
    void setUserWidgetValues(GraphicsItem *);
    void getContainerXY(WidgetDefinition* widget, int &, int & ,int &, int &);

private:
    DrawScene* m_scene;
    A661::Managers::A661Manager *mA661Manager{};
};

#endif // BTREEDRAW_H
