#ifndef BNODEEDITOR_LAYER_H
#define BNODEEDITOR_LAYER_H


#include <QtCore/QString>

#include "WidgetProperty.h"
#include "WidgetDefinition.h"
#include "a661_editor/barincconstants.h"

class Layer {
    QString mName{};  
    QString mXmlTypeName{};
    QQueue<QPair<QString,WidgetProperty*>> mMapProperty{};
    QQueue<QPair<QString,WidgetDefinition*>> mMapWidgets{};
private:
protected:
public:
    Layer(QString pXmlTypeName ="a661_layer");
    void fromXml(QXmlStreamReader &);
    void print();
    const QString &getName() const;
    void setName(const QString &);
    void addWidget(WidgetDefinition*);
    bool removeWidget(WidgetDefinition *);
    bool removeChildWidget(WidgetDefinition *);
    int getWidgetSize();
    void clear();
    void clearChild(WidgetDefinition* );
    WidgetDefinition* getWidgetByIndex(int );
    bool doesWidgetExist(const QString& );   
    bool doesPropertyExist(WidgetProperty *);

    QString getLayerId();
    QString getContextId();
    void addProperty(const QString & , const QString & );    
    QString getPropertyValueByName(const QString &pName);
    QQueue<QPair<QString, WidgetProperty *> > getMapProperty() const;

    WidgetDefinition* getWidgetByIdent(const QString &);
    WidgetDefinition* findChildWidget(WidgetDefinition *widget, const QString &);
};


#endif //BNODEEDITOR_LAYER_H
