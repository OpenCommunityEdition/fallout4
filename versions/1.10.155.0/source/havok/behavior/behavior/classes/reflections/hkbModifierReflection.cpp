#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

extern hkClass hkbModifierClass;

const hkClass &hkbModifier::staticClass() {
    return hkbModifierClass;
}
