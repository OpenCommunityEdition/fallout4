#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include <stdlib.h>
#include "Actor.h"
#include <string.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include <new>

// @f4 0x140f719c0
// BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::EaseInRagdollConstraints>   bsanimationgraphmanager.h:157
namespace f4m_140f719d0 {
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct VisitLock
{
    volatile long owner;
    volatile long depth;
};

void BSSpinLock_Lock(VisitLock* lock, uint32_t spinCount);

struct VisitLockScope
{
    VisitLock* lock;

    void Enter(VisitLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long depth = lock->depth;
            long remaining = depth - 1;
            if (remaining == 0)
            {
                lock->owner = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, remaining, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->depth);
            }
        }
    }
};

struct Entry;
struct EntryArray
{
    uint32_t capacityAndFlags;
    union
    {
        Entry* inlineEntry;
        Entry** allocation;
    };
    uint32_t count;

    Entry** Data()
    {
        return capacityAndFlags & 0x80000000u ? &inlineEntry : allocation;
    }
};

struct EntryCollection
{
    EntryArray& Entries()
    {
        return *reinterpret_cast<EntryArray*>(reinterpret_cast<char*>(this) + 0x40);
    }
    VisitLock* Lock()
    {
        return reinterpret_cast<VisitLock*>(reinterpret_cast<char*>(this) + 0xc8);
    }
};

struct Visitor;
uint32_t RagdollSystemUtils_EaseInRagdollConstraints_op_call(Visitor* visitor, Entry* const& entry);

void BSAnimationGraphManager_ForEachAnimationGraph(EntryCollection* collection, Visitor* visitor)
{
    AllocationContextScope context;
    context.Enter(0x73);
    VisitLockScope hold;
    hold.Enter(collection->Lock());

    uint32_t result = 1;
    for (uint32_t index = 0; index < collection->Entries().count; ++index)
    {
        if (result != 1)
            break;
        result = RagdollSystemUtils_EaseInRagdollConstraints_op_call(visitor, collection->Entries().Data()[index]);
    }

    hold.Leave();
    context.Leave();
}
}   // namespace f4m_140f719d0
