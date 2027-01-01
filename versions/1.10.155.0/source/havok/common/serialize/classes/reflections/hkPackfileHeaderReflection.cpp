#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/serialize/packfile/binary/hkpackfileheader.h"

extern hkClass hkPackfileHeaderClass;

const hkClass &hkPackfileHeader::staticClass() {
    return hkPackfileHeaderClass;
}
