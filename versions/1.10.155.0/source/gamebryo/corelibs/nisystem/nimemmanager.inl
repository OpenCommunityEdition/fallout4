inline void *NiMemManager::Allocate(unsigned __int64 stSizeInBytes, unsigned __int64 stAlignment, NiMemEventType eEventType,
    bool bProvideAccurateSizeOnDeallocate, const char *pcSourceFile, int iSourceLine, const char *pcFunction) {
    return m_pkAllocator->Allocate(stSizeInBytes, stAlignment, eEventType, bProvideAccurateSizeOnDeallocate, pcSourceFile, iSourceLine,
        pcFunction);
}

inline void *NiMemManager::Reallocate(void *pvMem, unsigned __int64 stSizeInBytes, unsigned __int64 stAlignment, NiMemEventType eEventType,
    bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, const char *pcSourceFile, int iSourceLine, const char *pcFunction) {
    return m_pkAllocator->Reallocate(pvMem, stSizeInBytes, stAlignment, eEventType, bProvideAccurateSizeOnDeallocate, stSizeCurrent,
        pcSourceFile, iSourceLine, pcFunction);
}

inline void NiMemManager::Deallocate(void *pvMem, NiMemEventType eEventType, unsigned __int64 stSizeinBytes) {
    m_pkAllocator->Deallocate(pvMem, eEventType, stSizeinBytes);
}

inline void *NiMemManager::AllocateExternal(unsigned __int64 stSizeInBytes, unsigned __int64 stAlignment, NiMemEventType eEventType,
    bool bProvideAccurateSizeOnDeallocate, const char *pcSourceFile, int iSourceLine, const char *pcFunction) {
    return m_pkAllocator->AllocateExternal(stSizeInBytes, stAlignment, eEventType, bProvideAccurateSizeOnDeallocate, pcSourceFile, iSourceLine,
        pcFunction);
}

inline void *NiMemManager::ReallocateExternal(void *pvMem, unsigned __int64 stSizeInBytes, unsigned __int64 stAlignment, NiMemEventType eEventType,
    bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, const char *pcSourceFile, int iSourceLine, const char *pcFunction) {
    return m_pkAllocator->ReallocateExternal(pvMem, stSizeInBytes, stAlignment, eEventType, bProvideAccurateSizeOnDeallocate, stSizeCurrent,
        pcSourceFile, iSourceLine, pcFunction);
}

inline void NiMemManager::DeallocateExternal(void *pvMem, NiMemEventType eEventType, unsigned __int64 stSizeinBytes) {
    m_pkAllocator->DeallocateExternal(pvMem, eEventType, stSizeinBytes);
}
