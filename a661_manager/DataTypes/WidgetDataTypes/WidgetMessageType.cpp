#include "WidgetMessageType.h"
namespace A661 {
    namespace DataTypes {
        namespace WidgetDataTypes {

            void WidgetMessageType::formXml(QXmlStreamReader &pReader) {
                if(pReader.name() == mXmlTypeName &&pReader.isStartElement()){
                    mArincId = pReader.attributes().value("arincID").toString();
                    mType = pReader.attributes().value("type").toString();

                    while(pReader.atEnd()){
                        if(pReader.name() == "messageParam", pReader.isStartElement()){
                            MessageParam *tParam = new MessageParam();
                            tParam->fromXml(pReader);
                            this->mParamList.append(tParam);
                        }
                        if(pReader.name() ==mXmlTypeName && pReader.isEndElement()){
                            break;
                        }
                        pReader.readNext();
                    }
                }
            }

            const QString &WidgetMessageType::getType() const {
                return mType;
            }

            void WidgetMessageType::setType(const QString &type) {
                mType = type;
            }

            const QString &WidgetMessageType::getXmlTypeName() const {
                return mXmlTypeName;
            }

            void WidgetMessageType::setXmlTypeName(const QString &xmlTypeName) {
                mXmlTypeName = xmlTypeName;
            }

            const QString &WidgetMessageType::getArincId() const {
                return mArincId;
            }

            void WidgetMessageType::setArincId(const QString &arincId) {
                mArincId = arincId;
            }

            WidgetMessageType::WidgetMessageType(const QString xmlTypeName) : mXmlTypeName(xmlTypeName) {
            }

            const QString &MessageParam::getArincId() const {
                return mArincId;
            }

            void MessageParam::setArincId(const QString &arincId) {
                MessageParam::mArincId = arincId;
            }

            MessageParam::MessageParam(QString pXmlTypeName) :mXmlTypeName(pXmlTypeName){

            }

            void MessageParam::fromXml(QXmlStreamReader &pReader) {
                if(pReader.name() ==mXmlTypeName &&  pReader.isStartElement()){
                    this->mArincId = pReader.attributes().value("arincID").toString();
                }
            }


        }
    }
}
