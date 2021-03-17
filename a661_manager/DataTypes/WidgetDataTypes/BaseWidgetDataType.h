#ifndef BCODEGEN_BASEWIDGET_H
#define BCODEGEN_BASEWIDGET_H

#include <QObject>
#include <QString>
#include <QDebug>
#include <QMap>

#include <QXmlStreamReader>


#include "WidgetAttributeDataType.h"
#include "WidgetMessageType.h"
#include "WidgetEventDataType.h"

#include<QQueue>

namespace A661 {
    namespace DataTypes {
        namespace WidgetDataTypes {

            class BaseWidgetDataType  {

            private:
                //<widget arincID="A661_USER_TEST_WIDGET"  hexID="0xA001" inherits="ABSTRACT_WIDGET" cat="graphic">

                QString mArincId{};
                QString mHexId{} ;
                QString mInherits{};
                QString mCat{};
                QString mAbstract{};

                //QMap<QString,WidgetAttributeDataType*> mWidgetAttrMap ;
                QQueue<QPair<QString,WidgetAttributeDataType*>> mWidgetAttrMap{} ;               
                QMap<QString,WidgetMessageType*> mMessageTypeMap{};
                QMap<QString,WidgetEventDataType*> mEventTypeMap{};

            protected:

            public:
                explicit BaseWidgetDataType();
                explicit BaseWidgetDataType( QString &, const QString &);
                ~BaseWidgetDataType()  = default;

                const QString &getArincId() const;

                void setArincId(const QString &);

                const QString &getHexId() const;

                void setHexId(const QString &);

                const QString &getInherits() const;

                void setInherits(const QString &);

                const QString &getCat() const;

                void setCat(const QString &);

                void fromXml(QXmlStreamReader &);

                void print();

                WidgetMessageType* getWidgetMessageByArincId(const QString &);
                WidgetEventDataType* getWidgetEventByArincId(const QString &);

                WidgetAttributeDataType* getWidgetAttributeByArincId(const QString &);               
                WidgetAttributeDataType* getWidgetAttributeByName(const QString &pName);
                WidgetAttributeDataType* getWidgetAttributeByIndex(int );
                int getAttributeSize();
                WidgetMessageType* getWidgetMessageByIndex(int );
                int getMessageSize();
                WidgetEventDataType* getWidgetEventByIndex(int );
                int getEventSize();

            };
        }
    }
}


#endif //BCODEGEN_BASEWIDGET_H
