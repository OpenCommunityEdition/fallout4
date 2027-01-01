inline NiRefObject::NiRefObject() : m_uiRefCount(0) {
    _InterlockedIncrement((volatile long *)&ms_uiObjects);
}

inline NiRefObject::~NiRefObject() {
    _InterlockedDecrement((volatile long *)&ms_uiObjects);
}

inline unsigned int NiRefObject::IncRefCount() {
    return _InterlockedIncrement((volatile long *)&m_uiRefCount);
}

inline unsigned int NiRefObject::DecRefCount() {
    unsigned int uiRefCount = _InterlockedDecrement((volatile long *)&m_uiRefCount);
    if (uiRefCount == 0)
        DeleteThis();
    return uiRefCount;
}

inline unsigned int NiRefObject::GetRefCount() const {
    return m_uiRefCount;
}

inline unsigned int NiRefObject::GetTotalObjectCount() {
    return ms_uiObjects;
}
