#include "havok/behavior/custom/modifier/bsinterpvalue/bsinterpvaluemodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass BSInterpValueModifierClass;

const hkClass &BSInterpValueModifier::staticClass() {
    return BSInterpValueModifierClass;
}
