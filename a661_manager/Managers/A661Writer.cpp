#include "A661Writer.h"

namespace A661 {
namespace Managers {

A661Writer::A661Writer(QObject *parent)
    : QObject(parent)
{
    mA661Manager = A661::Managers::A661Manager::getInstance();
}

bool A661Writer::writeDfFile(const QString &fileName)
{
    if(!mA661Manager)
        return false;

    QFile file(fileName);
    if (!file.open(QFile::WriteOnly | QFile::Text))
        return false;

    auto xmlWriter =  new QXmlStreamWriter (&file);
    xmlWriter->setAutoFormatting(true);

    auto defination = mA661Manager->getDefinition();

    auto dfName         = defination->getName();
    auto applicationId  = defination->getAplicationId();
    auto libVersion     = defination->getLibraryVersion();
    auto supVersion     = defination->getSuppVersion();
    auto lSize          = defination->getLayerSize();

    for (int i = 0; i< lSize; ++i)
    {
        auto layer          = defination->getLayerByIndex(i);
        if(!layer) return false;

        auto layerName      = layer->getName();
        auto layerId        = layer->getLayerId();
        auto contextNumber  = layer->getContextId();
        auto mWidth         = layer->getPropertyValueByName(A661_Width_TEXT);
        auto mHeight        = layer->getPropertyValueByName(A661_Height_TEXT);

        //DF Title
        xmlWriter->writeStartDocument();
        xmlWriter->writeStartElement("a661_df");
        xmlWriter->writeAttribute("name", dfName);
        xmlWriter->writeAttribute("library_version", libVersion);
        xmlWriter->writeAttribute("supp_version", supVersion);
        xmlWriter->writeStartElement("model");
        xmlWriter->writeStartElement("prop");
        xmlWriter->writeAttribute("name", "ApplicationId");
        xmlWriter->writeAttribute("value", applicationId);
        xmlWriter->writeEndElement();
        xmlWriter->writeEndElement();

        //Layer Title
        xmlWriter->writeStartElement("a661_layer");
        xmlWriter->writeAttribute("name", layerName);
        xmlWriter->writeStartElement("model");
        xmlWriter->writeStartElement("prop");
        xmlWriter->writeAttribute("name", "LayerId");
        xmlWriter->writeAttribute("value", layerId);
        xmlWriter->writeEndElement();
        xmlWriter->writeStartElement("prop");
        xmlWriter->writeAttribute("name", "ContextNumber");
        xmlWriter->writeAttribute("value", contextNumber);
        xmlWriter->writeEndElement();
        xmlWriter->writeStartElement("prop");
        xmlWriter->writeAttribute("name", "Height");
        xmlWriter->writeAttribute("value", mHeight);
        xmlWriter->writeEndElement();
        xmlWriter->writeStartElement("prop");
        xmlWriter->writeAttribute("name", "Width");
        xmlWriter->writeAttribute("value", mWidth);
        xmlWriter->writeEndElement();
        xmlWriter->writeEndElement();

        //Layer Items
        writeLayerItems(xmlWriter, layer);

        //Layer End Block
        xmlWriter->writeEndElement();
        xmlWriter->writeEndDocument();
    }

    return true;

}

void A661Writer::writeLayerItems(QXmlStreamWriter* xmlWriter, Layer* layer)
{
    auto wSize =  layer->getWidgetSize();

    for (int i = 0; i< wSize; i++)
    {
        auto widget = layer->getWidgetByIndex(i);
        writeWidgetToXml(xmlWriter,widget);
    }
}

void A661Writer::writeWidgetToXml(QXmlStreamWriter* xmlWriter, WidgetDefinition* widget)
{
    if(!widget)return;

    auto itemName = widget->getName();
    auto itemType = widget->getType();

    xmlWriter->writeStartElement("a661_widget");
    xmlWriter->writeAttribute("name", itemName);
    xmlWriter->writeAttribute("type", itemType);
    xmlWriter->writeStartElement("model");
    for (auto &it : widget->getPropertyList())
    {
        xmlWriter->writeStartElement("prop");
        xmlWriter->writeAttribute("name", it.second->getName());
        xmlWriter->writeAttribute("value", it.second->getValue());
        xmlWriter->writeEndElement(); //prop
    }

    auto mArrayList = widget->getMapArrayProperty();
    if(mArrayList.size() > 0)
    {
        bool startElementWritten = false;
        for(auto &arrayItem: mArrayList)
        {
            if(!startElementWritten)
            {
                xmlWriter->writeStartElement("arrayprop");
                xmlWriter->writeAttribute("name", arrayItem.first);
                startElementWritten = true;
            }

            xmlWriter->writeStartElement("entry");
            xmlWriter->writeAttribute("value", arrayItem.second);
            xmlWriter->writeEndElement(); //entry
        }
        xmlWriter->writeEndElement(); //arrayprop
    }

    xmlWriter->writeEndElement(); // model

    auto cwSize =  widget->getChildrenSize();
    for (int i = 0; i< cwSize; i++)
    {
        auto cWidget = widget->getChildByIndex(i);
        writeWidgetToXml(xmlWriter, cWidget);
    }

    xmlWriter->writeEndElement(); //widget
}

}
}
