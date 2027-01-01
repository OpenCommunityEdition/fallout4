#include "havok/behavior/behavior/modifier/damping/hkbdampingmodifier.h"
#include "havok/behavior/behavior/modifier/damping/hkbdampingmodifierutils.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

void hkbDampingModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbDampingModifierUtils::modifyInternal(*this);
}
