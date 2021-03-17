#include "Layer.h"

void Layer::fromXml(QXmlStreamReader &pReader) {

    if(pReader.name() ==mXmlTypeName && pReader.isStartElement()){
        this->mName = pReader.attributes().value("name").toString();
        while(!pReader.atEnd()){
            if(pReader.name() =="model" && pReader.isStartElement()) {
                while (!pReader.atEnd()) {
                    if (pReader.name() == "prop" && pReader.isStartElement()) {
                        WidgetProperty *tProperty = new WidgetProperty();
                        tProperty->fromXml(pReader);
                        this->mMapProperty.enqueue(qMakePair(tProperty->getName(),tProperty));
                    } else if (pReader.name() == "model" && pReader.isEndElement()) {
                        break;
                    }
                    pReader.readNext();
                }
            }
            else if(pReader.name() =="a661_widget" && pReader.isStartElement()){
                WidgetDefinition *tChildWidget = new WidgetDefinition();
                tChildWidget->fromXml(pReader);
                this->mMapWidgets.enqueue(qMakePair(tChildWidget->getPropertyValueByName("WidgetIdent"),tChildWidget));
            }
            else if(pReader.name() ==mXmlTypeName && pReader.isEndElement()){
                break;
            }
            pReader.readNext();
        }
    }
}

QQueue<QPair<QString, WidgetProperty *> > Layer::getMapProperty() const
{
    return mMapProperty;
}

Layer::Layer(QString pXmlTypeName) {
    this->mXmlTypeName = pXmlTypeName;
}

void Layer::print() {
    qDebug()<<"Layer"<<this->mName;
}

const QString &Layer::getName() const {
    return mName;
}

void Layer::setName(const QString &name) {
    mName = name;
}

void Layer::addWidget(WidgetDefinition *widget)
{
    if(!doesWidgetExist(widget->getIdent()))
    {
        this->mMapWidgets.enqueue(qMakePair(widget->getPropertyValueByName("WidgetIdent"),widget));
    }
}

WidgetDefinition* Layer::getWidgetByIdent(const QString & wIdent)
{
    for (auto it = mMapWidgets.begin(); it!=mMapWidgets.end(); ++it)
    {
        auto parent = it->second;

        if(it->first == wIdent)
        {
           return parent;
        }
        else
        {
            auto widget = findChildWidget(parent, wIdent);
            if(widget)
                return widget;
        }

    }
    return nullptr;
}


WidgetDefinition* Layer::findChildWidget(WidgetDefinition *parent, const QString & wIdent)
{
    auto cSize = parent->getChildrenSize();
    if(cSize > 0)
    {
        for (int i = 0; i < cSize; i++)
        {
            auto cWidget = parent->getChildByIndex(i);
            if(cWidget)
            {
                if(cWidget->getIdent() == wIdent)
                {
                    return cWidget;
                }
                else
                {
                    auto widget = findChildWidget(cWidget, wIdent);
                    if(widget)
                        return widget;
                }
            }
        }
    }

    return nullptr;
}

bool Layer::removeWidget(WidgetDefinition *widget)
{
    for (auto it = mMapWidgets.begin(); it!=mMapWidgets.end(); ++it)
    {
        if(it->first == widget->getIdent())
        {
            widget->clearProperties();
            mMapWidgets.removeOne(*it);
            return true;
        }
        else
        {
            if(removeChildWidget(widget))
                return true;
        }
    }
    return false;
}


bool Layer::removeChildWidget(WidgetDefinition *widget)
{
    for (int i = 0; i < widget->getChildrenSize(); i++)
    {
        auto cWidget = widget->getChildByIndex(i);
        if(cWidget)
        {
            if(widget->getIdent() == cWidget->getIdent())
            {
                cWidget->clearProperties();
                widget->removeChildWidget(cWidget);
                return true;
            }
            else
            {
                if(removeChildWidget(cWidget))
                    return true;
            }
        }
    }
    return false;
}

void Layer::clear()
{
    for(auto it = mMapWidgets.begin(); it != mMapWidgets.end(); it++)
    {
        auto widget = it->second;
        if(widget)
        {
            clearChild(widget);
        }

        mMapWidgets.erase(it);
    }
}

void Layer::clearChild(WidgetDefinition* widget)
{
    auto cSize = widget->getChildrenSize();
    if(cSize > 0)
    {
        for (int i = 0; i < cSize; i++)
        {
            auto cWidget = widget->getChildByIndex(i);
            if(cWidget)
            {
                widget->removeChildWidget(cWidget);
                clearChild(cWidget);
            }
        }
    }
}

int Layer::getWidgetSize()
{
    return mMapWidgets.size();
}

WidgetDefinition *Layer::getWidgetByIndex(int pIndex) {

    return mMapWidgets[pIndex].second;
}

bool Layer::doesWidgetExist(const QString& currentId)
{
    if(getWidgetByIdent(currentId))
        return true;
    else
        return false;
}

bool Layer::doesPropertyExist(WidgetProperty *tProperty)
{
    for (auto &item : mMapProperty)
    {
        if(item.first == tProperty->getName())
        {
            return true;
        }
    }
    return false;
}

QString Layer::getLayerId()
{   
    return getPropertyValueByName(A661_LayerId_TEXT);
}

QString Layer::getContextId()
{
    return getPropertyValueByName(A661_ContextNumber_TEXT);
}


QString Layer::getPropertyValueByName(const QString &pName)
{
    for (auto &item : mMapProperty)
    {
        if(item.first == pName)
        {
            return item.second->getValue();
        }
    }
    return QString();
}

void Layer::addProperty(const QString & pName, const QString & pValue)
{
    WidgetProperty *tProperty = new WidgetProperty();
    tProperty->setName(pName);
    tProperty->setValue(pValue);

    if(!doesPropertyExist(tProperty))
        this->mMapProperty.enqueue(qMakePair(tProperty->getName(),tProperty));
}
