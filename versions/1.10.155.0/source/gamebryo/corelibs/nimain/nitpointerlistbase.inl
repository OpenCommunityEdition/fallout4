template <class TAlloc, class T>
inline void NiTPointerListBase<TAlloc, T>::RemoveAll() {
    NiTListItem<T> *pkItem = this->m_pkHead;
    while (pkItem) {
        NiTListItem<T> *pkSave = pkItem;
        pkItem = pkItem->m_pkNext;
        DeleteItem(pkSave);
    }
    this->m_kAllocator.m_uiCount = 0;
    this->m_pkHead = 0;
    this->m_pkTail = 0;
}

template <class TAlloc, class T>
inline NiTPointerListBase<TAlloc, T>::~NiTPointerListBase() {
    RemoveAll();
}

template <class TAlloc, class T>
inline NiTListItem<T> *NiTPointerListBase<TAlloc, T>::NewItem() {
    return (NiTListItem<T> *)this->m_kAllocator.Allocate();
}

template <class TAlloc, class T>
inline void NiTPointerListBase<TAlloc, T>::DeleteItem(NiTListItem<T> *pkItem) {
    pkItem->m_element = 0;
    this->m_kAllocator.Deallocate(pkItem);
}

template <class TAlloc, class T>
inline const T &NiTPointerListBase<TAlloc, T>::GetHead() const {
    return this->m_pkHead->m_element;
}

template <class TAlloc, class T>
inline const T &NiTPointerListBase<TAlloc, T>::GetTail() const {
    return this->m_pkTail->m_element;
}

template <class TAlloc, class T>
inline const T &NiTPointerListBase<TAlloc, T>::GetNext(void *&kPos) const {
    const T &element = ((NiTListItem<T> *)kPos)->m_element;
    kPos = ((NiTListItem<T> *)kPos)->m_pkNext;
    return element;
}

template <class TAlloc, class T>
inline const T &NiTPointerListBase<TAlloc, T>::GetPrev(void *&kPos) const {
    const T &element = ((NiTListItem<T> *)kPos)->m_element;
    kPos = ((NiTListItem<T> *)kPos)->m_pkPrev;
    return element;
}

template <class TAlloc, class T>
inline const T &NiTPointerListBase<TAlloc, T>::Get(void *kPos) const {
    return ((NiTListItem<T> *)kPos)->m_element;
}

template <class TAlloc, class T>
inline T NiTPointerListBase<TAlloc, T>::RemoveHead() {
    NiTListItem<T> *pkItem = this->m_pkHead;
    this->m_pkHead = pkItem->m_pkNext;
    if (this->m_pkHead)
        this->m_pkHead->m_pkPrev = 0;
    else
        this->m_pkTail = 0;

    T element = pkItem->m_element;
    DeleteItem(pkItem);
    this->m_kAllocator.m_uiCount--;
    return element;
}

template <class TAlloc, class T>
inline T NiTPointerListBase<TAlloc, T>::RemoveTail() {
    NiTListItem<T> *pkItem = this->m_pkTail;
    this->m_pkTail = pkItem->m_pkPrev;
    if (this->m_pkTail)
        this->m_pkTail->m_pkNext = 0;
    else
        this->m_pkHead = 0;

    T element = pkItem->m_element;
    DeleteItem(pkItem);
    this->m_kAllocator.m_uiCount--;
    return element;
}

template <class TAlloc, class T>
inline T NiTPointerListBase<TAlloc, T>::RemovePos(void *&kPos) {
    NiTListItem<T> *pkItem = (NiTListItem<T> *)kPos;
    if (pkItem == this->m_pkHead) {
        kPos = pkItem->m_pkNext;
        return RemoveHead();
    }
    if (pkItem == this->m_pkTail) {
        kPos = 0;
        return RemoveTail();
    }

    NiTListItem<T> *pkPrev = pkItem->m_pkPrev;
    NiTListItem<T> *pkNext = pkItem->m_pkNext;
    kPos = pkNext;
    if (pkPrev)
        pkPrev->m_pkNext = pkNext;
    if (pkNext)
        pkNext->m_pkPrev = pkPrev;

    T element = pkItem->m_element;
    DeleteItem(pkItem);
    this->m_kAllocator.m_uiCount--;
    return element;
}

template <class TAlloc, class T>
inline void *NiTPointerListBase<TAlloc, T>::InsertBefore(void *kPos, const T &element) {
    NiTListItem<T> *pkItem = NewItem();
    pkItem->m_element = element;
    return this->AddNodeBefore(kPos, pkItem);
}

template <class TAlloc, class T>
inline void *NiTPointerListBase<TAlloc, T>::InsertAfter(void *kPos, const T &element) {
    NiTListItem<T> *pkItem = NewItem();
    pkItem->m_element = element;
    return this->AddNodeAfter(kPos, pkItem);
}

template <class TAlloc, class T>
inline void NiTPointerListBase<TAlloc, T>::AddHead(const T &element) {
    NiTListItem<T> *pkItem = NewItem();
    pkItem->m_element = element;
    this->AddNodeHead(pkItem);
}

template <class TAlloc, class T>
inline void NiTPointerListBase<TAlloc, T>::AddTail(const T &element) {
    NiTListItem<T> *pkItem = NewItem();
    pkItem->m_element = element;
    this->AddNodeTail(pkItem);
}

template <class TAlloc, class T>
inline T NiTPointerListBase<TAlloc, T>::Remove(const T &element) {
    void *kPos = FindPos(element);
    if (kPos)
        return RemovePos(kPos);
    return element;
}

template <class TAlloc, class T>
inline void *NiTPointerListBase<TAlloc, T>::FindPos(const T &element, void *kStart) const {
    void *kPos = kStart ? kStart : this->m_pkHead;
    while (kPos) {
        void *kFound = kPos;
        if (element == GetNext(kPos))
            return kFound;
    }
    return 0;
}
