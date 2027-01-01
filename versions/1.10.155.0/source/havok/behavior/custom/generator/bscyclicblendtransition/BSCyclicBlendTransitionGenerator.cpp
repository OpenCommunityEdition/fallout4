#include "havok/behavior/behavior/generator/hkbgeneratoroutpututils.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/generator/bscyclicblendtransition/bscyclicblendtransitiongenerator.h"

hkbNode *BSCyclicBlendTransitionGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSCyclicBlendTransitionGenerator(*this);
}

int BSCyclicBlendTransitionGenerator::getMaxNumChildren(int aiValue) {
    return GetCurrentNumberOfChildren();
}

void BSCyclicBlendTransitionGenerator::generate(const hkbContext &arHkbContext, const hkbGeneratorOutput **apHkbGeneratorOutput,
                                                hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) const {
    if (&arHkbGeneratorOutput != *apHkbGeneratorOutput && *apHkbGeneratorOutput)
        hkbGeneratorOutputUtils::copyGeneratorOutput(**apHkbGeneratorOutput, arHkbGeneratorOutput);
}

bool BSCyclicBlendTransitionGenerator::canRecycleOutput() const {
    return true;
}

int BSCyclicBlendTransitionGenerator::GetCurrentNumberOfChildren() const {
    return m_pBlenderGenerator ? 1 : 0;
}
