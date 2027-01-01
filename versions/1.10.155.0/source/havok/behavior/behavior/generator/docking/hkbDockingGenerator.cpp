#include "havok/behavior/behavior/generator/docking/hkbdockinggenerator.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/types/hkbasetypes.h"

namespace { extern float HK_INTERVAL_UNINITALIZED; }

void hkbDockingGenerator::activate(const hkbContext &arHkbContext) {
    m_localTime = 0.0f;
    m_previousLocalTime = 0.0f;
    m_intervalStartLocalTime = HK_INTERVAL_UNINITALIZED;
    m_intervalEndLocalTime = HK_INTERVAL_UNINITALIZED;
}

void hkbDockingGenerator::update(const hkbContext &arHkbContext, float afValue) {
    if (m_blendType.val() == 0 && (HK_INTERVAL_UNINITALIZED == m_intervalStartLocalTime ||
        HK_INTERVAL_UNINITALIZED == m_intervalEndLocalTime))
        intializeDockingInterval(arHkbContext);
    m_previousLocalTime = m_localTime;
    m_localTime += afValue;
}

int hkbDockingGenerator::getMaxNumChildren(int aiValue) {
    return 1;
}

hkbNode *hkbDockingGenerator::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbDockingGenerator(*this);
}

bool hkbDockingGenerator::canRecycleOutput() const {
    return true;
}
