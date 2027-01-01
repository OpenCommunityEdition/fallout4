#include "havok/behavior/behavior/modifier/handik/hkbhandikcontrolsmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbHandIkControlsModifierClass;
extern hkClass hkbHandIkControlsModifierHandClass;

const hkClass &hkbHandIkControlsModifier::Hand::staticClass() {
    return hkbHandIkControlsModifierHandClass;
}

const hkClass &hkbHandIkControlsModifier::staticClass() {
    return hkbHandIkControlsModifierClass;
}
