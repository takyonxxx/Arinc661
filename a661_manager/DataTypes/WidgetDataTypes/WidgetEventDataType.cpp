#include "WidgetEventDataType.h"
namespace A661 {
    namespace DataTypes {
        namespace WidgetDataTypes {

            EventParam::EventParam(QString pXmlTypeName) {
                this->mXmlTypeName = pXmlTypeName;
            }

            void EventParam::fromXml(QXmlStreamReader &pReader) {
                if(pReader.name() ==mXmlTypeName && pReader.isStartElement()){
                    mType = pReader.attributes().value("type").toString();
                    mName = pReader.attributes().value("name").toString();
                }
            }

            WidgetEventDataType::WidgetEventDataType(QString pXmlTypeName) {
                this->mXmlTypeName = pXmlTypeName;
            }

            void WidgetEventDataType::fromXml(QXmlStreamReader &pReader) {
                if(pReader.name() == mXmlTypeName && pReader.isStartElement()){
                    this->mArincID = pReader.attributes().value("arincID").toString();
                    this->mType = pReader.attributes().value("type").toString();
                    while (!pReader.atEnd()) {
                        if(pReader.name() =="eventParam" && pReader.isStartElement() ){
                            EventParam *tParam = new EventParam();
                            tParam->fromXml(pReader);
                            this->mParamList.append(tParam);
                        }
                        if(pReader.name() == mXmlTypeName && pReader.isEndElement()){
                            break;
                        }
                        pReader.readNext();
                    }
                }
            }

            const QString &WidgetEventDataType::getArincID() const {
                return mArincID;
            }

            void WidgetEventDataType::setArincID(const QString &arincID) {
                mArincID = arincID;
            }

            const QString &WidgetEventDataType::getType() const {
                return mType;
            }

            void WidgetEventDataType::setType(const QString &type) {
                mType = type;
            }
        }
    }
}
