#include "havok/behavior/custom/modifier/bsroottwist/bsroottwistmodifier.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *BSRootTwistModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSRootTwistModifier(*this);
}

void BSRootTwistModifier::predictiveModify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) {
    modify(arHkbContext, arHkbGeneratorOutput);
}
