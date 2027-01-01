#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"

// @f4 0x140e32b90
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<AIProcessPriv::AddIfHelper>   bstarray.h:688
namespace f4m_140e32ba0 {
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

uint32_t AIProcessPriv_AddIfHelper_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_4(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = AIProcessPriv_AddIfHelper_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e32ba0

// @f4 0x140e32c00
// BGSInventoryList::ForEach<AIProcessPriv::AddIfHelper>   bgsinventorylist.h:147
namespace f4m_140e32c10 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e32c10 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140e32c10* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140e32c10* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e32c10 {
    explicit ReadLockGuard140e32c10(ReadWriteLock140e32c10* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140e32c10() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140e32c10* lock;
};

struct Collection140e32c10 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e32c10 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_4(void* items, void* argument) throw();

// Run BSTArray_ForEach_4 on the items under the read lock.
void Collection140e32c10::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140e32c10 guard(&lock);
    BSTArray_ForEach_4(items, argument);
}
}   // namespace f4m_140e32c10

// @f4 0x140e32c50
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<BuildMultiTargetObjectListFunctor>   bstarray.h:688
namespace f4m_140e32c60 {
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

uint32_t BuildMultiTargetObjectListFunctor_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_5(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = BuildMultiTargetObjectListFunctor_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e32c60
