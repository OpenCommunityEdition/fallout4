#include "havok/behavior/behavior/modifier/ragdoll/hkbpoweredragdollcontrolsmodifier.h"
#include "havok/behavior/behavior/modifier/ragdoll/hkbragdollmodifierutils.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

void hkbPoweredRagdollControlsModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbRagdollModifierUtils::poweredRagdollControlsModifierModify(*this, arHkbGeneratorOutput);
}
