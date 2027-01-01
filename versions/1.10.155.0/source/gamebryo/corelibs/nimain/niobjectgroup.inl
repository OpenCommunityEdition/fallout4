inline void *NiObjectGroup::Allocate(unsigned int uiBytes) {
    void *pvMemory = m_pvFree;
    m_pvFree = (char *)m_pvFree + uiBytes;
    m_uiRefCount++;
    return pvMemory;
}

inline void NiObjectGroup::DecRefCount() {
    m_uiRefCount--;

    if (m_uiRefCount == 0) {
        delete this;
    }
}
