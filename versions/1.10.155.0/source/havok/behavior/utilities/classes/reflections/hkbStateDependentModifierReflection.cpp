#include "havok/behavior/utilities/modifier/statedependent/hkbstatedependentmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbStateDependentModifierClass;

const hkClass &hkbStateDependentModifier::staticClass() {
    return hkbStateDependentModifierClass;
}
