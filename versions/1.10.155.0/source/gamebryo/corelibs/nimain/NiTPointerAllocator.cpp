#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bb7440
// BSPointerAllocator::Allocate   nitpointerallocator.cpp:46
namespace f4m_141bb7450 {
uint64_t BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_145c0a1a0;

uint64_t BSPointerAllocator_Allocate(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = DAT_145c0a1a0;
    const uint64_t value2 = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(value1, arg2, arg3, arg4);
    *reinterpret_cast<uint64_t*>(value2) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(value2 + 0x10) = static_cast<uint64_t>(0);
    return value2;
}
}   // namespace f4m_141bb7450

// @f4 0x141bb7470
// BSPointerAllocator::Deallocate   nitpointerallocator.cpp:56
namespace f4m_141bb7480 {
extern void* DAT_145c0a1a0;

void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate(void* arg);

void BSPointerAllocator_Deallocate()
{
    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate(DAT_145c0a1a0);
}
}   // namespace f4m_141bb7480

// @f4 0x141bb7490
// BSPointerAllocator::_SDMInit   nitpointerallocator.cpp:64
namespace f4m_141bb74a0 {
extern int DAT_1438cce00;
extern int DAT_145c0a1e8;
extern unsigned char DAT_142e170c0[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1438ccdb0;
extern void* DAT_145c0a1a0;
extern void* allocInstance;
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(void*, void*, int, int);

void* BSPointerAllocator_SDMInit()
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor(&allocInstance, DAT_1438ccdb0, 0 + 0x18, 0);
    DAT_145c0a1e8 = 0;
    allocInstance = DAT_142e170c0;
    DAT_145c0a1a0 = &allocInstance;
    return DAT_142e170c0;
}
}   // namespace f4m_141bb74a0

// @f4 0x141bb7500
// BSPointerAllocator::_SDMShutdown   nitpointerallocator.cpp:71
namespace f4m_141bb7510 {
class DispatchSlots141bb7510 {
public:

    virtual uint64_t Invoke(uint32_t, uint64_t, uint64_t) = 0;
};

extern uint64_t DAT_145c0a1a0;

uint64_t BSPointerAllocator_SDMShutdown(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = DAT_145c0a1a0;
    const uint64_t value2 = reinterpret_cast<DispatchSlots141bb7510*>(value1)->Invoke(0, arg3, arg4);
    DAT_145c0a1a0 = 0;
    return value2;
}
}   // namespace f4m_141bb7510

// @f4 0x141bb7530
// BSSmallBlockAllocatorUtil::TLockingUserPool<24,`anonymous namespace'::BSPointerAllocatorPageAllocator,BSNonReentrantSpinLock>::TLockingUserPool<24,`anonymous namespace'::BSPointerAllocatorPageAllocato   bssmallblockallocator.h:409
namespace f4m_141bb7540 {
// src: RTTI (??_7?$TLockingUserPool@$0BI@UBSPointerAllocatorPageAllocator@?A0x79735cb7@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at DAT_142e170c0, the vtable installed here).
extern const void* const DAT_142e170c0;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by BSSmallBlockAllocatorUtil_UserPoolBase_ctor.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct NonReentrantSpinLockWord
{
	uint32_t m_lock;              // 00

	NonReentrantSpinLockWord& operator=(uint32_t a_value) { m_lock = a_value; return *this; }
};

void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x18, BSPointerAllocatorPageAllocator (anonymous namespace), BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool_141bb7540 : SmallBlockUserPoolBase
{
	NonReentrantSpinLockWord m_lock;  // 38

	LockingUserPool_141bb7540* BSSmallBlockAllocatorUtil_TLockingUserPool_ctor(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x18-byte elements, installs this class's vtable and clears the lock.
LockingUserPool_141bb7540* LockingUserPool_141bb7540::BSSmallBlockAllocatorUtil_TLockingUserPool_ctor(void* a_owner, uint32_t a_flags)
{
	BSSmallBlockAllocatorUtil_UserPoolBase_ctor(this, a_owner, 0x18, a_flags);
	m_vtable = &DAT_142e170c0;
	m_lock = 0;
	return this;
}
}   // namespace f4m_141bb7540

// @f4 0x141bb7580
// BSSmallBlockAllocatorUtil::TLockingUserPool<24,`anonymous namespace'::BSPointerAllocatorPageAllocator,BSNonReentrantSpinLock>::`scalar deleting destructor'
namespace f4m_141bb7590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141bb7590

// @f4 0x141bb75e0
// BSSmallBlockAllocatorUtil::TLockingUserPool<24,`anonymous namespace'::BSPointerAllocatorPageAllocator,BSNonReentrantSpinLock>::Allocate   bssmallblockallocator.h:412
namespace f4m_141bb75f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSSmallBlockAllocatorUtil
{
    struct UserPoolBase
    {
        char pad00[0x28];
        void* freeList;
    };

    struct BSPointerAllocatorPageAllocator;

    template <typename Allocator>
    struct ExternalAllocHelper
    {
    };

    struct BSNonReentrantSpinLock
    {
        long value;
    };

    template <unsigned int BlockSize, typename Allocator, typename Lock>
    struct TLockingUserPool : UserPoolBase, ExternalAllocHelper<Allocator>
    {
        Lock MyLock;
        void* Allocate();
    };
}

extern "C" void* BSSmallBlockAllocatorUtil_UserPoolBase_BaseAllocate(void* pool);
extern "C" void* BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc(void* lock, void* storage);

struct SpinGuard
{
    SpinGuard(void* lock) : lock(lock)
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    ~SpinGuard()
    {
        if (lock) {
            _mm_mfence();
            _InterlockedExchange((long*)lock, 0);
        }
    }
    void* lock;
};

// src: PC_PDB_2019 0x141bb75f0
void* BSSmallBlockAllocatorUtil::TLockingUserPool<24, BSSmallBlockAllocatorUtil::BSPointerAllocatorPageAllocator, BSSmallBlockAllocatorUtil::BSNonReentrantSpinLock>::Allocate()
{
    void* lock = (uint8_t*)this + 0x38;
    SpinGuard guard(lock);
    if (*(void**)((uint8_t*)this + 0x28))
        return BSSmallBlockAllocatorUtil_UserPoolBase_BaseAllocate(this);
    return BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc(lock, (uint8_t*)this + 8);
}
}   // namespace f4m_141bb75f0

// @f4 0x141bb7690
// BSSmallBlockAllocatorUtil::TLockingUserPool<24,`anonymous namespace'::BSPointerAllocatorPageAllocator,BSNonReentrantSpinLock>::Deallocate   bssmallblockallocator.h:419
namespace f4m_141bb76a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct SpinGuardedQueue {
    void* vtable;
    char pending[0x20];
    void* activeList;
    char pad30[0x8];
    long lock;
};

void BSSmallBlockAllocatorUtil_UserPoolBase_BaseDeallocate(SpinGuardedQueue* queue, void* item) throw();
void BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc(long* lock, void* item, void* pending) throw();

struct SpinGuard {
    SpinGuard(long* lock) : lock(lock)
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    ~SpinGuard()
    {
        if (lock) {
            _mm_mfence();
            _InterlockedExchange(lock, 0);
        }
    }
    long* lock;
};

// src: reasoned name (adds the item under the queue's lock, to the active list when there is one)
void AddQueuedItem(SpinGuardedQueue* queue, void* item)
{
    long* lock = &queue->lock;
    SpinGuard guard(lock);
    if (queue->activeList)
        BSSmallBlockAllocatorUtil_UserPoolBase_BaseDeallocate(queue, item);
    else
        BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc(lock, item, queue->pending);
}
}   // namespace f4m_141bb76a0

