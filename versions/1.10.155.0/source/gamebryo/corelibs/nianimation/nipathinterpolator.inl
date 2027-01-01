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

inline void NiPathInterpolator::SetPathData(NiPosData *pPathData) {
    m_spPathData = pPathData;
}

inline void NiPathInterpolator::SetPctData(NiFloatData *pPctData) {
    m_spPctData = pPctData;
}

inline NiPosKey *NiPathInterpolator::GetPathKeys(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
    NiPosKey *pkKeys = 0;

    if (m_spPathData) {
        pkKeys = m_spPathData->GetAnim(uiNumKeys, eType, ucSize);
    } else {
        uiNumKeys = 0;
        eType = NiAnimationKey::NOINTERP;
        ucSize = 0;
    }

    return pkKeys;
}

inline NiFloatKey *NiPathInterpolator::GetPctKeys(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
    NiFloatKey *pkKeys = 0;

    if (m_spPctData) {
        pkKeys = m_spPctData->GetAnim(uiNumKeys, eType, ucSize);
    } else {
        uiNumKeys = 0;
        eType = NiAnimationKey::NOINTERP;
        ucSize = 0;
    }

    return pkKeys;
}

inline void NiPathInterpolator::SetConstVelocity(bool bConstVelocity) {
    SetBit(bConstVelocity, CONST_VELOCITY_MASK);

    if (bConstVelocity && GetCVDataNeedsUpdate()) {
        m_fTotalLength = GetTotalPathLength();
        SetCVDataNeedsUpdate(false);
    }
}
