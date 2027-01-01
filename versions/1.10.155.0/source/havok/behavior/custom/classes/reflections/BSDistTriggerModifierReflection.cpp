#include "havok/behavior/custom/modifier/bsdisttrigger/bsdisttriggermodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass BSDistTriggerModifierClass;

const hkClass &BSDistTriggerModifier::staticClass() {
    return BSDistTriggerModifierClass;
}
