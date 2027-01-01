#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bssafesleep.h"
#include <intrin.h>
#include <string.h>

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSTLocklessQueue.h"

// Queues of pointers in a ring, which several threads use without locks. Size is a power of two.
namespace BSTLocklessQueue {

inline int LocklessQueueSize(int aiStart, int aiEnd, int aiSize) {
    BSASSERT(59, (aiSize & (aiSize - 1)) == 0 && aiSize > 0, "ISPOWEROFTWO( aiSize )");
    int iStart = aiStart & (aiSize - 1);
    int iEnd = aiEnd & (aiSize - 1);
    return iEnd >= iStart ? iEnd - iStart : iEnd - iStart + aiSize;
}

// For one thread that adds and one that takes.
template <class T, int Size>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() { Clear(); }

    void Clear() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }

    bool IsEmpty() const { return uiQueueStart == uiQueueEnd; }
    int GetNumElements() const { return LocklessQueueSize(uiQueueStart, uiQueueEnd, Size); }

    // Waits while the queue is full.
    void Add(T *element) {
        BSSafeSleep sleeper;
        while ((uiQueueEnd + 1) % Size == uiQueueStart % Size)
            sleeper.Sleep();
        QueueA[uiQueueEnd] = element;
        _mm_mfence();
        uiQueueEnd = (uiQueueEnd + 1) % Size;
    }

    bool TryAdd(T *element) {
        if ((uiQueueEnd + 1) % Size == uiQueueStart % Size)
            return false;
        QueueA[uiQueueEnd] = element;
        _mm_mfence();
        uiQueueEnd = (uiQueueEnd + 1) % Size;
        return true;
    }

    // The first pointer, or nullptr when the queue is empty.
    T *Next() {
        if (IsEmpty())
            return nullptr;
        T *pElement = QueueA[uiQueueStart];
        uiQueueStart = (uiQueueStart + 1) % Size;
        _mm_mfence();
        return pElement;
    }

private:
    T *QueueA[Size];
    __declspec(align(128)) volatile unsigned int uiQueueStart;
    __declspec(align(128)) volatile unsigned int uiQueueEnd;
};

// For any number of threads. A slot is allocated before its pointer is there, and read before it is free again: uiQueueEnd and
// uiQueueFetched follow uiQueueAlloced and uiQueueStart when that is done.
template <class T, int Size, int SyncType>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() { Clear(); }

    void Clear() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }

    bool IsEmpty() const { return uiQueueStart == uiQueueEnd; }
    int GetNumElements() const { return LocklessQueueSize(uiQueueStart, uiQueueEnd, Size); }

    void Sync(BSIntToType<0>) {}
    void Sync(BSIntToType<1>) { _mm_mfence(); }

    // Waits while the queue is full.
    void Add(T *apElement) {
        unsigned int uiSlot = uiQueueAlloced;
        for (;;) {
            if ((uiSlot + 1) % Size == uiQueueFetched % Size)
                ::Sleep(0);
            else if (CAS(uiQueueAlloced, uiSlot, uiSlot + 1))
                break;
            uiSlot = uiQueueAlloced;
        }
        BSASSERT(235, !QueueA[uiSlot % Size], "Spot already taken in queue.");
        QueueA[uiSlot % Size] = apElement;
        Sync(BSIntToType<SyncType>());

        unsigned int uiEnd = uiQueueEnd;
        while (QueueA[uiEnd % Size] && uiQueueEnd != uiQueueAlloced) {
            if (!CAS(uiQueueEnd, uiEnd, uiEnd + 1))
                break;
            uiEnd = uiQueueEnd;
        }
    }

    bool TryAdd(T *apElement) {
        unsigned int uiSlot = uiQueueAlloced;
        for (;;) {
            if ((uiSlot + 1) % Size == uiQueueFetched % Size)
                return false;
            if (CAS(uiQueueAlloced, uiSlot, uiSlot + 1))
                break;
            uiSlot = uiQueueAlloced;
        }
        BSASSERT(269, !QueueA[uiSlot % Size], "Spot already taken in queue.");
        QueueA[uiSlot % Size] = apElement;
        Sync(BSIntToType<SyncType>());

        unsigned int uiEnd = uiQueueEnd;
        while (QueueA[uiEnd % Size] && uiQueueEnd != uiQueueAlloced) {
            if (!CAS(uiQueueEnd, uiEnd, uiEnd + 1))
                break;
            uiEnd = uiQueueEnd;
        }
        return true;
    }

    // The first pointer, or nullptr when the queue is empty.
    T *Next() {
        unsigned int uiSlot = uiQueueStart;
        for (;;) {
            if (uiSlot == uiQueueEnd)
                return nullptr;
            if (CAS(uiQueueStart, uiSlot, uiSlot + 1))
                break;
            uiSlot = uiQueueStart;
        }
        T *pElement = QueueA[uiSlot % Size];
        QueueA[uiSlot % Size] = nullptr;
        Sync(BSIntToType<SyncType>());

        unsigned int uiFetched = uiQueueFetched;
        while (!QueueA[uiQueueFetched % Size] && uiQueueFetched != uiQueueStart) {
            if (!CAS(uiQueueFetched, uiFetched, uiFetched + 1))
                break;
            uiFetched = uiQueueFetched;
        }
        return pElement;
    }

