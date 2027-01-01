#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstfreelist.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/scrapheap.h"
#include <intrin.h>
#include <new>

// Queues that threads hand messages to each other with. The Try functions do not wait for another thread.
template <class T>
class BSTMessageQueue {
public:
    typedef T MessageType;

    BSTMessageQueue() {}
    virtual ~BSTMessageQueue() {}

    virtual bool Push(const T &aMessage) = 0;
    virtual bool TryPush(const T &aMessage) = 0;
    virtual bool Pop(T &aMessage) = 0;
    virtual bool TryPop(T &aMessage) = 0;

private:
    BSTMessageQueue(const BSTMessageQueue<T> &);
    const BSTMessageQueue<T> &operator=(const BSTMessageQueue<T> &);
};

// A queue with a lock. Derived classes say how the messages are kept.
template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    typedef T MessageType;

    BSTCommonMessageQueue() : uiLock(0) {}
    virtual ~BSTCommonMessageQueue() {}

    virtual bool Push(const T &aMessage);
    virtual bool TryPush(const T &aMessage);
    virtual bool Pop(T &aMessage);
    virtual bool TryPop(T &aMessage);

protected:
    bool TryLock() const;
    void Unlock() const;

private:
    virtual bool DoTryPush(const T &aMessage) { return false; }
    virtual bool DoTryPop(T &aMessage) { return false; }

    BSTCommonMessageQueue(const BSTCommonMessageQueue<T> &);
    const BSTCommonMessageQueue<T> &operator=(const BSTCommonMessageQueue<T> &);

    mutable unsigned int uiLock;
};

template <class T>
bool BSTCommonMessageQueue<T>::Push(const T &aMessage) {
    while (!TryLock())
        ;
    bool bPushed = DoTryPush(aMessage);
    Unlock();
    return bPushed;
}

template <class T>
bool BSTCommonMessageQueue<T>::Pop(T &aMessage) {
    while (!TryLock())
        ;
    bool bPopped = DoTryPop(aMessage);
    Unlock();
    return bPopped;
}

template <class T>
bool BSTCommonMessageQueue<T>::TryPush(const T &aMessage) {
    bool bPushed = false;
    if (TryLock()) {
        bPushed = DoTryPush(aMessage);
        Unlock();
    }
    return bPushed;
}

template <class T>
bool BSTCommonMessageQueue<T>::TryPop(T &aMessage) {
    bool bPopped = false;
    if (TryLock()) {
        bPopped = DoTryPop(aMessage);
        Unlock();
    }
    return bPopped;
}

template <class T>
bool BSTCommonMessageQueue<T>::TryLock() const {
    bool bLocked = _InterlockedCompareExchange((volatile long *)&uiLock, 1, 0) == 0;
    if (bLocked)
        _mm_mfence();
    return bLocked;
}

template <class T>
void BSTCommonMessageQueue<T>::Unlock() const {
    _mm_mfence();
    _InterlockedCompareExchange((volatile long *)&uiLock, 0, 1);
}

// A queue of at most Size messages, without locks.
template <class T, int Size>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T> {
public:
    typedef T MessageType;
    typedef BSTLocklessQueue::ObjMultiProdCons<T, Size, 0> LLQueueType;

    BSTCommonStaticMessageQueue();
    virtual ~BSTCommonStaticMessageQueue();

    virtual bool Push(const T &aMessage);
    virtual bool TryPush(const T &aMessage);
    virtual bool Pop(T &aMessage);
    virtual bool TryPop(T &aMessage);

    unsigned int QCount() const { return pLLQueue->GetNumQueuedElements(); }

    template <class Functor>
    void ForEach(Functor &aFunctor) const;

private:
    BSTCommonStaticMessageQueue(const BSTCommonStaticMessageQueue<T, Size> &);
    BSTCommonStaticMessageQueue<T, Size> &operator=(const BSTCommonStaticMessageQueue<T, Size> &);

    __declspec(align(128)) char QueueBuffer[sizeof(LLQueueType)];
    LLQueueType *pLLQueue;
};

