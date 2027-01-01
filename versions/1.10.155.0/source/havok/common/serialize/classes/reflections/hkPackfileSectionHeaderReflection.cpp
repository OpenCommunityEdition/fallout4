#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/serialize/packfile/binary/hkpackfilesectionheader.h"

extern hkClass hkPackfileSectionHeaderClass;

const hkClass &hkPackfileSectionHeader::staticClass() {
    return hkPackfileSectionHeaderClass;
}
