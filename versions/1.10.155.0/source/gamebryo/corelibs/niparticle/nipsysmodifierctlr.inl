inline void NiPSysModifierCtlr::GetModifierPointerFromName() {
    m_pkModifier = ((NiParticleSystem *)m_pkTarget)->GetModifierByName(m_kModifierName);
}
