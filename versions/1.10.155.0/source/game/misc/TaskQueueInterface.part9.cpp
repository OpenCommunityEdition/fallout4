#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <windows.h>
#include "TESObjectREFR.h"
#include <stdarg.h>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>
#include "Actor.h"
#include <emmintrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x140d643a0
// BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::SetPhysicsWorldFunctor>   bsanimationgraphmanager.h:157
namespace f4m_140d643b0 {
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock

// Holds a spin lock for a scope.
struct Locker_140d643b0
{
    Locker_140d643b0(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }
    ~Locker_140d643b0()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Item_140d643b0;
struct Visitor_140d643b0;

uint32_t RagdollSystemUtils_SetPhysicsWorldFunctor_op_call(Visitor_140d643b0* visitor, Item_140d643b0** item) throw(); // 1 to continue

// A small array: the items live inline while the top bit of capacity is set.
struct SmallArray_140d643b0
{
    Item_140d643b0** Data() { return (capacity & 0x80000000) ? reinterpret_cast<Item_140d643b0**>(&heap) : heap; }

    uint32_t         capacity; // 0x00
    uint32_t         unk04;
    Item_140d643b0** heap;     // 0x08
    uint32_t         size;     // 0x10
};

struct Owner_140d643b0
{
    void BSAnimationGraphManager_ForEachAnimationGraph_2(Visitor_140d643b0* visitor);

    uint8_t              unk00[0x40];
    SmallArray_140d643b0 items; // 0x40
    uint8_t              unk58[0x70];
    BSSpinLock           lock;  // 0xC8
};

// Visits every item under the lock, in memory context 0x73, until the visitor stops.
void Owner_140d643b0::BSAnimationGraphManager_ForEachAnimationGraph_2(Visitor_140d643b0* visitor)
{
    MemoryContextScope scope(0x73);
    Locker_140d643b0 locker(&lock);
    uint32_t result = 1;
    for (uint32_t i = 0; i < items.size && result == 1; ++i)
    {
        result = RagdollSystemUtils_SetPhysicsWorldFunctor_op_call(visitor, &items.Data()[i]);
    }
}
}   // namespace f4m_140d643b0
