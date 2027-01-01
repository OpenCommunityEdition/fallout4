#include "havok/behavior/behavior/modifier/delayed/hkbdelayedmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbDelayedModifierClass;

const hkClass &hkbDelayedModifier::staticClass() {
    return hkbDelayedModifierClass;
}
