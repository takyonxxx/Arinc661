#include "A661Manager.h"
#include "A661Writer.h"
#include <iostream>

namespace A661 {
namespace Managers {

A661Manager* A661Manager::theInstance_ = nullptr;

A661Manager* A661Manager::getInstance()
{
    if (theInstance_ == nullptr)
    {
        theInstance_ = new A661Manager();
    }
    return theInstance_;
}

A661Manager::A661Manager()
{
    tTemplatePath = QString(":/template/arincWidgets.xml");
    tTypePath = QString(":/template/dataTypes.xml");
    if(!tTemplatePath.isEmpty()){
        setDataTypesFile(tTemplatePath);
        readWidgetData(tTemplatePath);
        readAttributesDataTypes(tTemplatePath);
    }

    if(!tTypePath.isEmpty()){
        readArincDataTypes(tTypePath);
    }
}

bool A661Manager::readDfFile(const QString &pFilePath) {
    if(mDefinition == nullptr) {
        mDefinition = new Definition();
        if(mDefinition->fromXml(pFilePath)) {
            emit onDfFileReadComplate(true);
            return true;
        }
        emit onDfFileReadComplate(false);
        return false;
    }
    return false;
}

void A661Manager::readWidgetData(const QString &pFilePath) {
    QFile tFile(pFilePath);
    if(!tFile.exists()){
        return;
    }
    if(!tFile.open(QIODevice::ReadOnly | QIODevice::Text)){
        return;
    }

    QXmlStreamReader tReader(&tFile);

    while (!tReader.atEnd()){
        if(tReader.name() == "widgets" &&tReader.isStartElement()){
            tReader.readNextStartElement();
            while(!tReader.atEnd() ) {
                if(tReader.name() =="widget" && tReader.isStartElement()) {
                    DataTypes::WidgetDataTypes::BaseWidgetDataType *tBaseWidgetDataType = new DataTypes::WidgetDataTypes::BaseWidgetDataType();
                    tBaseWidgetDataType->fromXml(tReader);
                    mMapBaseWidgetDataType.insert(tBaseWidgetDataType->getArincId(), tBaseWidgetDataType);
                }
                else if(tReader.name() == "widgets" &&tReader.isEndElement()){
                    return;
                }
                tReader.readNext();
            }
        }

        if(tReader.name() == "widgets" &&tReader.isEndElement()){
            return;
        }
        tReader.readNextStartElement();
    }
    tFile.close();
}

void A661Manager::readAttributesDataTypes(const QString &pFilePath) {

    QFile tFile(pFilePath);
    if(!tFile.exists()){
        return;
    }
    if(!tFile.open(QIODevice::ReadOnly | QIODevice::Text)){
        return;
    }

    QXmlStreamReader tReader(&tFile);

    while (!tReader.atEnd()){
        if(tReader.name() == "attributes" &&tReader.isStartElement()){
            tReader.readNextStartElement();
            while(!tReader.atEnd() ) {
                if(tReader.name() =="attr" && tReader.isStartElement()) {
                    DataTypes::AttributesDataTypes::AttributesDataType *tAttribute = new DataTypes::AttributesDataTypes::AttributesDataType();
                    tAttribute->fromXml(tReader);
                    this->mAttributesDataTypesMap.enqueue(qMakePair(tAttribute->getArincId(),tAttribute));
                }
                else if(tReader.name() == "attributes" &&tReader.isEndElement()){
                    return;
                }
                tReader.readNext();
            }
        }

        if(tReader.name() == "attributes" &&tReader.isEndElement()){
            return;
        }
        tReader.readNextStartElement();
    }
    tFile.close();
}

void A661Manager::readArincDataTypes(const QString &pFilePath) {
    QFile tFile(pFilePath);
    if(!tFile.exists()){
        return;
    }
    if(!tFile.open(QIODevice::ReadOnly | QIODevice::Text)){
        return;
    }

    QXmlStreamReader tReader(&tFile);

    while (!tReader.atEnd()){
        if(tReader.name() == "arincDataTypes" &&tReader.isStartElement()){
            tReader.readNextStartElement();
            while(!tReader.atEnd() ) {
                if(tReader.name() =="dataType" && tReader.isStartElement()) {
                    DataTypes::AttributesDataTypes::ArincDataType *tAttribute = new DataTypes::AttributesDataTypes::ArincDataType();
                    tAttribute->fromXml(tReader);
                    this->mArincDataTypesMap.enqueue(qMakePair(tAttribute->getName(),tAttribute));
                }
                else if(tReader.name() == "arincDataTypes" &&tReader.isEndElement()){
                    return;
                }
                tReader.readNext();
            }
        }

        if(tReader.name() == "arincDataTypes" &&tReader.isEndElement()){
            return;
        }
        tReader.readNextStartElement();
    }
    tFile.close();
}

void A661Manager::addDefaultPropertiesToWidget(WidgetDefinition *widget)
{   
    auto id = widget->getIdent();
    auto name = widget->getName();
    auto type_Name = widget->getType();

    auto dataTypes = getWidgetTypeIdByTypeName(type_Name);
    auto size = dataTypes->getAttributeSize();
    for(int i = 0; i < size; i++)
    {
        auto attrArincId = dataTypes->getWidgetAttributeByIndex(i)->getArincId();
        auto attrName    = dataTypes->getWidgetAttributeByIndex(i)->getName();

        auto attrSize =  dataTypes->getWidgetAttributeByIndex(i)->getSize();
        if(!attrSize.isEmpty() || attrName == A661_EntryValidation_TEXT)
            continue;

        auto type = getAttrTypeByArincId(attrArincId);
        auto baseType = getAttrBaseType(type);
        auto defaultValue = getAttrDefaultValue(widget, attrArincId, baseType);
        if(!defaultValue.isEmpty())
        {
            addProperty(widget, attrName, defaultValue);
        }
    }
}

void A661Manager::addProperty(WidgetDefinition * widget, const QString & pName, const QString & pValue)
{
    WidgetProperty *tProperty = new WidgetProperty();
    tProperty->setName(pName);
    tProperty->setValue(pValue);
    widget->addPropertyValue(tProperty);
}

void A661Manager::updateProperty(WidgetDefinition * widget, const QString & pName, const QString & pValue)
{
    WidgetProperty *tProperty = new WidgetProperty();
    tProperty->setName(pName);
    tProperty->setValue(pValue);
    widget->updatePropertyValue(tProperty);
}

QString A661Manager::getAttrArincId( WidgetDefinition *widget, const QString& pAttrName)
{
    QString tFilePath = getDataTypesFile();

    QFile tFile(tFilePath);
    if(!tFile.exists()){
        return QString();
    }
    if(!tFile.open(QIODevice::ReadOnly | QIODevice::Text)){
        return QString();
    }

    QXmlStreamReader tReader(&tFile);

    while (!tReader.atEnd()){
        if(tReader.name() == "widgets" &&tReader.isStartElement()){
            tReader.readNextStartElement();
            while(!tReader.atEnd() ) {
                if(tReader.name() =="widget" && tReader.attributes().value("arincID") == widget->getType() && tReader.isStartElement())
                {
                    while (!tReader.atEnd())
                    {
                        if(tReader.name() =="widgetAttr" && tReader.attributes().value("name") == pAttrName && tReader.isStartElement())
                        {
                            return tReader.attributes().value("arincID").toString();
                        }
                        else if(tReader.name() =="widget" &&  tReader.isEndElement()){
                            break;
                        }
                        tReader.readNext();
                    }
                }
                else if(tReader.name() == "widgets" && tReader.isEndElement()){
                    return QString();
                }
                tReader.readNext();
            }
        }

        if(tReader.name() == "widgets" &&tReader.isEndElement()){
            return QString();
        }
        tReader.readNextStartElement();
    }
    tFile.close();

    return QString();
}


QString A661Manager::getAttrHexIdByArincId( const QString& attrArincId)
{
    for (auto &item : mAttributesDataTypesMap)
    {
        if(item.first == attrArincId)
            return item.second->getHexID();
    }
    return QString();
}

QString A661Manager::getAttrArincIdByHexId(const QString &attrHexId)
{
    for (auto &item : mAttributesDataTypesMap)
    {
        if(item.second->getHexID() == attrHexId)
            return item.second->getArincId();
    }
    return QString();
}

QString A661Manager::getAttrTypeByArincId(const QString &attrArincId)
{
    for (auto &item : mAttributesDataTypesMap)
    {
        if(item.first == attrArincId)
            return item.second->getType();
    }
    return QString();
}

QString A661Manager::getAttrBaseType( const QString& typeName)
{
    for (auto &item : mArincDataTypesMap)
    {
        if(item.first == typeName)
            return item.second->getBaseType();
    }
    return QString();
}

QString A661Manager::getAttrBaseSize( const QString& typeName)
{
    for (auto &item : mArincDataTypesMap)
    {
        if(item.first == typeName)
            return item.second->getSize();
    }
    return QString();
}

int A661Manager::getAttrIndex(WidgetProperty* tProperty, const QString& attrArincId)
{
    int index = 0;
    for (auto &item : mAttributesDataTypesMap)
    {
        if(item.first == attrArincId)
        {
            auto attrValuesMap = item.second->getAttrValueMap();
            if(attrValuesMap.size() > 0)
            {
                for(auto &item: attrValuesMap)
                {
                    if( tProperty->getValue() == item.second)
                        return index;

                    index++;
                }
            }
        }
    }
    return index;
}


bool A661Manager::hasAttrValue(const QString& attrArincId)
{
    for (auto &item : mAttributesDataTypesMap)
    {
        if(item.first == attrArincId)
        {
            auto attrValuesMap = item.second->getAttrValueMap();
            if(attrValuesMap.size() > 0)
                return true;
        }
    }
    return false;
}

QString A661Manager::getEventHexId( const QString& arincID)
{
    QString tFilePath = getDataTypesFile();

    if(!tFilePath.isEmpty()){

        QFile tFile(tFilePath);
        if(!tFile.exists()){
            return QString();
        }
        if(!tFile.open(QIODevice::ReadOnly | QIODevice::Text)){
            return QString();
        }

        QXmlStreamReader tReader(&tFile);

        while (!tReader.atEnd()){
            if(tReader.name() == "eventIDs" && tReader.isStartElement()){
                tReader.readNextStartElement();
                while(!tReader.atEnd() ) {

                    if(tReader.name() =="eventID" && tReader.attributes().value("arincID") == arincID && tReader.isStartElement())
                    {
                        return tReader.attributes().value("hexID").toString();
                    }
                    else if(tReader.name() == "eventIDs" &&tReader.isEndElement()){
                        return QString();
                    }
                    tReader.readNext();
                }
            }
            if(tReader.name() == "eventIDs" &&tReader.isEndElement()){
                return QString();
            }
            tReader.readNextStartElement();
        }
        tFile.close();
    }
    return QString();
}

QString A661Manager::getEventArincIdByHexId( const QString& hexID)
{
    QString tFilePath = getDataTypesFile();

    if(!tFilePath.isEmpty()){

        QFile tFile(tFilePath);
        if(!tFile.exists()){
            return QString();
        }
        if(!tFile.open(QIODevice::ReadOnly | QIODevice::Text)){
            return QString();
        }

        QXmlStreamReader tReader(&tFile);

        while (!tReader.atEnd()){
            if(tReader.name() == "eventIDs" && tReader.isStartElement()){
                tReader.readNextStartElement();
                while(!tReader.atEnd() ) {

                    if(tReader.name() =="eventID" && tReader.attributes().value("hexID") == hexID && tReader.isStartElement())
                    {
                        return tReader.attributes().value("arincID").toString();
                    }
                    else if(tReader.name() == "eventIDs" &&tReader.isEndElement()){
                        return QString();
                    }
                    tReader.readNext();
                }
            }
            if(tReader.name() == "eventIDs" &&tReader.isEndElement()){
                return QString();
            }
            tReader.readNextStartElement();
        }
        tFile.close();
    }
    return QString();
}

QString A661Manager::getAttrArrayDefaultValue(const QString& attrArincId)
{
    QFile tFile(tTemplatePath);
    if(!tFile.exists()){
        return QString();
    }
    if(!tFile.open(QIODevice::ReadOnly | QIODevice::Text)){
        return QString();
    }

    QXmlStreamReader tReader(&tFile);

    while (!tReader.atEnd()){
        if(tReader.name() == "attributes" &&tReader.isStartElement()){
            tReader.readNextStartElement();
            while(!tReader.atEnd() )
            {
                if(tReader.name() =="attr" && tReader.attributes().value("arincID") == attrArincId && tReader.isStartElement())
                {
                    while(!tReader.atEnd())
                    {
                        if(tReader.name() =="attrValue" && tReader.isStartElement())
                        {
                            return tReader.attributes().value("arincID").toString();
                        }
                        if(tReader.name() == "attr" && tReader.isEndElement()) {
                            return QString();
                        }
                        tReader.readNext();
                    }
                }
                else if(tReader.name() == "attributes" &&tReader.isEndElement()){
                    return QString();
                }
                tReader.readNext();
            }
        }

        if(tReader.name() == "attributes" &&tReader.isEndElement()){
            return QString();
        }
        tReader.readNextStartElement();
    }
    tFile.close();

    return QString();
}

QString A661Manager::getAttrDefaultValue( WidgetDefinition *widget, const QString& attrArincId, const QString& baseType)
{   
    auto hasAttrArray = hasAttrValue(attrArincId);

    if(hasAttrArray)
    {
        return getAttrArrayDefaultValue(attrArincId);
    }
    else
    {
        if(attrArincId == A661_StringTitle_TEXT)
            return widget->getName();
        else if(attrArincId == A661_Color_IndexTitle_TEXT || attrArincId == A661_Fill_IndexTitle_TEXT)
            return QString(A661_DEAFULT).toUpper();
        else if(attrArincId == A661_FontTitle_TEXT)
            return QString(A661_DEAFULT);
        else if(attrArincId == A661_StyleSetTitle_TEXT)
            return QString("0");
        else if(attrArincId == A661_MaxStringLengthTitle_TEXT)
            return QString("20");
        else if(attrArincId == A661_MaxNumberOfEntrisTitle_TEXT)
            return QString("20");
        else if(attrArincId == A661_SelectedEntryTitle_TEXT)
            return QString("1");
        else if(attrArincId == A661_OpeningdEntryTitle_TEXT)
            return QString("1");
        else if(attrArincId == A661_StartAngleTitle_TEXT)
            return QString("0.0");
        else if(attrArincId == A661_EndAngleTitle_TEXT)
            return QString("360.0");
        else if(baseType == "float")
            return QString("0.0");
        else if(baseType == "long"
                || baseType == "ulong"
                || baseType == "ushort"
                || baseType == "short"
                || baseType == "uchar")
            return QString("0");
    }

    return QString();
}

const QString &A661Manager::getWidgetDataFile() const {
    return mWidgetDataFile;
}

void A661Manager::setWidgetDataFile(const QString &widgetDataFile) {
    mWidgetDataFile = widgetDataFile;
}

const QString &A661Manager::getDataTypesFile() const {
    return mDataTypesFile;
}

void A661Manager::setDataTypesFile(const QString &dataTypesFile) {
    mDataTypesFile = dataTypesFile;
}

bool A661Manager::readDfFile() {
    return  this->readDfFile(this->mDfFile);
}

bool A661Manager::writeDfFile(const QString & fileName)
{
    A661Writer dfWriter;
    return dfWriter.writeDfFile(fileName);
}

const QString &A661Manager::getDfFile() const {
    return mDfFile;
}

void A661Manager::setDfFile(const QString &dfFile) {
    mDfFile = dfFile;
}

void A661Manager::readDataTypes() {
    this->readDataTypes(this->mDataTypesFile);
}

void A661Manager::readWidgetData() {
    this->readWidgetData(this->mWidgetDataFile);
}

void A661Manager::readDataTypes(const QString &pFilePath) {
    Q_UNUSED(pFilePath)
}

Definition *A661Manager::getDefinition() const {
    return mDefinition;
}

void A661Manager::setDefinition(Definition *definition) {
    mDefinition = definition;
}

A661::DataTypes::WidgetDataTypes::BaseWidgetDataType *
A661Manager::getWidgetTypeIdByTypeName(const QString &pType) {
    return  mMapBaseWidgetDataType[pType];
}

WidgetDefinition *A661Manager::getCurrentWidget() const
{
    return m_currentWidget;
}

void A661Manager::setCurrentWidget(WidgetDefinition *currentWidget)
{
    m_currentWidget = currentWidget;
}

void A661Manager::printDefinationTree()
{
    auto lSize =  mDefinition->getLayerSize();
    for (int i = 0; i< lSize; ++i)
    {
        auto layer = mDefinition->getLayerByIndex(i);
        if(layer)
            printLayerItems(layer);
        std::cout << ".........................." << std::endl;
    }
}

void A661Manager::printLayerItems(Layer *layer)
{
    auto wSize =  layer->getWidgetSize();

    for (int i = 0; i< wSize; i++)
    {
        auto widget = layer->getWidgetByIndex(i);
        if(widget)
        {
            QString path("");
            printWidgetItems(widget, path);
        }
    }
}

void A661Manager::printWidgetItems(WidgetDefinition *widget, QString path)
{
    if(!widget)return;

    auto cwSize =  widget->getChildrenSize();
    std::cout << path.toStdString() << widget->getName().toStdString() << " csize:" <<  cwSize << std::endl;
    path += ".";
    for (int i = 0; i< cwSize; i++)
    {
        auto cWidget = widget->getChildByIndex(i);
        if(cWidget)
        {
            printWidgetItems(cWidget, path);
        }
    }
}

}
}
