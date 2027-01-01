#include "havok/behavior/behavior/modifier/damping/hkbdampingmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbDampingModifierClass;

const hkClass &hkbDampingModifier::staticClass() {
    return hkbDampingModifierClass;
}
