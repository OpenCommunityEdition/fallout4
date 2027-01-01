inline unsigned short NiGeometryData::GetVertexCount() const {
    return m_usVertices;
}

inline NiBound &NiGeometryData::GetBound() {
    return m_kBound;
}

inline unsigned int NiGeometryData::GetKeepFlags() const {
    return m_ucKeepFlags;
}

inline unsigned int NiGeometryData::GetCompressFlags() const {
    return m_ucCompressFlags;
}

inline void NiGeometryData::SetActiveVertexCount(unsigned short) {}

inline unsigned short NiGeometryData::GetActiveVertexCount() const {
    return m_usVertices;
}

inline NiAdditionalGeometryData *NiGeometryData::GetAdditionalGeometryData() const {
    return m_spAdditionalGeomData;
}

inline NiGeometryData::DataFlags NiGeometryData::GetNormalBinormalTangentMethod() const {
    return (DataFlags)(m_usDataFlags & NBT_METHOD_MASK);
}

inline void NiGeometryData::SetNormalBinormalTangentMethod(DataFlags eNBTMethod) {
    m_usDataFlags = (m_usDataFlags & ~NBT_METHOD_MASK) | (unsigned short)eNBTMethod;
}

inline unsigned short NiGeometryData::GetTextureSets() const {
    return m_usDataFlags & TEXTURE_SET_MASK;
}

inline void NiGeometryData::SetNumTextureSets(unsigned short usNumTextureSets) {
    m_usDataFlags = (m_usDataFlags & ~TEXTURE_SET_MASK) | (usNumTextureSets & TEXTURE_SET_MASK);
}
