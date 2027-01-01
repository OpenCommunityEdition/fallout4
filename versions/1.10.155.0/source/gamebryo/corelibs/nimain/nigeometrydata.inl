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
