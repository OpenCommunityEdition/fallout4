#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/modifier/bsdirectat/bsdirectatmodifier.h"

void BSDirectAtModifier::deactivate(const hkbContext &arHkbContext) {
    m_active = false;
    m_timeStep = 0.0f;
    m_currentPitchOffset = 0.0f;
    m_currentGain = 0.0f;
    m_firstModify = true;
    m_headingOffset = 0.0f;
    m_pitchOffset = 0.0f;
    m_currentHeadingOffset = 0.0f;
}

hkbNode *BSDirectAtModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new BSDirectAtModifier(*this);
}
