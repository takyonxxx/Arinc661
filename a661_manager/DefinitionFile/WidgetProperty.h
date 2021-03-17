#ifndef BNODEEDITOR_WIDGETPROPERTY_H
#define BNODEEDITOR_WIDGETPROPERTY_H


#include <QtCore/QString>
#include <QtCore/QXmlStreamReader>
#include <QtCore/QVariant>
#include <QtCore/QDebug>


class WidgetProperty {

private:
    QString mName;
    QString mValue;
    QString mXmlTypeName;
protected:

public:
    WidgetProperty(QString pXmlTypeName ="prop");
    void fromXml(QXmlStreamReader &pReader);

    const QString &getName() const;

    void setName(const QString &name);

    const QString &getValue() const;

    void setValue(const QString &value);

    void print();

};


#endif //BNODEEDITOR_WIDGETPROPERTY_H
