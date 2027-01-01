#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/modifier/jiggler/hkbjigglermodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

void hkbJigglerModifier::modify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput) {
    predictiveModify(arHkbContext, arHkbGeneratorOutput, 0.0f);
}

void hkbJigglerModifier::update(const hkbContext &arHkbContext, float afValue) {
    m_timeStep = afValue + m_timeStep;
}

hkbNode *hkbJigglerModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbJigglerModifier(*this);
}
