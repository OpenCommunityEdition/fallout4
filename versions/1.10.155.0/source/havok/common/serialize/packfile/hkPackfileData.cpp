#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/source/common/serialize/packfile/hkpackfiledata.h"

unsigned int hkPackfileData::finishedObjects() const {
    return m_trackedTypes.getSize() != 0 ? 1 : 0;
}

void hkPackfileData::setContentsWithName(void *apBuffer, const char *apString) {
    m_topLevelObject = apBuffer;
}
