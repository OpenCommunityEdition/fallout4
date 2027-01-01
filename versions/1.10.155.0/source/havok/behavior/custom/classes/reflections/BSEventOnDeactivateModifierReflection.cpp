#include "havok/behavior/custom/modifier/bseventondeactivate/bseventondeactivatemodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass BSEventOnDeactivateModifierClass;

const hkClass &BSEventOnDeactivateModifier::staticClass() {
    return BSEventOnDeactivateModifierClass;
}
