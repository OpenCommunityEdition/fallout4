#pragma once
#include "bscore/bstlist.h"

template <class T, template <class> class Allocator>
BSTList<T, Allocator>::BSTList() : pList(nullptr) {}

template <class T, template <class> class Allocator>
BSTList<T, Allocator>::BSTList(const BSTList<T, Allocator> &arOther) : pList(nullptr) {
    for (ConstIterator i = arOther.Begin(); i != arOther.End(); ++i)
        AddBack(*i);
}

template <class T, template <class> class Allocator>
const BSTList<T, Allocator> &BSTList<T, Allocator>::operator=(const BSTList<T, Allocator> &arOther) {
    if (&arOther != this) {
        Clear();
        for (ConstIterator i = arOther.Begin(); i != arOther.End(); ++i)
            AddBack(*i);
    }
    return *this;
}

template <class T, template <class> class Allocator>
BSTList<T, Allocator>::~BSTList() {
    Clear();
    if (pList)
        DestroyList();
}

template <class T, template <class> class Allocator>
bool BSTList<T, Allocator>::AddFront() {
    if (!pList)
        CreateList();
    if (pList) {
        BSTListNode<T> *pNode = CreateNode();
        if (pNode) {
            AddFront(pNode);
            return true;
        }
    }
    return false;
}

template <class T, template <class> class Allocator>
bool BSTList<T, Allocator>::AddFront(const T &aItem) {
    if (!pList)
        CreateList();
    if (pList) {
        BSTListNode<T> *pNode = CreateNode(aItem);
        if (pNode) {
            AddFront(pNode);
            return true;
        }
    }
    return false;
}

template <class T, template <class> class Allocator>
bool BSTList<T, Allocator>::AddBack() {
    if (!pList)
        CreateList();
    if (pList) {
        BSTListNode<T> *pNode = CreateNode();
        if (pNode) {
            AddBack(pNode);
            return true;
        }
    }
    return false;
}

template <class T, template <class> class Allocator>
bool BSTList<T, Allocator>::AddBack(const T &aItem) {
    if (!pList)
        CreateList();
    if (pList) {
        BSTListNode<T> *pNode = CreateNode(aItem);
        if (pNode) {
            AddBack(pNode);
            return true;
        }
    }
    return false;
}

template <class T, template <class> class Allocator>
typename BSTList<T, Allocator>::ConstIterator BSTList<T, Allocator>::Begin() const {
    if (pList)
        return ConstIterator(pList->pNext);
    return ConstIterator(nullptr);
}

template <class T, template <class> class Allocator>
typename BSTList<T, Allocator>::Iterator BSTList<T, Allocator>::Begin() {
    if (pList)
        return Iterator(pList->pNext);
    return Iterator(nullptr);
}

template <class T, template <class> class Allocator>
typename BSTList<T, Allocator>::ConstIterator BSTList<T, Allocator>::End() const {
    return ConstIterator(pList);
}

template <class T, template <class> class Allocator>
typename BSTList<T, Allocator>::Iterator BSTList<T, Allocator>::End() {
    return Iterator(pList);
}

template <class T, template <class> class Allocator>
typename BSTList<T, Allocator>::ConstIterator BSTList<T, Allocator>::RBegin() const {
    if (pList)
        return ConstIterator(pList->pPrev);
    return ConstIterator(nullptr);
}

template <class T, template <class> class Allocator>
typename BSTList<T, Allocator>::Iterator BSTList<T, Allocator>::RBegin() {
    if (pList)
        return Iterator(pList->pPrev);
    return Iterator(nullptr);
}

template <class T, template <class> class Allocator>
typename BSTList<T, Allocator>::ConstIterator BSTList<T, Allocator>::REnd() const {
    return ConstIterator(pList);
}

template <class T, template <class> class Allocator>
typename BSTList<T, Allocator>::Iterator BSTList<T, Allocator>::REnd() {
    return Iterator(pList);
}

template <class T, template <class> class Allocator>
const T &BSTList<T, Allocator>::GetAt(ConstIterator aWhere) const {
    return *aWhere;
}

template <class T, template <class> class Allocator>
void BSTList<T, Allocator>::SetAt(Iterator aWhere, const T &aItem) {
    *aWhere = aItem;
}

template <class T, template <class> class Allocator>
const T &BSTList<T, Allocator>::GetFirst() const {
    return pList->pNext->Data;
}

