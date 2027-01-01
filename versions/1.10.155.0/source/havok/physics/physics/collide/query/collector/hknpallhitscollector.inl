#pragma once

inline hknpAllHitsCollector::hknpAllHitsCollector() {
}

inline void hknpAllHitsCollector::reset() {
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    m_hits.clear();
}
