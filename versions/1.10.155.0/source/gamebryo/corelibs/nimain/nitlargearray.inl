template <class T, class TAlloc>
inline NiTLargeArray<T, TAlloc>::NiTLargeArray(unsigned int uiMaxSize, unsigned int uiGrowBy) {
    m_uiMaxSize = uiMaxSize;
    m_uiGrowBy = uiGrowBy;
    m_uiSize = 0;
    m_uiESize = 0;
    if (m_uiMaxSize > 0)
        m_pBase = TAlloc::Allocate(m_uiMaxSize);
    else
        m_pBase = 0;
}

template <class T, class TAlloc>
inline NiTLargeArray<T, TAlloc>::~NiTLargeArray() {
    TAlloc::Deallocate(m_pBase);
}

template <class T, class TAlloc>
inline T *NiTLargeArray<T, TAlloc>::GetBase() {
    return m_pBase;
}

template <class T, class TAlloc>
inline unsigned int NiTLargeArray<T, TAlloc>::GetSize() const {
    return m_uiSize;
}

template <class T, class TAlloc>
inline unsigned int NiTLargeArray<T, TAlloc>::GetEffectiveSize() const {
    return m_uiESize;
}

template <class T, class TAlloc>
inline unsigned int NiTLargeArray<T, TAlloc>::GetAllocatedSize() const {
    return m_uiMaxSize;
}

template <class T, class TAlloc>
inline unsigned int NiTLargeArray<T, TAlloc>::GetGrowBy() const {
    return m_uiGrowBy;
}

template <class T, class TAlloc>
inline void NiTLargeArray<T, TAlloc>::SetSize(unsigned int uiMaxSize) {
    if (uiMaxSize == m_uiMaxSize)
        return;

    if (uiMaxSize < m_uiSize) {
        for (unsigned int ui = uiMaxSize; ui < m_uiSize; ui++) {
            if (m_pBase[ui] != T(0)) {
                m_pBase[ui] = T(0);
                m_uiESize--;
            }
        }
        m_uiSize = uiMaxSize;
    }

    T *pOldBase = m_pBase;
    m_uiMaxSize = uiMaxSize;
    if (m_uiMaxSize > 0) {
        m_pBase = TAlloc::Allocate(m_uiMaxSize);
        unsigned int ui;
        for (ui = 0; ui < m_uiSize; ui++)
            m_pBase[ui] = pOldBase[ui];
        for (ui = m_uiSize; ui < m_uiMaxSize; ui++)
            m_pBase[ui] = T(0);
    } else {
        m_pBase = 0;
    }
    TAlloc::Deallocate(pOldBase);
}

template <class T, class TAlloc>
inline void NiTLargeArray<T, TAlloc>::SetGrowBy(unsigned int uiGrowBy) {
    m_uiGrowBy = uiGrowBy;
}

template <class T, class TAlloc>
inline const T &NiTLargeArray<T, TAlloc>::GetAt(unsigned int uiIndex) const {
    return m_pBase[uiIndex];
}

template <class T, class TAlloc>
inline void NiTLargeArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T &element) {
    if (uiIndex >= m_uiSize) {
        m_uiSize = (uiIndex + 1);
        if (element != T(0))
            m_uiESize++;
    } else {
        if (element != T(0)) {
            if (m_pBase[uiIndex] == T(0))
                m_uiESize++;
        } else {
            if (m_pBase[uiIndex] != T(0))
                m_uiESize--;
        }
    }
    m_pBase[uiIndex] = element;
}

template <class T, class TAlloc>
inline unsigned int NiTLargeArray<T, TAlloc>::SetAtGrow(unsigned int uiIndex, const T &element) {
    if (uiIndex >= m_uiMaxSize)
        SetSize(uiIndex + m_uiGrowBy);
    SetAt(uiIndex, element);
    return uiIndex;
}

template <class T, class TAlloc>
inline unsigned int NiTLargeArray<T, TAlloc>::Add(const T &element) {
    return SetAtGrow(m_uiSize, element);
}

