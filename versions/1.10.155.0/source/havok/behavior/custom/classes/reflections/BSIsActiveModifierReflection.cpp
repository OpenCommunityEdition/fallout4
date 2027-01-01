#include "havok/behavior/custom/modifier/bsisactive/bsisactivemodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass BSIsActiveModifierClass;

const hkClass &BSIsActiveModifier::staticClass() {
    return BSIsActiveModifierClass;
}
