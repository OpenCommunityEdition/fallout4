#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"

float hkbGeneratorSyncInfo::computeLocalTimeFromActiveInterval() const {
    return m_activeInterval.m_syncPoints[1].m_time - ((m_activeInterval.m_syncPoints[1].m_time - m_activeInterval.m_syncPoints[0].m_time) * m_activeInterval.m_fraction + m_activeInterval.m_syncPoints[0].m_time);
}
