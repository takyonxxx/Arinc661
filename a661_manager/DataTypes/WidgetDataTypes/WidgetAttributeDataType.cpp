
#include "WidgetAttributeDataType.h"
namespace A661 {
    namespace DataTypes {
        namespace WidgetDataTypes {
            void WidgetAttributeDataType::fromXml(QXmlStreamReader &pReader) {
                if(pReader.name()==this->mXmlTypeName && pReader.isStartElement()){
                    mName    = pReader.attributes().value("name").toString();
                    mArincId = pReader.attributes().value("arincID").toString();
                    mSize    = pReader.attributes().value("size").toString();
                }
            }

            QString WidgetAttributeDataType::getSize() const
            {
                return mSize;
            }

            void WidgetAttributeDataType::setSize(const QString &size)
            {
                mSize = size;
            }

            WidgetAttributeDataType::WidgetAttributeDataType(QString pXmlTypeName) {
                this->mXmlTypeName = pXmlTypeName;
            }

            void WidgetAttributeDataType::print() {
                qDebug()<<"widgetAttr arincID="<<this->mArincId<<"Name="<<mName;
            }

            const QString &WidgetAttributeDataType::getName() const {
                return mName;
            }

            void WidgetAttributeDataType::setName(const QString &name) {
                mName = name;
            }

            const QString &WidgetAttributeDataType::getArincId() const {
                return mArincId;
            }

            void WidgetAttributeDataType::setArincId(const QString &arincId) {
                mArincId = arincId;
            }

        }
    }
}