template <class T, int Size>
BSTCommonStaticMessageQueue<T, Size>::BSTCommonStaticMessageQueue() {
    pLLQueue = new (QueueBuffer) LLQueueType;
}

template <class T, int Size>
BSTCommonStaticMessageQueue<T, Size>::~BSTCommonStaticMessageQueue() {
    pLLQueue = nullptr;
}

template <class T, int Size>
bool BSTCommonStaticMessageQueue<T, Size>::TryPush(const T &aMessage) {
    T *pMessage = pLLQueue->AllocObject();
    bool bPushed = pMessage != nullptr;
    if (bPushed)
        pLLQueue->Produce(new (pMessage) T(aMessage));
    return bPushed;
}

template <class T, int Size>
bool BSTCommonStaticMessageQueue<T, Size>::Push(const T &aMessage) {
    return BSTCommonStaticMessageQueue<T, Size>::TryPush(aMessage);
}

template <class T, int Size>
bool BSTCommonStaticMessageQueue<T, Size>::TryPop(T &aMessage) {
    T *pMessage = pLLQueue ? pLLQueue->Consume() : nullptr;
    bool bPopped = pMessage != nullptr;
    if (bPopped) {
        aMessage = *pMessage;
        pMessage->~T();
        pLLQueue->FreeObject(pMessage);
    }
    return bPopped;
}

template <class T, int Size>
bool BSTCommonStaticMessageQueue<T, Size>::Pop(T &aMessage) {
    return BSTCommonStaticMessageQueue<T, Size>::TryPop(aMessage);
}

// Takes each message out and puts it back at the end: the order is the same again after all of them.
template <class T, int Size>
template <class Functor>
void BSTCommonStaticMessageQueue<T, Size>::ForEach(Functor &aFunctor) const {
    int iCount = QCount();
    bool bContinue = true;
    for (; iCount && bContinue; --iCount) {
        T *pMessage = pLLQueue->Consume();
        bContinue = false;
        if (pMessage) {
            bContinue = aFunctor(*pMessage);
            pLLQueue->Produce(pMessage);
        }
    }

    bool bMore = true;
    while (iCount-- && bMore) {
        T *pMessage = pLLQueue->Consume();
        bMore = pMessage != nullptr;
        if (bMore)
            pLLQueue->Produce(pMessage);
    }
}

// A linked list, whose elements come from a free list.
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T> {
public:
    typedef T MessageType;
    typedef BSTFreeListElem<T> ElemType;

    BSTCommonLLMessageQueue() : pFreeList(nullptr), pHead(nullptr), ppTail(&pHead) {}
    BSTCommonLLMessageQueue(BSTFreeList<T> *apFreeList) : pFreeList(apFreeList), pHead(nullptr), ppTail(&pHead) {}
    virtual ~BSTCommonLLMessageQueue();

    void SetFreeList(BSTFreeList<T> *apFreeList) { pFreeList = apFreeList; }

    template <class Functor>
    void ForEach(Functor &aFunctor) const;

private:
    BSTCommonLLMessageQueue(const BSTCommonLLMessageQueue<T> &);
    const BSTCommonLLMessageQueue<T> &operator=(const BSTCommonLLMessageQueue<T> &);

    virtual bool DoTryPush(const T &aMessage);
    virtual bool DoTryPop(T &aMessage);

    BSTFreeList<T> *pFreeList;
    ElemType *pHead;
    ElemType **ppTail;
};

template <class T>
BSTCommonLLMessageQueue<T>::~BSTCommonLLMessageQueue() {
    T dummyMessage;
    while (this->TryPop(dummyMessage))
        ;
}

