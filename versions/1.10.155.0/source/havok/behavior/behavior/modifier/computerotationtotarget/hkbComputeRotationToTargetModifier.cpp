#include "havok/behavior/behavior/modifier/computerotationtotarget/hkbcomputerotationtotargetmodifier.h"
#include "havok/behavior/behavior/modifier/computerotationtotarget/hkbcomputerotationtotargetmodifierutils.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

void hkbComputeRotationToTargetModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbComputeRotationToTargetModifierUtils::modifyInternal(*this);
}
