inline void NiLookAtController::SetAxis(Axis eAxis) {
    SetField((unsigned short)eAxis, AXIS_MASK, AXIS_POS);
}

inline NiLookAtController::Axis NiLookAtController::GetAxis() const {
    return (Axis)GetField(AXIS_MASK, AXIS_POS);
}

inline void NiLookAtController::SetFlip(bool bFlip) {
    SetBit(bFlip, FLIP_MASK);
}

inline bool NiLookAtController::GetFlip() const {
    return GetBit(FLIP_MASK);
}
