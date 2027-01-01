#include "havok/behavior/behavior/modifier/handik/hkbhandikcontrolsmodifier.h"
#include "havok/behavior/behavior/modifier/handik/hkbhandikcontrolsmodifierutils.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

void hkbHandIkControlsModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    hkbHandIkControlsModifierUtils::modifyInternal(*this, arHkbGeneratorOutput);
}