template <class T, class TAlloc>
inline unsigned int NiTLargeArray<T, TAlloc>::AddFirstEmpty(const T &element) {
    if (element == T(0))
        return UINT_MAX;

    for (unsigned int ui = 0; ui < m_uiSize; ui++) {
        if (m_pBase[ui] == T(0)) {
            m_pBase[ui] = element;
            m_uiESize++;
            return ui;
        }
    }
    return Add(element);
}

template <class T, class TAlloc>
inline T NiTLargeArray<T, TAlloc>::RemoveAt(unsigned int uiIndex) {
    if (uiIndex >= m_uiSize)
        return T(0);

    T element = m_pBase[uiIndex];
    m_pBase[uiIndex] = T(0);
    if (element != T(0))
        m_uiESize--;
    if (uiIndex == (m_uiSize - 1))
        m_uiSize--;
    return element;
}

template <class T, class TAlloc>
inline T NiTLargeArray<T, TAlloc>::RemoveAtAndFill(unsigned int uiIndex) {
    if (uiIndex >= m_uiSize)
        return T(0);

    T element = m_pBase[uiIndex];
    if (element != T(0))
        m_uiESize--;
    m_pBase[uiIndex] = m_pBase[m_uiSize - 1];
    m_pBase[m_uiSize - 1] = T(0);
    m_uiSize--;
    return element;
}

template <class T, class TAlloc>
inline T NiTLargeArray<T, TAlloc>::RemoveEnd() {
    if (m_uiSize == 0)
        return T(0);

    T element = m_pBase[--m_uiSize];
    m_pBase[m_uiSize] = T(0);
    if (element != T(0))
        m_uiESize--;
    return element;
}

template <class T, class TAlloc>
inline void NiTLargeArray<T, TAlloc>::RemoveAll() {
    for (unsigned int ui = 0; ui < m_uiSize; ui++)
        m_pBase[ui] = T(0);
    m_uiSize = 0;
    m_uiESize = 0;
}

template <class T, class TAlloc>
inline unsigned int NiTLargeArray<T, TAlloc>::Remove(const T &element) {
    if (element == T(0))
        return UINT_MAX;

    for (unsigned int ui = 0; ui < m_uiSize; ui++) {
        if (m_pBase[ui] == element) {
            m_pBase[ui] = T(0);
            m_uiESize--;
            if (ui == m_uiSize - 1)
                m_uiSize--;
            return ui;
        }
    }
    return UINT_MAX;
}

template <class T, class TAlloc>
inline void NiTLargeArray<T, TAlloc>::Compact() {
    if (m_uiESize == m_uiSize)
        return;

    if (m_uiESize > 0) {
        for (unsigned int ui = 0, uiCurrent = 0; ui < m_uiSize; ui++) {
            if (m_pBase[ui] != T(0)) {
                if (m_pBase[uiCurrent] != m_pBase[ui])
                    m_pBase[uiCurrent] = m_pBase[ui];
                uiCurrent++;
            }
        }
    }

    T *pOldBase = m_pBase;
    m_uiSize = m_uiESize;
    m_uiMaxSize = m_uiESize;
    if (m_uiMaxSize > 0) {
        m_pBase = TAlloc::Allocate(m_uiMaxSize);
        for (unsigned int ui = 0; ui < m_uiSize; ui++)
            m_pBase[ui] = pOldBase[ui];
    } else {
        m_pBase = 0;
    }
    TAlloc::Deallocate(pOldBase);
}

template <class T, class TAlloc>
inline void NiTLargeArray<T, TAlloc>::UpdateSize() {
    while (m_uiSize > 0) {
        if (m_pBase[m_uiSize - 1] != T(0))
            break;
        m_uiSize--;
    }
}

template <class T>
inline NiTLargeObjectArray<T>::NiTLargeObjectArray(unsigned int uiMaxSize, unsigned int uiGrowBy) : NiTLargeArray<T, NiTNewInterface<T> >(uiMaxSize, uiGrowBy) {}

template <class T>
inline NiTLargePrimitiveArray<T>::NiTLargePrimitiveArray(unsigned int uiMaxSize, unsigned int uiGrowBy) : NiTLargeArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy) {}
