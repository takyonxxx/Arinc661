#ifndef BCODEGEN_A661MANAGER_H
#define BCODEGEN_A661MANAGER_H


#include <QObject>
#include <QtCore/QFile>
#include <QXmlStreamReader>
#include <QtCore/qmap.h>

#include "../DataTypes/WidgetDataTypes/BaseWidgetDataType.h"
#include "../DefinitionFile/Definition.h"
#include "../DataTypes/AttributesDataTypes/AttributesDataType.h"
#include "../DataTypes/AttributesDataTypes/ArincDataType.h"
#include "a661_editor/barincconstants.h"

namespace A661 {
namespace Managers {
class A661Manager : public QObject {
    Q_OBJECT

private:
    QMap<QString,DataTypes::WidgetDataTypes::BaseWidgetDataType*> mMapBaseWidgetDataType;
    QQueue<QPair<QString,DataTypes::AttributesDataTypes::AttributesDataType*>> mAttributesDataTypesMap{} ;
    QQueue<QPair<QString,DataTypes::AttributesDataTypes::ArincDataType*>> mArincDataTypesMap{} ;

    QString mWidgetDataFile;
    QString mDataTypesFile;
    QString mDfFile;

    Definition *mDefinition  = nullptr;
    static A661Manager* theInstance_;

public:

    static A661Manager* getInstance();

    A661Manager();

    QString tTemplatePath {};
    QString tTypePath {};

    bool readDfFile(const QString &);
    bool readDfFile();
    bool writeDfFile(const QString &);

    void readAttributesDataTypes(const QString &);
    void readArincDataTypes(const QString &);

    void readWidgetData(const QString &);
    void readWidgetData();

    void readDataTypes(const QString &);
    void readDataTypes();

    void addDefaultPropertiesToWidget(WidgetDefinition *);
    void addProperty(WidgetDefinition *, const QString &, const QString &);
    void updateProperty(WidgetDefinition *, const QString &, const QString &);

    QString getAttrBaseSize( const QString&);    
    QString getAttrBaseType( const QString& );
    QString getAttrHexIdByArincId( const QString&);
    QString getAttrArincIdByHexId( const QString&);
    QString getAttrTypeByArincId(const QString &);
    QString getAttrArincId( WidgetDefinition *, const QString& );
    int getAttrIndex(WidgetProperty* , const QString& );
    bool hasAttrValue(const QString& );
    QString getEventHexId( const QString&);
    QString getEventArincIdByHexId( const QString&);
    QString getAttrDefaultValue(WidgetDefinition *, const QString&, const QString&);
    QString getAttrArrayDefaultValue(const QString& );

    const QString &getWidgetDataFile() const;

    void setWidgetDataFile(const QString &);

    const QString &getDataTypesFile() const;

    void setDataTypesFile(const QString &);

    const QString &getDfFile() const;

    void setDfFile(const QString &);

    Definition *getDefinition() const;

    void setDefinition(Definition *);

    A661::DataTypes::WidgetDataTypes::BaseWidgetDataType* getWidgetTypeIdByTypeName(const QString &);

    WidgetDefinition* m_currentWidget{};

    WidgetDefinition *getCurrentWidget() const;
    void setCurrentWidget(WidgetDefinition *currentWidget);   

    void printDefinationTree();
    void printLayerItems(Layer*);
    void printWidgetItems(WidgetDefinition*, QString);

signals:
    void onDfFileReadComplate(bool pResult);
};
}
}


#endif //BCODEGEN_A661MANAGER_H
