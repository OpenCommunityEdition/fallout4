#include "havok/behavior/behavior/modifier/twist/hkbtwistmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbTwistModifierClass;

const hkClass &hkbTwistModifier::staticClass() {
    return hkbTwistModifierClass;
}
