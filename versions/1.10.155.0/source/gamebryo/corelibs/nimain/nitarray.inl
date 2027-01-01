template <class T, class TAlloc>
inline NiTArray<T, TAlloc>::NiTArray(unsigned int uiMaxSize, unsigned int uiGrowBy) {
    m_usMaxSize = (unsigned short)uiMaxSize;
    m_usGrowBy = (unsigned short)uiGrowBy;
    m_usSize = 0;
    m_usESize = 0;
    if (m_usMaxSize > 0)
        m_pBase = TAlloc::Allocate(m_usMaxSize);
    else
        m_pBase = 0;
}

template <class T, class TAlloc>
inline NiTArray<T, TAlloc>::~NiTArray() {
    TAlloc::Deallocate(m_pBase);
}

template <class T, class TAlloc>
inline unsigned int NiTArray<T, TAlloc>::GetSize() const {
    return m_usSize;
}

template <class T, class TAlloc>
inline unsigned int NiTArray<T, TAlloc>::GetEffectiveSize() const {
    return m_usESize;
}

template <class T, class TAlloc>
inline unsigned int NiTArray<T, TAlloc>::GetAllocatedSize() const {
    return m_usMaxSize;
}

template <class T, class TAlloc>
inline unsigned int NiTArray<T, TAlloc>::GetGrowBy() const {
    return m_usGrowBy;
}

template <class T, class TAlloc>
inline void NiTArray<T, TAlloc>::SetSize(unsigned int uiMaxSize) {
    unsigned short usMaxSize = (unsigned short)uiMaxSize;
    if (usMaxSize == m_usMaxSize)
        return;

    if (usMaxSize < m_usSize) {
        for (unsigned short us = usMaxSize; us < m_usSize; us++) {
            if (m_pBase[us] != T(0)) {
                m_pBase[us] = T(0);
                m_usESize--;
            }
        }
        m_usSize = usMaxSize;
    }

    T *pOldBase = m_pBase;
    m_usMaxSize = usMaxSize;
    if (m_usMaxSize > 0) {
        m_pBase = TAlloc::Allocate(m_usMaxSize);
        unsigned short us;
        for (us = 0; us < m_usSize; us++)
            m_pBase[us] = pOldBase[us];
        for (us = m_usSize; us < m_usMaxSize; us++)
            m_pBase[us] = T(0);
    } else {
        m_pBase = 0;
    }
    TAlloc::Deallocate(pOldBase);
}

template <class T, class TAlloc>
inline void NiTArray<T, TAlloc>::SetGrowBy(unsigned int uiGrowBy) {
    m_usGrowBy = (unsigned short)uiGrowBy;
}

template <class T, class TAlloc>
inline T *NiTArray<T, TAlloc>::GetBase() {
    return m_pBase;
}

template <class T, class TAlloc>
inline const T &NiTArray<T, TAlloc>::GetAt(unsigned int uiIndex) const {
    return m_pBase[uiIndex];
}

template <class T, class TAlloc>
inline void NiTArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T &element) {
    static const T tcmp = T(0);
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != tcmp)
            m_usESize++;
    } else {
        if (element != tcmp) {
            if (m_pBase[uiIndex] == tcmp)
                m_usESize++;
        } else {
            if (m_pBase[uiIndex] != tcmp)
                m_usESize--;
        }
    }
    m_pBase[uiIndex] = element;
}

template <class T, class TAlloc>
inline unsigned int NiTArray<T, TAlloc>::SetAtGrow(unsigned int uiIndex, const T &element) {
    if (uiIndex >= m_usMaxSize)
        SetSize(uiIndex + m_usGrowBy);
    SetAt(uiIndex, element);
    return uiIndex;
}

template <class T, class TAlloc>
inline unsigned int NiTArray<T, TAlloc>::Add(const T &element) {
    return SetAtGrow(m_usSize, element);
}

template <class T, class TAlloc>
inline unsigned int NiTArray<T, TAlloc>::AddFirstEmpty(const T &element) {
    if (element == T(0))
        return UINT_MAX;

    for (unsigned short us = 0; us < m_usSize; us++) {
        if (m_pBase[us] == T(0)) {
            m_pBase[us] = element;
            m_usESize++;
            return us;
        }
    }
    return Add(element);
}

template <class T, class TAlloc>
inline unsigned int NiTArray<T, TAlloc>::AddLastEmpty(const T &element) {
    if (element == T(0))
        return UINT_MAX;

    if (m_usESize < m_usSize) {
        short sBest = m_usSize;
        for (short s = m_usSize - 1; s >= 0; s--) {
            if (m_pBase[s] == T(0))
                sBest = s;
            else if (sBest != m_usSize)
                break;
        }
        if (sBest != m_usSize) {
            m_pBase[sBest] = element;
            m_usESize++;
            return sBest;
        }
    }
    return Add(element);
}

