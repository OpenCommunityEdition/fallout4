template <class TAlloc, class TKEY, class TVAL>
inline NiTMapBase<TAlloc, TKEY, TVAL>::NiTMapBase(unsigned int uiHashSize) {
    m_uiHashSize = uiHashSize;
    m_kAllocator.m_uiCount = 0;
    unsigned int uiSize = sizeof(NiTMapItem<TKEY, TVAL> *) * m_uiHashSize;
    m_ppkHashTable = (NiTMapItem<TKEY, TVAL> **)NiMalloc(uiSize);
    memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(NiTMapItem<TKEY, TVAL> *));
}

template <class TAlloc, class TKEY, class TVAL>
inline NiTMapBase<TAlloc, TKEY, TVAL>::~NiTMapBase() {
    RemoveAll();
    NiFree(m_ppkHashTable);
}

template <class TAlloc, class TKEY, class TVAL>
inline unsigned int NiTMapBase<TAlloc, TKEY, TVAL>::GetCount() const {
    return m_kAllocator.m_uiCount;
}

template <class TAlloc, class TKEY, class TVAL>
inline bool NiTMapBase<TAlloc, TKEY, TVAL>::IsEmpty() const {
    return m_kAllocator.m_uiCount == 0;
}

template <class TAlloc, class TKEY, class TVAL>
inline void NiTMapBase<TAlloc, TKEY, TVAL>::SetAt(TKEY key, TVAL val) {
    unsigned int uiIndex = KeyToHashIndex(key);
    NiTMapItem<TKEY, TVAL> *pkItem = m_ppkHashTable[uiIndex];
    while (pkItem) {
        if (IsKeysEqual(key, pkItem->m_key)) {
            pkItem->m_val = val;
            return;
        }
        pkItem = pkItem->m_pkNext;
    }

    pkItem = NewItem();
    SetValue(pkItem, key, val);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    m_kAllocator.m_uiCount++;
}

template <class TAlloc, class TKEY, class TVAL>
inline bool NiTMapBase<TAlloc, TKEY, TVAL>::RemoveAt(TKEY key) {
    unsigned int uiIndex = KeyToHashIndex(key);
    NiTMapItem<TKEY, TVAL> *pkItem = m_ppkHashTable[uiIndex];
    if (pkItem) {
        if (IsKeysEqual(key, pkItem->m_key)) {
            m_ppkHashTable[uiIndex] = pkItem->m_pkNext;
            ClearValue(pkItem);
            DeleteItem(pkItem);
            m_kAllocator.m_uiCount--;
            return true;
        }

        NiTMapItem<TKEY, TVAL> *pkPrev = pkItem;
        pkItem = pkItem->m_pkNext;
        while (pkItem) {
            if (IsKeysEqual(key, pkItem->m_key)) {
                pkPrev->m_pkNext = pkItem->m_pkNext;
                ClearValue(pkItem);
                DeleteItem(pkItem);
                m_kAllocator.m_uiCount--;
                return true;
            }
            pkPrev = pkItem;
            pkItem = pkItem->m_pkNext;
        }
    }
    return false;
}

template <class TAlloc, class TKEY, class TVAL>
inline void NiTMapBase<TAlloc, TKEY, TVAL>::RemoveAll() {
    for (unsigned int i = 0; i < m_uiHashSize; i++) {
        while (m_ppkHashTable[i]) {
            NiTMapItem<TKEY, TVAL> *pkItem = m_ppkHashTable[i];
            m_ppkHashTable[i] = pkItem->m_pkNext;
            ClearValue(pkItem);
            DeleteItem(pkItem);
        }
    }
    m_kAllocator.m_uiCount = 0;
}

template <class TAlloc, class TKEY, class TVAL>
inline bool NiTMapBase<TAlloc, TKEY, TVAL>::GetAt(TKEY key, TVAL &val) const {
    unsigned int uiIndex = KeyToHashIndex(key);
    NiTMapItem<TKEY, TVAL> *pkItem = m_ppkHashTable[uiIndex];
    while (pkItem) {
        if (IsKeysEqual(key, pkItem->m_key)) {
            val = pkItem->m_val;
            return true;
        }
        pkItem = pkItem->m_pkNext;
    }
    return false;
}

template <class TAlloc, class TKEY, class TVAL>
inline unsigned int NiTMapBase<TAlloc, TKEY, TVAL>::KeyToHashIndex(TKEY key) const {
    return (unsigned int)((size_t)key % m_uiHashSize);
}

template <class TAlloc, class TKEY, class TVAL>
inline bool NiTMapBase<TAlloc, TKEY, TVAL>::IsKeysEqual(TKEY key1, TKEY key2) const {
    return key1 == key2;
}

template <class TAlloc, class TKEY, class TVAL>
inline void NiTMapBase<TAlloc, TKEY, TVAL>::SetValue(NiTMapItem<TKEY, TVAL> *pkItem, TKEY key, TVAL val) {
    pkItem->m_key = key;
    pkItem->m_val = val;
}

template <class TAlloc, class TKEY, class TVAL>
inline void NiTMapBase<TAlloc, TKEY, TVAL>::ClearValue(NiTMapItem<TKEY, TVAL> *pkItem) {}

template <class TAlloc, class TKEY, class TVAL>
inline void *NiTMapBase<TAlloc, TKEY, TVAL>::GetFirstPos() const {
    for (unsigned int i = 0; i < m_uiHashSize; i++) {
        if (m_ppkHashTable[i])
            return m_ppkHashTable[i];
    }
    return 0;
}

template <class TAlloc, class TKEY, class TVAL>
inline void NiTMapBase<TAlloc, TKEY, TVAL>::GetNext(void *&pos, TKEY &key, TVAL &val) const {
    NiTMapItem<TKEY, TVAL> *pkItem = (NiTMapItem<TKEY, TVAL> *)pos;
    key = pkItem->m_key;
    val = pkItem->m_val;

    if (pkItem->m_pkNext) {
        pos = pkItem->m_pkNext;
        return;
    }

    for (unsigned int i = KeyToHashIndex(pkItem->m_key) + 1; i < m_uiHashSize; i++) {
        pkItem = m_ppkHashTable[i];
        if (pkItem) {
            pos = pkItem;
            return;
        }
    }
    pos = 0;
}

template <class TAlloc, class TKEY, class TVAL>
inline NiTMapItem<TKEY, TVAL> *NiTMapBase<TAlloc, TKEY, TVAL>::GetPtrToAssoc(TKEY key) const {
    unsigned int uiIndex = KeyToHashIndex(key);
    for (NiTMapItem<TKEY, TVAL> *pkItem = m_ppkHashTable[uiIndex]; pkItem; pkItem = pkItem->m_pkNext) {
        if (IsKeysEqual(key, pkItem->m_key))
            return pkItem;
    }
    return 0;
}
