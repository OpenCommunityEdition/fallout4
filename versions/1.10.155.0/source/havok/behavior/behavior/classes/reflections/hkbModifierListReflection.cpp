#include "havok/behavior/behavior/modifier/list/hkbmodifierlist.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbModifierListClass;

const hkClass &hkbModifierList::staticClass() {
    return hkbModifierListClass;
}
