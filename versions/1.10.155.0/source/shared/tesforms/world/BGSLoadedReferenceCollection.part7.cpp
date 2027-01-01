#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <intrin.h>

// @f4 0x14037b7b0
// BGSInventoryList::ForEach<FindObjectIterator>   bgsinventorylist.h:147
namespace f4m_14037b7c0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14037b7c0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock14037b7c0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock14037b7c0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14037b7c0 {
    explicit ReadLockGuard14037b7c0(ReadWriteLock14037b7c0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard14037b7c0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock14037b7c0* lock;
};

struct Collection14037b7c0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14037b7c0 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection14037b7c0::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard14037b7c0 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_14037b7c0
