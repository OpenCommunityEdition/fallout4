#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/behaviorreference/hkbbehaviorreferencegenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"

bool hkbBehaviorReferenceGenerator::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (!m_behavior) {
        arStringPtr = "You must provide a behavior.";
        return false;
    }
    return true;
}

void hkbBehaviorReferenceGenerator::generate(const hkbContext &arHkbContext, const hkbGeneratorOutput **apHkbGeneratorOutput,
                                             hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) const {
    if (&arHkbGeneratorOutput != *apHkbGeneratorOutput)
        hkbGeneratorOutputUtils::copyGeneratorOutput(**apHkbGeneratorOutput, arHkbGeneratorOutput);
}

bool hkbBehaviorReferenceGenerator::canRecycleOutput() const {
    return true;
}
