inline void NiPSysAirFieldModifier::SetDirection(const NiPoint3 &kDirection) {
    m_kDirection = kDirection;
    m_kUnitDirection = kDirection;
    m_kUnitDirection.Unitize();

    if (m_kUnitDirection == NiPoint3::ZERO) {
        m_kUnitDirection = NiPoint3::UNIT_X;
    }
}

inline void NiPSysAirFieldModifier::SetAirFriction(float fAirFriction) {
    if (fAirFriction < 0.0f) {
        m_fAirFriction = 0.0f;
    } else if (fAirFriction > 1.0f) {
        m_fAirFriction = 1.0f;
    } else {
        m_fAirFriction = fAirFriction;
    }
}

inline void NiPSysAirFieldModifier::SetInheritVelocity(float fInherit) {
    if (fInherit < 0.0f) {
        m_fInheritVelocity = 0.0f;
    } else if (fInherit > 1.0f) {
        m_fInheritVelocity = 1.0f;
    } else {
        m_fInheritVelocity = fInherit;
    }
}

inline void NiPSysAirFieldModifier::SetSpread(float fSpread) {
    if (fSpread < 0.0f) {
        m_fSpread = 0.0f;
    } else if (fSpread > 1.0f) {
        m_fSpread = 1.0f;
    } else {
        m_fSpread = fSpread;
    }
}
