#pragma once
#include "havok/physics/physics/dynamics/motion/hknpmotionproperties.h"

inline void hknpDeactivationState::resetCounters(int random) {
    m_frameCounter = static_cast<unsigned char>(random & 3);
    if (isDeactivationEnabled()) {
        m_numDeactivationChecks = 0;
    }
}

inline unsigned int hknpDeactivationState::isOkToDeactivateAsMask(const hknpMotionProperties &motionProperties) const {
    return (motionProperties.m_numDeactivationFrequencyPasses * 4 - m_numDeactivationChecks) >> 31;
}
