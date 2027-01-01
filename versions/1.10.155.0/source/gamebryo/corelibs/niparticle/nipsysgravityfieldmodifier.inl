inline void NiPSysGravityFieldModifier::SetDirection(const NiPoint3 &kDirection) {
    m_kDirection = kDirection;
    m_kUnitDirection = kDirection;
    m_kUnitDirection.Unitize();

    if (m_kUnitDirection == NiPoint3::ZERO) {
        m_kUnitDirection = -NiPoint3::UNIT_Y;
    }
}
