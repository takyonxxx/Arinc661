#ifndef ATTRIBUTESDATATYPE_H
#define ATTRIBUTESDATATYPE_H

#include <QtCore>
#include <QtCore/QXmlStreamReader>

namespace A661 {
    namespace DataTypes {
        namespace AttributesDataTypes {
            class AttributesDataType {
            private:
                QString mXmlTypeName;
                QString mHexID;
                QString mArincId;
                QString mType;
                QQueue<QPair<QString, QString>> mAttrValueMap;
            protected:
            public:
                AttributesDataType(const QString pXmlTypeName="attr");
                void fromXml(QXmlStreamReader &pReader);

                QString getHexID() const;
                void setHexID(const QString &value);
                QString getArincId() const;
                void setArincId(const QString &arincId);
                QString getType() const;
                void setType(const QString &type);
                QQueue<QPair<QString, QString> > getAttrValueMap() const;
            };
        }
    }
}


#endif // ATTRIBUTESDATATYPE_H
