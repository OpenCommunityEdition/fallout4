#pragma once

inline hknpFlippedShapeCastQueryCollector::hknpFlippedShapeCastQueryCollector(const hkVector4f &castDirectionWS, hknpCollisionQueryCollector *childCollector) : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector) {
    m_hints = childCollector->m_hints;
    m_earlyOutThreshold = childCollector->getEarlyOutThreshold();
}
