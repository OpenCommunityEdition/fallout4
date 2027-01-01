#include "havok/behavior/behavior/modifier/sensehandle/hkbsensehandlemodifier.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *hkbSenseHandleModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbSenseHandleModifier(*this);
}
