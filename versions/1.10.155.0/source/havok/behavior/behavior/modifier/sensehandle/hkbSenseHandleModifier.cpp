#include "havok/behavior/behavior/modifier/sensehandle/hkbsensehandlemodifier.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbNode *hkbSenseHandleModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbSenseHandleModifier(*this);
}

void hkbSenseHandleModifier::computeMinAndMaxDistance(float &minDistance, float &maxDistance) const {
    maxDistance = m_maxDistance;
    minDistance = m_minDistance;
    int numRanges = m_ranges.getSize();
    for (int i = 0; i < numRanges; ++i) {
        if (m_ranges[i].m_maxDistance > maxDistance)
            maxDistance = m_ranges[i].m_maxDistance;
        if (m_ranges[i].m_minDistance < minDistance)
            minDistance = m_ranges[i].m_minDistance;
    }
}
