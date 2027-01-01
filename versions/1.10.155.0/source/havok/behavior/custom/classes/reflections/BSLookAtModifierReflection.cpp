#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifier.h"

extern hkClass BSLookAtModifierClass;

const hkClass &BSLookAtModifier::staticClass() {
    return BSLookAtModifierClass;
}
