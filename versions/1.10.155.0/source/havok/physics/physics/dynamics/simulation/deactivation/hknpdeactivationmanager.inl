#pragma once
#include "havok/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"

inline void hknpDeactivatedIsland::setIslandId(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> id) {
    m_islandId = id;
    m_headConnectedIslandId = id;
}

inline hknpDeactivationState *hknpDeactivationManager::getAllDeactivationStates() {
    return m_deactivationStates.begin();
}

inline void hknpDeactivationManager::resetDeactivationFrameCounter(hknpMotionId motionId) {
    hknpDeactivationState &state = m_deactivationStates[motionId.value()];
    if (state.isDeactivationEnabled()) {
        state.m_numDeactivationChecks = 0;
    }
}

inline void hknpDeactivationManager::clearIslandsMarkedForDeactivation() {
    m_islandsMarkedForActivation.clear();
}
