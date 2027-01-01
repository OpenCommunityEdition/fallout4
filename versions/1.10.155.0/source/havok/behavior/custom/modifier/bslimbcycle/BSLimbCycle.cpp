#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/modifier/bslimbcycle/bslimbcycle.h"

hkbNode *BSLimbCycleModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSLimbCycleModifier(*this);
}
