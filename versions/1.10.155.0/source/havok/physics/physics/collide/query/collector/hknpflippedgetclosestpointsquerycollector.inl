#pragma once

inline hknpFlippedGetClosestPointsQueryCollector::hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector *childCollector) : m_childCollector(childCollector) {
    m_hints = childCollector->m_hints;
    m_earlyOutThreshold = childCollector->getEarlyOutThreshold();
}
