#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/generator/manualselector/hkbmanualselectorgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

void hkbManualSelectorGenerator::activate(const hkbContext &arHkbContext) {
    short sSelectedGeneratorIndex = getSelectedGeneratorIndex(arHkbContext);
    m_currentGeneratorIndex = sSelectedGeneratorIndex;
    m_generatorIndexAtActivate = sSelectedGeneratorIndex;
}

hkbNode *hkbManualSelectorGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbManualSelectorGenerator(*this);
}

void hkbManualSelectorGenerator::generate(const hkbContext &arHkbContext, const hkbGeneratorOutput **apHkbGeneratorOutput,
                                          hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) const {
    if (&arHkbGeneratorOutput != *apHkbGeneratorOutput)
        hkbGeneratorOutputUtils::copyGeneratorOutput(**apHkbGeneratorOutput, arHkbGeneratorOutput);
}

bool hkbManualSelectorGenerator::canRecycleOutput() const {
    return true;
}
