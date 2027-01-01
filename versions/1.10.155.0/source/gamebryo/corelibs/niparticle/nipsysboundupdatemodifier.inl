inline void NiPSysBoundUpdateModifier::SetUpdateSkip(short sUpdateSkip) {
    m_sUpdateSkip = sUpdateSkip;
    NiDelete[] m_pkSkipBounds;

    short sCount = sUpdateSkip > 1 ? sUpdateSkip : 1;
    m_pkSkipBounds = NiNew NiBound[sCount];

    for (short s = 0; s < sCount; s++) {
        m_pkSkipBounds[s].SetCenterAndRadius(NiPoint3::ZERO, 0.0f);
    }
}
