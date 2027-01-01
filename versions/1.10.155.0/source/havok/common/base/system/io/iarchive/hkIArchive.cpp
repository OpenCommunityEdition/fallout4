#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/io/iarchive/hkiarchive.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

hkIArchive::hkIArchive(hkStreamReader *sb, hkBool bs) : m_streamReader(sb), m_byteSwap(bs) {
}

hkIArchive::~hkIArchive() {}

void hkIArchive::readArrayFloat32(double *buf, int nelem) {
    for (int i = 0; i < nelem; ++i) {
        float f;
        readArrayGeneric(&f, 4, 1);
        buf[i] = f;
    }
}

int hkIArchive::readRaw(void *apBuffer, int aiValue) {
    return m_streamReader->read(apBuffer, aiValue);
}

hkStreamReader *hkIArchive::getStreamReader() {
    return m_streamReader;
}

void hkIArchive::setStreamReader(hkStreamReader *apStreamReader) {
    m_streamReader = apStreamReader;
}
