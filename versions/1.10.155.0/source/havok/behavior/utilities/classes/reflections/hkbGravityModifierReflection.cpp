#include "havok/behavior/utilities/modifier/gravity/hkbgravitymodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbGravityModifierClass;

const hkClass &hkbGravityModifier::staticClass() {
    return hkbGravityModifierClass;
}
