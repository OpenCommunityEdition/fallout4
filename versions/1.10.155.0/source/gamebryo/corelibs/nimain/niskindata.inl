inline NiSkinData::NiSkinData() : m_pkBoneData(0), m_uiBones(0) {
    m_kRootParentToSkin.m_fScale = 1.0f;
    m_kRootParentToSkin.m_Rotate = NiMatrix3::IDENTITY;
    m_kRootParentToSkin.m_Translate = NiPoint3::ZERO;
}
