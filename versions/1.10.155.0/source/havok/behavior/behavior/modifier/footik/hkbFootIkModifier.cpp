#include "havok/behavior/behavior/modifier/footik/hkbfootikmodifier.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *hkbFootIkModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbFootIkModifier(*this);
}