private:
    static __forceinline bool CAS(volatile unsigned int &aruiValue, unsigned int auiExpected, unsigned int auiNew) {
        return _InterlockedCompareExchange((volatile long *)&aruiValue, auiNew, auiExpected) == (long)auiExpected;
    }

    T *QueueA[Size];
    __declspec(align(128)) volatile unsigned int uiQueueStart;
    __declspec(align(128)) volatile unsigned int uiQueueFetched;
    __declspec(align(128)) volatile unsigned int uiQueueEnd;
    __declspec(align(128)) volatile unsigned int uiQueueAlloced;
};

// A queue of objects with the objects themselves: one queue has those in use, and another the free ones.
template <class PtrQueue, class T, int Size, int SyncType>
class ObjQueueBase {
public:
    T *AllocObject() { return Free.Next(); }
    void FreeObject(T *apObj) { Free.Add(apObj); }
    void Produce(T *apObj) { Queued.Add(apObj); }
    T *Consume() { return Queued.Next(); }

    bool AllocAndProduce(const T &apObj) {
        T *pObj = AllocObject();
        if (!pObj)
            return false;
        *pObj = apObj;
        Produce(pObj);
        return true;
    }

    int GetNumQueuedElements() const { return Queued.GetNumElements(); }
    int GetNumFreeElements() const { return Free.GetNumElements(); }

    unsigned int QObjectIndex(const T *apObj) const {
        BSASSERT(377, apObj >= ObjectA && apObj <= ObjectA + (Size - 1), "apObj >= ObjectA && apObj <= ObjectA + (NUM_ELEMENTS - 1)");
        return static_cast<unsigned int>(apObj - ObjectA);
    }

private:
    // Only the two classes below make one.
    template <class U, int N>
    friend class ObjSingleProdCons;
    template <class U, int N, int Sync>
    friend class ObjMultiProdCons;

    ObjQueueBase() : Queued(PtrQueue()), Free(PtrQueue()) {
        for (int i = 0; i < Size; ++i)
            Free.Add(&ObjectA[i]);
    }

    T ObjectA[Size];
    PtrQueue Queued;
    PtrQueue Free;
};

template <class T, int Size>
class ObjSingleProdCons : public ObjQueueBase<PtrSingleProdCons<T, Size * 2>, T, Size, 0> {
};

template <class T, int Size, int SyncType>
class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, Size * 2, SyncType>, T, Size, SyncType> {
};

}  // namespace BSTLocklessQueue
