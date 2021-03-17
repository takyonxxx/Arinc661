#ifndef BNODEEDITOR_DEFINITION_H
#define BNODEEDITOR_DEFINITION_H

#include <QObject>
#include <QString>
#include <QFile>

#include "Layer.h"

class Definition  {

    QString mXmlTypeName;
    QString mName;
    QString mLibraryVersion;
    QString mSuppVersion;

    QList<Layer*> mLayerList;
    //QMap<QString,WidgetProperty*> mMapProperty;
    QQueue<QPair<QString,WidgetProperty*>> mMapProperty;
public:
    Definition(QString pXmlType ="a661_df");
    bool fromXml(const QString );
    Layer* getLayerByIndex(int );
    int getLayerSize();
    void print();
    void addProperty(const QString & , const QString & );

    const QString &getName() const;

    void setName(const QString &);

    void addLayer(Layer*);

    const QString &getLibraryVersion() const;
    void setLibraryVersion(const QString &);

    const QString &getSuppVersion() const;
    void setSuppVersion(const QString &);

    QString getAplicationId();

    QString getPropertyValueByName(const QString &);
};

Q_DECLARE_METATYPE(Definition*)
#endif //BNODEEDITOR_DEFINITION_H
