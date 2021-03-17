#ifndef BNODEEDITOR_WIDGETDEFINITION_H
#define BNODEEDITOR_WIDGETDEFINITION_H

#include <QtCore/qmap.h>
#include <QQueue>
#include <QMutex>
#include "WidgetProperty.h"

class WidgetDefinition {
private:
    //QMap<QString,WidgetProperty*> mMapProperty;
    QQueue<QPair<QString,WidgetProperty*>> mMapProperty;
    QQueue<QPair<QString,QString>> mMapArrayProperty;
    QQueue<QPair<QString,WidgetDefinition*>> mMapChildren;

    QMutex mutex{};

    QString mName{};
    QString mType{};
    int mTypeId{};  
    QString mXmlTypeName{};
    WidgetDefinition* mParent{};
    bool isContainer{};


protected:
public:
    WidgetDefinition(QString pXmlTypeName = "a661_widget");   
    void fromXml(QXmlStreamReader &);
    const QString &getName() const;
    void setName(const QString &);
    const QString &getType() const;
    void setType(const QString &);
    void print(const QString& space = QString());
    int getChildrenSize();
    void addChildWidget(WidgetDefinition*);
    void removeChildWidget(WidgetDefinition *);
    WidgetDefinition* getChildByIndex(int);
    QString getPropertyValueByName(const QString &);
    bool doesPropertyExist(WidgetProperty *);
    bool doesWidgetExist(const QString &);
    void addPropertyValue(WidgetProperty *);
    void addArrayValue(const QString &, const QString &);
    void updatePropertyValue(WidgetProperty*);        
    void clearProperties();
    WidgetDefinition* getChildByIdent(const QString &);
    QString getIdent();     
    bool getIsContainer() const;
    void setIsContainer(bool );
    int getTypeId() const;
    void setTypeId(int );
    int getDefaultIdent() const;
    void setDefaultIdent(int );
    WidgetDefinition *getParent() const;
    void setParent(WidgetDefinition *parent);

    QQueue<QPair<QString, QString> > getMapArrayProperty() const;
    QQueue<QPair<QString,WidgetProperty*>> getPropertyList() const;
};

Q_DECLARE_METATYPE(WidgetDefinition*)
#endif //BNODEEDITOR_WIDGETDEFINITION_H
