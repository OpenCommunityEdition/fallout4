inline NiPSysCollider *NiPSysCollider::GetNext() const {
    return m_spNext;
}

inline void NiPSysCollider::SetNext(NiPSysCollider *pkNext) {
    m_spNext = pkNext;
}
