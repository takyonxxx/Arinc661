#include "WidgetProperty.h"

void WidgetProperty::fromXml(QXmlStreamReader &pReader) {
    if(pReader.name() == mXmlTypeName && pReader.isStartElement()){
        this->mName = pReader.attributes().value("name").toString();
        this->mValue = pReader.attributes().value("value").toString();
    }
}

WidgetProperty::WidgetProperty(QString pXmlTypeName) {
    this->mXmlTypeName = pXmlTypeName;
}

const QString &WidgetProperty::getName() const {
    return mName;
}

void WidgetProperty::setName(const QString &name) {
    mName = name;
}

const QString &WidgetProperty::getValue() const {
    return mValue;
}

void WidgetProperty::setValue(const QString &value) {
    mValue = value;
}

void WidgetProperty::print() {
    qDebug()<<"prop"<<"name="<<this->mName<<"Value="<<this->mValue;
}
