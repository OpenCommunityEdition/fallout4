#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/system/io/iarchive/hkiarchive.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

hkIArchive::~hkIArchive() {}

int hkIArchive::readRaw(void *apBuffer, int aiValue) {
    return m_streamReader->read(apBuffer, aiValue);
}

hkStreamReader *hkIArchive::getStreamReader() {
    return m_streamReader;
}

void hkIArchive::setStreamReader(hkStreamReader *apStreamReader) {
    m_streamReader = apStreamReader;
}
