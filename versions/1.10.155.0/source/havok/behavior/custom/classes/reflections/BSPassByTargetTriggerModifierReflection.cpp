#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/modifier/bspassbytargettrigger/bspassbytargettriggermodifier.h"

extern hkClass BSPassByTargetTriggerModifierClass;

const hkClass &BSPassByTargetTriggerModifier::staticClass() {
    return BSPassByTargetTriggerModifierClass;
}
