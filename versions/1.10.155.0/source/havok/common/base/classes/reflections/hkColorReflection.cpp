#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/color/hkcolor.h"

extern hkClass hkColorClass;

const hkClass &hkColor::staticClass() {
    return hkColorClass;
}