template <class T>
template <class Functor>
void BSTCommonLLMessageQueue<T>::ForEach(Functor &aFunctor) const {
    while (!this->TryLock())
        ;
    ElemType *pElem = pHead;
    while (pElem && aFunctor(pElem->Elem()) == BSContainer::Continue)
        pElem = pElem->pNext;
    this->Unlock();
}

template <class T>
bool BSTCommonLLMessageQueue<T>::DoTryPush(const T &aMessage) {
    ElemType *pElem = nullptr;
    if (pFreeList && pFreeList->Allocate(pElem, aMessage)) {
        if (!pHead)
            ppTail = &pHead;
        *ppTail = pElem;
        pElem->pNext = nullptr;
        ppTail = &pElem->pNext;
        return true;
    }
    return false;
}

template <class T>
bool BSTCommonLLMessageQueue<T>::DoTryPop(T &aMessage) {
    ElemType *pElem = pHead;
    if (pElem) {
        aMessage = pElem->Elem();
        pHead = pElem->pNext;
        pFreeList->Deallocate(pElem);
        return true;
    }
    return false;
}

template <class T>
struct BSScrapHeapQueueElem {
    typedef BSScrapHeapQueueElem<T> ElemType;

    BSScrapHeapQueueElem() : pNext(nullptr) {}
    ~BSScrapHeapQueueElem() {}

private:
    BSScrapHeapQueueElem(const BSScrapHeapQueueElem<T> &);
    const BSScrapHeapQueueElem<T> &operator=(const BSScrapHeapQueueElem<T> &);

public:
    BSScrapHeapQueueElem<T> *pNext;
    T Elem;
};

// A linked list, whose elements come from a scrap heap.
template <class T>
class BSTCommonScrapHeapMessageQueue : public BSTCommonMessageQueue<T> {
public:
    typedef T MessageType;
    typedef BSScrapHeapQueueElem<T> ElemType;

    BSTCommonScrapHeapMessageQueue() : pScrapHeap(nullptr), pHead(nullptr), ppTail(&pHead) {}
    BSTCommonScrapHeapMessageQueue(ScrapHeap *apScrapHeap) : pScrapHeap(apScrapHeap), pHead(nullptr), ppTail(&pHead) {}
    virtual ~BSTCommonScrapHeapMessageQueue();

    void SetScrapHeap(ScrapHeap *apScrapHeap) { pScrapHeap = apScrapHeap; }
    bool QEmpty() const { return pHead == nullptr; }

private:
    BSTCommonScrapHeapMessageQueue(const BSTCommonScrapHeapMessageQueue<T> &);
    const BSTCommonScrapHeapMessageQueue<T> &operator=(const BSTCommonScrapHeapMessageQueue<T> &);

    virtual bool DoTryPush(const T &aMessage);
    virtual bool DoTryPop(T &aMessage);

    ScrapHeap *pScrapHeap;
    ElemType *pHead;
    ElemType **ppTail;
};

template <class T>
BSTCommonScrapHeapMessageQueue<T>::~BSTCommonScrapHeapMessageQueue() {
    T dummyMessage;
    while (this->TryPop(dummyMessage))
        ;
}

template <class T>
bool BSTCommonScrapHeapMessageQueue<T>::DoTryPush(const T &aMessage) {
    ElemType *pElem = static_cast<ElemType *>(pScrapHeap->Allocate(sizeof(ElemType), 8));
    new (pElem) ElemType;
    pElem->Elem = aMessage;
    if (!pHead)
        ppTail = &pHead;
    *ppTail = pElem;
    pElem->pNext = nullptr;
    ppTail = &pElem->pNext;
    return true;
}

template <class T>
bool BSTCommonScrapHeapMessageQueue<T>::DoTryPop(T &aMessage) {
    ElemType *pElem = pHead;
    if (pElem) {
        aMessage = pElem->Elem;
        pHead = pElem->pNext;
        pElem->~ElemType();
        pScrapHeap->Deallocate(pElem);
        return true;
    }
    return false;
}
