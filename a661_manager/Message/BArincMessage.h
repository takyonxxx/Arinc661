#ifndef BARINCMESSAGE_H
#define BARINCMESSAGE_H
#include <QtCore>
#include "a661_editor/barincconstants.h"

namespace A661 {
namespace Message {

struct messageParameter
{
    int layerId_ = -1;
    int contextId_;
    int widgetId_;
    int commandId_;
    int parameterId;
    int parameterSize;
    QString value;
    QString property;
};
typedef struct messageParameter ArincMessageParameter;

class BArincMessage
{
public:   
    bool parseLayerBlock(const QByteArray &, int , QByteArray &);
    void create_message(QByteArray &, const ArincMessageParameter&);
    bool getParameters(const QByteArray &, int &, int &, int &, int &, A661Constant16Bit &);
};
}}

#endif // BARINCMESSAGE_H
