#include "havok/behavior/behavior/modifier/ragdoll/hkbpoweredragdollcontrolsmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbPoweredRagdollControlsModifierClass;

const hkClass &hkbPoweredRagdollControlsModifier::staticClass() {
    return hkbPoweredRagdollControlsModifierClass;
}
