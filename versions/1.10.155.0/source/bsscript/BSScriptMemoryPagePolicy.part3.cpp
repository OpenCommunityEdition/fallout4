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

// @f4 0x14271d320
// BSScript::SimpleAllocMemoryPagePolicy::MaximumPageSize   bsscriptmemorypagepolicy.cpp:58
namespace f4m_14271d330 {
// Returns the signed integer in the fourth slot of the block.
int BSScript_SimpleAllocMemoryPagePolicy_MaximumPageSize(int* block)
{
    return block[3];
}
}   // namespace f4m_14271d330

// @f4 0x14271d330
// BSScript::SimpleAllocMemoryPagePolicy::MaximumStackDepth   bsscriptmemorypagepolicy.cpp:65
namespace f4m_14271d340 {
struct Obj
{
    void* unk00;
    void* unk08;
    int unk10;
    int value14;
};

int BSScript_SimpleAllocMemoryPagePolicy_MaximumStackDepth(const Obj* self)
{
    return self->value14;
}
}   // namespace f4m_14271d340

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

// @f4 0x14271d690
// BSScript::MemoryPage::MemoryPage   bsscriptmemorypagepolicy.h:33
namespace f4m_14271d6a0 {
uint64_t memset_f(uint64_t, uint32_t, uint32_t);

uint64_t BSScript_MemoryPage_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = static_cast<uint32_t>(arg2);
    memset_f((arg1 + 4), 0, static_cast<uint32_t>(arg2));
    return arg1;
}
}   // namespace f4m_14271d6a0

// @f4 0x14271d6c0
// BSScript::MemoryPage::operator new   bsscriptmemorypagepolicy.h:47
namespace f4m_14271d6d0 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

// Allocates base + extra bytes on the engine heap.
void* BSScript_MemoryPage_op_new(size_t base, uint32_t extra)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(&DAT_1438cc980, base + extra, 0, false);
}
}   // namespace f4m_14271d6d0

// @f4 0x14271d710
// BSTSmartPointer<BSScript::MemoryPage,BSTSmartPointerAutoPtr>::operator=   bstsmartpointer.h:175
namespace f4m_14271d720 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// Replaces the held block, freeing the old one on the engine heap.
void** BSTSmartPointer_op_assign(void** holder, void* block)
{
    void* old = *holder;
    if (block != old) {
        *holder = block;
        if (old) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(old, false);
        }
    }
    return holder;
}
}   // namespace f4m_14271d720

// @f4 0x14271d7c0
// BSScript::IMemoryPagePolicy::`scalar deleting destructor'
namespace f4m_14271d7d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

namespace BSScript
{
    class IMemoryPagePolicy
    {
    public:
        virtual ~IMemoryPagePolicy() {}
        virtual void Reset() = 0;
    };
}

BSScript::IMemoryPagePolicy* BSScript_IMemoryPagePolicy_scalar_deleting_destructor(BSScript::IMemoryPagePolicy* policy, uint32_t deleteFlags)
{
    policy->BSScript::IMemoryPagePolicy::~IMemoryPagePolicy();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, policy, false);
    }
    return policy;
}
}   // namespace f4m_14271d7d0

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

// @f4 0x14271d870
// BSScript::IMemoryPagePolicy::CreatePage   bsscriptmemorypagepolicy.h:134
namespace f4m_14271d880 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void MemoryManager_Deallocate(void* manager, void* mem, bool aligned) throw();

struct ScopedMemoryContext_14271d880
{
    explicit ScopedMemoryContext_14271d880(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14271d880() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct SizedBuffer_14271d880
{
    uint32_t size;
    char data[1];
};

bool BSScript_IMemoryPagePolicy_CreatePage(uint32_t size, SizedBuffer_14271d880** out) throw()
{
    ScopedMemoryContext_14271d880 scope(0x12);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    SizedBuffer_14271d880* mem = (SizedBuffer_14271d880*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)size + 4, 0, false);
    SizedBuffer_14271d880* buf;
    if (mem)
    {
        mem->size = size;
        memset(mem->data, 0, (size_t)size);
        buf = mem;
    }
    else
    {
        buf = 0;
    }
    SizedBuffer_14271d880* old = *out;
    if (buf != old)
    {
        *out = buf;
        if (old)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, old, false);
        }
    }
    return *out != 0;
}
}   // namespace f4m_14271d880

// @f4 0x142b488a0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b488b0 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b488b0

// @f4 0x142b488d0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b488e0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142b488e0

// @f4 0x142b48900
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b48910 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b48910

// @f4 0x142b48930
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b48940 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b48940

// @f4 0x142b48960
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b48970 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142b48970

// @f4 0x142c07920
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07930

// @f4 0x142c07930
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07940

// @f4 0x142c07940
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c07950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c07950

// @f4 0x142c07950
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c07960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c07960

// @f4 0x142c07960
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c07970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c07970
