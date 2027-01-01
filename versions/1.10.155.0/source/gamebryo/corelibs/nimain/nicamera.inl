inline NiPoint3 NiCamera::GetWorldDirection() const {
    NiPoint3 kVector;
    m_kWorld.m_Rotate.GetCol(0, kVector);
    return kVector;
}

inline NiPoint3 NiCamera::GetWorldUpVector() const {
    NiPoint3 kVector;
    m_kWorld.m_Rotate.GetCol(1, kVector);
    return kVector;
}

inline NiPoint3 NiCamera::GetWorldRightVector() const {
    NiPoint3 kVector;
    m_kWorld.m_Rotate.GetCol(2, kVector);
    return kVector;
}
