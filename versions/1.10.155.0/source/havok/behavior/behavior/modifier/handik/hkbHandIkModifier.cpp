#include "havok/behavior/behavior/modifier/handik/hkbhandikmodifier.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *hkbHandIkModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbHandIkModifier(*this);
}
