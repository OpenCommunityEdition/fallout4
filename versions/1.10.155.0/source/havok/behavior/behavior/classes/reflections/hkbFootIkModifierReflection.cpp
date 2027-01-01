#include "havok/behavior/behavior/modifier/footik/hkbfootikmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbFootIkModifierClass;
extern hkClass hkbFootIkModifierLegClass;
extern hkClass hkbFootIkModifierInternalLegDataClass;

const hkClass &hkbFootIkModifier::Leg::staticClass() {
    return hkbFootIkModifierLegClass;
}

const hkClass &hkbFootIkModifier::InternalLegData::staticClass() {
    return hkbFootIkModifierInternalLegDataClass;
}

const hkClass &hkbFootIkModifier::staticClass() {
    return hkbFootIkModifierClass;
}
