#include "havok/behavior/behavior/modifier/ragdoll/hkbragdollmodifierutils.h"
#include "havok/behavior/behavior/modifier/ragdoll/hkbrigidbodyragdollcontrolsmodifier.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

void hkbRigidBodyRagdollControlsModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbRagdollModifierUtils::rigidBodyRagdollControlsModifierModify(*this, arHkbGeneratorOutput);
}
