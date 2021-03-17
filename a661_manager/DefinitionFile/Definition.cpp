#include "Definition.h"

bool Definition::fromXml(const QString pFilePath) {

    QFile tFile(pFilePath);
    if(!tFile.exists()){
        return false;
    }
    if(!tFile.open(QIODevice::ReadOnly | QIODevice::Text)){
        return false;
    }

    QXmlStreamReader tReader(&tFile);

    while (!tReader.atEnd()){
        if(tReader.name() == mXmlTypeName && tReader.isStartElement()){
            mName = tReader.attributes().value("name").toString();
            mLibraryVersion =tReader.attributes().value("library_version").toString();
            mSuppVersion = tReader.attributes().value("supp_version").toString();
        }
        else if(tReader.name() =="model" && tReader.isStartElement()) {
            while (!tReader.atEnd()) {
                if (tReader.name() == "prop" && tReader.isStartElement()) {
                    WidgetProperty *tProperty = new WidgetProperty();
                    tProperty->fromXml(tReader);
                    this->mMapProperty.enqueue(qMakePair(tProperty->getName(),tProperty));
                } else if (tReader.name() == "model" && tReader.isEndElement()) {
                    break;
                }
                tReader.readNext();
            }
        }
        else if(tReader.name() == "a661_layer" && tReader.isStartElement()){
            Layer *tLayer = new Layer();
            tLayer->fromXml(tReader);
            mLayerList.append(tLayer);
        }
        else if(tReader.name() ==mXmlTypeName && tReader.isEndElement() ){
            return  true;
        }
        tReader.readNext();
    }
    tFile.close();
    return false;
}

QString Definition::getAplicationId()
{
    return getPropertyValueByName("ApplicationId");
}

QString Definition::getPropertyValueByName(const QString &pName) {

    for (auto &item : mMapProperty)
    {
        if(item.first == pName)
        {
            return item.second->getValue();
        }
    }
    return QString();
}

Definition::Definition(QString pXmlType) {
    this->mXmlTypeName =pXmlType;
}

void Definition::print() {
    qDebug()<<"name="<<this->mName;
}

void Definition::addProperty(const QString & pName, const QString & pValue)
{
    WidgetProperty *tProperty = new WidgetProperty();
    tProperty->setName(pName);
    tProperty->setValue(pValue);
    this->mMapProperty.enqueue(qMakePair(tProperty->getName(),tProperty));
}

Layer *Definition::getLayerByIndex(int pIndex) {
    return mLayerList.at(pIndex);
}

int Definition::getLayerSize() {
    return mLayerList.size();
}

const QString &Definition::getName() const {
    return mName;
}

void Definition::setName(const QString &name) {
    mName = name;
}

void Definition::addLayer(Layer *layer)
{
    mLayerList.push_back(layer);
}

const QString &Definition::getLibraryVersion() const {
    return mLibraryVersion;
}

void Definition::setLibraryVersion(const QString &libraryVersion) {
    mLibraryVersion = libraryVersion;
}

const QString &Definition::getSuppVersion() const {
    return mSuppVersion;
}

void Definition::setSuppVersion(const QString &suppVersion) {
    mSuppVersion = suppVersion;
}
