#include "ArincDataType.h"

namespace A661 {
namespace DataTypes {
namespace AttributesDataTypes {

void ArincDataType::fromXml(QXmlStreamReader &tReader) {
    if(tReader.name()==this->mXmlTypeName && tReader.isStartElement()){
        mName = tReader.attributes().value("name").toString();
        mBaseType = tReader.attributes().value("baseType").toString();
        mSize = tReader.attributes().value("size").toString();
    }
}

ArincDataType::ArincDataType(QString pXmlTypeName) {
    this->mXmlTypeName = pXmlTypeName;
}

QString ArincDataType::getName() const
{
    return mName;
}

void ArincDataType::setName(const QString &name)
{
    mName = name;
}

QString ArincDataType::getSize() const
{
    return mSize;
}

void ArincDataType::setSize(const QString &size)
{
    mSize = size;
}

QString ArincDataType::getBaseType() const
{
    return mBaseType;
}

void ArincDataType::setBaseType(const QString &baseType)
{
    mBaseType = baseType;
}


}}}
