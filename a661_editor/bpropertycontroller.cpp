#include "bpropertycontroller.h"
#include "bdrawmanager.h"

BPropertyController *BPropertyController::theInstance_= nullptr;

BPropertyController::BPropertyController(QWidget *parent)
    : QWidget(parent)
{
    mA661Manager = A661::Managers::A661Manager::getInstance();

    auto browser = new QtTreePropertyBrowser(this);
    browser->setRootIsDecorated(false);
    m_Browser = browser;
    auto layout = new QVBoxLayout(this);
    layout->setMargin(0);
    layout->addWidget(m_Browser);

    m_Manager = new QtVariantPropertyManager(this);
    auto factory = new QtVariantEditorFactory(this);
    m_Browser->setFactoryForManager(m_Manager, factory);

    connect(m_Manager, &QtVariantPropertyManager::valueChanged, this, &BPropertyController::propertyValueChanged);
}

BPropertyController::~BPropertyController()
{
    m_Browser->deleteLater();
    m_Browser = nullptr;
}

BPropertyController* BPropertyController::getInstance()
{
    if (theInstance_ == nullptr)
    {
        theInstance_ = new BPropertyController();
    }
    return theInstance_;
}

void BPropertyController::propertyValueChanged(QtProperty *property, const QVariant &value)
{
    if (!m_Manager)
        return;

    if (!m_propertyToIndex.contains(property))
        return;

    if(!m_currentGraphicItem)
        return;

    if( property->propertyName() == A661_WidgetIdent_TEXT)
        return;

    auto widget = mA661Manager->getCurrentWidget();
    if(!widget)return;

    mA661Manager->updateProperty(widget, property->propertyName(), property->valueText());

    BDrawManager * m_drawManager = new BDrawManager(dynamic_cast< DrawScene*>(m_currentGraphicItem->scene()));
    if(m_drawManager)
    {
        m_drawManager->setItemGeometryFromProperty(m_currentGraphicItem, widget->getTypeId());
        m_drawManager->setItemWidgetProperties(m_currentGraphicItem, widget->getTypeId());
        m_drawManager->setUserWidgetValues(m_currentGraphicItem);
    }
}

void BPropertyController::setProperty(WidgetDefinition* widget)
{
    QListIterator<QtProperty *> it(m_TopLevelProperties);
    while (it.hasNext())
    {
        m_Browser->removeProperty(it.next());
    }
    m_Browser->clear();
    m_TopLevelProperties.clear();

    auto property = getProperties(widget);

    if(property != nullptr)
    {
        m_TopLevelProperties.append(property);
        m_Browser->addProperty(property);
    }
}

void BPropertyController::setLayerProperty(Layer *layer)
{
    QListIterator<QtProperty *> it(m_TopLevelProperties);
    while (it.hasNext())
    {
        m_Browser->removeProperty(it.next());
    }
    m_Browser->clear();
    m_TopLevelProperties.clear();

    auto property = getLayerProperties(layer);

    if(property != nullptr)
    {
        m_TopLevelProperties.append(property);
        m_Browser->addProperty(property);
    }
}


GraphicsItem *BPropertyController::getCurrentGraphicItem() const
{
    return m_currentGraphicItem;
}

void BPropertyController::setCurrentGraphicItem(GraphicsItem *currentGraphicItem)
{
    m_currentGraphicItem = currentGraphicItem;
}

QtVariantPropertyManager *BPropertyController::getManager() const
{
    return m_Manager;
}

void BPropertyController::clearProperty()
{
    QListIterator<QtProperty *> it(m_TopLevelProperties);
    while (it.hasNext()) {
        m_Browser->removeProperty(it.next());
    }
    m_TopLevelProperties.clear();
    m_Browser->clear();
}

bool BPropertyController::setAttrValues(WidgetProperty* tProperty, const QString& attrArincId)
{
    QStringList enumNames;

    if(!pitem)
        return false;

    QString tFilePath = mA661Manager->getDataTypesFile();

    if(!tFilePath.isEmpty()){

        QFile tFile(tFilePath);
        if(!tFile.exists()){
            return false;
        }
        if(!tFile.open(QIODevice::ReadOnly | QIODevice::Text)){
            return false;
        }

        QXmlStreamReader tReader(&tFile);

        while (!tReader.atEnd()){
            if(tReader.name() == "attributes" && tReader.isStartElement()){
                tReader.readNextStartElement();
                while(!tReader.atEnd() )
                {
                    if(tReader.name() =="attr" && attrArincId == tReader.attributes().value("arincID").toString() && tReader.isStartElement())
                    {
                        while(!tReader.atEnd())
                        {
                            if(tReader.name() =="attrValue" && tReader.isStartElement())
                            {
                                pitem = m_Manager->addProperty(QtVariantPropertyManager::enumTypeId(), tProperty->getName());
                                enumNames.append(tReader.attributes().value("arincID").toString());

                                if(!enumNames.empty())
                                {
                                    pitem->setAttribute(QLatin1String("enumNames"), enumNames);                                   
                                }
                            }
                            if(tReader.name() == "attr" && tReader.isEndElement())
                            {
                                auto index = mA661Manager->getAttrIndex(tProperty, attrArincId);
                                pitem->setValue(QString::number(index));
                                return true;
                            }
                            tReader.readNext();
                        }
                    }
                    tReader.readNext();
                }
            }
            if(tReader.name() == "attributes" &&tReader.isEndElement()){
                return false;
            }
            tReader.readNextStartElement();
        }
        tFile.close();
    }
    return false;
}

