#pragma once

inline hknpCharacterSurfaceInfo::hknpCharacterSurfaceInfo() :
    m_isSurfaceDynamic(false),
    m_supportedState(SUPPORTED),
    m_surfaceDistanceExcess(0.0f) {
    m_surfaceNormal.set(0.0f, 0.0f, 1.0f, 0.0f);
    m_surfaceVelocity.setZero();
}

inline hkBool hknpCharacterSurfaceInfo::isValid() const {
    if (m_supportedState != UNSUPPORTED) {
        return m_surfaceNormal.isOk<3>() && m_surfaceNormal.isNormalized<3>() && m_surfaceVelocity.isOk<3>() &&
               hkMath::isFinite(m_surfaceDistanceExcess);
    }
    return true;
}
