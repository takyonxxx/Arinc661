#ifndef A661WRITER_H
#define A661WRITER_H

#include <QObject>
#include <QFile>
#include "A661Manager.h"

namespace A661 {
namespace Managers {
class A661Writer : public QObject
{
    Q_OBJECT

public:
    A661Writer(QObject *parent = nullptr);
    virtual ~A661Writer(){}

    bool writeDfFile(const QString &);
    void writeLayerItems(QXmlStreamWriter*, Layer*);
    void writeWidgetToXml(QXmlStreamWriter*, WidgetDefinition* );

private:

    A661::Managers::A661Manager *mA661Manager{};
};
}
}
#endif // A661WRITER_H
