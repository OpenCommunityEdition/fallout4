inline NiPosData *NiPathController::GetPathData() {
    return m_spPathData;
}

inline NiFloatData *NiPathController::GetPctData() {
    return m_spPctData;
}

inline void NiPathController::SetAllowFlip(bool bAllowFlip) {
    SetBit(bAllowFlip, ALLOW_FLIP_MASK);
}

inline bool NiPathController::GetAllowFlip() const {
    return GetBit(ALLOW_FLIP_MASK);
}

inline void NiPathController::SetBank(bool bBank) {
    SetBit(bBank, BANK_MASK);
}

inline bool NiPathController::GetBank() const {
    return GetBit(BANK_MASK);
}

inline bool NiPathController::GetConstVelocity() const {
    return GetBit(CONST_VELOCITY_MASK);
}

inline void NiPathController::SetFollow(bool bFollow) {
    SetBit(bFollow, FOLLOW_MASK);
}

inline bool NiPathController::GetFollow() const {
    return GetBit(FOLLOW_MASK);
}

inline void NiPathController::SetFlip(bool bFlip) {
    SetBit(bFlip, FLIP_MASK);
}

inline bool NiPathController::GetFlip() const {
    return GetBit(FLIP_MASK);
}

inline void NiPathController::SetCurveTypeOpen(bool bOpen) {
    SetBit(bOpen, CURVE_TYPE_OPEN_MASK);
}

inline bool NiPathController::GetCurveTypeOpen() const {
    return GetBit(CURVE_TYPE_OPEN_MASK);
}

inline void NiPathController::SetCVDataNeedsUpdate(bool bUpdate) {
    SetBit(bUpdate, CVDATA_NEEDS_UPDATE_MASK);
}

inline bool NiPathController::GetCVDataNeedsUpdate() const {
    return GetBit(CVDATA_NEEDS_UPDATE_MASK);
}

inline void NiPathController::SetPathData(NiPosData *pPathData) {
    m_spPathData = pPathData;
}

inline void NiPathController::SetPctData(NiFloatData *pPctData) {
    m_spPctData = pPctData;
}

inline void NiPathController::SetConstVelocity(bool bConstVelocity) {
    SetBit(bConstVelocity, CONST_VELOCITY_MASK);

    if (bConstVelocity && GetCVDataNeedsUpdate()) {
        m_fTotalLength = GetTotalPathLength();
        SetCVDataNeedsUpdate(false);
    }
}

inline bool NiPathController::TargetIsRequiredType() const {
    return NiIsKindOf(NiAVObject, m_pkTarget);
}

inline void NiPathController::GetPathData(NiPosKey *&pkPathData, unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
    if (m_spPathData) {
        pkPathData = m_spPathData->GetAnim(uiNumKeys, eType, ucSize);
    } else {
        uiNumKeys = 0;
        eType = NiAnimationKey::NOINTERP;
        pkPathData = nullptr;
        ucSize = 0;
    }
}

inline void NiPathController::GetPctData(NiFloatKey *&pkPctData, unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
    if (m_spPctData) {
        pkPctData = m_spPctData->GetAnim(uiNumKeys, eType, ucSize);
    } else {
        uiNumKeys = 0;
        eType = NiAnimationKey::NOINTERP;
        pkPctData = nullptr;
        ucSize = 0;
    }
}
