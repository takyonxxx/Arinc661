#include "AttributesDataType.h"

namespace A661 {
namespace DataTypes {
namespace AttributesDataTypes {

void AttributesDataType::fromXml(QXmlStreamReader &tReader) {
    if(tReader.name()==this->mXmlTypeName && tReader.isStartElement()){
        mHexID = tReader.attributes().value("hexID").toString();
        mArincId = tReader.attributes().value("arincID").toString();
        mType = tReader.attributes().value("type").toString();
        while(!tReader.atEnd())
        {
            if(tReader.name() =="attrValue" && tReader.isStartElement())
            {
               mAttrValueMap.enqueue(qMakePair(mArincId, tReader.attributes().value("arincID").toString()));
            }
            if(tReader.name() == "attr" && tReader.isEndElement()) {
                break;
            }
            tReader.readNext();
        }
    }
}

QQueue<QPair<QString, QString> > AttributesDataType::getAttrValueMap() const
{
    return mAttrValueMap;
}

AttributesDataType::AttributesDataType(QString pXmlTypeName) {
    this->mXmlTypeName = pXmlTypeName;
}


QString AttributesDataType::getHexID() const
{
    return mHexID;
}

void AttributesDataType::setHexID(const QString &value)
{
    mHexID = value;
}

QString AttributesDataType::getArincId() const
{
    return mArincId;
}

void AttributesDataType::setArincId(const QString &arincId)
{
    mArincId = arincId;
}

QString AttributesDataType::getType() const
{
    return mType;
}

void AttributesDataType::setType(const QString &type)
{
    mType = type;
}
}}}
