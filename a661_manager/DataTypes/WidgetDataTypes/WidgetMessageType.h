#ifndef BNODEEDITOR_WIDGETMESSAGETYPE_H
#define BNODEEDITOR_WIDGETMESSAGETYPE_H

#include <QtCore/QString>
#include <QtCore/QXmlStreamReader>

namespace A661 {
    namespace DataTypes {
        namespace WidgetDataTypes {
            class MessageParam{
                QString mArincId;
                QString mXmlTypeName;
            public:
                MessageParam(QString pXmlTypeName ="messageParam");
                const QString &getArincId() const;
                void setArincId(const QString &arincId);
                void fromXml(QXmlStreamReader &pReader);

            };

            class WidgetMessageType {

            private:
                QString mType;
                QString mXmlTypeName;
                QString mArincId;
                QList<MessageParam*> mParamList;
            public:

                WidgetMessageType(const QString xmlTypeName ="message");

                void formXml(QXmlStreamReader &pReader);

                const QString &getType() const;

                void setType(const QString &type);

                const QString &getXmlTypeName() const;

                void setXmlTypeName(const QString &xmlTypeName);

                const QString &getArincId() const;

                void setArincId(const QString &arincId);
            };

        }
    }
}
#endif //BNODEEDITOR_WIDGETMESSAGETYPE_H
