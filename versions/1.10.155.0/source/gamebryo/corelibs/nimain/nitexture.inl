inline NiTexture *NiTexture::GetListNext() {
    return m_pkNext;
}

inline NiTexture *NiTexture::GetListHead() {
    return ms_pkHead;
}

inline NiTexture::NiTexture() :
    uiFlags(TEXTURE_CREATING),
    pRendererTexture(0),
    DesiredDegradeLevel(0),
    SavedDegradeLevel(0),
    m_bIsDDX(true),
    m_bIsSRGB(true) {
    AddTextureToList();
#ifdef BETAVERSION
    ++uiTotalTextureCount;
#endif
}

inline void NiTexture::AddTextureToList() {
    LockTextureList();

    if (!ms_pkHead) {
        ms_pkHead = this;
    }

    if (ms_pkTail) {
        ms_pkTail->m_pkNext = this;
        m_pkPrev = ms_pkTail;
    } else {
        m_pkPrev = 0;
    }

    ms_pkTail = this;
    m_pkNext = 0;

    UnlockTextureList();
}

inline void NiTexture::RemoveTextureFromList() {
    LockTextureList();

    if (ms_pkHead == this) {
        ms_pkHead = m_pkNext;
    }

    if (ms_pkTail == this) {
        ms_pkTail = m_pkPrev;
    }

    if (m_pkPrev) {
        m_pkPrev->m_pkNext = m_pkNext;
    }

    if (m_pkNext) {
        m_pkNext->m_pkPrev = m_pkPrev;
    }

    UnlockTextureList();
}

inline void NiTexture::LockTextureList() {
    ms_kTextureListCriticalSection.Lock();
}

inline void NiTexture::UnlockTextureList() {
    ms_kTextureListCriticalSection.Unlock();
}
