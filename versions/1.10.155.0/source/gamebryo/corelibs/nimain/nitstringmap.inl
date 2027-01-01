template <class TVAL>
inline NiTStringMap<TVAL>::NiTStringMap(unsigned int uiHashSize, bool bCopy)
    : NiTStringTemplateMap<NiTMap<const char *, TVAL>, TVAL>(uiHashSize, bCopy) {}

template <class TVAL>
inline NiTStringPointerMap<TVAL>::NiTStringPointerMap(unsigned int uiHashSize, bool bCopy)
    : NiTStringTemplateMap<NiTPointerMap<const char *, TVAL>, TVAL>(uiHashSize, bCopy) {}

template <class TParent, class TVAL>
inline NiTStringTemplateMap<TParent, TVAL>::NiTStringTemplateMap(unsigned int uiHashSize, bool bCopy) : TParent(uiHashSize) {
    m_bCopy = bCopy;
}

template <class TParent, class TVAL>
inline NiTStringTemplateMap<TParent, TVAL>::~NiTStringTemplateMap() {
    if (m_bCopy) {
        // The keys must go before the base class frees the items.
        for (unsigned int i = 0; i < this->m_uiHashSize; i++) {
            NiTMapItem<const char *, TVAL> *pkItem = this->m_ppkHashTable[i];
            while (pkItem) {
                NiTMapItem<const char *, TVAL> *pkSave = pkItem;
                pkItem = pkItem->m_pkNext;
                NiFree((void *)pkSave->m_key);
            }
        }
    }
}

template <class TParent, class TVAL>
inline unsigned int NiTStringTemplateMap<TParent, TVAL>::KeyToHashIndex(const char *pKey) const {
    unsigned int uiHash = 0;
    while (*pKey)
        uiHash = HashChar(*pKey++, uiHash);
    return uiHash % this->m_uiHashSize;
}

template <class TParent, class TVAL>
inline unsigned int NiTStringTemplateMap<TParent, TVAL>::HashChar(const char cKey, unsigned int uiCurrentHash) const {
    return (uiCurrentHash << 5) + uiCurrentHash + cKey;
}

template <class TParent, class TVAL>
inline bool NiTStringTemplateMap<TParent, TVAL>::IsKeysEqual(const char *pcKey1, const char *pcKey2) const {
    return _stricmp(pcKey1, pcKey2) == 0;
}

template <class TParent, class TVAL>
inline void NiTStringTemplateMap<TParent, TVAL>::SetValue(NiTMapItem<const char *, TVAL> *pkItem, const char *pcKey, TVAL val) {
    if (m_bCopy) {
        size_t stLen = strlen(pcKey) + 1;
        char *pcCopy = NiAlloc(char, stLen);
        pkItem->m_key = pcCopy;
        strcpy_s(pcCopy, stLen, pcKey);
    } else {
        pkItem->m_key = pcKey;
    }
    pkItem->m_val = val;
}

template <class TParent, class TVAL>
inline void NiTStringTemplateMap<TParent, TVAL>::ClearValue(NiTMapItem<const char *, TVAL> *pkItem) {
    if (m_bCopy)
        NiFree((void *)pkItem->m_key);
}

template <class TParent, class TVAL>
inline const char *NiTStringTemplateMap<TParent, TVAL>::GetKeyPtrForKey(const char *pcKey) {
    unsigned int uiIndex = KeyToHashIndex(pcKey);
    for (NiTMapItem<const char *, TVAL> *pkItem = this->m_ppkHashTable[uiIndex]; pkItem; pkItem = pkItem->m_pkNext) {
        if (IsKeysEqual(pcKey, pkItem->m_key))
            return pkItem->m_key;
    }
    return 0;
}

template <class TParent, class TVAL>
inline void NiTStringTemplateMap<TParent, TVAL>::SetAt(const char *pcKey, TVAL val) {
    unsigned int uiIndex = KeyToHashIndex(pcKey);
    NiTMapItem<const char *, TVAL> *pkItem = this->m_ppkHashTable[uiIndex];
    while (pkItem) {
        if (IsKeysEqual(pcKey, pkItem->m_key)) {
            if (!m_bCopy)
                pkItem->m_key = pcKey;
            pkItem->m_val = val;
            return;
        }
        pkItem = pkItem->m_pkNext;
    }

    pkItem = TParent::NewItem();
    SetValue(pkItem, pcKey, val);
    pkItem->m_pkNext = this->m_ppkHashTable[uiIndex];
    this->m_ppkHashTable[uiIndex] = pkItem;
    this->m_kAllocator.m_uiCount++;
}
