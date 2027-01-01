#pragma once
#include "bscore/bslist.h"

template <class T>
BSListBase<T>::BSListBase() : m_uiCount(0), m_pkHead(nullptr), m_pkTail(nullptr) {}

template <class T>
BSListBase<T>::~BSListBase() {}

template <class T>
unsigned int BSListBase<T>::GetSize() const {
    return m_uiCount;
}

template <class T>
bool BSListBase<T>::IsEmpty() const {
    return m_uiCount == 0;
}

template <class T>
void BSListBase<T>::RemoveAll() {
    BSListItem<T> *pkItem = m_pkHead;
    while (pkItem) {
        BSListItem<T> *pkOld = pkItem;
        pkItem = pkItem->m_pkNext;
        DeleteItem(pkOld);
    }
    m_uiCount = 0;
    m_pkHead = nullptr;
    m_pkTail = nullptr;
}

template <class T>
void *BSListBase<T>::GetHeadPos() const {
    return m_pkHead;
}

template <class T>
void *BSListBase<T>::GetTailPos() const {
    return m_pkTail;
}

template <class T>
void *BSListBase<T>::GetNextPos(void *apPos) const {
    return apPos ? static_cast<BSListItem<T> *>(apPos)->m_pkNext : nullptr;
}

template <class T>
void *BSListBase<T>::GetPrevPos(void *apPos) const {
    return apPos ? static_cast<BSListItem<T> *>(apPos)->m_pkPrev : nullptr;
}

template <class T>
void BSListBase<T>::AddNodeHead(BSListItem<T> *apkItem) {
    apkItem->m_pkPrev = nullptr;
    apkItem->m_pkNext = m_pkHead;
    if (m_pkHead)
        m_pkHead->m_pkPrev = apkItem;
    else
        m_pkTail = apkItem;
    m_pkHead = apkItem;
    ++m_uiCount;
}

template <class T>
void BSListBase<T>::AddNodeTail(BSListItem<T> *apkItem) {
    apkItem->m_pkNext = nullptr;
    apkItem->m_pkPrev = m_pkTail;
    if (m_pkTail)
        m_pkTail->m_pkNext = apkItem;
    else
        m_pkHead = apkItem;
    m_pkTail = apkItem;
    ++m_uiCount;
}

template <class T>
BSPointerListBase<T>::~BSPointerListBase() {
    this->RemoveAll();
}

template <class T>
BSListItem<T> *BSPointerListBase<T>::NewItem() {
    return static_cast<BSListItem<T> *>(MemoryManager::Instance().Allocate(sizeof(BSListItem<T>)));
}

template <class T>
void BSPointerListBase<T>::DeleteItem(BSListItem<T> *apkItem) {
    apkItem->m_element = nullptr;
    MemoryManager::Instance().Deallocate(apkItem);
}

template <class T>
const T &BSPointerListBase<T>::GetNext(void *&arpPos) const {
    BSListItem<T> *pkItem = static_cast<BSListItem<T> *>(arpPos);
    const T &rElement = pkItem->m_element;
    arpPos = pkItem->m_pkNext;
    return rElement;
}

template <class T>
const T &BSPointerListBase<T>::GetPrev(void *&arpPos) const {
    BSListItem<T> *pkItem = static_cast<BSListItem<T> *>(arpPos);
    const T &rElement = pkItem->m_element;
    arpPos = pkItem->m_pkPrev;
    return rElement;
}

template <class T>
const T &BSPointerListBase<T>::Get(void *apPos) const {
    return static_cast<BSListItem<T> *>(apPos)->m_element;
}

template <class T>
T BSPointerListBase<T>::RemoveHead() {
    BSListItem<T> *pkItem = this->m_pkHead;
    this->m_pkHead = pkItem->m_pkNext;
    if (this->m_pkHead)
        this->m_pkHead->m_pkPrev = nullptr;
    else
        this->m_pkTail = nullptr;

    T element = pkItem->m_element;
    DeleteItem(pkItem);
    --this->m_uiCount;
    return element;
}

template <class T>
T BSPointerListBase<T>::RemoveTail() {
    BSListItem<T> *pkItem = this->m_pkTail;
    this->m_pkTail = pkItem->m_pkPrev;
    if (this->m_pkTail)
        this->m_pkTail->m_pkNext = nullptr;
    else
        this->m_pkHead = nullptr;

    T element = pkItem->m_element;
    DeleteItem(pkItem);
    --this->m_uiCount;
    return element;
}

// Goes on to the next position.
template <class T>
T BSPointerListBase<T>::RemovePos(void *&arpPos) {
    BSListItem<T> *pkItem = static_cast<BSListItem<T> *>(arpPos);
    if (pkItem == this->m_pkHead) {
        arpPos = pkItem->m_pkNext;
        pkItem = this->m_pkHead;
        this->m_pkHead = pkItem->m_pkNext;
        if (this->m_pkHead)
            this->m_pkHead->m_pkPrev = nullptr;
        else
            this->m_pkTail = nullptr;
    } else if (pkItem == this->m_pkTail) {
        arpPos = nullptr;
        pkItem = this->m_pkTail;
        this->m_pkTail = pkItem->m_pkPrev;
        if (this->m_pkTail)
            this->m_pkTail->m_pkNext = nullptr;
        else
            this->m_pkHead = nullptr;
    } else {
        BSListItem<T> *pkPrev = pkItem->m_pkPrev;
        BSListItem<T> *pkNext = pkItem->m_pkNext;
        arpPos = pkNext;
        if (pkPrev)
            pkPrev->m_pkNext = pkNext;
        if (pkNext)
            pkNext->m_pkPrev = pkPrev;
    }

    T element = pkItem->m_element;
    DeleteItem(pkItem);
    --this->m_uiCount;
    return element;
}

template <class T>
void BSPointerListBase<T>::AddHead(const T &element) {
    BSListItem<T> *pkItem = NewItem();
    pkItem->m_element = element;
    this->AddNodeHead(pkItem);
}

template <class T>
void BSPointerListBase<T>::AddTail(const T &element) {
    BSListItem<T> *pkItem = NewItem();
    pkItem->m_element = element;
    this->AddNodeTail(pkItem);
}
