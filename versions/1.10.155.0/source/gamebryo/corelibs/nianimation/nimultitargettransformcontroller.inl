inline NiBlendTransformInterpolator *NiMultiTargetTransformController::GetBlendInterpolator(unsigned short usIndex) {
    return &m_pkBlendInterps[usIndex];
}

inline void NiMultiTargetTransformController::SetInterpolatorTarget(unsigned short usIndex, NiAVObject *pkTarget) {
    m_ppkTargets[usIndex] = pkTarget;

    if (pkTarget) {
        pkTarget->SetSelectiveUpdateTransformsOverride(true);
    }
}

inline unsigned short NiMultiTargetTransformController::GetInterpolatorTargetIndex(const NiAVObject *pkObj) const {
    for (unsigned short us = 0; us < m_usNumInterps; us++) {
        if (m_ppkTargets[us] == pkObj) {
            return us;
        }
    }

    return INVALID_INDEX;
}

inline unsigned short NiMultiTargetTransformController::AddInterpolatorTarget(NiAVObject *pkTarget) {
    for (unsigned short us = 0; us < m_usNumInterps; us++) {
        if (!m_ppkTargets[us]) {
            SetInterpolatorTarget(us, pkTarget);
            return us;
        }
    }

    return INVALID_INDEX;
}
