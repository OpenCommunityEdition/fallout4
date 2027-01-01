#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/modifier/bslimbik/bslimbikmodifier.h"

extern hkClass BSLimbIKModifierClass;

const hkClass &BSLimbIKModifier::staticClass() {
    return BSLimbIKModifierClass;
}
