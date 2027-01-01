inline void NiPathInterpolator::SetAllowFlip(bool bAllowFlip) {
    SetBit(bAllowFlip, ALLOW_FLIP_MASK);
}

inline bool NiPathInterpolator::GetAllowFlip() const {
    return GetBit(ALLOW_FLIP_MASK);
}

inline void NiPathInterpolator::SetBank(bool bBank) {
    SetBit(bBank, BANK_MASK);
}

inline bool NiPathInterpolator::GetBank() const {
    return GetBit(BANK_MASK);
}

inline bool NiPathInterpolator::GetConstVelocity() const {
    return GetBit(CONST_VELOCITY_MASK);
}

inline void NiPathInterpolator::SetFollow(bool bFollow) {
    SetBit(bFollow, FOLLOW_MASK);
}

inline bool NiPathInterpolator::GetFollow() const {
    return GetBit(FOLLOW_MASK);
}

inline void NiPathInterpolator::SetFlip(bool bFlip) {
    SetBit(bFlip, FLIP_MASK);
}

inline bool NiPathInterpolator::GetFlip() const {
    return GetBit(FLIP_MASK);
}

inline void NiPathInterpolator::SetCurveTypeOpen(bool bOpen) {
    SetBit(bOpen, CURVE_TYPE_OPEN_MASK);
}

inline bool NiPathInterpolator::GetCurveTypeOpen() const {
    return GetBit(CURVE_TYPE_OPEN_MASK);
}

inline void NiPathInterpolator::SetCVDataNeedsUpdate(bool bUpdate) {
    SetBit(bUpdate, CVDATA_NEEDS_UPDATE_MASK);
}

inline bool NiPathInterpolator::GetCVDataNeedsUpdate() const {
    return GetBit(CVDATA_NEEDS_UPDATE_MASK);
}
