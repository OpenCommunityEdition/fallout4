#include "havok/common/base/system/io/istream/hkistream.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

hkIstream::~hkIstream() {}

hkIstream &hkIstream::operator>>(char &arValue) {
    m_streamReader->read(&arValue, 1);
    return *this;
}

int hkIstream::read(void *apBuffer, int aiValue) {
    return m_streamReader->read(apBuffer, aiValue);
}
