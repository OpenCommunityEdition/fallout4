#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x14030b540
// BGSInventoryList::ForEach<GatherKeysFunctor>   bgsinventorylist.h:147
namespace f4m_14030b550 {
struct BSReadWriteLock_14030b550
{
    void BSReadWriteLock_LockForRead() throw(); // locks for reading
    void BSReadWriteLock_UnlockRead() throw(); // unlocks for reading

    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker_14030b550
{
    ReadLocker_14030b550(BSReadWriteLock_14030b550* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~ReadLocker_14030b550()
    {
        if (lock)
        {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock_14030b550* lock;
};

struct Table_14030b550
{
    void BSTArray_ForEach(void* argument) throw(); // the unlocked operation
};

struct Owner_14030b550
{
    void BGSInventoryList_ForEach(void* argument);

    uint8_t                   unk00[0x58];
    Table_14030b550           table; // 0x58
    uint8_t                   unk59[0x1F];
    BSReadWriteLock_14030b550 lock;  // 0x78
};

// Runs the table operation under the read lock.
void Owner_14030b550::BGSInventoryList_ForEach(void* argument)
{
    ReadLocker_14030b550 locker(&lock);
    table.BSTArray_ForEach(argument);
}
}   // namespace f4m_14030b550
