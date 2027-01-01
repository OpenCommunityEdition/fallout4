#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <time.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include <new>
#include <stddef.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "Setting.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <float.h>
#include <cstdint>
#include <atomic>
#include "BSScrapArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "hkPlanarPrelude.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"
#include "hkMultiMap.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140ece9b0
// BGSInventoryList::ForEach<StatInventoryVisitor>   bgsinventorylist.h:147
namespace f4m_140ece9c0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ece9c0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140ece9c0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140ece9c0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ece9c0 {
    explicit ReadLockGuard140ece9c0(ReadWriteLock140ece9c0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140ece9c0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140ece9c0* lock;
};

struct Collection140ece9c0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ece9c0 lock;  // 78

    void BGSInventoryList_ForEach_3(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection140ece9c0::BGSInventoryList_ForEach_3(void* argument)
{
    ReadLockGuard140ece9c0 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_140ece9c0
