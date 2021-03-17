#ifndef ARINCDATATYPES_H
#define ARINCDATATYPES_H

#include <QtCore/QString>
#include <QtCore/QXmlStreamReader>

namespace A661 {
    namespace DataTypes {
        namespace AttributesDataTypes {
            class ArincDataType
            {
            private:
                QString mXmlTypeName;
                QString mName;
                QString mBaseType;
                QString mSize;
            protected:
            public:
                ArincDataType(const QString pXmlTypeName="dataType");
                void fromXml(QXmlStreamReader &pReader);
                QString getName() const;
                void setName(const QString &getName);
                QString getBaseType() const;
                void setBaseType(const QString &baseType);
                QString getSize() const;
                void setSize(const QString &size);
            };

        }
    }
}

#endif // ARINCDATATYPES_H
