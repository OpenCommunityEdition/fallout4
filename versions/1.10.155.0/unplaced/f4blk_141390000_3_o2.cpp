#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "BaseFormComponent.h"
#include <type_traits>


// 1.10.163: 0x1413938e0
namespace f4m_1413938e0 {
// Each element is tested against two values carried by the caller's context.
int FUN_141393a70(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_1413938e0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_141393a70(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1413938e0

// 1.10.163: 0x141393960
namespace f4m_141393960 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    char GetQuickkeyIndex() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Clears the quick key index when one stack of the item uses it.
struct ClearUsedQuickkeyFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (arStack.spExtra->GetQuickkeyIndex() == rcIndex)
            rcIndex = -1;
        return rcIndex == -1 ? BSContainer::Stop : BSContainer::Continue;
    }

    char& rcIndex;
};

// The lambda in BGSActorBindings.cpp that checks whether a quick key is free (it clears the index when a stack uses it).
class lambda_8d3d776e83064d999a207615cffbdb36
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        const ClearUsedQuickkeyFunctor kStackFunctor = { rcQuickkeyIndex };
        arItem.ForEachStack(kStackFunctor);
        return rcQuickkeyIndex != -1 ? BSContainer::Continue : BSContainer::Stop;
    }

    char& rcQuickkeyIndex;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x141393960
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<lambda_8d3d776e83064d999a207615cffbdb36>(
    const lambda_8d3d776e83064d999a207615cffbdb36& functor) const;
}   // namespace f4m_141393960

// 1.10.163: 0x141393a20
namespace f4m_141393a20 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock141393a20 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock141393a20* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock141393a20* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard141393a20 {
    explicit ReadLockGuard141393a20(ReadWriteLock141393a20* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard141393a20() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock141393a20* lock;
};

struct Collection141393a20 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock141393a20 lock;  // 78

    void FUN_141393a20(void* argument);
};
// Work on the items with `argument`.
void FUN_141393960(void* items, void* argument) throw();

// Run FUN_141393960 on the items under the read lock.
void Collection141393a20::FUN_141393a20(void* argument)
{
    ReadLockGuard141393a20 guard(&lock);
    FUN_141393960(items, argument);
}
}   // namespace f4m_141393a20