// @f4 0x141bb7740
// BSSmallBlockAllocatorUtil::ExternalAllocHelper<`anonymous namespace'::BSPointerAllocatorPageAllocator>::ExternalAlloc   bssmallblockallocator.h:128
namespace f4m_141bb7750 {
struct Entry
{
    uint8_t unknown000[0x1a];
    uint16_t unknown01a;
};

struct Object
{
    Entry* unknown000;
    Entry* unknown008;
    uint32_t unknown010;
};

struct Buffer
{
    uint8_t unknown000[0x1fe0];
    Entry unknown1fe0;
};

Buffer* NiMalloc(uint32_t size);
void* BSSmallBlockAllocatorUtil_Pool_AddPageExternal(void* object, void* buffer);
int BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(void* object, void* target);

int BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc(Object* object, Object* source)
{
    Entry* target;
    if (source->unknown010 != 0)
    {
        target = source->unknown008;
        if (target == nullptr || target->unknown01a == 0)
            target = source->unknown000;
    }
    else
    {
        Buffer* buffer = NiMalloc(0x2000);
        target = &buffer->unknown1fe0;
        BSSmallBlockAllocatorUtil_Pool_AddPageExternal(source, target);
    }
    if (target)
        return BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(source, target);
    return 0;
}
}   // namespace f4m_141bb7750

// @f4 0x141bb77b0
// BSSmallBlockAllocatorUtil::ExternalAllocHelper<`anonymous namespace'::BSPointerAllocatorPageAllocator>::ExternalDealloc   bssmallblockallocator.h:165
namespace f4m_141bb77c0 {
// BSSmallBlockAllocatorUtil::ExternalAllocHelper<`anonymous namespace'::BSPointerAllocatorPageAllocator>::ExternalDealloc
// src: PC_PDB_2019 0x141bb77c0
void NiFree(void* apMem);

namespace BSSmallBlockAllocatorUtil {

struct BlockPage
{
    char* QBlockStartAddressExternal();
    BlockPage* pPrev;
    BlockPage* pNext; // +0x08
};

struct Pool
{
    bool DeallocateToPage(BlockPage* apPage, void* apPtr);
    void RemovePage(BlockPage* apPage);
    BlockPage* pPageList; // +0x00
    char pad08[0x18];
};

template <class PageAllocator> class ExternalAllocHelper
{
public:
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

}

namespace {
class BSPointerAllocatorPageAllocator {};
}

template <>
bool BSSmallBlockAllocatorUtil::ExternalAllocHelper<BSPointerAllocatorPageAllocator>::ExternalDealloc(void* apPtr, Pool& arPool)
{
    BlockPage* pFirst = arPool.pPageList;
    if (pFirst)
    {
        BlockPage* pPage = pFirst;
        do
        {
            char* pStart = pPage->QBlockStartAddressExternal();
            if (apPtr >= pStart && apPtr < pStart + 0x2000)
            {
                if (arPool.DeallocateToPage(pPage, apPtr))
                {
                    arPool.RemovePage(pPage);
                    NiFree(pPage->QBlockStartAddressExternal());
                }
                return true;
            }
            pPage = pPage->pNext;
        } while (pPage != pFirst);
        return false;
    }
    return false;
}
}   // namespace f4m_141bb77c0

// @f4 0x142aef390
// `dynamic initializer for 'NiTAbstractPoolAllocator<unsigned __int64>::ms_kSpinLock''   nitpointerallocator.cpp:23
namespace f4m_142aef3a0 {
extern uint32_t DAT_145c0a1ac;

void init_ms_kSpinLock()
{
    DAT_145c0a1ac = 0;
}
}   // namespace f4m_142aef3a0
