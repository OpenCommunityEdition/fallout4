#include "havok/behavior/behavior/modifier/getup/hkbgetupmodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

void hkbGetUpModifier::activate(const hkbContext &arHkbContext) {
    m_initNextModify = true;
    m_timeSinceBegin = 0.0f;
    m_timeStep = 0.0f;
}

void hkbGetUpModifier::update(const hkbContext &context, float deltaTime) {
    m_timeSinceBegin += deltaTime;
    m_timeStep += deltaTime;
}

hkbNode *hkbGetUpModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbGetUpModifier(*this);
}
