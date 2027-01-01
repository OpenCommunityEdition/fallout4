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
