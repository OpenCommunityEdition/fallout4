template <class TAlloc, class T>
inline NiTListBase<TAlloc, T>::NiTListBase() {
    m_kAllocator.m_uiCount = 0;
    m_pkHead = 0;
    m_pkTail = 0;
}

template <class TAlloc, class T>
inline NiTListBase<TAlloc, T>::~NiTListBase() {}

template <class TAlloc, class T>
inline unsigned int NiTListBase<TAlloc, T>::GetSize() const {
    return m_kAllocator.m_uiCount;
}

template <class TAlloc, class T>
inline bool NiTListBase<TAlloc, T>::IsEmpty() const {
    return m_kAllocator.m_uiCount == 0;
}

template <class TAlloc, class T>
inline void *NiTListBase<TAlloc, T>::GetHeadPos() const {
    return m_pkHead;
}

template <class TAlloc, class T>
inline void *NiTListBase<TAlloc, T>::GetTailPos() const {
    return m_pkTail;
}

template <class TAlloc, class T>
inline void *NiTListBase<TAlloc, T>::GetNextPos(void *kPos) const {
    return kPos ? ((NiTListItem<T> *)kPos)->m_pkNext : 0;
}

template <class TAlloc, class T>
inline void *NiTListBase<TAlloc, T>::GetPrevPos(void *kPos) const {
    return kPos ? ((NiTListItem<T> *)kPos)->m_pkPrev : 0;
}

template <class TAlloc, class T>
inline void NiTListBase<TAlloc, T>::AddNodeHead(NiTListItem<T> *pkNode) {
    pkNode->m_pkPrev = 0;
    pkNode->m_pkNext = m_pkHead;
    if (m_pkHead)
        m_pkHead->m_pkPrev = pkNode;
    else
        m_pkTail = pkNode;
    m_kAllocator.m_uiCount++;
    m_pkHead = pkNode;
}

template <class TAlloc, class T>
inline void NiTListBase<TAlloc, T>::AddNodeTail(NiTListItem<T> *pkNode) {
    pkNode->m_pkNext = 0;
    pkNode->m_pkPrev = m_pkTail;
    if (m_pkTail)
        m_pkTail->m_pkNext = pkNode;
    else
        m_pkHead = pkNode;
    m_kAllocator.m_uiCount++;
    m_pkTail = pkNode;
}

template <class TAlloc, class T>
inline void *NiTListBase<TAlloc, T>::AddNodeBefore(void *kPos, NiTListItem<T> *pkNode) {
    NiTListItem<T> *pkItem = (NiTListItem<T> *)kPos;
    pkNode->m_pkNext = pkItem;
    pkNode->m_pkPrev = pkItem->m_pkPrev;
    if (pkItem->m_pkPrev)
        pkItem->m_pkPrev->m_pkNext = pkNode;
    else
        m_pkHead = pkNode;
    pkItem->m_pkPrev = pkNode;
    m_kAllocator.m_uiCount++;
    return pkNode;
}

template <class TAlloc, class T>
inline void *NiTListBase<TAlloc, T>::AddNodeAfter(void *kPos, NiTListItem<T> *pkNode) {
    NiTListItem<T> *pkItem = (NiTListItem<T> *)kPos;
    pkNode->m_pkPrev = pkItem;
    pkNode->m_pkNext = pkItem->m_pkNext;
    if (pkItem->m_pkNext)
        pkItem->m_pkNext->m_pkPrev = pkNode;
    else
        m_pkTail = pkNode;
    pkItem->m_pkNext = pkNode;
    m_kAllocator.m_uiCount++;
    return pkNode;
}

template <class TAlloc, class T>
inline void NiTListBase<TAlloc, T>::MoveToBefore(void *kObjectToMove, void *kDestination) {
    if (kObjectToMove == kDestination)
        return;

    NiTListItem<T> *pkObject = (NiTListItem<T> *)kObjectToMove;
    NiTListItem<T> *pkDestination = (NiTListItem<T> *)kDestination;

    if (m_pkHead == pkObject)
        m_pkHead = pkObject->m_pkNext;
    if (m_pkHead == pkDestination)
        m_pkHead = pkObject;
    if (m_pkTail == pkObject)
        m_pkTail = pkObject->m_pkPrev;

    if (pkObject->m_pkNext)
        pkObject->m_pkNext->m_pkPrev = pkObject->m_pkPrev;
    if (pkObject->m_pkPrev)
        pkObject->m_pkPrev->m_pkNext = pkObject->m_pkNext;

    pkObject->m_pkPrev = pkDestination->m_pkPrev;
    pkObject->m_pkNext = pkDestination;
    if (pkObject->m_pkPrev)
        pkObject->m_pkPrev->m_pkNext = pkObject;
    pkDestination->m_pkPrev = pkObject;
}

template <class TAlloc, class T>
inline void NiTListBase<TAlloc, T>::MoveToAfter(void *kObjectToMove, void *kDestination) {
    if (kObjectToMove == kDestination)
        return;

    NiTListItem<T> *pkObject = (NiTListItem<T> *)kObjectToMove;
    NiTListItem<T> *pkDestination = (NiTListItem<T> *)kDestination;

    if (m_pkTail == pkObject)
        m_pkTail = pkObject->m_pkPrev;
    if (m_pkTail == pkDestination)
        m_pkTail = pkObject;
    if (m_pkHead == pkObject)
        m_pkHead = pkObject->m_pkNext;

    if (pkObject->m_pkNext)
        pkObject->m_pkNext->m_pkPrev = pkObject->m_pkPrev;
    if (pkObject->m_pkPrev)
        pkObject->m_pkPrev->m_pkNext = pkObject->m_pkNext;

    pkObject->m_pkNext = pkDestination->m_pkNext;
    pkObject->m_pkPrev = pkDestination;
    if (pkObject->m_pkNext)
        pkObject->m_pkNext->m_pkPrev = pkObject;
    pkDestination->m_pkNext = pkObject;
}
