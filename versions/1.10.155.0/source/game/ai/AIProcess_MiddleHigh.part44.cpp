#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <type_traits>
#include "BSFaceGenAnimationData.h"
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <float.h>
#include "BSSimpleList.h"
#include "BSScrapArray.h"
#include <cstdint>
#include "BaseFormComponent.h"

// @f4 0x140e89bb0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<BGSInventoryList::CanUnequipObjectFunctor>   bstarray.h:688
namespace f4m_140e89bc0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t BGSInventoryList_CanUnequipObjectFunctor_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_17(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = BGSInventoryList_CanUnequipObjectFunctor_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e89bc0

// @f4 0x140e89c20
// BGSInventoryList::ForEach<BGSInventoryList::CanUnequipObjectFunctor>   bgsinventorylist.h:147
namespace f4m_140e89c30 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e89c30 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140e89c30* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140e89c30* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e89c30 {
    explicit ReadLockGuard140e89c30(ReadWriteLock140e89c30* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140e89c30() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140e89c30* lock;
};

struct Collection140e89c30 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e89c30 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_17(void* items, void* argument) throw();

// Run BSTArray_ForEach_17 on the items under the read lock.
void Collection140e89c30::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140e89c30 guard(&lock);
    BSTArray_ForEach_17(items, argument);
}
}   // namespace f4m_140e89c30

// @f4 0x140e89e80
// BGSInventoryList::ForEach<SetAmmoItemInfoFunctor>   bgsinventorylist.h:147
namespace f4m_140e89e90 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e89e90 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140e89e90* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140e89e90* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e89e90 {
    explicit ReadLockGuard140e89e90(ReadWriteLock140e89e90* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140e89e90() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140e89e90* lock;
};

struct Collection140e89e90 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e89e90 lock;  // 78

    void BGSInventoryList_ForEach_2(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_18(void* items, void* argument) throw();

// Run BSTArray_ForEach_18 on the items under the read lock.
void Collection140e89e90::BGSInventoryList_ForEach_2(void* argument)
{
    ReadLockGuard140e89e90 guard(&lock);
    BSTArray_ForEach_18(items, argument);
}
}   // namespace f4m_140e89e90