template <class T, template <class> class Allocator>
const T &BSTList<T, Allocator>::GetLast() const {
    return pList->pPrev->Data;
}

template <class T, template <class> class Allocator>
void BSTList<T, Allocator>::SetFirst(const T &aItem) {
    pList->pNext->Data = aItem;
}

template <class T, template <class> class Allocator>
void BSTList<T, Allocator>::SetLast(const T &aItem) {
    pList->pPrev->Data = aItem;
}

template <class T, template <class> class Allocator>
typename BSTList<T, Allocator>::Iterator BSTList<T, Allocator>::Insert(Iterator aBefore) {
    BSTListNode<T> *pNode = CreateNode();
    if (pNode)
        Insert(pNode, aBefore.pCurrent);
    return Iterator(pNode);
}

template <class T, template <class> class Allocator>
typename BSTList<T, Allocator>::Iterator BSTList<T, Allocator>::Insert(Iterator aBefore, const T &aItem) {
    BSTListNode<T> *pNode = CreateNode(aItem);
    if (pNode)
        Insert(pNode, aBefore.pCurrent);
    return Iterator(pNode);
}

template <class T, template <class> class Allocator>
typename BSTList<T, Allocator>::Iterator BSTList<T, Allocator>::RemoveAt(Iterator aWhere) {
    BSTListNode<T> *pNode = aWhere.pCurrent;
    BSTListNode<T> *pNextNode = pNode->pNext;
    Remove(pNode);
    DeleteNode(pNode);
    return Iterator(pNextNode);
}

template <class T, template <class> class Allocator>
void BSTList<T, Allocator>::RemoveFirst() {
    BSTListNode<T> *pNode = pList->pNext;
    Remove(pNode);
    DeleteNode(pNode);
}

template <class T, template <class> class Allocator>
void BSTList<T, Allocator>::RemoveLast() {
    BSTListNode<T> *pNode = pList->pPrev;
    Remove(pNode);
    DeleteNode(pNode);
}

template <class T, template <class> class Allocator>
void BSTList<T, Allocator>::Clear() {
    if (pList) {
        BSTListNode<T> *pNode = pList->pNext;
        while (pNode != pList) {
            BSTListNode<T> *pNextNode = pNode->pNext;
            DeleteNode(pNode);
            pNode = pNextNode;
        }
        pList->pPrev = pList;
        pList->pNext = pList;
    }
}

template <class T, template <class> class Allocator>
bool BSTList<T, Allocator>::QEmpty() const {
    return !pList || pList->pNext == pList;
}

template <class T, template <class> class Allocator>
unsigned int BSTList<T, Allocator>::ComputeSize() const {
    unsigned int uiSize = 0;
    if (pList) {
        for (BSTListNode<T> *pNode = pList->pNext; pNode != pList; pNode = pNode->pNext)
            ++uiSize;
    }
    return uiSize;
}

template <class T, template <class> class Allocator>
bool BSTList<T, Allocator>::CreateList() {
    pList = AllocatorType::Allocate();
    if (pList) {
        pList->pNext = pList;
        pList->pPrev = pList;
    }
    return pList != nullptr;
}

template <class T, template <class> class Allocator>
void BSTList<T, Allocator>::DestroyList() {
    AllocatorType::Deallocate(pList);
    pList = nullptr;
}

template <class T, template <class> class Allocator>
BSTListNode<T> *BSTList<T, Allocator>::CreateNode() {
    BSTListNode<T> *pNode = AllocatorType::Allocate();
    if (pNode)
        pNode->ConstructT();
    return pNode;
}

template <class T, template <class> class Allocator>
BSTListNode<T> *BSTList<T, Allocator>::CreateNode(const T &aP0) {
    BSTListNode<T> *pNode = AllocatorType::Allocate();
    if (pNode)
        pNode->ConstructT(aP0);
    return pNode;
}

template <class T, template <class> class Allocator>
void BSTList<T, Allocator>::DeleteNode(BSTListNode<T> *apNode) {
    apNode->DestroyT();
    AllocatorType::Deallocate(apNode);
}

template <class T, template <class> class Allocator>
void BSTList<T, Allocator>::AddFront(BSTListNode<T> *apNode) {
    apNode->pNext = pList->pNext;
    apNode->pPrev = pList;
    pList->pNext->pPrev = apNode;
    pList->pNext = apNode;
}

