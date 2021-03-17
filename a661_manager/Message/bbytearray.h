#ifndef BBYTEARRAY_H
#define BBYTEARRAY_H

#include <QByteArray>

union ConversionDouble
{
    uint8_t bytes[sizeof(float)];
    float val;
};

using m_ConversionDouble = ConversionDouble;

QByteArray &operator<<(QByteArray &l, quint8 r)
{
    l.append(r);
    return l;
}

QByteArray &operator<<(QByteArray &l, quint16 r)
{
    return l<<quint8(r>>8)<<quint8(r);
}

QByteArray &operator<<(QByteArray &l, quint32 r)
{
    return l<<quint16(r>>16)<<quint16(r);
}

QByteArray &operator<<(QByteArray &l, qint32 r)
{
    char a = (r >> 24) & 0XFF;
    char b = (r >> 16) & 0XFF;
    char c = (r >> 8) & 0XFF;
    char d = r & 0XFF;
    l.append(a);
    l.append(b);
    l.append(c);
    l.append(d);
    return l;
}

QByteArray &operator<<(QByteArray &l, float r)
{

    m_ConversionDouble converter;
    converter.val = r;

    for(auto &b : converter.bytes)
    {
        l.append(b);
    }

    return l;
}


#endif // BBYTEARRAY_H
