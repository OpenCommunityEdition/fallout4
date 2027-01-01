#include "havok/behavior/behavior/modifier/detectclosetoground/hkbdetectclosetogroundmodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

void hkbDetectCloseToGroundModifier::activate(const hkbContext &arHkbContext) {
    m_isCloseToGround = false;
}

hkbNode *hkbDetectCloseToGroundModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbDetectCloseToGroundModifier(*this);
}
