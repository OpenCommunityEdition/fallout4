#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/behavior/custom/generator/bsboneswitch/bsboneswitchgeneratorutils.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/custom/generator/bsboneswitch/bsboneswitchgenerator.h"

void BSBoneSwitchGenerator::activate(const hkbContext &arHkbContext) {
    hkStringPtr kStringPtr;
    isValid(arHkbContext.m_character, kStringPtr);
}

void BSBoneSwitchGenerator::generate(const hkbContext &arHkbContext, const hkbGeneratorOutput **apHkbGeneratorOutput,
                                     hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) const {
    hkbGeneratorOutputUtils::copyGeneratorOutput(**apHkbGeneratorOutput, arHkbGeneratorOutput);
    BSBoneSwitchGeneratorUtils::generateInternal(*this, apHkbGeneratorOutput, arHkbGeneratorOutput);
}

bool BSBoneSwitchGenerator::canRecycleOutput() const {
    return false;
}
