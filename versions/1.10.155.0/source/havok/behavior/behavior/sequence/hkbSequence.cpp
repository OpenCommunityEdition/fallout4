#include "havok/behavior/behavior/sequence/hkbsequence.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbNode *hkbSequence::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbSequence(*this);
}
