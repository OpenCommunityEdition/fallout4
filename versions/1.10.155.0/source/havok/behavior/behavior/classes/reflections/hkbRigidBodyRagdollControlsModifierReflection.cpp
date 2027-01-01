#include "havok/behavior/behavior/modifier/ragdoll/hkbrigidbodyragdollcontrolsmodifier.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkbRigidBodyRagdollControlsModifierClass;

const hkClass &hkbRigidBodyRagdollControlsModifier::staticClass() {
    return hkbRigidBodyRagdollControlsModifierClass;
}
