inline NiEulerRotKey::~NiEulerRotKey() {}

inline NiEulerRotKey::NiEulerRotKey() {
    memset(m_uiNumKeys, 0, sizeof(m_uiNumKeys));
    memset(m_apkKeys, 0, sizeof(m_apkKeys));
    memset(m_eType, 0, sizeof(m_eType));
    memset(m_uiLastIdx, 0, sizeof(m_uiLastIdx));
    memset(m_ucSizes, 0, sizeof(m_ucSizes));
}

inline void NiEulerRotKey::Initialize(NiFloatKey *pkX, unsigned int uiNumX, NiAnimationKey::KeyType eTypeX, NiFloatKey *pkY,
    unsigned int uiNumY, NiAnimationKey::KeyType eTypeY, NiFloatKey *pkZ, unsigned int uiNumZ, NiAnimationKey::KeyType eTypeZ) {
    CleanUp();

    m_apkKeys[0] = pkX;
    m_apkKeys[1] = pkY;
    m_apkKeys[2] = pkZ;
    m_uiNumKeys[0] = uiNumX;
    m_uiNumKeys[1] = uiNumY;
    m_uiNumKeys[2] = uiNumZ;
    m_eType[0] = eTypeX;
    m_eType[1] = eTypeY;
    m_eType[2] = eTypeZ;
    memset(m_uiLastIdx, 0, sizeof(m_uiLastIdx));

    for (unsigned int i = 0; i < 3; i++) {
        if (m_uiNumKeys[i] != 0) {
            m_ucSizes[i] = NiFloatKey::GetKeySize(m_eType[i]);
        } else {
            m_ucSizes[i] = 0;
        }
    }
}

inline void NiEulerRotKey::SetKeys(unsigned char ucIndex, NiFloatKey *pkKeys) {
    m_apkKeys[ucIndex] = pkKeys;
    m_uiLastIdx[ucIndex] = 0;
}

inline void NiEulerRotKey::SetNumKeys(unsigned char ucIndex, unsigned int uiKeys) {
    m_uiNumKeys[ucIndex] = uiKeys;
    m_uiLastIdx[ucIndex] = 0;
}

inline void NiEulerRotKey::SetType(unsigned char ucIndex, NiAnimationKey::KeyType eType) {
    m_eType[ucIndex] = eType;
    m_uiLastIdx[ucIndex] = 0;
    m_ucSizes[ucIndex] = NiFloatKey::GetKeySize(eType);
}

inline NiFloatKey *NiEulerRotKey::GetKeys(unsigned char ucIndex) const {
    return m_apkKeys[ucIndex];
}

inline unsigned char NiEulerRotKey::GetKeySize(unsigned char ucIndex) const {
    return m_ucSizes[ucIndex];
}

inline unsigned int NiEulerRotKey::GetNumKeys(unsigned char ucIndex) const {
    return m_uiNumKeys[ucIndex];
}

inline NiAnimationKey::KeyType NiEulerRotKey::GetType(unsigned char ucIndex) const {
    return m_eType[ucIndex];
}
