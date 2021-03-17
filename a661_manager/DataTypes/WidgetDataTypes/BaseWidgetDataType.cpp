#include "BaseWidgetDataType.h"

namespace A661 {
    namespace DataTypes {
        namespace WidgetDataTypes {
            BaseWidgetDataType::BaseWidgetDataType()  {

            }

            BaseWidgetDataType::BaseWidgetDataType( QString &elementName, const QString &elementType)  {

            }

            void BaseWidgetDataType::fromXml(QXmlStreamReader &pReader) {

                if(pReader.name() == "widget" && pReader.isStartElement()){
                    this->mArincId = pReader.attributes().value("arincID").toString();
                    this->mAbstract =pReader.attributes().value("abstract").toString();
                    this->mHexId = pReader.attributes().value("hexID").toString();
                    this->mInherits = pReader.attributes().value("inherits").toString();
                    this->mCat = pReader.attributes().value("cat").toString();

                    while (!pReader.atEnd()){
                        if(pReader.name() =="widgetAttr" && pReader.isStartElement()){
                            WidgetAttributeDataType *tAttribute = new WidgetAttributeDataType();
                            tAttribute->fromXml(pReader);                            
                            this->mWidgetAttrMap.enqueue(qMakePair(tAttribute->getArincId(),tAttribute));
                        }
                        else if(pReader.name() == "message" && pReader.isStartElement()){
                            WidgetMessageType *tMessage = new WidgetMessageType();
                            tMessage->formXml(pReader);
                            mMessageTypeMap.insert(tMessage->getArincId(),tMessage);
                        }
                        else if(pReader.name() =="event" && pReader.isStartElement() ){
                            WidgetEventDataType *tEvent = new WidgetEventDataType();
                            tEvent->fromXml(pReader);
                            mEventTypeMap.insert(tEvent->getArincID(),tEvent);
                        }
                        else if(pReader.name() =="widget" &&  pReader.isEndElement()){
                            break;
                        }
                        pReader.readNext();
                    }
                }               
            }

            const QString &BaseWidgetDataType::getArincId() const {
                return mArincId;
            }

            void BaseWidgetDataType::setArincId(const QString &arincId) {
                mArincId = arincId;
            }

            const QString &BaseWidgetDataType::getHexId() const {
                return mHexId;
            }

            void BaseWidgetDataType::setHexId(const QString &hexId) {
                mHexId = hexId;
            }

            const QString &BaseWidgetDataType::getInherits() const {
                return mInherits;
            }

            void BaseWidgetDataType::setInherits(const QString &inherits) {
                mInherits = inherits;
            }

            const QString &BaseWidgetDataType::getCat() const {
                return mCat;
            }

            void BaseWidgetDataType::setCat(const QString &cat) {
                mCat = cat;
            }

            void BaseWidgetDataType::print() {
                qDebug()<<"Widget arincID="<<this->mArincId<<"hexID="<<this->mHexId<<"inherits="<<this->mInherits<<"cat="<<this->mCat;
            }

            WidgetAttributeDataType *BaseWidgetDataType::getWidgetAttributeByArincId(const QString &pArincId) {

                for (auto &item : mWidgetAttrMap)
                {
                    if(item.first == pArincId)
                        return item.second;
                }
                return nullptr;
            }

            WidgetAttributeDataType *BaseWidgetDataType::getWidgetAttributeByName(const QString &pName) {
                for (auto &item : mWidgetAttrMap)
                {
                    if(item.second->getName() == pName)
                        return item.second;
                }
                return nullptr;
            }

            WidgetMessageType *BaseWidgetDataType::getWidgetMessageByArincId(const QString &pArincId) {
                return mMessageTypeMap[pArincId];
            }

            WidgetEventDataType *BaseWidgetDataType::getWidgetEventByArincId(const QString &pArincId) {
                return mEventTypeMap[pArincId];
            }

            WidgetAttributeDataType *BaseWidgetDataType::getWidgetAttributeByIndex(int pIndex) {
                return mWidgetAttrMap[pIndex].second;
            }

            int BaseWidgetDataType::getAttributeSize() {
                return mWidgetAttrMap.size();
            }

            WidgetMessageType *BaseWidgetDataType::getWidgetMessageByIndex(int pIndex) {
                return mMessageTypeMap[mMessageTypeMap.keys().at(pIndex)];
            }

            int BaseWidgetDataType::getMessageSize() {
                return mMessageTypeMap.size();
            }

            WidgetEventDataType *BaseWidgetDataType::getWidgetEventByIndex(int pIndex) {
                return mEventTypeMap[mEventTypeMap.keys().at(pIndex)];
            }

            int BaseWidgetDataType::getEventSize() {
                return mEventTypeMap.size();
            }
        }
    }

}
