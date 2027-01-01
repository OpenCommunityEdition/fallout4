#include "havok/behavior/behavior/modifier/footik/hkbfootikcontrolsmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbFootIkControlsModifierClass;
extern hkClass hkbFootIkControlsModifierLegClass;

const hkClass &hkbFootIkControlsModifier::Leg::staticClass() {
    return hkbFootIkControlsModifierLegClass;
}

const hkClass &hkbFootIkControlsModifier::staticClass() {
    return hkbFootIkControlsModifierClass;
}
