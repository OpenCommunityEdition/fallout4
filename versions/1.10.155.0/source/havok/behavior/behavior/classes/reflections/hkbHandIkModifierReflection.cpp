#include "havok/behavior/behavior/modifier/handik/hkbhandikmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbHandIkModifierClass;
extern hkClass hkbHandIkModifierHandClass;

const hkClass &hkbHandIkModifier::Hand::staticClass() {
    return hkbHandIkModifierHandClass;
}

const hkClass &hkbHandIkModifier::staticClass() {
    return hkbHandIkModifierClass;
}
