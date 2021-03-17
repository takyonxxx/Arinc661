#ifndef BNODEEDITOR_WIDGETEVENTDATATYPE_H
#define BNODEEDITOR_WIDGETEVENTDATATYPE_H

#include <QtCore/QString>
#include <QtCore/QXmlStreamReader>

namespace A661 {
    namespace DataTypes {
        namespace WidgetDataTypes {
            //<eventParam type="ushort" name="LinkedIdent"/>
            class EventParam {
            private:
                QString mType;
                QString mName;
                QString mXmlTypeName;
            protected:
            public:
                EventParam(QString pXmlTypeName = "eventParam");
                void fromXml(QXmlStreamReader &pReader);
            };

            // <event arincID="A661_EVT_ITEM_SYNCHRONIZATION" type="synchronization">
            class WidgetEventDataType {
            private:
                QString mArincID;
                QString mType;
                QString mXmlTypeName;
                QList<EventParam*> mParamList;
            protected:
            public:
                WidgetEventDataType(QString pXmlTypeName = "event");
                void fromXml(QXmlStreamReader &pReader);

                const QString &getArincID() const;
                void setArincID(const QString &arincID);

                const QString &getType() const;
                void setType(const QString &type);
            };
        }
    }
}

#endif //BNODEEDITOR_WIDGETEVENTDATATYPE_H
