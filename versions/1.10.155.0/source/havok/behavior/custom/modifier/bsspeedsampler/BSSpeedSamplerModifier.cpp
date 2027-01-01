#include "havok/behavior/custom/modifier/bsspeedsampler/bsspeedsamplermodifier.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *BSSpeedSamplerModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSSpeedSamplerModifier(*this);
}
