#include "havok/behavior/utilities/modifier/computeworldfrommodel/hkbcomputeworldfrommodelmodifier.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *hkbComputeWorldFromModelModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return hkbNode::cloneNode(arHkbBehaviorGraph);
}
