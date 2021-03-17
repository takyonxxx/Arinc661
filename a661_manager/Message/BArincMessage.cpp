#include "BArincMessage.h"
#include "bbytearray.h"

namespace A661 {
namespace Message {

    //creates a pack ready to serialyze
    void BArincMessage::create_message(QByteArray &pack, const ArincMessageParameter &parameters)
    {
        QByteArray parameterStructure;

        parameterStructure << quint16(parameters.parameterId);

        if(parameters.parameterSize == sizeof(quint8))
        {
            parameterStructure << quint8(parameters.value.toInt());
            parameterStructure << quint8(0x00);
        }
        else if(parameters.parameterSize == sizeof(quint16))
        {
            parameterStructure << quint16(parameters.value.toInt());
        }
        else if(parameters.parameterSize == sizeof(quint32))
        {
            if(parameters.parameterId == static_cast<int>(A661Constant16Bit::A661_STRING)
                    ||  parameters.parameterId  == static_cast<int>(A661Constant16Bit::A661_EVT_STRING_CHANGE)
                    || parameters.parameterId  == static_cast<int>(A661Constant16Bit::A661_EVT_STRING_CHANGE_ABORTED))
            {
                int incByte = static_cast<int>(parameters.value.size() / parameters.parameterSize );
                quint16 stringSize = quint16(parameters.parameterSize + incByte * parameters.parameterSize);//including terminating null
                parameterStructure << stringSize;
                parameterStructure.append(parameters.value);

                if(parameters.value.size() < parameters.parameterSize + incByte * parameters.parameterSize)
                {
                    for(int i = parameters.value.size(); i< parameters.parameterSize + incByte * parameters.parameterSize; i++)
                    {
                        parameterStructure << quint8(0x00);
                    }
                }
            }
            else
            {
                parameterStructure << quint16(0x0000);
                parameterStructure << parameters.value.toFloat();
            }
        }

        pack << quint8(A661Constant8Bit::A661_BEGIN_BLOCK);
        pack << quint8(parameters.layerId_);
        pack << quint16(parameters.contextId_);
        pack << quint32(20 + parameterStructure.size());
        pack << quint16(parameters.commandId_);
        pack << quint16(8 + parameterStructure.size());
        pack << quint16(parameters.widgetId_);
        pack << quint16(0x0000);//for events place Event Origin
        pack.append(parameterStructure);
        pack << quint8(A661Constant8Bit::A661_END_BLOCK);
        pack << quint16(0x0000);
        pack << quint8(0x00);
    }

    //Parse a Layer block and return and return layer id, widget id, property name-value
    bool BArincMessage::parseLayerBlock(const QByteArray &pack, int parameterSize, QByteArray &data)
    {
        //QString valueInHex= QString("%1").arg(byte , 2, 16, QChar('0'));
        QDataStream ds(pack);
        quint8 val0;
        ds >> val0;

        //check begin block
        if (val0 != static_cast<quint8>(A661Constant8Bit::A661_BEGIN_BLOCK))
        {
            qDebug() << "Invalid Message Header...";
            return false;
        }

        quint8 val1;
        ds >> val1;
        //layerIdent = static_cast<int>(val1);

        quint16 val2;
        ds >> val2;
        //int contextId = static_cast<int>(val2);

        quint32 val3;
        ds >> val3;
        int blockSize = static_cast<int>(val3);

        int endPos = blockSize - 4;

        if (endPos >= pack.length() ||
                static_cast<quint8>(pack[endPos]) != static_cast<int>(A661Constant8Bit::A661_END_BLOCK))
        {
            qDebug() << "Invalid Message Size...";
            return false;
        }

        quint16 val4; //command parameter
        ds >> val4;
        auto commandId = val4;

        quint16 val5;
        ds >> val5;
        //int remainingSize = val5;

        quint16 val6;
        ds >> val6;
        //widgetID = val6;

        quint16 val7; //we now have a padding of an ushort, to align to 32 bit
        ds >> val7;

        quint16 val8;
        ds >> val8;
        auto parameterID = static_cast<A661Constant16Bit>(val8);

        if(commandId == static_cast<int>(A661Constant16Bit::A661_NOTIFY_WIDGET_EVENT))
        {
            parameterSize = sizeof(quint16);

            if (parameterID == A661Constant16Bit::A661_EVT_STRING_CHANGE
                     || parameterID == A661Constant16Bit::A661_EVT_STRING_CHANGE_ABORTED)
            {
                parameterSize = sizeof(quint32);
            }
        }

        if(parameterSize == sizeof(quint8))
        {
            quint8 byte;
            ds >> byte;
            data << quint8(byte);
        }
        else if(parameterSize == sizeof(quint16))
        {
            quint16 byte;
            ds >> byte;
            data << quint16(byte);
        }
        else if(parameterSize >= static_cast<int>(sizeof(quint32)))
        {
            quint16 size; //size of string
            ds >> size;

            if(size > sizeof(quint32))
            {
                auto packetCount = static_cast<int>( ((size -1) / 4));

                for(int i = 0; i< packetCount + 1; i++)
                {
                    quint32 byte;
                    ds >> byte;
                    data << quint32(byte);
                }
            }
            else
            {
                m_ConversionDouble converter;
                ds >> converter.bytes[0];
                ds >> converter.bytes[1];
                ds >> converter.bytes[2];
                ds >> converter.bytes[3];
                data << converter.val;
            }
        }

        return true;
    }

    //Parse a Layer block and return parameters
    bool BArincMessage::getParameters(const QByteArray &pack, int &layerIdent, int &contextId, int & commandId, int &widgetID, A661Constant16Bit &parameterID)
    {
        //QString valueInHex= QString("%1").arg(byte , 2, 16, QChar('0'));
        QDataStream ds(pack);
        quint8 val0;
        ds >> val0;

        //check begin block
        if (val0 != static_cast<quint8>(A661Constant8Bit::A661_BEGIN_BLOCK))
        {
            qDebug() << "Invalid Message Header...";
            return false;
        }

        quint8 val1;
        ds >> val1;
        layerIdent = static_cast<int>(val1);

        quint16 val2;
        ds >> val2;
        contextId = static_cast<int>(val2);

        quint32 val3;
        ds >> val3;
        int blockSize = static_cast<int>(val3);

        int endPos = blockSize - 4;

        if (endPos >= pack.length() ||
                static_cast<quint8>(pack[endPos]) != static_cast<int>(A661Constant8Bit::A661_END_BLOCK))
        {
            qDebug() << "Invalid Message Size...";
            return false;
        }

        quint16 val4; //command parameter
        ds >> val4;
        commandId = val4;

        quint16 val5;
        ds >> val5;
        //int remainingSize = val5;

        quint16 val6;
        ds >> val6;
        widgetID = val6;

        quint16 val7; //we now have a padding of an ushort, to align to 32 bit
        ds >> val7;

        quint16 val8; //parameter id
        ds >> val8;
        parameterID =  static_cast<A661Constant16Bit>(val8);
    }

}}
