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

inline NiLookAtController::NiLookAtController() : m_uFlags(0), m_pkLookAt(0) {
    SetFlip(false);
    SetAxis(X);
    SetComputeScaledTime(false);
}

inline bool NiLookAtController::TargetIsRequiredType() const {
    return NiIsKindOf(NiAVObject, m_pkTarget);
}
