inline NiControllerSequence::InterpArrayItem::InterpArrayItem()
    : m_pkBlendInterp(nullptr), m_ucBlendIdx(NiBlendInterpolator::INVALID_INDEX), m_ucPriority(0xFF) {}

inline void NiControllerSequence::InterpArrayItem::ClearValues() {
    m_spInterpolator = nullptr;
    m_spInterpCtlr = nullptr;
    m_pkBlendInterp = nullptr;
    m_ucBlendIdx = NiBlendInterpolator::INVALID_INDEX;
    m_ucPriority = 0xFF;
}

inline bool NiControllerSequence::InterpArrayItem::AreValuesClear() {
    return m_spInterpolator == nullptr && m_spInterpCtlr == nullptr && m_pkBlendInterp == nullptr &&
           m_ucBlendIdx == NiBlendInterpolator::INVALID_INDEX && m_ucPriority == 0xFF;
}

inline NiControllerSequence::IDTag::IDTag(const BSFixedString &kAVObjectName, const BSFixedString &kPropertyType, const BSFixedString &kCtlrType,
                                          const BSFixedString &kCtlrID, const BSFixedString &kInterpolatorID) {
    ClearValues();
    m_kAVObjectName = kAVObjectName;
    m_kPropertyType = kPropertyType;
    m_kCtlrType = kCtlrType;
    m_kCtlrID = kCtlrID;
    m_kInterpolatorID = kInterpolatorID;
}

inline NiControllerSequence::IDTag::IDTag(const IDTag &kOther) {
    m_kAVObjectName = kOther.m_kAVObjectName;
    m_kPropertyType = kOther.m_kPropertyType;
    m_kCtlrType = kOther.m_kCtlrType;
    m_kCtlrID = kOther.m_kCtlrID;
    m_kInterpolatorID = kOther.m_kInterpolatorID;
}

inline NiControllerSequence::IDTag &NiControllerSequence::IDTag::operator=(const IDTag &kTag) {
    m_kAVObjectName = kTag.m_kAVObjectName;
    m_kPropertyType = kTag.m_kPropertyType;
    m_kCtlrType = kTag.m_kCtlrType;
    m_kCtlrID = kTag.m_kCtlrID;
    m_kInterpolatorID = kTag.m_kInterpolatorID;
    return *this;
}

inline const BSFixedString &NiControllerSequence::IDTag::GetAVObjectName() const {
    return m_kAVObjectName;
}

inline void NiControllerSequence::IDTag::SetAVObjectName(const BSFixedString &kAVObjectName) {
    m_kAVObjectName = kAVObjectName;
}

inline const BSFixedString &NiControllerSequence::IDTag::GetPropertyType() const {
    return m_kPropertyType;
}

inline void NiControllerSequence::IDTag::SetPropertyType(const BSFixedString &kPropertyType) {
    m_kPropertyType = kPropertyType;
}

inline const BSFixedString &NiControllerSequence::IDTag::GetCtlrType() const {
    return m_kCtlrType;
}

inline void NiControllerSequence::IDTag::SetCtlrType(const BSFixedString &kCtlrType) {
    m_kCtlrType = kCtlrType;
}

inline const BSFixedString &NiControllerSequence::IDTag::GetCtlrID() const {
    return m_kCtlrID;
}

inline void NiControllerSequence::IDTag::SetCtlrID(const BSFixedString &kCtlrID) {
    m_kCtlrID = kCtlrID;
}

inline const BSFixedString &NiControllerSequence::IDTag::GetInterpolatorID() const {
    return m_kInterpolatorID;
}

inline void NiControllerSequence::IDTag::SetInterpolatorID(const BSFixedString &kInterpolatorID) {
    m_kInterpolatorID = kInterpolatorID;
}

inline void NiControllerSequence::IDTag::ClearValues() {
    m_kAVObjectName = BSFixedString(nullptr);
    m_kPropertyType = BSFixedString(nullptr);
    m_kCtlrType = BSFixedString(nullptr);
    m_kCtlrID = BSFixedString(nullptr);
    m_kInterpolatorID = BSFixedString(nullptr);
}

inline bool NiControllerSequence::IDTag::AreValuesClear() {
    return m_kAVObjectName == nullptr && m_kPropertyType == nullptr && m_kCtlrType == nullptr &&
           m_kCtlrID == nullptr && m_kInterpolatorID == nullptr;
}

inline void NiControllerSequence::SetName(const BSFixedString &kName) {
    m_kName = kName;
}

inline NiTextKeyExtraData *NiControllerSequence::GetTextKeys() const {
    return m_spTextKeys;
}

inline void NiControllerSequence::SetTextKeys(NiTextKeyExtraData *pkKeys) {
    m_spTextKeys = pkKeys;
}

inline NiInterpolator *NiControllerSequence::GetInterpolatorAt(unsigned int uiIndex) const {
    return m_pkInterpArray[uiIndex].m_spInterpolator;
}

inline void NiControllerSequence::SetSequenceWeight(float fWeight) {
    m_fSeqWeight = fWeight;
    if (m_fSeqWeight < 0.0f)
        m_fSeqWeight = 0.0f;
}

inline bool NiControllerSequence::SetCycleType(NiTimeController::CycleType eCycleType) {
    if (eCycleType == NiTimeController::LOOP || eCycleType == NiTimeController::CLAMP) {
        m_eCycleType = eCycleType;
        return true;
    }
    return false;
}

inline float NiControllerSequence::TimeDivFreq(float fTime) const {
    return fTime / m_fFrequency;
}

inline float NiControllerSequence::GetLength() {
    return TimeDivFreq(m_fEndKeyTime - m_fBeginKeyTime);
}

inline void NiControllerSequence::ResetSequence() {
    m_fOffset = -FLT_MAX;
}

// A sequence can have only one owner at a time.
inline bool NiControllerSequence::SetOwner(NiControllerManager *pkOwner) {
    if (pkOwner && m_pkOwner)
        return false;
    m_pkOwner = pkOwner;
    return true;
}

inline void NiControllerSequence::SetAccumRootName(const BSFixedString &kAccumRootName) {
    m_kAccumRootName = kAccumRootName;
}
