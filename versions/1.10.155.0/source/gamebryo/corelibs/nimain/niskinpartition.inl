inline unsigned int NiSkinPartition::GetPartitionCount() const {
    return m_uiPartitions;
}

inline NiSkinPartition::Partition *NiSkinPartition::GetPartitions() {
    return m_pkPartitions;
}

inline const NiSkinPartition::Partition *NiSkinPartition::GetPartitions() const {
    return m_pkPartitions;
}
