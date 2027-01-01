#include "havok/behavior/behavior/modifier/charactercontroller/hkbcharactercontrollermodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbCharacterControllerModifierControlDataClass;
extern hkClass hkbCharacterControllerModifierClass;

const hkClass &hkbCharacterControllerModifier::staticClass() {
    return hkbCharacterControllerModifierClass;
}

const hkClass &hkbCharacterControllerModifierControlData::staticClass() {
    return hkbCharacterControllerModifierControlDataClass;
}
