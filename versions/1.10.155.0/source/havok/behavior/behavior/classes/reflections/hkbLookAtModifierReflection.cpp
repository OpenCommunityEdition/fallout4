#include "havok/behavior/behavior/modifier/lookat/hkblookatmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbLookAtModifierClass;

const hkClass &hkbLookAtModifier::staticClass() {
    return hkbLookAtModifierClass;
}
