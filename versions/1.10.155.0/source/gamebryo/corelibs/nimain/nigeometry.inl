inline NiGeometryData *NiGeometry::GetModelData() const {
    return m_spModelData;
}

inline NiSkinInstance *NiGeometry::GetSkinInstance() const {
    return m_spSkinInstance;
}

inline unsigned short NiGeometry::GetVertexCount() const {
    return m_spModelData->GetVertexCount();
}

inline NiGeometryData::DataFlags NiGeometry::GetNormalBinormalTangentMethod() const {
    return m_spModelData->GetNormalBinormalTangentMethod();
}

inline NiAdditionalGeometryData *NiGeometry::GetAdditionalGeometryData() const {
    return m_spModelData ? m_spModelData->GetAdditionalGeometryData() : nullptr;
}
