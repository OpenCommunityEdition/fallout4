inline void NiDefaultAVObjectPalette::SetScene(NiAVObject *pkScene) {
    m_pkScene = pkScene;
}

inline NiAVObject *NiDefaultAVObjectPalette::GetScene() {
    return m_pkScene;
}

inline NiDefaultAVObjectPalette::NiDefaultAVObjectPalette(NiAVObject *pkScene, unsigned int uiHashSize) : m_kHash(uiHashSize), m_pkScene(pkScene) {
    ResetAndFillFromScenegraph();
}

inline NiAVObject *NiDefaultAVObjectPalette::GetAVObject(const BSFixedString &arName) {
    NiAVObject *pkObj = 0;

    if (arName.QString()) {
        m_kHash.GetAt(arName, pkObj);
    }

    return pkObj;
}

inline void NiDefaultAVObjectPalette::SetAVObject(const BSFixedString &arName, NiAVObject *pkObj) {
    if (!pkObj) {
        m_kHash.RemoveAt(arName, pkObj);
    } else {
        m_kHash.SetAt(arName, pkObj);
    }
}
