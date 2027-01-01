#include "havok/behavior/custom/modifier/bsmodifyonce/bsmodifyoncemodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass BSModifyOnceModifierClass;

const hkClass &BSModifyOnceModifier::staticClass() {
    return BSModifyOnceModifierClass;
}
