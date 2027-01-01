inline bool NiLookAtInterpolator::GetFlip() const {
    return GetBit(FLIP_MASK);
}

inline void NiLookAtInterpolator::SetFlip(bool bFlip) {
    SetBit(bFlip, FLIP_MASK);
}

inline NiLookAtInterpolator::Axis NiLookAtInterpolator::GetAxis() const {
    return (Axis)GetField(AXIS_MASK, AXIS_POS);
}

inline void NiLookAtInterpolator::SetAxis(Axis eAxis) {
    SetField((unsigned short)eAxis, AXIS_MASK, AXIS_POS);
}

inline void NiLookAtInterpolator::SetLookAt(NiAVObject *pkLookAt) {
    m_pkLookAt = pkLookAt;
    SetLookAtName(BSFixedString::QEmptyString());
}

inline void NiLookAtInterpolator::SetTranslateInterpolator(NiInterpolator *pkInterp) {
    if (pkInterp) {
        m_aspInterpolators[0] = pkInterp;
    } else {
        m_aspInterpolators[0] = 0;
    }
}

inline void NiLookAtInterpolator::SetRollInterpolator(NiInterpolator *pkInterp) {
    if (pkInterp) {
        m_aspInterpolators[1] = pkInterp;
    } else {
        m_aspInterpolators[1] = 0;
    }
}

inline void NiLookAtInterpolator::SetScaleInterpolator(NiInterpolator *pkInterp) {
    if (pkInterp) {
        m_aspInterpolators[2] = pkInterp;
    } else {
        m_aspInterpolators[2] = 0;
    }
}
