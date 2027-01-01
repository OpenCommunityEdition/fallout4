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
