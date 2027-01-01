inline void NiBlendInterpolator::SetComputeNormalizedWeights(bool bComputeNormalizedWeights) {
    SetBit(bComputeNormalizedWeights, COMPUTE_NORMALIZED_WEIGHTS_MASK);
}

inline bool NiBlendInterpolator::GetOnlyUseHighestWeight() const {
    return GetBit(ONLY_USE_HIGHEST_WEIGHT_MASK);
}

inline bool NiBlendInterpolator::GetManagerControlled() const {
    return GetBit(MANAGER_CONTROLLED_MASK);
}

inline void NiBlendInterpolator::SetManagerControlled(bool bManagerControlled) {
    SetBit(bManagerControlled, MANAGER_CONTROLLED_MASK);
}

inline bool NiBlendInterpolator::GetComputeNormalizedWeights() const {
    return GetBit(COMPUTE_NORMALIZED_WEIGHTS_MASK);
}

inline NiBlendInterpolator::InterpArrayItem::InterpArrayItem() :
    m_fWeight(0.0f),
    m_fNormalizedWeight(0.0f),
    m_cPriority(0),
    m_fEaseSpinner(0.0f),
    m_fUpdateTime(-FLT_MAX) {}

inline NiInterpolator *NiBlendInterpolator::GetInterpolator(unsigned char ucIndex) const {
    if (m_ucInterpCount == 1 && ucIndex == m_ucSingleIdx) {
        return m_pkSingleInterpolator;
    }

    return m_pkInterpArray[ucIndex].m_spInterpolator;
}

inline void NiBlendInterpolator::SetEaseSpinner(float fEaseSpinner, float fWeight, float fTime, unsigned char ucIndex) {
    if (m_ucInterpCount == 1 && ucIndex == m_ucSingleIdx) {
        m_fSingleTime = fTime;
        return;
    }

    m_pkInterpArray[ucIndex].m_fUpdateTime = fTime;
    m_pkInterpArray[ucIndex].m_fWeight = fWeight;
    m_pkInterpArray[ucIndex].m_fEaseSpinner = fEaseSpinner;

    ClearWeightSums();
    SetComputeNormalizedWeights(true);
}

inline float NiBlendInterpolator::GetTime(unsigned char ucIndex) const {
    if (m_ucInterpCount == 1 && ucIndex == m_ucSingleIdx) {
        return m_fSingleTime;
    }

    return m_pkInterpArray[ucIndex].m_fUpdateTime;
}

inline void NiBlendInterpolator::ClearWeightSums() {
    m_fHighSumOfWeights = -FLT_MAX;
    m_fNextHighSumOfWeights = -FLT_MAX;
    m_fHighEaseSpinner = -FLT_MAX;
}

inline bool NiBlendInterpolator::GetSingleUpdateTime(float &fTime) {
    if (GetManagerControlled()) {
        fTime = m_fSingleTime;
    }

    if (fTime == INVALID_TIME) {
        return false;
    }

    return true;
}

inline bool NiBlendInterpolator::GetUpdateTimeForItem(float &fTime, InterpArrayItem &kItem) {
    if (kItem.m_spInterpolator && kItem.m_fNormalizedWeight != 0.0f) {
        if (GetManagerControlled()) {
            fTime = kItem.m_fUpdateTime;
        }

        if (fTime != INVALID_TIME) {
            return true;
        }
    }

    return false;
}
