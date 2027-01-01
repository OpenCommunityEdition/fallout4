#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/io/istream/hkistream.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/base/types/hkrefptr.h"

unsigned __int64 readInteger64(hkStreamReader *, hkBool &);
void eatWhiteSpace(hkStreamReader *);
float readFloat(hkStreamReader *);

hkIstream::~hkIstream() {}

hkIstream &hkIstream::operator>>(char &arValue) {
    m_streamReader->read(&arValue, 1);
    return *this;
}

hkIstream &hkIstream::operator>>(int &result) {
    hkBool slot;
    int iValue = readInteger64(m_streamReader.val(), slot);
    if (slot)
        iValue = -iValue;
    result = iValue;
    return *this;
}

hkIstream &hkIstream::operator>>(unsigned int &result) {
    hkBool slot;
    int iValue = readInteger64(m_streamReader.val(), slot);
    if (slot)
        iValue = -iValue;
    result = iValue;
    return *this;
}

hkIstream &hkIstream::operator>>(float &out) {
    out = readFloat(m_streamReader.val());
    return *this;
}

hkIstream &hkIstream::operator>>(double &out) {
    out = readFloat(m_streamReader.val());
    return *this;
}

hkIstream &hkIstream::operator>>(__int64 &output) {
    hkBool kBool;
    unsigned __int64 uiValue = readInteger64(m_streamReader.val(), kBool);
    if (kBool)
        uiValue = -uiValue;
    output = uiValue;
    return *this;
}

int hkIstream::getline(char *str, int maxsize, char delim) {
    eatWhiteSpace(m_streamReader.val());
    int nbytes = m_streamReader->peek(str, maxsize);
    for (int i = 0; i < nbytes; ++i) {
        if (str[i] == delim) {
            str[i] = '\0';
            m_streamReader->skip(i + 1);
            return i;
        }
    }
    if (nbytes > 0 && nbytes < maxsize) {
        m_streamReader->skip(nbytes);
        str[nbytes] = '\0';
        return nbytes;
    }
    if (!nbytes && maxsize > 0)
        m_streamReader->skip(1);
    m_streamReader->skip(nbytes);
    if (maxsize)
        *str = '\0';
    return -1;
}

int hkIstream::read(void *apBuffer, int aiValue) {
    return m_streamReader->read(apBuffer, aiValue);
}

void hkIstream::setStreamReader(hkStreamReader *apStreamReader) {
    m_streamReader = apStreamReader;
}
