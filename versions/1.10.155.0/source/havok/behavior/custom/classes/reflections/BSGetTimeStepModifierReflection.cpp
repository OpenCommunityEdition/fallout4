#include "havok/behavior/custom/modifier/bsgettimestep/bsgettimestepmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass BSGetTimeStepModifierClass;

const hkClass &BSGetTimeStepModifier::staticClass() {
    return BSGetTimeStepModifierClass;
}
