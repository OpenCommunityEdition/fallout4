#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/behavior/utilities/generator/radialselector/hkbradialselectorgenerator.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

bool hkbRadialSelectorGenerator::isValid(const hkbCharacter *, hkStringPtr &errorString) const {
    if (!m_generatorPairs.getSize()) {
        errorString = "You must have at least one generator pair.";
        return false;
    }
    for (int i = 0; i < m_generatorPairs.getSize(); ++i) {
        if (!m_generatorPairs[i].m_generators[0].m_generator) {
            errorString = "One of the generator pairs does not have a first generator.";
            return false;
        }
    }
    return true;
}

hkbNode *hkbRadialSelectorGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbRadialSelectorGenerator(*this);
}

void hkbRadialSelectorGenerator::activate(const hkbContext &arHkbContext) {
    m_hasSetLocalTime = false;
    chooseBestPair();
}

void hkbRadialSelectorGenerator::generate(const hkbContext &arHkbContext, const hkbGeneratorOutput **apHkbGeneratorOutput,
                                          hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) const {
    if (m_currentEndpointIndex == -1)
        hkbGeneratorOutputUtils::blendOutputs(arHkbContext.m_character->getSetup()->m_animationSkeleton, **apHkbGeneratorOutput,
            *apHkbGeneratorOutput[1], m_currentFraction, arHkbGeneratorOutput);
    else if (&arHkbGeneratorOutput != *apHkbGeneratorOutput)
        hkbGeneratorOutputUtils::copyGeneratorOutput(**apHkbGeneratorOutput, arHkbGeneratorOutput);
}

bool hkbRadialSelectorGenerator::canRecycleOutput() const {
    return m_currentEndpointIndex != -1;
}
