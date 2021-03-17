#ifndef BNODEEDITOR_WIDGETATTRIBUTEDATATYPE_H
#define BNODEEDITOR_WIDGETATTRIBUTEDATATYPE_H

#include <QtCore/QString>
#include <QtCore/QXmlStreamReader>
#include <qdebug.h>
namespace A661 {
    namespace DataTypes {
        namespace WidgetDataTypes {
            class WidgetAttributeDataType {
            private:
                QString mXmlTypeName;
                QString mName;
                QString mArincId;
                QString mSize;
            protected:
            public:
                WidgetAttributeDataType(const QString pXmlTypeName="widgetAttr");
                void fromXml(QXmlStreamReader &pReader);
                void print();

                const QString &getName() const;
                void setName(const QString &name);

                const QString &getArincId() const;
                void setArincId(const QString &arincId);

                QString getSize() const;
                void setSize(const QString &size);
            };
        }
    }
}

#endif //BNODEEDITOR_WIDGETATTRIBUTEDATATYPE_H
