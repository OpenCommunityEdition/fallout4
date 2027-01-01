#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include "BSTEventSink.h"

// @f4 0x141476870
// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,int>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_1c5c8b85905ee524e7d7e4692efa3706> >   bstarray.h:614
namespace f4m_141476880 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        const uint32_t uiTail = size - uiIndex - 1;
        const uint32_t uiMove = uiTail < 1 ? uiTail : 1;
        static_cast<T*>(Allocator::data)[uiIndex].~T();
        MoveItems(Allocator::data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object: intrusively counted, freed through the memory manager)
    class Object
    {
    public:
        ~Object();
        unsigned int DecRef();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pPtr;
};

typedef BSTTuple<BSTSmartPointer<BSScript::Object>, int> TrackedStatTarget;   // a script object and the stat value it waits for

// `anonymous namespace'::DispatchTrackedStatsEvent
void DispatchTrackedStatsEvent_f(const TrackedStatTarget& arTarget, void* apStatData, int aiStatValue, void* apDispatchData);

// The lambda in BGSGameScriptTrackedStatsEventHandler.cpp that sends the event to the targets the stat value has
// reached and drops them (names of the captures assumed).
class lambda_1c5c8b85905ee524e7d7e4692efa3706
{
public:
    BSContainer::ForEachResult operator()(const TrackedStatTarget& arTarget, bool& rbRemove) const
    {
        rbRemove = iStatValue >= arTarget.second;
        if (rbRemove)
            DispatchTrackedStatsEvent_f(arTarget, pStatData, iStatValue, pDispatchData);
        return BSContainer::Continue;
    }

    void* pStatData;
    int iStatValue;
    void* pDispatchData;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x141476880
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<TrackedStatTarget>::ConditionalRemove<lambda_1c5c8b85905ee524e7d7e4692efa3706>(const lambda_1c5c8b85905ee524e7d7e4692efa3706& aFunctor, bool abRemoveFast);
}   // namespace f4m_141476880