template <class T, template <class> class Allocator>
void BSTList<T, Allocator>::AddBack(BSTListNode<T> *apNode) {
    apNode->pNext = pList;
    apNode->pPrev = pList->pPrev;
    pList->pPrev->pNext = apNode;
    pList->pPrev = apNode;
}

template <class T, template <class> class Allocator>
void BSTList<T, Allocator>::Insert(BSTListNode<T> *apNode, BSTListNode<T> *apBeforeNode) {
    apNode->pNext = apBeforeNode;
    apNode->pPrev = apBeforeNode->pPrev;
    apBeforeNode->pPrev->pNext = apNode;
    apBeforeNode->pPrev = apNode;
}

template <class T, template <class> class Allocator>
void BSTList<T, Allocator>::Remove(BSTListNode<T> *apNode) {
    apNode->pPrev->pNext = apNode->pNext;
    apNode->pNext->pPrev = apNode->pPrev;
    apNode->pPrev = nullptr;
    apNode->pNext = nullptr;
}

template <class T>
BSTListNode<T> *BSTListHeapAllocator<T>::Allocate() {
    return static_cast<BSTListNode<T> *>(MemoryManager::Instance().Allocate(sizeof(BSTListNode<T>)));
}

template <class T>
void BSTListHeapAllocator<T>::Deallocate(BSTListNode<T> *apNode) {
    MemoryManager::Instance().Deallocate(apNode);
}

template <class T>
BSTListConstIterator<T>::BSTListConstIterator() : pCurrent(nullptr) {}

template <class T>
BSTListConstIterator<T>::~BSTListConstIterator() {}

template <class T>
BSTListConstIterator<T>::BSTListConstIterator(const BSTListConstIterator<T> &aCIt) : pCurrent(aCIt.pCurrent) {}

template <class T>
const BSTListConstIterator<T> &BSTListConstIterator<T>::operator=(const BSTListConstIterator<T> &aCIt) {
    pCurrent = aCIt.pCurrent;
    return *this;
}

template <class T>
bool BSTListConstIterator<T>::operator==(const BSTListConstIterator<T> &aCIt) const {
    return pCurrent == aCIt.pCurrent;
}

template <class T>
bool BSTListConstIterator<T>::operator!=(const BSTListConstIterator<T> &aCIt) const {
    return pCurrent != aCIt.pCurrent;
}

template <class T>
const T &BSTListConstIterator<T>::operator*() const {
    return pCurrent->Data;
}

template <class T>
const T *BSTListConstIterator<T>::operator->() const {
    return &pCurrent->Data;
}

template <class T>
BSTListConstIterator<T> &BSTListConstIterator<T>::operator++() {
    pCurrent = pCurrent->pNext;
    return *this;
}

template <class T>
BSTListConstIterator<T> &BSTListConstIterator<T>::operator--() {
    pCurrent = pCurrent->pPrev;
    return *this;
}

template <class T>
BSTListConstIterator<T>::BSTListConstIterator(BSTListNode<T> *apCurrent) : pCurrent(apCurrent) {}

template <class T>
BSTListIterator<T>::BSTListIterator() {}

template <class T>
BSTListIterator<T>::~BSTListIterator() {}

template <class T>
BSTListIterator<T>::BSTListIterator(const BSTListIterator<T> &aIt) : BSTListConstIterator<T>(aIt) {}

template <class T>
const BSTListIterator<T> &BSTListIterator<T>::operator=(const BSTListIterator<T> &aIt) {
    BSTListConstIterator<T>::operator=(aIt);
    return *this;
}

template <class T>
T &BSTListIterator<T>::operator*() const {
    return this->pCurrent->Data;
}

template <class T>
T *BSTListIterator<T>::operator->() const {
    return &this->pCurrent->Data;
}

template <class T>
BSTListIterator<T> &BSTListIterator<T>::operator++() {
    this->pCurrent = this->pCurrent->pNext;
    return *this;
}

template <class T>
BSTListIterator<T> &BSTListIterator<T>::operator--() {
    this->pCurrent = this->pCurrent->pPrev;
    return *this;
}

template <class T>
BSTListIterator<T>::BSTListIterator(BSTListNode<T> *apCurrent) : BSTListConstIterator<T>(apCurrent) {}

template <class T>
void BSTListNode<T>::ConstructT() {
    new (&Data) T;
}

template <class T>
void BSTListNode<T>::ConstructT(const T &aP0) {
    new (&Data) T(aP0);
}

template <class T>
void BSTListNode<T>::DestroyT() {
    Data.~T();
}