template <class T, class TAlloc>
inline unsigned int NiTArray<T, TAlloc>::InsertAt(unsigned int uiIndex, const T &element) {
    if (element == T(0))
        return UINT_MAX;

    unsigned int uiSize = m_usSize;
    for (unsigned int ui = uiSize; ui > uiIndex; ui--) {
        T previous = m_pBase[ui - 1];
        if (ui == uiSize)
            SetAtGrow(ui, previous);
        else
            SetAt(ui, previous);
    }
    return SetAtGrow(uiIndex, element);
}

template <class T, class TAlloc>
inline T NiTArray<T, TAlloc>::RemoveAt(unsigned int uiIndex) {
    if (uiIndex >= m_usSize)
        return T(0);

    T element = m_pBase[uiIndex];
    m_pBase[uiIndex] = T(0);
    if (element != T(0))
        m_usESize--;
    if (uiIndex == (unsigned short)(m_usSize - 1))
        m_usSize--;
    return element;
}

template <class T, class TAlloc>
inline T NiTArray<T, TAlloc>::RemoveAtAndFill(unsigned int uiIndex) {
    if (uiIndex >= m_usSize)
        return T(0);

    T element = m_pBase[uiIndex];
    if (element != T(0))
        m_usESize--;
    m_pBase[uiIndex] = m_pBase[m_usSize - 1];
    m_pBase[m_usSize - 1] = T(0);
    m_usSize--;
    return element;
}

template <class T, class TAlloc>
inline T NiTArray<T, TAlloc>::RemoveEnd() {
    if (m_usSize == 0)
        return T(0);

    --m_usSize;
    T element = m_pBase[m_usSize];
    m_pBase[m_usSize] = T(0);
    if (element != T(0))
        m_usESize--;
    return element;
}

template <class T, class TAlloc>
inline void NiTArray<T, TAlloc>::RemoveAll() {
    for (unsigned short us = 0; us < m_usSize; us++)
        m_pBase[us] = T(0);
    m_usSize = 0;
    m_usESize = 0;
}

template <class T, class TAlloc>
inline unsigned int NiTArray<T, TAlloc>::Remove(const T &element) {
    if (element == T(0))
        return UINT_MAX;

    for (unsigned short us = 0; us < m_usSize; us++) {
        if (m_pBase[us] == element) {
            m_pBase[us] = T(0);
            m_usESize--;
            if (us == m_usSize - 1)
                m_usSize--;
            return us;
        }
    }
    return UINT_MAX;
}

template <class T, class TAlloc>
inline void NiTArray<T, TAlloc>::Compact() {
    if (m_usESize == m_usSize)
        return;

    if (m_usESize > 0) {
        for (unsigned short us = 0, usCurrent = 0; us < m_usSize; us++) {
            if (m_pBase[us] != T(0)) {
                if (m_pBase[usCurrent] != m_pBase[us])
                    m_pBase[usCurrent] = m_pBase[us];
                usCurrent++;
            }
        }
    }

    T *pOldBase = m_pBase;
    m_usSize = m_usESize;
    m_usMaxSize = m_usESize;
    if (m_usMaxSize > 0) {
        m_pBase = TAlloc::Allocate(m_usMaxSize);
        for (unsigned short us = 0; us < m_usSize; us++)
            m_pBase[us] = pOldBase[us];
    } else {
        m_pBase = 0;
    }
    TAlloc::Deallocate(pOldBase);
}

template <class T, class TAlloc>
inline void NiTArray<T, TAlloc>::UpdateSize() {
    while (m_usSize > 0) {
        if (m_pBase[m_usSize - 1] != T(0))
            break;
        m_usSize--;
    }
}

template <class T>
inline NiTObjectArray<T>::NiTObjectArray(unsigned int uiMaxSize, unsigned int uiGrowBy) : NiTArray<T, NiTNewInterface<T> >(uiMaxSize, uiGrowBy) {}

template <class T>
inline NiTPrimitiveArray<T>::NiTPrimitiveArray(unsigned int uiMaxSize, unsigned int uiGrowBy) : NiTArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy) {}

template <class T>
inline NiTScrapArray<T>::NiTScrapArray(unsigned int uiMaxSize, unsigned int uiGrowBy) : NiTArray<T, NiTScrapHeapInterface<T> >(uiMaxSize, uiGrowBy) {}
