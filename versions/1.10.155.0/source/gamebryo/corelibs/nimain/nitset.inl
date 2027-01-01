template <class T, class TAlloc>
inline NiTSet<T, TAlloc>::NiTSet(unsigned int uiInitialSize) {
    if (uiInitialSize > 0)
        m_pBase = TAlloc::Allocate(uiInitialSize);
    else
        m_pBase = 0;
    m_uiAlloced = uiInitialSize;
    m_uiUsed = 0;
}

template <class T, class TAlloc>
inline NiTSet<T, TAlloc>::~NiTSet() {
    TAlloc::Deallocate(m_pBase);
}

template <class T, class TAlloc>
inline unsigned int NiTSet<T, TAlloc>::GetSize() const {
    return m_uiUsed;
}

template <class T, class TAlloc>
inline T *NiTSet<T, TAlloc>::GetBase() const {
    return m_pBase;
}

template <class T, class TAlloc>
inline const T &NiTSet<T, TAlloc>::GetAt(unsigned int uiIndex) const {
    return m_pBase[uiIndex];
}

template <class T, class TAlloc>
inline T &NiTSet<T, TAlloc>::GetAt(unsigned int uiIndex) {
    return m_pBase[uiIndex];
}

template <class T, class TAlloc>
inline void NiTSet<T, TAlloc>::Add(const T &element) {
    if (m_uiUsed == m_uiAlloced)
        Realloc(m_uiAlloced != 0 ? 2 * m_uiAlloced : 1);
    m_pBase[m_uiUsed++] = element;
}

template <class T, class TAlloc>
inline void NiTSet<T, TAlloc>::AddUnique(const T &element) {
    if (Find(element) == -1)
        Add(element);
}

template <class T, class TAlloc>
inline int NiTSet<T, TAlloc>::Find(const T &element) const {
    for (unsigned int i = 0; i < m_uiUsed; i++) {
        if (m_pBase[i] == element)
            return i;
    }
    return -1;
}

template <class T, class TAlloc>
inline void NiTSet<T, TAlloc>::RemoveAt(unsigned int uiIndex) {
    m_pBase[uiIndex] = m_pBase[--m_uiUsed];
}

template <class T, class TAlloc>
inline void NiTSet<T, TAlloc>::OrderedRemoveAt(unsigned int uiIndex) {
    for (unsigned int i = uiIndex; i < m_uiUsed - 1; i++)
        m_pBase[i] = m_pBase[i + 1];
    m_uiUsed--;
}

template <class T, class TAlloc>
inline bool NiTSet<T, TAlloc>::Remove(const T &element) {
    int iIndex = Find(element);
    if (iIndex == -1)
        return false;
    RemoveAt(iIndex);
    return true;
}

template <class T, class TAlloc>
inline bool NiTSet<T, TAlloc>::OrderedRemove(const T &element) {
    int iIndex = Find(element);
    if (iIndex == -1)
        return false;
    OrderedRemoveAt(iIndex);
    return true;
}

template <class T, class TAlloc>
inline void NiTSet<T, TAlloc>::ReplaceAt(unsigned int uiIndex, const T &element) {
    m_pBase[uiIndex] = element;
}

template <class T, class TAlloc>
inline void NiTSet<T, TAlloc>::RemoveAll() {
    m_uiUsed = 0;
}

template <class T, class TAlloc>
inline void NiTSet<T, TAlloc>::Realloc(unsigned int uiNewSize) {
    if (uiNewSize == m_uiAlloced)
        return;

    T *pNewArray;
    if (uiNewSize > 0) {
        pNewArray = TAlloc::Allocate(uiNewSize);
        for (unsigned int i = 0; i < m_uiUsed; i++)
            pNewArray[i] = m_pBase[i];
    } else {
        pNewArray = 0;
    }
    TAlloc::Deallocate(m_pBase);
    m_pBase = pNewArray;
    m_uiAlloced = uiNewSize;
}

template <class T, class TAlloc>
inline void NiTSet<T, TAlloc>::Realloc() {
    Realloc(m_uiUsed);
}

template <class T>
inline NiTObjectSet<T>::NiTObjectSet(unsigned int uiInitialSize) : NiTSet<T, NiTNewInterface<T> >(uiInitialSize) {}

template <class T>
inline NiTPrimitiveSet<T>::NiTPrimitiveSet(unsigned int uiInitialSize) : NiTSet<T, NiTMallocInterface<T> >(uiInitialSize) {}