bool BPropertyController::setColorAttrValues(WidgetProperty* tProperty)
{
    QStringList enumNames;
    bool result = false;

    if(!pitem)
        return result;

    pitem = m_Manager->addProperty(QtVariantPropertyManager::enumTypeId(), tProperty->getName());

    enumNames.append(QString(A661_DEAFULT).toUpper());
    enumNames.append("black");
    enumNames.append("blue");
    enumNames.append("darkgreen");
    enumNames.append("green");
    enumNames.append("orange");
    enumNames.append("red");
    enumNames.append("white");
    enumNames.append("yellow");

    if(!enumNames.empty())
    {
        pitem->setAttribute(QLatin1String("enumNames"), enumNames);
        auto m_color = colorToColorIndex.value(tProperty->getValue());

        pitem->setValue(m_color);
        result = true;
    }
    return result;
}

QtProperty* BPropertyController::getProperties(WidgetDefinition* widget)
{
    int count = 0;
    auto propertyList = widget->getPropertyList();

    auto title = QString(" Widget ID: " + widget->getIdent() + "\n " + widget->getType());
    QtProperty *topItem = m_Manager->addProperty(QtVariantPropertyManager::groupTypeId(), title);

    for(auto & tProperty : propertyList)
    {
        if(tProperty.second->getName() == A661_EntryList_TEXT
                || tProperty.second->getName() == A661_LabelStringArray_TEXT)
            continue;

        pitem = m_Manager->addProperty(QVariant::String, tProperty.second->getName());

        auto attrArincId = mA661Manager->getAttrArincId(widget, tProperty.second->getName());

        if(mA661Manager->hasAttrValue(attrArincId))
            setAttrValues(tProperty.second, attrArincId);
        else
        {
            if(tProperty.second->getName() == A661_ColorIndex_TEXT || tProperty.second->getName() == A661_FillIndex_TEXT)
                setColorAttrValues(tProperty.second);
            else
                pitem->setValue(tProperty.second->getValue());
        }       

        topItem->addSubProperty(pitem);
        m_propertyToIndex[pitem] = count;
        count++;
    }

    if(addArrayProp(widget))
    {
        topItem->addSubProperty(pitem);
        m_propertyToIndex[pitem] = count;
        count++;
    }

    return topItem;
}

QtProperty* BPropertyController::getLayerProperties(Layer* layer)
{
    int count = 0;
    auto propertyList = layer->getMapProperty();

    auto title = QString(" Widget ID: " + layer->getLayerId() + "\n " + "Layer");
    QtProperty *topItem = m_Manager->addProperty(QtVariantPropertyManager::groupTypeId(), title);

    for(auto & tProperty : propertyList)
    {

        qDebug() << tProperty.first << tProperty.second->getName() << tProperty.second->getValue();

        pitem = m_Manager->addProperty(QVariant::String, tProperty.second->getName());
        pitem->setValue(tProperty.second->getValue());

        topItem->addSubProperty(pitem);
        m_propertyToIndex[pitem] = count;
        count++;
    }
    return topItem;
}

bool BPropertyController::addArrayProp(WidgetDefinition* widget)
{
    auto mArrayList = widget->getMapArrayProperty();
    if(mArrayList.size() > 0)
    {
        QStringList enumNames;
        for(auto &arrayItem: mArrayList)
        {
            pitem = m_Manager->addProperty(QtVariantPropertyManager::enumTypeId(),arrayItem.first);
            enumNames.append(arrayItem.second);
            if(!enumNames.empty())
            {
                pitem->setAttribute(QLatin1String("enumNames"), enumNames);
            }
        }
        return true;
    }

    return false;
}

QtProperty* BPropertyController::getPropertyByName(WidgetDefinition* widget, const QString &propertyName)
{
    int count = 0;
    auto propertyList = widget->getPropertyList();

    auto title = QString(" Widget ID: " + widget->getIdent() + "\n " + widget->getType());
    QtProperty *topItem = m_Manager->addProperty(QtVariantPropertyManager::groupTypeId(), title);

    auto dataTypes = mA661Manager->getWidgetTypeIdByTypeName(widget->getType());
    auto pName = dataTypes->getWidgetAttributeByArincId(propertyName)->getName();
    if(pName.isEmpty())
        pName = propertyName;

    for(auto & tProperty : propertyList)
    {
        pitem = m_Manager->addProperty(QVariant::String, tProperty.second->getName());

        auto attrArincId = mA661Manager->getAttrArincId(widget, tProperty.second->getName());

        if(mA661Manager->hasAttrValue(attrArincId))
            setAttrValues(tProperty.second, attrArincId);
        else
        {
            if(tProperty.second->getName() == A661_ColorIndex_TEXT || tProperty.second->getName() == A661_FillIndex_TEXT)
                setColorAttrValues(tProperty.second);
            else
                pitem->setValue(tProperty.second->getValue());
        }

        if(tProperty.first == pName)
        {
            topItem->addSubProperty(pitem);
            m_propertyToIndex[pitem] = count;
            count++;
        }
    }
    return topItem;
}

void BPropertyController::setPropertyByName(WidgetDefinition* widget, const QString &propertyName)
{
    if(propertyName.isNull())
        return;

    QListIterator<QtProperty *> it(m_TopLevelProperties);
    while (it.hasNext())
    {
        m_Browser->removeProperty(it.next());
    }
    m_Browser->clear();
    m_TopLevelProperties.clear();

    auto property = getPropertyByName(widget , propertyName);

    if(property != nullptr)
    {
        m_TopLevelProperties.append(property);
        m_Browser->addProperty(property);
    }
}
