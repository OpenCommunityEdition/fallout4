inline NiFrustumPlanes::NiFrustumPlanes() : m_uiActivePlanes(0x3F), m_uiBasePlaneStates(0x3F) {}

inline void NiFrustumPlanes::SetPlane(unsigned int ePlane, const NiPlane &kPlane) {
    m_akCullingPlanes[ePlane] = kPlane;
}

inline bool NiFrustumPlanes::IsPlaneActive(unsigned int ePlane) const {
    return (m_uiActivePlanes & (1 << ePlane)) ? true : false;
}

inline bool NiFrustumPlanes::IsAnyPlaneActive() const {
    return m_uiActivePlanes ? true : false;
}

inline void NiFrustumPlanes::CopyToViewOffset(NiFrustumPlanes &aTarget, const NiPoint3 &aOffset) const {
    aTarget = *this;

    if (m_uiActivePlanes & 1) {
        aTarget.m_akCullingPlanes[0].m_fConstant = m_akCullingPlanes[0].m_fConstant - m_akCullingPlanes[0].m_kNormal * aOffset;
    }

    if (m_uiActivePlanes & 2) {
        aTarget.m_akCullingPlanes[1].m_fConstant = m_akCullingPlanes[1].m_fConstant - m_akCullingPlanes[1].m_kNormal * aOffset;
    }

    for (unsigned int i = 2; i < 6; i++) {
        aTarget.m_akCullingPlanes[i].m_fConstant = 0.0f;
    }
}
