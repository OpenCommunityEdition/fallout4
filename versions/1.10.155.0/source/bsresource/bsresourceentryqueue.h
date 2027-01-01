#pragma once
#include <intrin.h>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bsnonreentrantspinlock.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsresource\\BSResourceEntryQueue.h"

namespace BSResource {

// A queue of entries, which are linked through their pNext.
template <class T>
struct EntryQueue {
public:
    EntryQueue() : pHead(0), ppTail(&pHead) {}
    ~EntryQueue() { BSASSERT(42, pHead == 0, "Destruction of non-empty queue"); }

    void Push(T *apEntry);
    void Join(T *apHead, T **appTail);
    bool Pop(T *&arpEntry);
    bool LoosePeek() const { return pHead != 0; }
    bool PopAll(T *&arpHead, T **&arppTail);

private:
    EntryQueue(const EntryQueue<T> &);
    const EntryQueue<T> &operator=(const EntryQueue<T> &);

    BSNonReentrantSpinLock Lock;
    T *pHead;
    T **ppTail;
};

template <class T>
void EntryQueue<T>::Push(T *apEntry) {
    if (apEntry) {
        BSASSERT(50, apEntry->pNext == 0, "Trying to push already queued entry");
        BSAutoLock<BSNonReentrantSpinLock, BSAutoLockDefaultPolicy> lock(Lock);
        *ppTail = apEntry;
        ppTail = &apEntry->pNext;
    }
}

template <class T>
void EntryQueue<T>::Join(T *apHead, T **appTail) {
    if (apHead) {
        BSAutoLock<BSNonReentrantSpinLock, BSAutoLockDefaultPolicy> lock(Lock);
        *ppTail = apHead;
        ppTail = appTail;
    }
}

template <class T>
bool EntryQueue<T>::Pop(T *&arpEntry) {
    BSAutoLock<BSNonReentrantSpinLock, BSAutoLockDefaultPolicy> lock(Lock);
    bool bResult;
    T *pEntry = pHead;
    if (pEntry) {
        arpEntry = pEntry;
        pHead = pEntry->pNext;
        pEntry->pNext = 0;
        bResult = true;
        if (!pHead)
            ppTail = &pHead;
    } else {
        bResult = false;
    }
    return bResult;
}

template <class T>
bool EntryQueue<T>::PopAll(T *&arpHead, T **&arppTail) {
    bool bResult = false;
    BSAutoLock<BSNonReentrantSpinLock, BSAutoLockDefaultPolicy> lock(Lock);
    if (pHead) {
        arpHead = pHead;
        arppTail = ppTail;
        pHead = 0;
        ppTail = &pHead;
        bResult = true;
    }
    return bResult;
}

// Queues by the step in which their entries are due. Each Process takes the bucket of the current step and goes on to the next.
template <class T, int BUCKETS>
struct EntryBucketQueue {
public:
    typedef EntryQueue<T> QueueType;

private:
    unsigned int UpdateStep() {
        unsigned int uiOld;
        do {
            uiOld = uiStep;
        } while (_InterlockedCompareExchange(reinterpret_cast<volatile long *>(&uiStep), (uiOld + 1) & (BUCKETS - 1), uiOld) != uiOld);
        return uiOld;
    }

public:
    EntryBucketQueue() : uiStep(0) {}
    ~EntryBucketQueue() {}

    void PushAbsolute(T *apEntry, unsigned int auiBucket) { Buckets[auiBucket & (BUCKETS - 1)].Push(apEntry); }
    void JoinAbsolute(T *apHead, T **appTail, unsigned int auiBucket) { Buckets[auiBucket & (BUCKETS - 1)].Join(apHead, appTail); }

    void Push(T *apEntry, unsigned int auiStepDelay) { PushAbsolute(apEntry, uiStep + auiStepDelay); }
    void Join(T *apHead, T **appTail, unsigned int auiStepDelay) { JoinAbsolute(apHead, appTail, uiStep + auiStepDelay); }

    template <class FunctorType>
    void Process(const FunctorType &aFunctor);
    template <class FunctorType>
    void LooseProcessAbsolute(unsigned int auiBucket, const FunctorType &aFunctor);

    void MergeBucketsFromTo(unsigned int auiFrom, unsigned int auiTo) {
        MergeBucketsFromToAbsolute((uiStep + auiFrom) & (BUCKETS - 1), (uiStep + auiTo) & (BUCKETS - 1));
    }
    void MergeBucketsFromToAbsolute(unsigned int auiFrom, unsigned int auiTo);

private:
    EntryBucketQueue(const EntryBucketQueue<T, BUCKETS> &);
    const EntryBucketQueue<T, BUCKETS> &operator=(const EntryBucketQueue<T, BUCKETS> &);

    QueueType Buckets[BUCKETS];
    volatile unsigned int uiStep;
};

template <class T, int BUCKETS>
template <class FunctorType>
void EntryBucketQueue<T, BUCKETS>::Process(const FunctorType &aFunctor) {
    unsigned int uiCurrent = UpdateStep();
    QueueType &queue = Buckets[uiCurrent];
    T *pEntry = 0;
    while (queue.Pop(pEntry))
        aFunctor(pEntry, uiCurrent);
}

template <class T, int BUCKETS>
template <class FunctorType>
void EntryBucketQueue<T, BUCKETS>::LooseProcessAbsolute(unsigned int auiBucket, const FunctorType &aFunctor) {
    BSASSERT(315, auiBucket < BUCKETS, "Invalid bucket index.");
    QueueType &queue = Buckets[auiBucket];
    if (queue.LoosePeek()) {
        T *pEntry = 0;
        while (queue.Pop(pEntry))
            aFunctor(pEntry);
    }
}

template <class T, int BUCKETS>
void EntryBucketQueue<T, BUCKETS>::MergeBucketsFromToAbsolute(unsigned int auiFrom, unsigned int auiTo) {
    BSASSERT(378, auiFrom < BUCKETS, "Invalid bucket index.");
    BSASSERT(379, auiTo < BUCKETS, "Invalid bucket index.");
    if (auiFrom > auiTo) {
        unsigned int uiCount = auiFrom - auiTo;
        BSASSERT(383, uiCount < BUCKETS, "Merge buckets overflow");
        QueueType &dest = Buckets[auiTo];
        unsigned int uiBucket = 0;
        while (uiCount--) {
            T *pHead = 0;
            T **ppTail = 0;
            BSASSERT(390, uiBucket < BUCKETS - 1, "Merge buckets overflow");
            if (Buckets[++uiBucket].PopAll(pHead, ppTail))
                dest.Join(pHead, ppTail);
        }
    }
}

}  // namespace BSResource
