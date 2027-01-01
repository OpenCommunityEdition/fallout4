#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include "Actor.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"

// @f4 0x14070e1a0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<GetObjectbyPackObjTypeFunctor>   bstarray.h:688
namespace f4m_14070e1b0 {
// A 16-byte element of the visited array.
struct VisitedPair14070e1b0 {
    void* first;
    void* second;
};

struct VisitedPairArray14070e1b0 {
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    struct Iterator {
        VisitedPair14070e1b0* current;
        Iterator(VisitedPair14070e1b0* at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        VisitedPair14070e1b0* operator*() const { return current; }
    };

    Iterator begin() { return Iterator(itemCount.size == 0 ? 0 : static_cast<VisitedPair14070e1b0*>(items.data)); }
    Iterator end()
    {
        return Iterator(itemCount.size == 0 ? 0 : static_cast<VisitedPair14070e1b0*>(items.data) + itemCount.size);
    }
};

int GetObjectbyPackObjTypeFunctor_op_call(void* visitor, VisitedPair14070e1b0* item);

// src: reasoned name (passes each element to the visitor; stops at the first result other than continue)
int BSTArray_ForEach_2(VisitedPairArray14070e1b0* array, void* visitor)
{
    int result = 1;
    for (VisitedPairArray14070e1b0::Iterator it = array->begin(), end = array->end(); it != end; ++it) {
        result = GetObjectbyPackObjTypeFunctor_op_call(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14070e1b0

// @f4 0x14070e210
// BGSInventoryList::ForEach<GetObjectbyPackObjTypeFunctor>   bgsinventorylist.h:147
namespace f4m_14070e220 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14070e220 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock14070e220* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock14070e220* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14070e220 {
    explicit ReadLockGuard14070e220(ReadWriteLock14070e220* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard14070e220() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock14070e220* lock;
};

struct Collection14070e220 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14070e220 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_2(void* items, void* argument) throw();

// Run BSTArray_ForEach_2 on the items under the read lock.
void Collection14070e220::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard14070e220 guard(&lock);
    BSTArray_ForEach_2(items, argument);
}
}   // namespace f4m_14070e220
