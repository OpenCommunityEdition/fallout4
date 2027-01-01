#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14271d260
// BSScript::SimpleAllocMemoryPagePolicy::SimpleAllocMemoryPagePolicy   bsscriptmemorypagepolicy.cpp:45
namespace f4m_14271d270 {
// The engine's spin lock, created unlocked.
struct UnlockedSpinLock : BSSpinLock
{
    UnlockedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace BSScript
{
    class IMemoryPagePolicy
    {
    public:
        virtual ~IMemoryPagePolicy();
    };

    class SimpleAllocMemoryPagePolicy : public IMemoryPagePolicy
    {
    public:
        SimpleAllocMemoryPagePolicy(unsigned int aMinPageSize, unsigned int aMaxPageSize, unsigned int aMaxAllocatedMemory, unsigned int aMaxStackDepth);
        virtual ~SimpleAllocMemoryPagePolicy();

        const unsigned int uiMinPageSizeC;          // 0x08
        const unsigned int uiMaxPageSizeC;          // 0x0C
        const unsigned int uiMaxAllocatedMemoryC;   // 0x10
        const unsigned int MaxStackDepthC;          // 0x14
        bool bIgnoreMemoryLimit;                    // 0x18
        bool bOutOfMemory;                          // 0x19
        UnlockedSpinLock kDataLock;                     // 0x1C
        unsigned int uiCurrentMemorySize;           // 0x24
        unsigned int uiMaxAdditionalAllocations;    // 0x28
    };

    static inline unsigned int ClampValue(unsigned int aValue, unsigned int aMin, unsigned int aMax)
    {
        if (aValue > aMax)
            return aMax;
        if (aValue < aMin)
            return aMin;
        return aValue;
    }

    // Keeps the page sizes, memory budget and stack depth inside their supported ranges.
    // src: PC_PDB_2019 0x14271d270
    SimpleAllocMemoryPagePolicy::SimpleAllocMemoryPagePolicy(unsigned int aMinPageSize, unsigned int aMaxPageSize, unsigned int aMaxAllocatedMemory, unsigned int aMaxStackDepth)
        : uiMinPageSizeC(ClampValue(aMinPageSize, 0x40, 0x2000)),
          uiMaxPageSizeC(ClampValue(aMaxPageSize, 0x40, 0x2000)),
          uiMaxAllocatedMemoryC(ClampValue(aMaxAllocatedMemory, 0x12c00, 0x100000)),
          MaxStackDepthC(ClampValue(aMaxStackDepth, 0x32, 0x1f4)),
          bIgnoreMemoryLimit(false),
          bOutOfMemory(false),
          uiCurrentMemorySize(0),
          uiMaxAdditionalAllocations(0)
    {
    }
}
}   // namespace f4m_14271d270

// @f4 0x14271d300
// BSScript::SimpleAllocMemoryPagePolicy::~SimpleAllocMemoryPagePolicy   bsscriptmemorypagepolicy.cpp:52
namespace f4m_14271d310 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14307c0d8[];
}

void BSScript_SimpleAllocMemoryPagePolicy_dtor(void* self)
{
    *(void**)self = DAT_14307c0d8;
}
}   // namespace f4m_14271d310

// @f4 0x14271d590
// BSScript::SimpleAllocMemoryPagePolicy::DisposePage   bsscriptmemorypagepolicy.cpp:150
namespace f4m_14271d5a0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock

extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

// Holds a spin lock until the scope ends.
struct Locker_14271d5a0
{
    Locker_14271d5a0(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, NULL); }
    ~Locker_14271d5a0()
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

// src: the import's mangled name
class MemoryManager
{
public:
    void Deallocate(void* block, bool aligned) throw();
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// A block whose first word is its size.
struct FUN_14271d5a0_Block
{
    uint32_t size;
};

// Reasoned: a pool that tracks the bytes it has handed out (lock at 0x1c, total at 0x24).
struct FUN_14271d5a0_Pool
{
    void BSScript_SimpleAllocMemoryPagePolicy_DisposePage(FUN_14271d5a0_Block** block);

    uint8_t    unk00[0x1c];
    BSSpinLock lock;      // 0x1c
    uint32_t   allocated; // 0x24
};

// Returns a block to the pool: subtracts its size, clears it and frees it.
void FUN_14271d5a0_Pool::BSScript_SimpleAllocMemoryPagePolicy_DisposePage(FUN_14271d5a0_Block** block)
{
    MemoryContextScope context(0x12);
    if (*block)
    {
        Locker_14271d5a0 locker(&lock);
        allocated -= (*block)->size;
        if (*block)
            (*block)->size = 0;
        FUN_14271d5a0_Block* freed = *block;
        if (freed)
        {
            *block = NULL;
            MemoryManager::GetSingleton().Deallocate(freed, false);
        }
    }
}
}   // namespace f4m_14271d5a0

// @f4 0x14271d810
// BSScript::SimpleAllocMemoryPagePolicy::`scalar deleting destructor'
namespace f4m_14271d820 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307c0d8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSScript_SimpleAllocMemoryPagePolicy_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14307c0d8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14271d820
