#include "havok/behavior/behavior/modifier/ragdoll/hkbkeyframebonesmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbKeyframeBonesModifierClass;
extern hkClass hkbKeyframeBonesModifierKeyframeInfoClass;

const hkClass &hkbKeyframeBonesModifier::KeyframeInfo::staticClass() {
    return hkbKeyframeBonesModifierKeyframeInfoClass;
}

const hkClass &hkbKeyframeBonesModifier::staticClass() {
    return hkbKeyframeBonesModifierClass;
}
