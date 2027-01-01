#include "havok/common/serialize/packfile/binary/hkpackfilesectionheader.h"
#include "havok/source/common/serialize/packfile/binary/hkpackfileheader.h"

hkPackfileSectionHeader *hkPackfileHeader::getSectionHeader(void *apBuffer, int aiValue) const {
    return const_cast<hkPackfileSectionHeader *>(getSectionHeader(static_cast<const void *>(apBuffer), aiValue));
}
