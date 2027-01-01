#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"

hkbGeneratorSyncInfo::ActiveInterval::ActiveInterval() : m_fraction(-1.0f) {
    m_syncPoints[0].m_id = -1;
    m_syncPoints[0].m_time = 0.0f;
    m_syncPoints[1].m_time = 0.0f;
    m_syncPoints[1].m_id = -1;
}

void hkbGeneratorSyncInfo::mirrorSyncInfo(const hkbContext &arHkbContext) {
    hkbBehaviorGraph *pHkbBehaviorGraph = !arHkbContext.m_rootBehavior ? arHkbContext.m_character->getBehavior() :
        arHkbContext.m_rootBehavior;
    for (int i = 0; i < m_numSyncPoints; ++i)
        m_syncPoints[i].m_id = pHkbBehaviorGraph->getMirroredExternalEventId(m_syncPoints[i].m_id);
    m_isMirrored = true;
}

bool hkbGeneratorSyncInfo::computeActiveIntervalFromCommonPoints(int *apValue, int aiValue) {
    findPreviousSyncPoint(m_localTime, apValue, aiValue, *m_activeInterval.m_syncPoints);
    findNextSyncPoint(m_activeInterval.m_syncPoints[0].m_time, apValue, aiValue, m_activeInterval.m_syncPoints[1]);
    m_activeInterval.m_fraction = computeActiveIntervalFraction(m_localTime, m_activeInterval.m_syncPoints[1].m_time,
        m_activeInterval.m_syncPoints[0].m_time);
    return true;
}

bool hkbGeneratorSyncInfo::computeActiveIntervalFromOther(const hkbGeneratorSyncInfo &other, bool syncLocalTime) {
    if (other.m_activeInterval.m_syncPoints[1].m_id == -2) {
        m_activeInterval.m_syncPoints[1].m_id = -2;
        m_activeInterval.m_syncPoints[1].m_time = m_duration;
    } else {
        findNextSyncPoint(syncLocalTime ? 0.0f : m_localTime, &other.m_activeInterval.m_syncPoints[1].m_id, 1,
            m_activeInterval.m_syncPoints[1]);
    }
    if (other.m_activeInterval.m_syncPoints[0].m_id == -2) {
        m_activeInterval.m_syncPoints[0].m_time = 0.0f;
        m_activeInterval.m_syncPoints[0].m_id = -2;
    } else {
        findPreviousSyncPoint(syncLocalTime ? m_activeInterval.m_syncPoints[1].m_time : m_localTime,
            &other.m_activeInterval.m_syncPoints[0].m_id, 1, m_activeInterval.m_syncPoints[0]);
    }
    bool bResult = m_localTime < m_activeInterval.m_syncPoints[0].m_time && !syncLocalTime;
    if (bResult) {
        findNextSyncPoint(m_localTime, &other.m_activeInterval.m_syncPoints[0].m_id, 1, m_activeInterval.m_syncPoints[0]);
        findNextSyncPoint(m_activeInterval.m_syncPoints[0].m_time, &other.m_activeInterval.m_syncPoints[1].m_id, 1,
            m_activeInterval.m_syncPoints[1]);
    } else if (syncLocalTime)
        computeLocalTimeFromOther(other);
    m_activeInterval.m_fraction = computeActiveIntervalFraction(m_localTime, m_activeInterval.m_syncPoints[1].m_time,
        m_activeInterval.m_syncPoints[0].m_time);
    bool valid = true;
    if (!m_isCyclic && !other.m_isCyclic) {
        valid = true;
    } else if (!m_isCyclic && m_activeInterval.m_syncPoints[1].m_id == -2)
        valid = false;
    return valid;
}

float hkbGeneratorSyncInfo::computeLocalTimeFromActiveInterval() const {
    return m_activeInterval.m_syncPoints[1].m_time - ((m_activeInterval.m_syncPoints[1].m_time - m_activeInterval.m_syncPoints[0].m_time) * m_activeInterval.m_fraction + m_activeInterval.m_syncPoints[0].m_time);
}

float hkbGeneratorSyncInfo::computeActiveIntervalFraction(float afValue, float afValue2, float afValue3) const {
    if (afValue2 - afValue3 > 0.0f)
        return (afValue - afValue3) / (afValue2 - afValue3);
    return 0.0f;
}

hkbGeneratorSyncInfo::hkbGeneratorSyncInfo(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : m_activeInterval(aFinishLoadedObjectFlag) {}

hkbReferencedGeneratorSyncInfo::hkbReferencedGeneratorSyncInfo(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) :
                                                               hkReferencedObject(aFinishLoadedObjectFlag),
                                                               m_syncInfo(aFinishLoadedObjectFlag) {}
