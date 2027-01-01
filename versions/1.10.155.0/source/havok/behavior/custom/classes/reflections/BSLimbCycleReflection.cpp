#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/modifier/bslimbcycle/bslimbcycle.h"

extern hkClass BSLimbCycleModifierClass;

const hkClass &BSLimbCycleModifier::staticClass() {
    return BSLimbCycleModifierClass;
}
