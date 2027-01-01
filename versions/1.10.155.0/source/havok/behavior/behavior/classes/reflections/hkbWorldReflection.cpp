#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"

extern hkClass hkbWorldEnumsClass;

const hkClass &hkbWorldEnums::staticClass() {
    return hkbWorldEnumsClass;
}
