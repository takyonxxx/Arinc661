#ifndef PROPERTYCONTROLLER_H
#define PROPERTYCONTROLLER_H

#include "qtvariantproperty.h"
#include "qttreepropertybrowser.h"
#include "qtpropertybrowser.h"
#include "btreemodel.h"

class BPropertyController : public QWidget
{
    Q_OBJECT

public:
    BPropertyController(QWidget *parent = nullptr);
    ~BPropertyController();

    static BPropertyController* getInstance();
    void setProperty(WidgetDefinition*);
    void setLayerProperty(Layer *);
    void setPropertyByName(WidgetDefinition*, const QString &);

    GraphicsItem *getCurrentGraphicItem() const;
    void setCurrentGraphicItem(GraphicsItem *currentGraphicItem);
    void clearProperty();

    QtVariantPropertyManager *getManager() const;    
    QMap<QtProperty *, int>      m_propertyToIndex{};

private:

    A661::Managers::A661Manager *mA661Manager{};

    QtAbstractPropertyBrowser   *m_Browser{};
    QtVariantPropertyManager    *m_Manager{};   
    QList<QtProperty *>          m_TopLevelProperties{};
    GraphicsItem                *m_currentGraphicItem{};

    QtProperty* getProperties(WidgetDefinition* );
    QtProperty* getLayerProperties(Layer*);
    QtProperty* getPropertyByName(WidgetDefinition*, const QString &);
    bool addArrayProp(WidgetDefinition* widget);

    bool setAttrValues(WidgetProperty*, const QString&);
    bool setColorAttrValues(WidgetProperty* tProperty);   

    QtVariantProperty *pitem {};

public slots:

    void propertyValueChanged(QtProperty *, const QVariant &);
private:
    static BPropertyController *theInstance_;
};

#endif
