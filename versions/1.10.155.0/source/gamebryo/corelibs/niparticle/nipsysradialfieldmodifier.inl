inline void NiPSysRadialFieldModifier::SetRadialType(float fRadialType) {
    m_fRadialType = fRadialType;
    m_fRadialType = m_fRadialType < 0.0f ? 0.0f : m_fRadialType;
    m_fRadialType = m_fRadialType > 1.0f ? 1.0f : m_fRadialType;
}
