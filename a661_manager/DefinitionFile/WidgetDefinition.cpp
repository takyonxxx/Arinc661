#include "WidgetDefinition.h"

void WidgetDefinition::fromXml(QXmlStreamReader &pReader) {

    QString arrayName{};

    if(pReader.name() == mXmlTypeName && pReader.isStartElement()){
        this->mName = pReader.attributes().value("name").toString();
        this->mType = pReader.attributes().value("type").toString();
        pReader.readNextStartElement();
        while (!pReader.atEnd()){
            if(pReader.name() =="model" && pReader.isStartElement()){
                while (!pReader.atEnd()){
                    if(pReader.name() == "prop" && pReader.isStartElement()){
                        WidgetProperty *tProperty = new WidgetProperty();
                        tProperty->fromXml(pReader);
                        this->mMapProperty.enqueue(qMakePair(tProperty->getName(),tProperty));
                    }else if(pReader.name() =="model" && pReader.isEndElement() ) {
                        break;
                    }
                    else if(pReader.name() == "arrayprop" && pReader.isStartElement())
                    {
                        arrayName = pReader.attributes().value("name").toString();
                    }
                    else if (!pReader.attributes().value("value").toString().isEmpty())
                    {
                        if (pReader.name() == "entry" && !arrayName.isEmpty())
                            if(arrayName == "EntryList" || arrayName == "LabelStringArray")
                                this->mMapArrayProperty.enqueue(qMakePair(arrayName, pReader.attributes().value("value").toString()));
                    }
                    pReader.readNext();
                }
            } else if(pReader.name() ==mXmlTypeName && pReader.isStartElement()){
                WidgetDefinition *tChildWidget = new WidgetDefinition();
                tChildWidget->fromXml(pReader);
                this->mMapChildren.enqueue(qMakePair(tChildWidget->getPropertyValueByName("WidgetIdent"),tChildWidget));
            }
            else if(pReader.name() == mXmlTypeName && pReader.isEndElement()){
                arrayName = QString();
                break;
            }
            pReader.readNext();
        }
    }
}

int WidgetDefinition::getTypeId() const
{
    return mTypeId;
}

void WidgetDefinition::setTypeId(int typeId)
{
    mTypeId = typeId;
}

WidgetDefinition *WidgetDefinition::getParent() const
{
    return mParent;
}

void WidgetDefinition::setParent(WidgetDefinition *parent)
{
    mParent = parent;
}

QQueue<QPair<QString, QString> > WidgetDefinition::getMapArrayProperty() const
{
    return mMapArrayProperty;
}

WidgetDefinition::WidgetDefinition(QString pXmlTypeName) {
    this->mXmlTypeName = pXmlTypeName;
    this->isContainer = false;
}

const QString &WidgetDefinition::getName() const {
    return mName;
}

void WidgetDefinition::setName(const QString &name) {
    mName = name;
}

const QString &WidgetDefinition::getType() const {
    return mType;
}

void WidgetDefinition::setType(const QString &type) {
    mType = type;
}

void WidgetDefinition::print(const QString& space) {
    qDebug() << space << "widget" << "name=" << this->getName() << "type=" << this->getType() << "xmlTypename=" << mXmlTypeName;
}

int WidgetDefinition::getChildrenSize() {
    return mMapChildren.size();
}

void WidgetDefinition::addChildWidget(WidgetDefinition *widget)
{
    if(!doesWidgetExist(widget->getIdent()))
    {
        this->mMapChildren.enqueue(qMakePair(widget->getPropertyValueByName("WidgetIdent"),widget));
    }    
}

void WidgetDefinition::removeChildWidget(WidgetDefinition *widget)
{   
    if(!doesWidgetExist(widget->getIdent()))return;

    for (auto it = mMapChildren.begin(); it!=mMapChildren.end(); ++it)
    {
        if(it->first == widget->getIdent())
        {
            mMapChildren.removeOne(*it);
            break;
        }
    }
}

WidgetDefinition *WidgetDefinition::getChildByIndex(int pIndex)
{
    for (int i=0; i < mMapChildren.size(); i++)
    {
        if(pIndex == i)
        {
            return mMapChildren.at(pIndex).second;
        }
    }

    return nullptr;
}

bool WidgetDefinition::doesPropertyExist(WidgetProperty *tProperty)
{
    for (auto &item : mMapProperty)
    {
        if(item.first == tProperty->getName())
            return true;
    }
    return false;
}

bool WidgetDefinition::doesWidgetExist(const QString &pIdent)
{
    for (int i=0; i < mMapChildren.size(); i++)
    {
        if(mMapChildren.at(i).first == pIdent)
        {
            return true;
        }
    }
    return false;
}

QString WidgetDefinition::getPropertyValueByName(const QString &pName) {

    for (auto &item : mMapProperty)
    {
        if(item.first == pName)
        {
            return item.second->getValue();
        }
    }
    return QString();
}

void WidgetDefinition::addPropertyValue(WidgetProperty *tProperty)
{
    if(!doesPropertyExist(tProperty))
    this->mMapProperty.enqueue(qMakePair(tProperty->getName(),tProperty));
}

void WidgetDefinition::addArrayValue(const QString & name, const QString & value)
{
    this->mMapArrayProperty.enqueue(qMakePair(name, value));
}

void WidgetDefinition::updatePropertyValue(WidgetProperty *tProperty)
{   
    if(!doesPropertyExist(tProperty))return;

    for (auto &item : mMapProperty)
    {
        if(item.first == tProperty->getName())
        {
            item.second = tProperty;
        }
    }
}

void WidgetDefinition::clearProperties()
{
    mMapProperty.clear();
}

WidgetDefinition *WidgetDefinition::getChildByIdent(const QString &pIdent)
{
    for (int i=0; i < mMapChildren.size(); i++)
    {
        if(mMapChildren.at(i).first == pIdent)
        {
            return mMapChildren.at(i).second;
        }
    }
    return nullptr;
}

QString WidgetDefinition::getIdent() {
    return getPropertyValueByName("WidgetIdent");
}

QQueue<QPair<QString,WidgetProperty*>> WidgetDefinition::getPropertyList() const
{    
    return mMapProperty;
}

bool WidgetDefinition::getIsContainer() const
{
    return isContainer;
}

void WidgetDefinition::setIsContainer(bool value)
{
    isContainer = value;
}
