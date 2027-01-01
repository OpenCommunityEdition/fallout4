#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/ik/footplacement/hkafootplacementiksolver.h"

bool hkaFootPlacementIkSolver::castRay(const hkaFootPlacementIkSolver::Input &arInput, const hkVector4f &arVector4f,
                                       const hkVector4f &arVector4f2, float &arValue, hkVector4f &arVector4f3) const {
    if (arInput.m_useCollisionFilterInfo)
        return arInput.m_raycastInterface->castRay(arVector4f, arVector4f2, arInput.m_collisionFilterInfo, arValue, arVector4f3);
    return arInput.m_raycastInterface->castRay(arVector4f, arVector4f2, arValue, arVector4f3);
}

hkaFootPlacementIkSolver::hkaFootPlacementIkSolver(const hkaFootPlacementIkSolver::Setup &setup) : m_setup(setup),
    m_currentWeight(0.0f), m_previousGroundHeightWS(0.0f), m_previousGroundNormalWS(setup.m_worldUpDirectionWS),
    m_previousVerticalDisplacement(0.0f), m_isFootLocked(false), m_lockedFootPositionInWS(hkVector4f::getZero()),
    m_footLockUnlockFactor(0.0f), m_firstTime(true), m_footUnlockingOffset(hkVector4f::getZero()) {
}
