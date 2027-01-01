inline NiTransformData *NiTransformInterpolator::GetTransformData() const {
    return m_spData;
}

inline void NiTransformInterpolator::SetTransformData(NiTransformData *pkData) {
    m_spData = pkData;
    m_usLastTransIdx = m_usLastRotIdx = m_usLastScaleIdx = 0;
}

inline unsigned int NiTransformInterpolator::GetNumPosKeys() const {
    return m_spData ? m_spData->GetNumPosKeys() : 0;
}

inline NiPosKey *NiTransformInterpolator::GetPosData(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
    if (m_spData)
        return m_spData->GetPosAnim(uiNumKeys, eType, ucSize);
    uiNumKeys = 0;
    eType = NiAnimationKey::NOINTERP;
    ucSize = 0;
    return nullptr;
}

// The value takes the place of the keys.
inline void NiTransformInterpolator::SetPoseTranslate(NiPoint3 kTranslate) {
    m_kTransformValue.SetTranslate(kTranslate);
    if (m_spData)
        m_spData->ReplacePosAnim(nullptr, 0, NiAnimationKey::NOINTERP);
}

inline unsigned int NiTransformInterpolator::GetNumRotKeys() const {
    return m_spData ? m_spData->GetNumRotKeys() : 0;
}

inline NiRotKey *NiTransformInterpolator::GetRotData(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
    if (m_spData)
        return m_spData->GetRotAnim(uiNumKeys, eType, ucSize);
    uiNumKeys = 0;
    eType = NiAnimationKey::NOINTERP;
    ucSize = 0;
    return nullptr;
}

// The value takes the place of the keys.
inline void NiTransformInterpolator::SetPoseRotate(NiQuaternion kRotate) {
    m_kTransformValue.SetRotate(kRotate);
    if (m_spData)
        m_spData->ReplaceRotAnim(nullptr, 0, NiAnimationKey::NOINTERP);
}

inline unsigned int NiTransformInterpolator::GetNumScaleKeys() const {
    return m_spData ? m_spData->GetNumScaleKeys() : 0;
}

inline NiFloatKey *NiTransformInterpolator::GetScaleData(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
    if (m_spData)
        return m_spData->GetScaleAnim(uiNumKeys, eType, ucSize);
    uiNumKeys = 0;
    eType = NiAnimationKey::NOINTERP;
    ucSize = 0;
    return nullptr;
}

// The value takes the place of the keys.
inline void NiTransformInterpolator::SetPoseScale(float fScale) {
    m_kTransformValue.SetScale(fScale);
    if (m_spData)
        m_spData->ReplaceScaleAnim(nullptr, 0, NiAnimationKey::NOINTERP);
}

inline void NiTransformInterpolator::SetPoseValue(NiQuatTransform kPoseValue) {
    if (kPoseValue.IsRotateValid())
        SetPoseRotate(kPoseValue.GetRotate());
    if (kPoseValue.IsScaleValid())
        SetPoseScale(kPoseValue.GetScale());
    if (kPoseValue.IsTranslateValid())
        SetPoseTranslate(kPoseValue.GetTranslate());
}
