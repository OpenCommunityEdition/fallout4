inline NiFloatInterpolator *NiPSysEmitterCtlr::GetBirthRateInterpolator() const {
    NiFloatInterpolator *pkInterpolator = NiDynamicCast(NiFloatInterpolator, m_spInterpolator);

    if (pkInterpolator) {
        return pkInterpolator;
    }

    NiBlendFloatInterpolator *pkBlend = NiDynamicCast(NiBlendFloatInterpolator, m_spInterpolator);

    if (pkBlend) {
        unsigned char ucIndex = pkBlend->GetHighestWeightedIndex();

        if (ucIndex != NiBlendInterpolator::INVALID_INDEX) {
            return (NiFloatInterpolator *)pkBlend->GetInterpolator(ucIndex);
        }
    }

    return 0;
}

inline NiBoolInterpolator *NiPSysEmitterCtlr::GetEmitterActiveInterpolator() const {
    NiBoolInterpolator *pkInterpolator = m_spEmitterActiveInterpolator->IsNiBoolInterpolator();

    if (pkInterpolator) {
        return pkInterpolator;
    }

    NiBlendBoolInterpolator *pkBlend = NiDynamicCast(NiBlendBoolInterpolator, m_spEmitterActiveInterpolator);

    if (pkBlend) {
        unsigned char ucIndex = pkBlend->GetHighestWeightedIndex();

        if (ucIndex != NiBlendInterpolator::INVALID_INDEX) {
            return (NiBoolInterpolator *)pkBlend->GetInterpolator(ucIndex);
        }
    }

    return 0;
}
