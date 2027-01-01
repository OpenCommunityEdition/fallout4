#include "havok/behavior/behavior/modifier/lookat/hkblookatmodifier.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *hkbLookAtModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbLookAtModifier(*this);
}
