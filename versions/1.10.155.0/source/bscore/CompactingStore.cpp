#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <new>
#include "MemoryManager.h"
#include <emmintrin.h>
#include "BSNonReentrantSpinLock.h"
#include <stddef.h>
#include <string.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141b16ba0
// CompactingStore::HandleType::Access   compactingstore.cpp:254
namespace f4m_141b16bb0 {
namespace CompactingStore
{
    struct StoreBlock
    {
        char unk00[8];
        long refCount;
    };

    class HandleType;

    class Accessor
    {
    public:
        StoreBlock* pStoreBlock;
        void* pAddress;
    private:
        friend class HandleType;
        static void* BeginStoreBlockAccess(volatile StoreBlock* apBlock);
    };

    class HandleType
    {
    public:
        StoreBlock* pStoreBlock;
        void CompactingStore_HandleType_Access(Accessor& arAccess) const;
    };

    void HandleType::CompactingStore_HandleType_Access(Accessor& arAccess) const
    {
        if (arAccess.pStoreBlock != pStoreBlock)
        {
            if (arAccess.pStoreBlock)
                _InterlockedDecrement(&arAccess.pStoreBlock->refCount);
            StoreBlock* blk = pStoreBlock;
            arAccess.pStoreBlock = blk;
            arAccess.pAddress = blk ? Accessor::BeginStoreBlockAccess(blk) : 0;
        }
    }
}
}   // namespace f4m_141b16bb0

// @f4 0x141b16c10
// CompactingStore::Accessor::Accessor   compactingstore.cpp:168
namespace f4m_141b16c20 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* CompactingStore_Accessor_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_141b16c20

// @f4 0x141b16c30
// CompactingStore::Accessor::Accessor   compactingstore.cpp:176
namespace f4m_141b16c40 {
extern "C" {
    void* CompactingStore_Accessor_BeginStoreBlockAccess(void* param);
}

struct TargetObject {
    void* member_0;
    void* member_8;
};

TargetObject* CompactingStore_Accessor_ctor_2(TargetObject* self, void* value) {
    self->member_0 = value;
    self->member_8 = CompactingStore_Accessor_BeginStoreBlockAccess(value);
    return self;
}
}   // namespace f4m_141b16c40

// @f4 0x141b16c90
// CompactingStore::Accessor::Accessor   compactingstore.cpp:193
namespace f4m_141b16ca0 {
void* CompactingStore_Accessor_BeginStoreBlockAccess(void* object);

struct Pair_141b16ca0 {
    void* object;  // 00
    void* extra;   // 08
};

// src: reasoned; copies the object and derives its companion with CompactingStore_Accessor_BeginStoreBlockAccess (null without one). Name unknown.
Pair_141b16ca0* CompactingStore_Accessor_ctor_3(Pair_141b16ca0* pair, void* const* object)
{
    void* p = *object;
    pair->object = p;
    if (p) {
        pair->extra = CompactingStore_Accessor_BeginStoreBlockAccess(p);
        return pair;
    }
    pair->extra = 0;
    return pair;
}
}   // namespace f4m_141b16ca0

// @f4 0x141b16cd0
// CompactingStore::Accessor::~Accessor   compactingstore.cpp:198
namespace f4m_141b16ce0 {
// src: reasoned; a held object with a reference count at +8
struct Counted_141b16ce0 {
    void* vtable;            // 00
    volatile long refCount;  // 08
};

struct Holder_141b16ce0 {
    Counted_141b16ce0* object;  // 00
};

// src: reasoned; drops one reference from the held object when there is one. Name unknown.
void CompactingStore_Accessor_dtor(const Holder_141b16ce0* holder)
{
    Counted_141b16ce0* object = holder->object;
    if (object) {
        _InterlockedDecrement(&object->refCount);
    }
}
}   // namespace f4m_141b16ce0

// @f4 0x141b16cf0
// CompactingStore::Accessor::operator=   compactingstore.cpp:208
namespace f4m_141b16d00 {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct Object
{
    RefCounted* target;
    uint64_t unknown008;
};

Object* CompactingStore_Accessor_op_assign(Object* object, Object* source)
{
    RefCounted* current = object->target;
    if (source->target != current)
    {
        if (current)
            _InterlockedDecrement(&current->refCount);
        object->target = source->target;
        object->unknown008 = source->unknown008;
        source->target = nullptr;
        source->unknown008 = 0;
    }
    return object;
}
}   // namespace f4m_141b16d00

// @f4 0x141b16d30
// CompactingStore::Accessor::operator=   compactingstore.cpp:226
namespace f4m_141b16d40 {
extern "C" void* CompactingStore_Accessor_BeginStoreBlockAccess(void* self);

struct FUN_141b16d40_RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
    uint32_t unk0c;
};

struct FUN_141b16d40_Struct {
    FUN_141b16d40_RefCounted* unk00;
    void* unk08;
};

extern "C" FUN_141b16d40_Struct* CompactingStore_Accessor_op_assign_2(FUN_141b16d40_Struct* self, FUN_141b16d40_Struct* other)
{
    FUN_141b16d40_RefCounted* old = self->unk00;
    if (old != other->unk00) {
        if (old != nullptr) {
            _InterlockedDecrement(&old->refCount);
        }
        FUN_141b16d40_RefCounted* next = other->unk00;
        self->unk00 = next;
        void* result;
        if (next != nullptr) {
            result = CompactingStore_Accessor_BeginStoreBlockAccess(next);
        } else {
            result = nullptr;
        }
        self->unk08 = result;
    }
    return self;
}
}   // namespace f4m_141b16d40

// @f4 0x141b16d80
// CompactingStore::Accessor::Replicate   compactingstore.cpp:241
namespace f4m_141b16d90 {
struct Object_141b16d90
{
    void*         vtable;
    volatile long refCount; // 0x08
};

void* CompactingStore_Accessor_BeginStoreBlockAccess(Object_141b16d90* object);

// A handle: the object (counted) and its cached data.
struct Handle_141b16d90
{
    Object_141b16d90* object; // 0x00
    void*             data;   // 0x08
};

struct Source_141b16d90
{
    void CompactingStore_Accessor_Replicate(Handle_141b16d90* handle) const; // assign into the handle

    Object_141b16d90* object; // 0x00
};

void Source_141b16d90::CompactingStore_Accessor_Replicate(Handle_141b16d90* handle) const
{
    if (object != handle->object)
    {
        if (handle->object)
        {
            _InterlockedDecrement(&handle->object->refCount);
        }
        handle->object = object;
        handle->data = object ? CompactingStore_Accessor_BeginStoreBlockAccess(object) : NULL;
    }
}
}   // namespace f4m_141b16d90

// @f4 0x141b16dd0
// CompactingStore::Accessor::BeginStoreBlockAccess   compactingstore.cpp:132
namespace f4m_141b16de0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Back-off between attempts: yields for the first 10000 tries, then sleeps.
struct SpinWait
{
    uint32_t count;

    void Wait()
    {
        if (count < 10000)
        {
            ++count;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// Pointer guarded by a reader count (low 31 bits) and a writer bit (bit 31).
struct ReadGuardedPointer
{
    void* object;
    uint32_t lockState;

    void* CompactingStore_Accessor_BeginStoreBlockAccess();
};

// Registers one more reader, spinning while a writer holds the lock, and returns the pointer.
void* ReadGuardedPointer::CompactingStore_Accessor_BeginStoreBlockAccess()
{
    SpinWait wait = { 0 };
    uint32_t expected = lockState & 0x7FFFFFFF;
    bool acquired = false;
    while (!acquired)
    {
        uint32_t current = _InterlockedCompareExchange(reinterpret_cast<long*>(&lockState), expected + 1, expected);
        if (current == expected)
        {
            acquired = true;
        }
        else
        {
            expected = current & 0x7FFFFFFF;
            wait.Wait();
        }
    }
    return object;
}
}   // namespace f4m_141b16de0

// @f4 0x141b16e50
// CompactingStore::Store::Store   compactingstore.cpp:279
namespace f4m_141b16e60 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    Object2* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    unsigned char m38;
    uint8_t pad39[0x20f];
    void* m248;
    void* m250;
    void* m258;
    void* m260;
    void* m268;
    int m270;
    uint8_t pad274[0x4];
    void* m278;
    int m280;
    uint8_t pad284[0x4];
    void* m288;
    int m290;
    uint8_t pad294[0x4];
    int m298;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char DAT_142e0afd0[];
void IMemoryStoreBase_ctor(void*, void*, void*);
extern "C" void* memset(void*, int, uintptr_t);

extern "C" uint32_t (__stdcall *imp_GetCurrentThreadId)();
extern "C" uint32_t (__stdcall *imp_TlsAlloc)();
extern "C" void* (__stdcall *imp_VirtualAlloc)(void*, uintptr_t, uintptr_t, uint32_t);

Object* CompactingStore_Store_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    void* value3 = apArg3;
    void* value2 = apArg2;
    Object* value1 = apArg1;
    IMemoryStoreBase_ctor(value1, value2, value3);
    int zero = 0;
    *(void**)value1 = (void*)DAT_142e0afd0;
    (&value1->m8)[0] = zero;
    (&value1->m10)[0] = (Object2*)(uintptr_t)zero;
    (&value1->m18)[0] = (void*)(uintptr_t)zero;
    (&value1->m20)[0] = (void*)(uintptr_t)zero;
    (&value1->m28)[0] = (void*)(uintptr_t)zero;
    (&value1->m30)[0] = (void*)(uintptr_t)zero;
    (&value1->m248)[0] = (void*)(uintptr_t)zero;
    (&value1->m250)[0] = (void*)(uintptr_t)zero;
    (&value1->m258)[0] = (void*)(uintptr_t)zero;
    (&value1->m260)[0] = (void*)(uintptr_t)zero;
    (&value1->m268)[0] = (void*)(uintptr_t)zero;
    uint32_t value4 = imp_GetCurrentThreadId();
    (&value1->m278)[0] = (void*)(uintptr_t)zero;
    (&value1->m280)[0] = zero;
    (&value1->m288)[0] = (void*)(uintptr_t)zero;
    *(void**)((uint8_t*)value1 + 0x290) = (void*)(uintptr_t)zero;
    (&value1->m270)[0] = (int)value4;
    uint32_t value5 = imp_TlsAlloc();
    (&value1->m298)[0] = value5;

    uint32_t value6;
    uint32_t value7;
    if ((uint64_t)value2 <= 0x10000)
    {
        value6 = 0x20000;
        value7 = 0x10000;
    }
    else
    {
        value6 = ((uint32_t)(uint64_t)value2 + 0xffff) & 0xffff0000;
        if ((uint64_t)value3 <= 0x10000)
        {
            value7 = 0x10000;
        }
        else
        {
            value7 = ((uint32_t)(uint64_t)value3 + 0xffff) & 0xffff0000;
            value7 = value7 - 0x10000;
        }
    }

    uint32_t value8save = value6;
    void* value8 = imp_VirtualAlloc(0, value6, 0x2000, 4);
    void* value9 = (uint8_t*)value8 + value7;
    (&value1->m10)[0] = (Object2*)value8;
    (&value1->m20)[0] = value9;
    (&value1->m18)[0] = value9;
    imp_VirtualAlloc(value8, value7, 0x1000, 4);

    Object2* value11 = value1->m10;
    void* value12 = (uint8_t*)value11 + value8save;
    (&value1->m28)[0] = value12;
    (&value1->m260)[0] = (uint8_t*)value12 - 0x10;
    void* value13 = (uint8_t*)value12 - 0x10000;
    (&value1->m258)[0] = value13;
    imp_VirtualAlloc(value13, 0x10000, 0x1000, 4);

    Object2* value14 = value1->m10;
    (&value14->m0)[0] = (void*)(uintptr_t)value7;
    (&value14->m10)[0] = value14;
    (&value14->m8)[0] = value14;
    (&value1->m248)[0] = value14;
    (&value1->m30)[0] = value14;
    (&value1->m290)[0] = 1;
    (&value1->m288)[0] = (void*)(uintptr_t)value7;
    memset(&value1->m38, 0, 0x210);
    return value1;
}
}   // namespace f4m_141b16e60

// @f4 0x141b17000
// CompactingStore::Store::~Store   compactingstore.cpp:338
namespace f4m_141b17010 {
extern "C" void* DAT_142e0afd0;
extern "C" void* imp_VirtualFree;
extern "C" void* imp_TlsFree;
extern "C" void IMemoryStoreBase_dtor(void* self);

struct Store_141b17010 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
    uint8_t unk18[0x280];
    uint32_t tlsIndex;
};

extern "C" void CompactingStore_Store_dtor(Store_141b17010* self)
{
    typedef int (__stdcall *VirtualFree_t)(void*, size_t, uint32_t);
    typedef int (__stdcall *TlsFree_t)(uint32_t);
    self->vtable = &DAT_142e0afd0;
    reinterpret_cast<VirtualFree_t>(imp_VirtualFree)(self->unk10, 0, 0x8000);
    reinterpret_cast<TlsFree_t>(imp_TlsFree)(self->tlsIndex);
    IMemoryStoreBase_dtor(self);
}
}   // namespace f4m_141b17010

// @f4 0x141b175e0
// CompactingStore::Store::Deallocate   compactingstore.cpp:1388
namespace f4m_141b175f0 {
struct Task_141b175f0 {
    uint64_t unk00;              
    long refCount;               
};

struct AllocHeader_141b175f0 {
    uint64_t info;               
    uint64_t unk08;              
};

struct Context_141b175f0 {
    uint64_t unk00;              
    uint32_t lockWord;           
    uint32_t unk0c;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    uint64_t unk48;              
    uint64_t unk50;              
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    uint64_t unk78;              
    uint64_t unk80;              
    uint64_t unk88;              
    uint64_t unk90;              
    uint64_t unk98;              
    uint64_t unka0;              
    uint64_t unka8;              
    uint64_t unkb0;              
    uint64_t unkb8;              
    uint64_t unkc0;              
    uint64_t unkc8;              
    uint64_t unkd0;              
    uint64_t unkd8;              
    uint64_t unke0;              
    uint64_t unke8;              
    uint64_t unkf0;              
    uint64_t unkf8;              
    uint64_t unk100;             
    uint64_t unk108;             
    uint64_t unk110;             
    uint64_t unk118;             
    uint64_t unk120;             
    uint64_t unk128;             
    uint64_t unk130;             
    uint64_t unk138;             
    uint64_t unk140;             
    uint64_t unk148;             
    uint64_t unk150;             
    uint64_t unk158;             
    uint64_t unk160;             
    uint64_t unk168;             
    uint64_t unk170;             
    uint64_t unk178;             
    uint64_t unk180;             
    uint64_t unk188;             
    uint64_t unk190;             
    uint64_t unk198;             
    uint64_t unk1a0;             
    uint64_t unk1a8;             
    uint64_t unk1b0;             
    uint64_t unk1b8;             
    uint64_t unk1c0;             
    uint64_t unk1c8;             
    uint64_t unk1d0;             
    uint64_t unk1d8;             
    uint64_t unk1e0;             
    uint64_t unk1e8;             
    uint64_t unk1f0;             
    uint64_t unk1f8;             
    uint64_t unk200;             
    uint64_t unk208;             
    uint64_t unk210;             
    uint64_t unk218;             
    uint64_t unk220;             
    uint64_t unk228;             
    uint64_t unk230;             
    uint64_t unk238;             
    uint64_t unk240;             
    uint64_t unk248;             
    uint64_t unk250;             
    uint64_t unk258;             
    uint64_t unk260;             
    uint64_t unk268;             
    uint32_t threadId;           
    uint32_t unk274;             
    uint32_t unk278;             
    uint32_t unk27c;             
    uint32_t unk280;             
    uint32_t unk284;             
    uint32_t unk288;             
    uint32_t unk28c;             
    uint32_t unk290;             
    uint32_t unk294;             
    uint32_t tlsIndex;           
};

extern uint8_t CompactingStore_NoopMoveCallback_instance;
extern long CompactingStore_uiWantFree;

extern void* imp_TlsGetValue;
extern void* imp_Sleep;
extern void* imp_GetCurrentThreadId;

uint8_t* CompactingStore_Accessor_BeginStoreBlockAccess(Task_141b175f0* task);
Task_141b175f0** BSTObjectArena_Reserve(void* tlsValue);
void CompactingStore_Store_DeallocateBlock(Context_141b175f0* self, void* arg, bool flag, void* task);

static inline void* callTlsGetValue_141b175f0(unsigned long index)
{
    typedef void* (__stdcall *Fn)(unsigned long);
    return ((Fn)imp_TlsGetValue)(index);
}

static inline void callSleep_141b175f0(unsigned long ms)
{
    typedef void (__stdcall *Fn)(unsigned long);
    ((Fn)imp_Sleep)(ms);
}

static inline unsigned long callGetCurrentThreadId_141b175f0()
{
    typedef unsigned long (__stdcall *Fn)();
    return ((Fn)imp_GetCurrentThreadId)();
}

// src: PC_PDB_2019 0x141b175f0
void CompactingStore_Store_Deallocate(Context_141b175f0* self, void* arg, bool flag, Task_141b175f0** outPtr)
{
    void* tlsValue = callTlsGetValue_141b175f0(self->tlsIndex);
    if (tlsValue != 0) {
        Task_141b175f0* task = *outPtr;
        if (task != 0) {
            uint8_t* data = CompactingStore_Accessor_BeginStoreBlockAccess(task);
            AllocHeader_141b175f0* header = (AllocHeader_141b175f0*)data - 1;
            uint64_t info = header->info;
            if ((info & 2) != 0) {
                uint32_t offset = ((uint32_t)info & ~3u) - 0x18;
                *(void**)&data[offset] = &CompactingStore_NoopMoveCallback_instance;
            }
            Task_141b175f0** slot = BSTObjectArena_Reserve(tlsValue);
            if (slot != 0)
                *slot = *outPtr;
            *outPtr = 0;
            _InterlockedDecrement(&task->refCount);
        }
    } else {
        void* task = *outPtr;
        _InterlockedIncrement(&CompactingStore_uiWantFree);
        long* lockPtr = (long*)&self->lockWord;
        uint32_t spinCount = 0;
        while (_InterlockedCompareExchange(lockPtr, 1, 0) != 0) {
            if (spinCount < 10000) {
                ++spinCount;
                callSleep_141b175f0(0);
            } else {
                callSleep_141b175f0(1);
            }
        }
        _mm_mfence();
        self->threadId = callGetCurrentThreadId_141b175f0();
        *outPtr = 0;
        CompactingStore_Store_DeallocateBlock(self, arg, flag, task);
        self->threadId = 0;
        _InterlockedDecrement(&CompactingStore_uiWantFree);
        if (lockPtr != 0) {
            _mm_mfence();
            _InterlockedExchange(lockPtr, 0);
        }
    }
}
}   // namespace f4m_141b175f0

// @f4 0x141b17720
// CompactingStore::Store::BeginBatchDeallocate   compactingstore.cpp:1425
namespace f4m_141b17730 {
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long index, void* value);

struct Owner_141b17730
{
    char pad000[0x298];
    uint32_t tlsIndex;      // 0x298
};

struct Context_141b17730
{
    char pad00[0x40];
    Owner_141b17730* owner; // 0x40
    void* target;           // 0x48
    uint8_t flag;           // 0x50
};

int CompactingStore_Store_BeginBatchDeallocate(Owner_141b17730* owner, void* target, uint8_t flag, Context_141b17730* context)
{
    context->target = target;
    context->owner = owner;
    context->flag = flag;
    return TlsSetValue(owner->tlsIndex, context);
}
}   // namespace f4m_141b17730

// @f4 0x141b17750
// CompactingStore::Store::FlushBatchDeallocates   compactingstore.cpp:1447
namespace f4m_141b17760 {
class BSNonReentrantSpinLock
{
public:
    uint32_t lock;
    uint32_t unk04;
};

namespace CompactingStore
{
    class BlockHeader;
    class FreeBlock;
    class StoreBlock;

    // Pointers waiting to be freed, kept in fixed blocks of 32 slots; emptied blocks go to a free list.
    class BatchDeallocateOperation
    {
    public:
        struct Block
        {
            void* items[32];
            Block* next;
        };

        void ReleaseHeadBlock()
        {
            Block* next = head->next;
            if (head == tail)
            {
                writePos = 0;
                readPos = 0;
                tailLink = &head;
                tail = 0;
            }
            else
            {
                readPos = next->items;
            }
            head->next = freeBlocks;
            freeBlocks = head;
            head = next;
        }

        void PopFront()
        {
            *readPos = 0;
            ++readPos;
            if (readPos >= head->items + 32)
                ReleaseHeadBlock();
            --count;
        }

        uint64_t unk00;
        Block* head;
        Block** tailLink;
        Block* tail;
        Block* freeBlocks;
        void** writePos;
        void** readPos;
        uint32_t count;
    };

    class Store
    {
    public:
        virtual ~Store();

        void FlushBatchDeallocates();

    private:
        void ProcessBatchDeallocate(BatchDeallocateOperation& arOperation);

    public:
        BSNonReentrantSpinLock Lock;
        void* pAllocBase;
        void* pAllocEndMin;
        void* pAllocEnd;
        void* pStoreEnd;
        BlockHeader* pLastBlock;
        FreeBlock* pSmallFreeA[66];
        FreeBlock* pCurrentFree;
        FreeBlock* pNextMerge;
        StoreBlock* pStoreBlockMin;
        StoreBlock* pNextStoreBlock;
        StoreBlock* pFreeStoreBlockList;
        unsigned int CurrentThread;
        unsigned __int64 uiAllocated;
        unsigned int uiNumAllocatedBlocks;
        unsigned __int64 uiFree;
        unsigned int uiNumFreeBlocks;
        unsigned int uiCompacted;
        unsigned int uiBatchDeallocateTlsSlot;
    };
}

// src: PC_PDB_2019 0x141b17760
void CompactingStore::Store::FlushBatchDeallocates()
{
    BatchDeallocateOperation* operation = (BatchDeallocateOperation*)TlsGetValue(uiBatchDeallocateTlsSlot);
    if (operation)
    {
        ProcessBatchDeallocate(*operation);
        while (operation->count)
            operation->PopFront();
        while (operation->head)
            operation->ReleaseHeadBlock();
        operation->tailLink = &operation->head;
        operation->tail = 0;
        operation->writePos = 0;
        operation->readPos = 0;
    }
}
}   // namespace f4m_141b17760

// @f4 0x141b17860
// CompactingStore::Store::AllocateAlignPinned   compactingstore.cpp:1500
namespace f4m_141b17870 {
class IMemoryTracker;

namespace CompactingStore
{
	struct StoreBlock;
	class MoveCallback;

	class HandleType
	{
	public:
		StoreBlock* pStoreBlock;
	};

	class Store
	{
	public:
		// Q14: noalias stands in for AllocateAlign's body, which the original unit compiled in this same file; with it in view the compiler sees the handle's address is not kept, so the final call stays a tail jump.
		__declspec(noalias) bool AllocateAlign(IMemoryTracker* apTrack, bool abTrack, HandleType& arResult, unsigned __int64 auiSize, unsigned __int64 auiAlignment, MoveCallback* apCallback, bool abMustSucceed, bool abAllowExtend);
		void RequestFullCompact();
		void* AllocateAlignPinned(IMemoryTracker* apTrack, bool abTrack, unsigned __int64 auiSize, unsigned __int64 auiAlignment);
	};

	class Accessor
	{
		friend class Store;

	private:
		// Pointer to volatile, as in the original's decorated name.
		static void* BeginStoreBlockAccess(volatile StoreBlock* apBlock);
	};
}

// src: PC_PDB_2019 0x141b17870
// Allocates a pinned block: on success the store is compacted and the block is opened for access.
void* CompactingStore::Store::AllocateAlignPinned(IMemoryTracker* apTrack, bool abTrack, unsigned __int64 auiSize, unsigned __int64 auiAlignment)
{
	HandleType hresult;
	hresult.pStoreBlock = nullptr;
	void* pResult = nullptr;  // Q14: one result and a single return; two returns place the handle's zero store differently.
	if (AllocateAlign(apTrack, abTrack, hresult, auiSize, auiAlignment, nullptr, true, true))
	{
		RequestFullCompact();
		pResult = Accessor::BeginStoreBlockAccess(hresult.pStoreBlock);
	}
	return pResult;
}
}   // namespace f4m_141b17870

// @f4 0x141b178d0
// CompactingStore::Store::DeallocatePinned   compactingstore.cpp:1516
namespace f4m_141b178e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct SpinWait
{
    unsigned int count;
    SpinWait() : count(0) {}
    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock
{
    volatile long lLock;

    void Lock()
    {
        SpinWait spin;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
            spin.Wait();
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

class IMemoryTracker;

namespace CompactingStore {

struct StoreBlock
{
    char pad00[8];
    volatile long uiPinCount;       // 0x08
};

class Store
{
public:
    void DeallocatePinned(IMemoryTracker* apTrack, bool abTrack, void* apPtr);

    virtual void Slot0();
    BSNonReentrantSpinLock Lock;    // 0x08
    char pad0c[0x270 - 0x0c];
    uint32_t CurrentThread;         // 0x270

private:
    void DeallocateBlock(IMemoryTracker* apTrack, bool abTrack, StoreBlock* apBlock) throw();
};

// src: PC_PDB_2019 0x141b178e0
void Store::DeallocatePinned(IMemoryTracker* apTrack, bool abTrack, void* apPtr)
{
    if (apPtr)
    {
        BSAutoLock<BSNonReentrantSpinLock> kAutoLock(Lock);
        CurrentThread = GetCurrentThreadId();
        StoreBlock* block = ((StoreBlock**)apPtr)[-1];
        _InterlockedDecrement(&block->uiPinCount);
        DeallocateBlock(apTrack, abTrack, block);
        CurrentThread = 0;
    }
}

}
}   // namespace f4m_141b178e0

// @f4 0x141b179a0
// CompactingStore::Store::RequestDecommit   compactingstore.cpp:987
namespace f4m_141b179b0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Heap_141b179b0
{
    void CompactingStore_Store_RequestDecommit(bool flush);
    void CompactingStore_Store_RequestCompact(uint64_t size);
    void CompactingStore_Store_TryDecommit();

    char pad00[8];
    volatile long lock;     // 0x08
    char pad0c[4];
    uint64_t start;         // 0x10
    uint64_t base;          // 0x18
    uint64_t top;           // 0x20
    char pad28[0x230];
    uint64_t limit;         // 0x258
    char pad260[0x10];
    uint32_t owner;         // 0x270
    char pad274[0x14];
    uint64_t committed;     // 0x288
};

void Heap_141b179b0::CompactingStore_Store_RequestDecommit(bool flush)
{
    bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        owner = GetCurrentThreadId();
        if (committed >= 0x10000 && top > base)
        {
            CompactingStore_Store_RequestCompact(limit - start);
            CompactingStore_Store_TryDecommit();
        }
        else if (flush)
            CompactingStore_Store_RequestCompact(limit - start);
        owner = 0;
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
}
}   // namespace f4m_141b179b0

// @f4 0x141b17a40
// CompactingStore::Store::RequestFullCompact   compactingstore.cpp:1030
namespace f4m_141b17a50 {
// Blocks the calling thread for the given number of milliseconds.  src: Win32
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);

// The id of the calling thread.  src: Win32
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

// Runs the locked update step of the object.  src: reasoned name
extern "C" void CompactingStore_Store_RequestCompact(void* self, uint64_t value);

// A one-word busy flag.  src: reasoned name
struct BusyFlag {
    volatile long flag;  // 0x00
};

// The object guarded by the busy flag.  src: reasoned name
struct GuardedObject {
    uint8_t pad00[0x08];
    BusyFlag lock;        // 0x08
    uint8_t pad0c[0x04];
    uint64_t field10;     // 0x10
    uint8_t pad18[0x240];
    uint64_t field258;    // 0x258
    uint8_t pad260[0x10];
    uint32_t threadId;    // 0x270
};

// Takes the busy flag, updates the object on the current thread and releases it.
// src: reasoned name
void GuardedObject_Update(GuardedObject* self)
{
    BusyFlag* lock = &self->lock;
    uint32_t spin = 0;

    if (_InterlockedCompareExchange(&lock->flag, 1, 0) != 0) {
        do {
            if (spin < 0x2710) {
                ++spin;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange(&lock->flag, 1, 0) != 0);
    }
    _mm_mfence();

    self->threadId = GetCurrentThreadId();
    CompactingStore_Store_RequestCompact(self, self->field258 - self->field10);
    self->threadId = 0;

    if (lock != NULL) {
        _mm_mfence();
        _InterlockedExchange(&lock->flag, 0);
    }
}
}   // namespace f4m_141b17a50

// @f4 0x141b17af0
// CompactingStore::Store::RequestCompactForSize   compactingstore.cpp:1039
namespace f4m_141b17b00 {
extern "C" unsigned long (__stdcall* imp_GetCurrentThreadId)();
extern "C" void CompactingStore_Store_RequestCompact(void* self, void* ptr);

struct Cls_141b17b00 {
    uint8_t unk00[8];
    volatile long lock;
    uint8_t unk0c[0x264];
    uint32_t threadId;
    uint8_t unk274[0x14];
    uint64_t unk288;
};

extern "C" void CompactingStore_Store_RequestCompactForSize(Cls_141b17b00* self, uint64_t* ptr)
{
    uint64_t* rdi = reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x10);
    if (self->unk288 < reinterpret_cast<uint64_t>(rdi)) {
        return;
    }
    long expected = 0;
    uint8_t ok = (_InterlockedCompareExchange(&self->lock, 1, expected) == 0);
    if (!ok) {
        return;
    }
    _mm_mfence();
    self->threadId = imp_GetCurrentThreadId();
    CompactingStore_Store_RequestCompact(self, rdi);
    self->threadId = 0;
    _mm_mfence();
    _InterlockedExchange(&self->lock, 0);
}
}   // namespace f4m_141b17b00

// @f4 0x141b17b60
// CompactingStore::Store::RequestStepMerge   compactingstore.cpp:1008
namespace f4m_141b17b70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Node_141b17b70
{
    char pad00[0x10];
    Node_141b17b70* next;   // 0x10
};

struct Heap_141b17b70
{
    void CompactingStore_Store_RequestStepMerge();
    void CompactingStore_Store_MergeFrom(Node_141b17b70* node);
    void CompactingStore_Store_TryDecommit();

    char pad00[8];
    volatile long lock;     // 0x08
    char pad0c[0x23c];
    Node_141b17b70* head;   // 0x248
    Node_141b17b70* current;    // 0x250
    char pad258[0x18];
    uint32_t owner;         // 0x270
};

void Heap_141b17b70::CompactingStore_Store_RequestStepMerge()
{
    bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        owner = GetCurrentThreadId();
        Node_141b17b70* node = current;
        if (!node)
            node = head;
        if (node)
        {
            CompactingStore_Store_MergeFrom(node);
            node = node->next;
        }
        current = node;
        CompactingStore_Store_TryDecommit();
        owner = 0;
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
}
}   // namespace f4m_141b17b70

// @f4 0x141b17bf0
// CompactingStore::Store::QSizePinned   compactingstore.cpp:1533
namespace f4m_141b17c00 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// BSNonReentrantSpinLock  src: PDB 1.10.155
struct BSNonReentrantSpinLock {
    unsigned int uiLock;
};

// CompactingStore::Store  src: PDB 1.10.155
struct CompactingStoreStore {
    unsigned char pad0[8];
    BSNonReentrantSpinLock Lock;  // 0x08
    unsigned char pad1[0x264];
    unsigned int CurrentThread;   // 0x270
};

// CompactingStore::Store::QSizePinned  src: PDB 1.10.155
unsigned __int64 CompactingStore_Store_QSizePinned(CompactingStoreStore* self, unsigned int* apPtr)
{
    unsigned __int64 result = 0;
    if (apPtr != nullptr)
    {
        BSNonReentrantSpinLock* lock = &self->Lock;
        for (unsigned int spinCount = 0;
             _InterlockedCompareExchange((long*)&lock->uiLock, 1, 0) != 0; )
        {
            if (spinCount < 0x2710)
            {
                ++spinCount;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        _mm_mfence();
        self->CurrentThread = (unsigned int)GetCurrentThreadId();
        result = apPtr[-4] & 0xFFFFFFFCu;
        self->CurrentThread = 0;
        if (lock != nullptr)
        {
            _mm_mfence();
            _InterlockedExchange((long*)&lock->uiLock, 0);
        }
    }
    return result;
}
}   // namespace f4m_141b17c00

// @f4 0x141b17cb0
// CompactingStore::Store::Size   compactingstore.cpp:1556
namespace f4m_141b17cc0 {
// CompactingStore::Store keeps its entries in a compacted block. A reference
// holds a pointer to an entry's data; the entry's leading qword lies 0x10
// bytes before that data pointer. This accessor returns that leading qword.
class CompactingStore {
public:
    class Store {
    public:
        void* CompactingStore_Store_Size(void* ref);
    };
};

void* CompactingStore::Store::CompactingStore_Store_Size(void* ref)
{
    char* entry = *static_cast<char**>(ref);
    return *reinterpret_cast<void**>(entry - 0x10);
}
}   // namespace f4m_141b17cc0

// @f4 0x141b17cc0
// CompactingStore::Store::GetMemoryStats   compactingstore.cpp:1563
namespace f4m_141b17cd0 {
struct MemoryStats_141b17cd0
{
    const char* name;        
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint32_t unk20;          
    uint32_t unk24;          
    uint64_t unk28;          
};

struct CompactingStore_141b17cd0
{
    uint8_t unk00[0x10];
    uint32_t unk10;          
    uint8_t unk14[0xc];
    uint32_t unk20;          
    uint8_t unk24[0x4];
    uint32_t unk28;          
    uint8_t unk2c[0x22c];
    uint32_t unk258;         
    uint8_t unk25c[0x1c];
    uint32_t unk278;         
    uint32_t unk27c;
    uint32_t unk280;         
    uint32_t unk284;
    uint32_t unk288;         
};

extern const char cstoreName_f[];

void CompactingStore_Store_GetMemoryStats(CompactingStore_141b17cd0* store, MemoryStats_141b17cd0* stats)
{
    stats->name = cstoreName_f;

    uint32_t used = store->unk28 - store->unk258;
    used = (used + 0xffff) & 0xffff0000;
    used += store->unk20;
    used -= store->unk10;
    stats->unk10 = used;

    stats->unk28 = store->unk288;

    uint32_t total = (store->unk280 << 4) + store->unk278;
    stats->unk08 = total;

    stats->unk18 = store->unk28 - store->unk10;

    stats->unk20 = 0x2a0;
}
}   // namespace f4m_141b17cd0

// @f4 0x141b17d20
// CompactingStore::Store::GetHeapStats   compactingstore.cpp:1580
namespace f4m_141b17d30 {
struct HeapStats
{
    const char* pHeapName;
    uint64_t MemHeapSize;
    uint64_t MemHeapCommitted;
    uint64_t iMemAllocatedToBlocks;
    int iNumBlocks;
    int iNumFreeBlocks;
    uint64_t iMemFreeInBlocks;
    uint64_t iMemUsedInBlocks;
    uint64_t iSmallestFreeBlock;
    uint64_t iLargestFreeBlock;
    uint64_t iHeapOverhead;
    uint64_t iFreeListOverhead;
    uint64_t iBlockOverhead;
    uint64_t iTotalFree;
};

class IMemoryStoreBase
{
public:
    virtual ~IMemoryStoreBase();
};

namespace CompactingStore
{
    struct BlockHeader;
    struct FreeBlock;
    struct StoreBlock;

    class Store : public IMemoryStoreBase
    {
    public:
        void GetHeapStats(HeapStats* apStats, bool abFullBlockInfo);

    private:
        BSNonReentrantSpinLock Lock;
        void* pAllocBase;
        void* pAllocEndMin;
        void* pAllocEnd;
        void* pStoreEnd;
        BlockHeader* pLastBlock;
        FreeBlock* pSmallFreeA[66];
        FreeBlock* pCurrentFree;
        FreeBlock* pNextMerge;
        StoreBlock* pStoreBlockMin;
        StoreBlock* pNextStoreBlock;
        StoreBlock* pFreeStoreBlockList;
        unsigned int CurrentThread;
        uint64_t uiAllocated;
        unsigned int uiNumAllocatedBlocks;
        uint64_t uiFree;
        unsigned int uiNumFreeBlocks;
        unsigned int uiCompacted;
        unsigned int uiBatchDeallocateTlsSlot;
    };
}

extern const char cstoreName_2[]; // cstoreName

// src: PC_PDB_2019 0x141b17d30
void CompactingStore::Store::GetHeapStats(HeapStats* apStats, bool abFullBlockInfo)
{
    unsigned int storeBlockBytes = (static_cast<unsigned int>(reinterpret_cast<char*>(pStoreEnd) - reinterpret_cast<char*>(pStoreBlockMin)) + 0xffff) & 0xffff0000;
    uint64_t committedBytes = storeBlockBytes + reinterpret_cast<uintptr_t>(pAllocEnd) - reinterpret_cast<uintptr_t>(pAllocBase); // Q14: the committed byte count, kept for the bytes (362 B with it, 362 B without but the bytes differ; the PDB lists no such local)
    uint64_t allocated = uiAllocated;
    uint64_t freeBytes = uiFree;
    unsigned int blocks = uiNumFreeBlocks + uiNumAllocatedBlocks; // Q14: the total block count, kept for the bytes (362 B with it, 362 B without but the bytes differ; the PDB lists no such local)

    apStats->pHeapName = cstoreName_2;
    apStats->MemHeapSize = static_cast<unsigned int>(reinterpret_cast<char*>(pStoreEnd) - static_cast<char*>(pAllocBase));
    apStats->MemHeapCommitted = static_cast<unsigned int>(committedBytes);
    apStats->iMemAllocatedToBlocks = static_cast<int>(allocated + freeBytes);
    apStats->iNumBlocks = static_cast<int>(blocks);
    apStats->iNumFreeBlocks = static_cast<int>(uiNumFreeBlocks);
    apStats->iHeapOverhead = sizeof(Store);
    uint64_t blockOverhead = static_cast<uint64_t>(uiNumFreeBlocks) * 24 + (static_cast<uint64_t>(uiNumAllocatedBlocks) << 5);
    apStats->iSmallestFreeBlock = 0xfffffff;
    apStats->iLargestFreeBlock = 0;
    apStats->iBlockOverhead = blockOverhead;
    apStats->iFreeListOverhead = static_cast<uint64_t>(storeBlockBytes) - blockOverhead;
    apStats->iMemFreeInBlocks = static_cast<int>(freeBytes);
    apStats->iMemUsedInBlocks = static_cast<int>(allocated);

    if (!abFullBlockInfo)
        return;

    bool locked = _InterlockedCompareExchange(reinterpret_cast<long*>(&Lock.uiLock), 1, 0) == 0;
    if (locked)
        _mm_mfence();
    else if (CurrentThread != GetCurrentThreadId())
        return;

    apStats->iMemFreeInBlocks = 0;
    apStats->iMemUsedInBlocks = 0;
    if (!locked)
        return;

    char* end = static_cast<char*>(pAllocEnd);
    for (char* block = static_cast<char*>(pAllocBase); block < end; )
    {
        uint64_t header = *reinterpret_cast<uint64_t*>(block);
        unsigned int size = static_cast<unsigned int>(header) & ~3u;
        apStats->iMemUsedInBlocks += size;
        if (!(header & 1))
        {
            if (size < static_cast<unsigned int>(apStats->iSmallestFreeBlock))
                apStats->iSmallestFreeBlock = size;
            if (size > static_cast<unsigned int>(apStats->iLargestFreeBlock))
                apStats->iLargestFreeBlock = size;
        }
        block += size;
    }
    _mm_mfence();
    _InterlockedExchange(reinterpret_cast<long*>(&Lock.uiLock), 0);
}
}   // namespace f4m_141b17d30

// @f4 0x141b17e90
// CompactingStore::Store::ContainsBlockImpl   compactingstore.cpp:1550
namespace f4m_141b17ea0 {
struct Pool_141b17ea0 {
    char unk000[0x28];
    const char* end;     // 28
    char unk030[0x228];
    const char* base;    // 258
};

// src: reasoned; true when the address is a 16-byte-aligned block inside the pool. Name unknown.
bool CompactingStore_Store_ContainsBlockImpl(const Pool_141b17ea0* pool, const char* address)
{
    const char* base = pool->base;
    return ((unsigned char)((unsigned char)(unsigned long long)address - (unsigned char)(unsigned long long)base) & 0xf) == 0
        && address >= base && address < pool->end;
}
}   // namespace f4m_141b17ea0

// @f4 0x141b17ec0
// CompactingStore::Store::RequestCompact   compactingstore.cpp:875
namespace f4m_141b17ed0 {
extern int CompactingStore_uiWantFree;

class IMemoryStoreBase
{
public:
    virtual ~IMemoryStoreBase();
};

namespace CompactingStore {

struct BlockHeader;
struct FreeBlock;

class Store : public IMemoryStoreBase
{
public:
    uint64_t RequestCompact(uint64_t auiAmount);

private:
    uint64_t MergeFrom(FreeBlock* apBlock);
    uint64_t PushFree(FreeBlock*& apBlock, bool abFlag);
    uint64_t UpdateFree(FreeBlock*& apBlock);
    BlockHeader* MergeBlockList(FreeBlock*& apList, BlockHeader* apPrev);

    char pad08[0x30 - 0x08];
    BlockHeader* pLastBlock;            // 0x30
    FreeBlock* pSmallFreeA[66];         // 0x38
    FreeBlock* pCurrentFree;            // 0x248
    char pad250[0x290 - 0x250];
    uint32_t uiNumFreeBlocks;           // 0x290
    uint32_t uiCompacted;               // 0x294
};

// src: PC_PDB_2019 0x141b17ed0
uint64_t Store::RequestCompact(uint64_t auiAmount)
{
    uint64_t result = 0;
    if (uiCompacted < 1 && uiNumFreeBlocks > 1)
    {
        BlockHeader* block = pLastBlock;
        for (uint32_t i = 0; i < 66; ++i)
            block = MergeBlockList(pSmallFreeA[i], block);
        block = MergeBlockList(pCurrentFree, block);
        if (block != pLastBlock)
        {
            FreeBlock* pgap = (FreeBlock*)block;
            uint64_t status = PushFree(pgap, true);
            do
            {
                if (CompactingStore_uiWantFree)
                {
                    status = 0;
                }
                else if (status)
                {
                    if (!(status & 1))
                    {
                        uint64_t merged = MergeFrom(pgap);
                        if (merged >= auiAmount)
                        {
                            status = 0;
                            result = merged;
                        }
                        else
                        {
                            status = PushFree(pgap, true);
                        }
                    }
                    else
                    {
                        status = UpdateFree(pgap);
                    }
                }
            } while (pgap && status);
        }
        ++uiCompacted;
    }
    return result;
}

}
}   // namespace f4m_141b17ed0

// @f4 0x141b17fd0
// CompactingStore::Store::TryDecommit   compactingstore.cpp:941
namespace f4m_141b17fe0 {
extern "C" __declspec(dllimport) int VirtualFree(void* address, size_t size, uint32_t type);

struct Heap_141b17fe0
{
    void CompactingStore_Store_TryDecommit();
    void CompactingStore_Store_RemoveFreeBlock(uint64_t* block, uint64_t size);
    void CompactingStore_Store_InsertFreeBlock(uint64_t* block, uint64_t size);

    char pad00[0x18];
    uint64_t base;          // 0x18
    uint64_t top;           // 0x20
    char pad28[8];
    uint64_t* lastBlock;    // 0x30
    char pad38[0x220];
    uint64_t limit;         // 0x258
    char pad260[0x28];
    uint64_t committed;     // 0x288
};

void Heap_141b17fe0::CompactingStore_Store_TryDecommit()
{
    uint64_t* block = lastBlock;
    if (!block)
        return;
    uint64_t size = *block;
    if (size & 1)
        return;
    uint64_t end = (top + 0xffff) & 0xffff0000ULL;
    if (end > limit)
        return;
    uint64_t blockEnd = (uint64_t)block + 0x18;
    uint64_t start = base;
    uint64_t aligned = (blockEnd + 0xffff) & 0xffff0000ULL;
    if (aligned > start)
        start = aligned;
    if (start >= blockEnd && start < end)
    {
        uint64_t length = end - start;
        if (length != 0)
        {
            CompactingStore_Store_RemoveFreeBlock(block, size);
            committed -= length;
            size -= length;
            top = start;
            VirtualFree((void*)start, length, 0x4000);
            *block = size;
            CompactingStore_Store_InsertFreeBlock(block, size);
        }
    }
}
}   // namespace f4m_141b17fe0

// @f4 0x141b18280
// CompactingStore::Store::DeallocateBlock   compactingstore.cpp:1341
namespace f4m_141b18290 {
struct BlockHeader_141b18290
{
    union {
        uint32_t size;                        
        uint64_t aligned;                     
    };
    BlockHeader_141b18290* prev;              
    BlockHeader_141b18290* next;              
};

struct Handle_141b18290
{
    uint8_t* userData;                        
    uint32_t marker;                          
    uint32_t unk0c;                           
};

struct Manager_141b18290
{
    uint64_t unk00;                           
    uint64_t unk08;                           
    uint64_t unk10;                           
    uint64_t unk18;                           
    uint64_t unk20;                           
    uint64_t unk28;                           
    uint64_t unk30;                           
    BlockHeader_141b18290* freeLists[66];     
    BlockHeader_141b18290* overflowList;      
    uint64_t unk250;                          
    uint64_t unk258;                          
    uint64_t unk260;                          
    Handle_141b18290* pendingHead;            
    uint64_t unk270;                          
    uint64_t availableBytes;                  
    uint32_t activeCount;                     
    uint32_t unk284;                          
    uint64_t allocatedBytes;                  
    uint32_t freeCount;                       
    uint32_t lastCounter;                     
};

void CompactingStore_Store_MergeFrom(Manager_141b18290* manager);
void CompactingStore_Store_TryDecommit(Manager_141b18290* manager);

void CompactingStore_Store_DeallocateBlock(Manager_141b18290* manager, void* unused1, void* unused2, Handle_141b18290* handle)
{
    if (!handle)
        return;

    uint8_t* userData = handle->userData;
    BlockHeader_141b18290* header = (BlockHeader_141b18290*)((uint64_t*)userData - 2);
    uint32_t size = header->size & 0xfffffffc;
    uint32_t units = (uint32_t)(((uint64_t)size + 7) / 8);
    header->aligned = size;
    manager->allocatedBytes += size;
    uint32_t index = units - 1;

    BlockHeader_141b18290** bucket;
    if (index < 66)
        bucket = &manager->freeLists[index];
    else
        bucket = &manager->overflowList;

    if (*bucket) {
        header->next = *bucket;
        header->prev = (*bucket)->prev;
        (*bucket)->prev->next = header;
        (*bucket)->prev = header;
    } else {
        header->prev = header;
        header->next = header;
    }
    *bucket = header;

    ++manager->freeCount;
    manager->availableBytes -= size;
    --manager->activeCount;
    CompactingStore_Store_MergeFrom(manager);
    CompactingStore_Store_TryDecommit(manager);

    handle->marker = 0xffffffff;
    handle->userData = (uint8_t*)manager->pendingHead;
    manager->pendingHead = handle;
    manager->lastCounter = 0;
}
}   // namespace f4m_141b18290

// @f4 0x141b18370
// CompactingStore::Store::RemoveFreeBlock   compactingstore.cpp:434
namespace f4m_141b18380 {
// src: reasoned
namespace CompactingStore {
struct FreeBlock {
    unsigned __int64 uiSize;
    FreeBlock* pPrev;
    FreeBlock* pNext;
};
struct BlockHeader { unsigned __int64 uiSize; };
class Store {
public:
    char pad0[56];
    FreeBlock* pSmallFreeA[66];
    FreeBlock* pCurrentFree;
    FreeBlock* pNextMerge;
    char pad1[56];
    unsigned int uiNumFreeBlocks;
    void RemoveFreeBlock(BlockHeader* apFreeBlock, unsigned __int64 auiSize);
};
}

void CompactingStore::Store::RemoveFreeBlock(BlockHeader* apFreeBlock, unsigned __int64 auiSize) {
    FreeBlock* pBlock = (FreeBlock*)apFreeBlock;
    unsigned int idx = (unsigned int)((auiSize + 7) >> 3) - 1;
    FreeBlock** ppHead;
    if (idx < 66)
        ppHead = &pSmallFreeA[idx];
    else
        ppHead = &pCurrentFree;
    if (pBlock->pNext == pBlock) {
        *ppHead = 0;
    } else {
        pBlock->pNext->pPrev = pBlock->pPrev;
        pBlock->pPrev->pNext = pBlock->pNext;
        if (*ppHead == pBlock)
            *ppHead = pBlock->pNext;
        pBlock->pNext = (FreeBlock*)0xdecafbad;
        pBlock->pPrev = (FreeBlock*)0xdecafbad;
    }
    --uiNumFreeBlocks;
    if (pBlock == pNextMerge)
        pNextMerge = pCurrentFree;
}
}   // namespace f4m_141b18380

// @f4 0x141b18400
// CompactingStore::Store::InsertFreeBlock   compactingstore.cpp:467
namespace f4m_141b18410 {
struct FreeNode {
    void* unk0;
    FreeNode* prev;
    FreeNode* next;
};

struct FreeBins {
    char unk0[0x38];
    FreeNode* bins[0x42];
    FreeNode* largeBin;
    char unk250[0x40];
    unsigned int count;
};

void __fastcall fn_141b18410(FreeBins* self, FreeNode* node, unsigned long long size) {
    unsigned long long idx = (size + 7) >> 3;
    unsigned int b = (unsigned int)idx - 1;
    FreeNode** headPtr = (b < 0x42) ? &self->bins[b] : &self->largeBin;
    FreeNode* head = *headPtr;
    if (head) {
        node->next = head;
        node->prev = (*headPtr)->prev;
        (*headPtr)->prev->next = node;
        (*headPtr)->prev = node;
        *headPtr = node;
        ++self->count;
    } else {
        node->prev = node;
        node->next = node;
        *headPtr = node;
        ++self->count;
    }
}
}   // namespace f4m_141b18410

// @f4 0x141b18610
// CompactingStore::Store::EndBatchDeallocate   compactingstore.cpp:1439
namespace f4m_141b18620 {
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long index, void* value);

void CompactingStore_Store_ProcessBatchDeallocate(void* store);

struct Store_141b18620 {
    char unk000[0x298];
    unsigned long tlsIndex;  // 298
};

// src: Windows import (TlsSetValue); CompactingStore_Store_ProcessBatchDeallocate, then clears this thread slot. Name unknown.
int CompactingStore_Store_EndBatchDeallocate(Store_141b18620* store)
{
    CompactingStore_Store_ProcessBatchDeallocate(store);
    return TlsSetValue(store->tlsIndex, 0);
}
}   // namespace f4m_141b18620

// @f4 0x141b18660
// CompactingStore::Store::GetBestScoredBlockFromList   compactingstore.cpp:1103
namespace f4m_141b18670 {
namespace CompactingStore
{
    struct FreeBlock
    {
        unsigned __int64 uiSize;
        FreeBlock* pLeft;
        FreeBlock* pRight;
    };

    class Store
    {
    public:
        FreeBlock* GetBestScoredBlockFromList(
            FreeBlock* apList,
            unsigned int auiSize,
            unsigned int auiAlignment,
            unsigned int auiAlignPadMask,
            unsigned int auiAlignMask,
            unsigned __int64& aruiResultAddr,
            unsigned __int64& aruiEndAddr,
            unsigned __int64& aruiTrailerAddr,
            unsigned __int64& aruiLeaderSize,
            unsigned __int64& aruiBlockToUseSize);
    };
}

// src: PC_PDB_2019 0x141b18670
CompactingStore::FreeBlock* CompactingStore::Store::GetBestScoredBlockFromList(
    CompactingStore::FreeBlock* apList,
    unsigned int auiSize,
    unsigned int auiAlignment,
    unsigned int auiAlignPadMask,
    unsigned int auiAlignMask,
    unsigned __int64& aruiResultAddr,
    unsigned __int64& aruiEndAddr,
    unsigned __int64& aruiTrailerAddr,
    unsigned __int64& aruiLeaderSize,
    unsigned __int64& aruiBlockToUseSize)
{
    FreeBlock* best = 0;

    if (apList != 0)
    {
        unsigned __int64 bestStart = 0, bestLeader = 0, bestAligned = 0, bestEnd = 0, bestScore = 0;
        unsigned int score = auiSize;
        unsigned __int64 maxScore = 0xffffffff;

        FreeBlock* node = apList;
        do
        {
            unsigned __int64 start = node->uiSize;
            unsigned int aligned = ((unsigned int)node + (auiAlignPadMask + 0x10)) & auiAlignMask;
            unsigned __int64 blockEnd = start + (unsigned __int64)node;
            aligned -= 0x10;
            unsigned __int64 leader = (unsigned __int64)aligned - (unsigned __int64)node;
            if (leader - 1 <= 0x17)
            {
                aligned += auiAlignment;
                leader += auiAlignment;
            }
            score += aligned;
            if (score <= blockEnd && (leader - score + blockEnd) < maxScore)
            {
                best = node;
                bestStart = start;
                bestLeader = leader;
                bestAligned = aligned;
                bestEnd = blockEnd;
                bestScore = score;
            }
            node = node->pRight;
            score = auiSize;
        } while (node != apList);

        aruiBlockToUseSize = bestStart;
        aruiLeaderSize = bestLeader;
        aruiResultAddr = bestAligned;
        aruiEndAddr = bestEnd;
        aruiTrailerAddr = bestScore;
    }

    return best;
}
}   // namespace f4m_141b18670

// @f4 0x141b18790
// CompactingStore::Store::MergeFrom   compactingstore.cpp:495
namespace f4m_141b187a0 {
namespace CompactingStore {
struct BlockHeader;
struct StoreBlock;
struct FreeBlock {
    size_t uiSize;
    FreeBlock* pPrev;
    FreeBlock* pNext;

    FreeBlock* Advance(size_t count) {
        return reinterpret_cast<FreeBlock*>(reinterpret_cast<char*>(this) + count);
    }
};
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase();
};
class Store : public IMemoryStoreBase {
    void* Lock;
    void* pAllocBase;
    void* pAllocEndMin;
    FreeBlock* pAllocEnd;
    void* pStoreEnd;
    FreeBlock* pLastBlock;
    FreeBlock* pSmallFreeA[66];
    FreeBlock* pCurrentFree;
    FreeBlock* pNextMerge;
    StoreBlock* pStoreBlockMin;
    StoreBlock* pNextStoreBlock;
    StoreBlock* pFreeStoreBlockList;
    unsigned CurrentThread;
    unsigned __int64 uiAllocated;
    unsigned uiNumAllocatedBlocks;
    unsigned __int64 uiFree;
    unsigned uiNumFreeBlocks;

    __forceinline FreeBlock*& FreeList(size_t length) {
        unsigned index = unsigned((length + 7) / 8) - 1;
        return index < 66 ? pSmallFreeA[index] : pCurrentFree;
    }
    __forceinline void RemoveFree(FreeBlock* block, size_t length) {
        FreeBlock*& head = FreeList(length);
        if (block->pNext == block)
            head = 0;
        else {
            block->pNext->pPrev = block->pPrev;
            block->pPrev->pNext = block->pNext;
            if (head == block)
                head = block->pNext;
            block->pPrev = block->pNext = reinterpret_cast<FreeBlock*>(0xdecafbadU);
        }
        if (block == pNextMerge)
            pNextMerge = pCurrentFree;
        --uiNumFreeBlocks;
    }
    __forceinline void AddFree(FreeBlock* block, size_t length) {
        FreeBlock*& head = FreeList(length);
        if (head) {
            block->pNext = head;
            block->pPrev = head->pPrev;
            head->pPrev->pNext = block;
            head->pPrev = block;
        } else {
            block->pNext = block->pPrev = block;
        }
        head = block;
        ++uiNumFreeBlocks;
    }
    size_t MergeFrom(FreeBlock* apFreeBlock);
};

// src: PC_PDB_2019 0x141b187a0
size_t Store::MergeFrom(FreeBlock* apFreeBlock)
{
    size_t size = apFreeBlock->uiSize;
    FreeBlock* last = apFreeBlock;
    FreeBlock* adjacent = apFreeBlock->Advance(size);
    size_t length;
    if (adjacent < pAllocEnd && !((length = adjacent->uiSize) & 1)) {
        RemoveFree(apFreeBlock, size);
        do {
            last = adjacent;
            RemoveFree(adjacent, length);
            size += length;
            adjacent = adjacent->Advance(length);
        } while (adjacent < pAllocEnd && !((length = adjacent->uiSize) & 1));
        apFreeBlock->uiSize = size;
        AddFree(apFreeBlock, size);
    }
    if (last == pLastBlock)
        pLastBlock = apFreeBlock;
    return size;
}
}
}   // namespace f4m_141b187a0

// @f4 0x141b18970
// CompactingStore::Store::PushFree   compactingstore.cpp:580
namespace f4m_141b18980 {
class IMemoryStoreBase
{
public:
    virtual ~IMemoryStoreBase();
};

namespace CompactingStore
{
struct BlockHeader
{
    uint64_t uiUnknown00;  // meaning unknown
};

struct FreeBlock : public BlockHeader
{
    FreeBlock* pLeft;
    FreeBlock* pRight;
};

// the block's owner, held through the handle: the data pointer, then flags
// (bits 23..30 alignment mask, bit 31 locked while the data moves)
struct StoreBlock
{
    void* pUnknown00;  // meaning unknown
    unsigned int uiUnknown08;  // meaning unknown
};

// Allocated block header (reasoned name), followed by its payload.
struct AllocatedBlock : public BlockHeader
{
    StoreBlock* pUnknown08;  // meaning unknown
};

// kept in the last qword of a block flagged 2
class MoveCallback
{
public:
    virtual void UnknownVirtual00(void* apDest, void* apSource, uint64_t auiSize);
};

// @f4-second-body 0x141b19660
inline void ExecuteMove(void* apDest, void* apSource, uint64_t auiHeader)
{
    size_t uiDataSize = (auiHeader & ~3u) - sizeof(AllocatedBlock);
    if (auiHeader & 2)
    {
        size_t uiMoveSize = uiDataSize - sizeof(MoveCallback*);
        MoveCallback* pCallback = *(MoveCallback**)((char*)apSource + uiMoveSize);
        pCallback->UnknownVirtual00(apDest, apSource, uiMoveSize);
        *(MoveCallback**)((char*)apDest + uiMoveSize) = pCallback;
    }
    else
    {
        memmove_s(apDest, uiDataSize, apSource, uiDataSize);
    }
}

// src: PC_PDB_2019 (CompactingStore::Store)
class Store : public IMemoryStoreBase
{
private:
    // @f4-second-body 0x141b18380
    void RemoveFreeBlock(BlockHeader* apBlock, uint64_t auiSize)
    {
        FreeBlock* pBlock = static_cast<FreeBlock*>(apBlock);
        unsigned int uiIndex = (unsigned int)((auiSize + 7) >> 3) - 1;
        FreeBlock*& rpList = uiIndex < 66 ? pSmallFreeA[uiIndex] : pCurrentFree;
        if (pBlock->pRight == pBlock)
        {
            rpList = 0;
        }
        else
        {
            pBlock->pRight->pLeft = pBlock->pLeft;
            pBlock->pLeft->pRight = pBlock->pRight;
            if (rpList == pBlock)
                rpList = pBlock->pRight;
            pBlock->pRight = (FreeBlock*)0xdecafbad;
            pBlock->pLeft = (FreeBlock*)0xdecafbad;
        }
        if (apBlock == pNextMerge)
            pNextMerge = pCurrentFree;
        --uiNumFreeBlocks;
    }

    // @f4-second-body 0x141b18410
    void InsertFreeBlock(BlockHeader* apBlock, uint64_t auiSize)
    {
        FreeBlock* pBlock = static_cast<FreeBlock*>(apBlock);
        unsigned int uiIndex = (unsigned int)((auiSize + 7) >> 3) - 1;
        FreeBlock*& rpList = uiIndex < 66 ? pSmallFreeA[uiIndex] : pCurrentFree;
        if (rpList)
        {
            pBlock->pRight = rpList;
            pBlock->pLeft = rpList->pLeft;
            rpList->pLeft->pRight = pBlock;
            rpList->pLeft = pBlock;
            rpList = pBlock;
            ++uiNumFreeBlocks;
        }
        else
        {
            pBlock->pLeft = pBlock;
            pBlock->pRight = pBlock;
            rpList = pBlock;
            ++uiNumFreeBlocks;
        }
    }

    uint64_t PushFree(FreeBlock*& arpFreeBlock, bool abAllowAlignPad);

public:
    BSNonReentrantSpinLock Lock;
    void* pAllocBase;
    void* pAllocEndMin;
    void* pAllocEnd;
    void* pStoreEnd;
    BlockHeader* pLastBlock;
    FreeBlock* pSmallFreeA[66];
    FreeBlock* pCurrentFree;
    FreeBlock* pNextMerge;
    StoreBlock* pStoreBlockMin;
    StoreBlock* pNextStoreBlock;
    StoreBlock* pFreeStoreBlockList;
    unsigned int CurrentThread;
    uint64_t uiAllocated;
    unsigned int uiNumAllocatedBlocks;
    uint64_t uiFree;
    unsigned int uiNumFreeBlocks;
};

// src: PC_PDB_2019 0x141b18980
uint64_t Store::PushFree(FreeBlock*& arpFreeBlock, bool abAllowAlignPad)
{
    FreeBlock* pBlock = arpFreeBlock;
    uint64_t uiSize = pBlock->uiUnknown00;
    unsigned int uiPasses = abAllowAlignPad + 1;
    uint64_t uiHeader = 0;
    bool bAlignPad = false;
    for (;;)
    {
        BlockHeader* pNext = (BlockHeader*)((char*)pBlock + uiSize);
        bool bContinue;
        if (pNext < pAllocEnd)
        {
            do
            {
                bContinue = false;
                uiHeader = pNext->uiUnknown00;
                if (uiHeader & 1)
                {
                    StoreBlock* pStoreBlock = static_cast<AllocatedBlock*>(pNext)->pUnknown08;
                    uint64_t uiRemaining = uiSize;
                    unsigned int uiFlags = pStoreBlock->uiUnknown08 & 0x7f800000;
                    unsigned int uiAlignMask = uiFlags >> 23;
                    unsigned int uiAlign = uiAlignMask + 1;
                    AllocatedBlock* pNewHeader = (AllocatedBlock*)(((uint64_t)pBlock + sizeof(AllocatedBlock) + uiAlignMask) & (0 - uiAlign)) - 1;
                    uint64_t uiNewSize = (char*)pNewHeader - (char*)pBlock;
                    bool bFits;
                    if (bAlignPad)
                    {
                        if (uiNewSize == 0)
                        {
                            bFits = true;
                        }
                        else
                        {
                            if (uiNewSize < sizeof(FreeBlock))
                            {
                                uiNewSize += uiAlign;
                                pNewHeader = (AllocatedBlock*)((char*)pNewHeader + uiAlign);
                            }
                            uiRemaining -= uiNewSize;
                            bFits = uiRemaining <= uiSize && uiRemaining >= sizeof(FreeBlock);
                        }
                    }
                    else
                    {
                        bFits = uiNewSize == 0;
                    }
                    if (bFits && _InterlockedCompareExchange((long*)&pStoreBlock->uiUnknown08, uiFlags | 0x80000000, uiFlags) == (long)uiFlags)
                    {
                        FreeBlock* pNewBlock = 0;
                        char* pNewData = (char*)pNewHeader + sizeof(AllocatedBlock);
                        RemoveFreeBlock(pBlock, uiSize);
                        if (uiNewSize)
                        {
                            pBlock->uiUnknown00 = uiNewSize;
                            InsertFreeBlock(pBlock, uiNewSize);
                            pNewBlock = pBlock;
                            uiSize = uiRemaining;
                        }
                        _mm_mfence();
                        ExecuteMove(pNewData, static_cast<AllocatedBlock*>(pNext) + 1, uiHeader);
                        uint64_t uiBlockSize = uiHeader & ~3u;
                        pNewHeader->pUnknown08 = pStoreBlock;
                        pNewHeader->uiUnknown00 = uiHeader;
                        pStoreBlock->pUnknown00 = pNewData;
                        pBlock = (FreeBlock*)((char*)pNewHeader + uiBlockSize);
                        pBlock->uiUnknown00 = uiSize;
                        InsertFreeBlock(pBlock, uiSize);
                        _mm_mfence();
                        pStoreBlock->uiUnknown08 = uiFlags;
                        if (pNext == pLastBlock)
                            pLastBlock = pBlock;
                        if (uiNewSize > uiSize)
                        {
                            pBlock = pNewBlock;
                            pNext = pNewHeader;
                        }
                        else
                        {
                            bContinue = true;
                            pNext = (BlockHeader*)((char*)pBlock + uiSize);
                            uiHeader = 0;
                        }
                    }
                }
            } while (pNext < pAllocEnd && bContinue);
        }
        if (--uiPasses == 0 || !(uiHeader & 1))
            break;
        bAlignPad = true;
    }
    arpFreeBlock = pBlock;
    return uiHeader;
}
} // namespace CompactingStore
}   // namespace f4m_141b18980

// @f4 0x141b18cc0
// CompactingStore::Store::UpdateFree   compactingstore.cpp:723
namespace f4m_141b18cd0 {
namespace CompactingStore
{
    const unsigned int BLOCK_ALLOCATED = 1;
    const unsigned int BLOCK_HAS_MOVER = 2;
    const unsigned int BLOCK_SIZE_MASK = 0xFFFFFFFC;
    const unsigned int ACCESS_ALIGN_MASK = 0x7F800000;
    const unsigned int ACCESS_ALIGN_SHIFT = 23;
    const unsigned int ACCESS_LOCKED = 0x80000000;

    struct StoreBlock
    {
        void* pAddress;
        volatile unsigned int uiAccessFlags;
    };

    struct BlockHeader
    {
        unsigned __int64 uiSize;
    };

    struct AllocatedBlock : public BlockHeader
    {
        StoreBlock* pOwner;
    };

    struct FreeBlock : public BlockHeader
    {
        FreeBlock* pLeft;
        FreeBlock* pRight;
    };

    class Mover
    {
    public:
        virtual void Move(void* apDest, const void* apSource, unsigned __int64 auiSize) = 0;
    };

    class Store
    {
    public:
        unsigned __int64 UpdateFree(FreeBlock*& arpFreeBlock);

    private:
        void RemoveFreeBlock(BlockHeader* apBlock, unsigned __int64 auiSize);
        void InsertFreeBlock(BlockHeader* apBlock, unsigned __int64 auiSize);
        unsigned __int64 PushFree(FreeBlock*& arpFreeBlock, bool abMerge);

        void* pVTable;
        void* Lock;
        void* pAllocBase;
        void* pAllocEndMin;
        void* pAllocEnd;
    };

    static __forceinline BlockHeader* NextBlock(BlockHeader* apBlock, unsigned __int64 auiHeader)
    {
        return reinterpret_cast<BlockHeader*>(reinterpret_cast<char*>(apBlock) + (auiHeader & BLOCK_SIZE_MASK));
    }

    // src: PC_PDB_2019 0x141b18cd0
    unsigned __int64 Store::UpdateFree(FreeBlock*& arpFreeBlock)
    {
        FreeBlock* pFree = arpFreeBlock;
        unsigned int uiFreeSize = static_cast<unsigned int>(pFree->uiSize & BLOCK_SIZE_MASK);
        BlockHeader* pNext = reinterpret_cast<BlockHeader*>(reinterpret_cast<char*>(pFree) + uiFreeSize);
        BlockHeader* pBlock = NextBlock(pNext, pNext->uiSize);
        BlockHeader* pFound = 0;
        unsigned __int64 uiFoundSize = 0;

        if (pBlock < pAllocEnd)
        {
            do
            {
                unsigned __int64 uiHeader = pBlock->uiSize;
                if (uiHeader & BLOCK_ALLOCATED)
                {
                    StoreBlock* pOwner = static_cast<AllocatedBlock*>(pBlock)->pOwner;
                    unsigned int uiAccess = pOwner->uiAccessFlags & ACCESS_ALIGN_MASK;
                    unsigned int uiAlign = uiAccess >> ACCESS_ALIGN_SHIFT;
                    AllocatedBlock* pMoved = reinterpret_cast<AllocatedBlock*>(
                        ((reinterpret_cast<unsigned __int64>(reinterpret_cast<AllocatedBlock*>(pFree) + 1) + uiAlign) &
                         (0xFFFFFFFF - uiAlign)) -
                        sizeof(AllocatedBlock));
                    if (pMoved == static_cast<BlockHeader*>(pFree))
                    {
                        unsigned int uiRemaining = uiFreeSize - (static_cast<unsigned int>(uiHeader) & BLOCK_SIZE_MASK);
                        if (uiRemaining <= uiFreeSize && (uiRemaining == 0 || uiRemaining >= sizeof(FreeBlock)) &&
                            static_cast<unsigned int>(_InterlockedCompareExchange(
                                reinterpret_cast<long*>(const_cast<unsigned int*>(&pOwner->uiAccessFlags)),
                                static_cast<long>(uiAccess | ACCESS_LOCKED), static_cast<long>(uiAccess))) == uiAccess)
                        {
                            void* pDest = pMoved + 1;
                            RemoveFreeBlock(pFree, uiFreeSize);
                            uiFreeSize = uiRemaining;
                            _mm_mfence();

                            unsigned __int64 uiBlockSize = uiHeader & BLOCK_SIZE_MASK;
                            unsigned __int64 uiDataSize = uiBlockSize - sizeof(AllocatedBlock);
                            if (uiHeader & BLOCK_HAS_MOVER)
                            {
                                unsigned __int64 uiMoveSize = uiDataSize - sizeof(Mover*);
                                void* pSource = static_cast<AllocatedBlock*>(pBlock) + 1;
                                Mover* pMover = *reinterpret_cast<Mover**>(static_cast<char*>(pSource) + uiMoveSize);
                                pMover->Move(pDest, pSource, uiMoveSize);
                                *reinterpret_cast<Mover**>(static_cast<char*>(pDest) + uiMoveSize) = pMover;
                            }
                            else
                            {
                                memmove_s(pDest, uiDataSize, static_cast<AllocatedBlock*>(pBlock) + 1, uiDataSize);
                            }
                            pMoved->uiSize = uiHeader;
                            pMoved->pOwner = pOwner;
                            pOwner->pAddress = pDest;

                            pBlock->uiSize = uiBlockSize;
                            InsertFreeBlock(pBlock, uiBlockSize);
                            _mm_mfence();
                            pOwner->uiAccessFlags = uiAccess;

                            if (uiRemaining)
                            {
                                pFree = reinterpret_cast<FreeBlock*>(reinterpret_cast<char*>(pMoved) + uiBlockSize);
                                pFree->uiSize = uiRemaining;
                                InsertFreeBlock(pFree, uiRemaining);
                                FreeBlock* ppushFree = pFree;
                                unsigned __int64 uiPushSize = PushFree(ppushFree, false);
                                if (ppushFree != pFree)
                                {
                                    pFound = ppushFree;
                                    uiFoundSize = uiPushSize;
                                    pFree = 0;
                                }
                            }
                            else
                            {
                                pFree = 0;
                            }
                            if (pBlock < pFound)
                            {
                                pFound = pBlock;
                                uiFoundSize = uiBlockSize;
                            }
                        }
                    }
                }
                else if (!pFound)
                {
                    pFound = pBlock;
                    uiFoundSize = uiHeader;
                }
                pBlock = NextBlock(pBlock, uiHeader);
            } while (pFree && pBlock < pAllocEnd);

            if (!uiFreeSize)
            {
                while (!pFound && pBlock < pAllocEnd)
                {
                    unsigned __int64 uiHeader = pBlock->uiSize;
                    if (!(uiHeader & BLOCK_ALLOCATED))
                    {
                        pFound = pBlock;
                        uiFoundSize = uiHeader;
                    }
                    else
                    {
                        pBlock = NextBlock(pBlock, uiHeader);
                    }
                }
            }
        }
        arpFreeBlock = static_cast<FreeBlock*>(pFound);
        return uiFoundSize;
    }
}
}   // namespace f4m_141b18cd0

// @f4 0x141b18f70
// CompactingStore::Store::MergeBlockList   compactingstore.cpp:540
namespace f4m_141b18f80 {
struct HeapBlock {
    size_t size;
    HeapBlock *previous;
    HeapBlock *next;

    HeapBlock *advance(size_t count) {
        return reinterpret_cast<HeapBlock *>(reinterpret_cast<char *>(this) + count);
    }
};
struct CompactHeap {
    void *heapInfo[4];
    HeapBlock *end;
    void *storage;
    HeapBlock *last;
    HeapBlock *bins[66];
    HeapBlock *large;
    HeapBlock *cursor;
    size_t stats[7];
    unsigned freeCount;

    HeapBlock *&bin(size_t length) {
        unsigned index = unsigned((length + 7) / 8) - 1;
        return index < 66 ? bins[index] : large;
    }
    void remove(HeapBlock *block, size_t length) {
        HeapBlock *&head = bin(length);
        if (block->next == block)
            head = 0;
        else {
            block->next->previous = block->previous;
            block->previous->next = block->next;
            if (head == block)
                head = block->next;
            block->previous = block->next = reinterpret_cast<HeapBlock *>(0xdecafbadU);
        }
        if (block == cursor)
            cursor = large;
        --freeCount;
    }
    void insert(HeapBlock *block, size_t length) {
        HeapBlock *&head = bin(length);
        if (head) {
            block->next = head;
            block->previous = head->previous;
            head->previous->next = block;
            head->previous = block;
        } else {
            block->next = block->previous = block;
        }
        head = block;
        ++freeCount;
    }
    size_t coalesce(HeapBlock *block, HeapBlock *&last) {
        size_t size = block->size;
        last = block;
        HeapBlock *adjacent = block->advance(size);
        size_t length;
        if (adjacent < end && !((length = adjacent->size) & 1)) {
            remove(block, size);
            do {
                last = adjacent;
                remove(adjacent, length);
                size += length;
                adjacent = adjacent->advance(length);
            } while (adjacent < end && !((length = adjacent->size) & 1));
            block->size = size;
            insert(block, size);
        }
        return size;
    }
};

HeapBlock *CompactingStore_Store_MergeBlockList(CompactHeap *heap, HeapBlock *&head, HeapBlock *limit) {
    HeapBlock *result = limit;
    HeapBlock *start = head;
    HeapBlock *block = start;
    while (block) {
        if (block < limit)
            result = block;
        const size_t originalSize = block->size;
        HeapBlock *nextInBin = block->next;
        HeapBlock *last;
        size_t size = heap->coalesce(block, last);
        if (last == heap->last)
            heap->last = block;
        if (size > originalSize) {
            start = block = head;
        } else {
            if (nextInBin == start)
                break;
            block = nextInBin;
        }
    }
    return result;
}
}   // namespace f4m_141b18f80

// @f4 0x141b192d0
// CompactingStore::Store::QBlockIsValid   compactingstore.cpp:376
namespace f4m_141b192e0 {
unsigned char CompactingStore_Store_QBlockIsValid(__int64 a0, __int64 a1)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned char v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned char v1020;
    unsigned char v1021;
    unsigned char t1;
    unsigned char t5;
    unsigned char t13;
    unsigned char t23;
    unsigned char t25;
    v1002 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
    t1 = (unsigned char)((unsigned char)(v1002) & (unsigned char)1);
    if (t1 != (unsigned char)0) {
        if ((unsigned __int64)((__int64)(a1)) < (unsigned __int64)*(__int64*)((char*)((__int64)(a0)) + 16)) goto L141b193b5;
        v1003 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
        if ((unsigned __int64)((__int64)(a1)) > (unsigned __int64)(v1003)) goto L141b193b5;
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
        v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 600));
        v1006 = (unsigned int)((unsigned char)(v1004));
        v1007 = (unsigned char)((unsigned char)(v1006) - (unsigned char)(v1005));
        t5 = (unsigned char)(v1007 & (unsigned char)15);
        if (t5 != (unsigned char)0) goto L141b193b5;
        if ((unsigned __int64)(v1004) < (unsigned __int64)(v1005)) goto L141b193b5;
        if ((unsigned __int64)(v1004) >= (unsigned __int64)*(__int64*)((char*)((__int64)(a0)) + 40)) goto L141b193b5;
        v1008 = (__int64)(*(__int64*)((char*)(v1004)));
        v1009 = (__int64)(v1008 - (__int64)16);
        if (v1009 != (__int64)(a1)) goto L141b193b5;
        v1010 = (unsigned int)((int)(-4));
        v1011 = (__int64)(v1002 & v1010);
        v1012 = (__int64)(v1011 + (__int64)(a1));
        if ((unsigned __int64)(v1012) > (unsigned __int64)(v1003)) goto L141b193b5;
    } else {
        v1013 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
        if ((unsigned __int64)((__int64)(a1)) < (unsigned __int64)(v1013)) goto L141b193b5;
        v1014 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
        if ((unsigned __int64)((__int64)(a1)) > (unsigned __int64)(v1014)) goto L141b193b5;
        t13 = (unsigned char)((unsigned char)(v1002) & (unsigned char)3);
        if (t13 != (unsigned char)0) goto L141b193b5;
        if ((unsigned __int64)(v1002) < (unsigned __int64)24) goto L141b193b5;
        if ((unsigned __int64)(v1002) > (unsigned __int64)*(__int64*)((char*)((__int64)(a0)) + 648)) goto L141b193b5;
        v1015 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 16));
        if ((unsigned __int64)(v1015) < (unsigned __int64)(v1013)) goto L141b193b5;
        if ((unsigned __int64)(v1015) > (unsigned __int64)(v1014)) goto L141b193b5;
        v1016 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
        if ((unsigned __int64)(v1016) < (unsigned __int64)(v1013)) goto L141b193b5;
        if ((unsigned __int64)(v1016) > (unsigned __int64)(v1014)) goto L141b193b5;
        if ((__int64)*(__int64*)((char*)(v1015) + 8) != (__int64)(a1)) goto L141b193b5;
        if ((__int64)*(__int64*)((char*)(v1016) + 16) != (__int64)(a1)) goto L141b193b5;
        t23 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1016)) & (unsigned char)1);
        if (t23 != (unsigned char)0) goto L141b193b5;
        t25 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1015)) & (unsigned char)1);
        if (t25 != (unsigned char)0) goto L141b193b5;
        v1017 = (unsigned int)((int)(-4));
        v1018 = (__int64)(v1002 & v1017);
        v1019 = (__int64)(v1018 + (__int64)(a1));
        if ((unsigned __int64)(v1019) > (unsigned __int64)(v1014)) goto L141b193b5;
    }
    v1020 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1020);
    L141b193b5:;
    v1021 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1021);
}
}   // namespace f4m_141b192e0

// @f4 0x141b193b0
// CompactingStore::Store::QNextBlockIsValid   compactingstore.cpp:383
namespace f4m_141b193c0 {
// src: reasoned (a heap block: its size in the header word, the low two bits are flags)
struct Block_141b193c0
{
    uint32_t sizeAndFlags; // 0x00
};

// src: reasoned
struct Heap_141b193c0
{
    bool CompactingStore_Store_QNextBlockIsValid(Block_141b193c0* block);
    bool CompactingStore_Store_QBlockIsValid(Block_141b193c0* block);

    uint8_t          unk00[0x20];
    Block_141b193c0* end; // 0x20
};

// Whether the block after this one is the end of the heap, or passes the check.
bool Heap_141b193c0::CompactingStore_Store_QNextBlockIsValid(Block_141b193c0* block)
{
    Block_141b193c0* next = reinterpret_cast<Block_141b193c0*>(reinterpret_cast<uint8_t*>(block) + (block->sizeAndFlags & ~3u));
    if (next == end || CompactingStore_Store_QBlockIsValid(next))
        return true;
    return false;
}
}   // namespace f4m_141b193c0

// @f4 0x141b19410
// CompactingStore::Store::ValidateBlocks   compactingstore.cpp:1833
namespace f4m_141b19420 {
struct IMemoryStoreBase141b19420 {
    uint8_t pad00[8];
};

struct BSNonReentrantSpinLock141b19420 {
    uint8_t pad00[8];
};

struct CompactingStoreBlockHeader141b19420 {
    uint64_t size;
    uint64_t prev;
    uint64_t next;
};

struct CompactingStoreFreeBlock141b19420 {
    uint64_t fields[3];
};

struct CompactingStoreStoreBlock141b19420 {
    uint64_t fields[3];
};

struct CompactingStoreStore141b19420 {
    IMemoryStoreBase141b19420 base;
    BSNonReentrantSpinLock141b19420 Lock;
    void* pAllocBase;
    void* pAllocEndMin;
    void* pAllocEnd;
    void* pStoreEnd;
    CompactingStoreBlockHeader141b19420* pLastBlock;
    CompactingStoreFreeBlock141b19420* pSmallFreeA[66];
    CompactingStoreFreeBlock141b19420* pCurrentFree;
    CompactingStoreFreeBlock141b19420* pNextMerge;
    CompactingStoreStoreBlock141b19420* pStoreBlockMin;
    CompactingStoreStoreBlock141b19420* pNextStoreBlock;
    CompactingStoreStoreBlock141b19420* pFreeStoreBlockList;
    uint32_t CurrentThread;
    uint32_t pad274;
    uint64_t uiAllocated;
    uint32_t uiNumAllocatedBlocks;
    uint32_t pad284;
    uint64_t uiFree;
    uint32_t uiNumFreeBlocks;
    uint32_t uiCompacted;
    uint32_t uiBatchDeallocateTlsSlot;
};

namespace CompactingStore {

class Store {
public:
    void ValidateBlocks() const;
};

}

extern const char DAT_142e0b038[];

int BSprintf(const char* format, ...);

// src: PC_PDB_2019 0x141b19420
void CompactingStore::Store::ValidateBlocks() const
{
    const CompactingStoreStore141b19420* store = (const CompactingStoreStore141b19420*)this;

    CompactingStoreBlockHeader141b19420* current = (CompactingStoreBlockHeader141b19420*)store->pAllocBase;
    CompactingStoreBlockHeader141b19420* end = (CompactingStoreBlockHeader141b19420*)store->pAllocEnd;
    CompactingStoreBlockHeader141b19420* previous = 0;
    uint64_t alignMask = 0xfffffffcu;

    while (current < end) {
        uint64_t size = current->size;
        bool valid;

        if (size & 1) {
            uint64_t owner;
            uint64_t base;
            valid = (uint8_t*)current >= store->pAllocBase
                 && (uint8_t*)current <= store->pAllocEnd
                 && ((owner = (uint64_t)current->prev, base = (uint64_t)store->pStoreBlockMin),
                     (((uint8_t)(owner - base)) & 0xf) == 0)
                 && owner >= base
                 && owner < (uint64_t)store->pStoreEnd
                 && ((CompactingStoreBlockHeader141b19420*)owner)->size - 0x10 == (uint64_t)current
                 && (uint8_t*)current + (size & alignMask) <= store->pAllocEnd;
        }
        else {
            valid = (uint8_t*)current >= store->pAllocBase
                 && (uint8_t*)current <= store->pAllocEnd
                 && (size & 3) == 0
                 && size >= 0x18
                 && size <= store->uiFree
                 && current->next >= (uint64_t)store->pAllocBase
                 && current->next <= (uint64_t)store->pAllocEnd
                 && current->prev >= (uint64_t)store->pAllocBase
                 && current->prev <= (uint64_t)store->pAllocEnd
                 && ((CompactingStoreBlockHeader141b19420*)current->next)->prev == (uint64_t)current
                 && ((CompactingStoreBlockHeader141b19420*)current->prev)->next == (uint64_t)current
                 && (((CompactingStoreBlockHeader141b19420*)current->prev)->size & 1) == 0
                 && (((CompactingStoreBlockHeader141b19420*)current->next)->size & 1) == 0
                 && (uint8_t*)current + (size & alignMask) <= store->pAllocEnd;
        }

        if (!valid)
            BSprintf(DAT_142e0b038, current, previous);

        size &= alignMask;
        previous = current;
        current = (CompactingStoreBlockHeader141b19420*)((uint8_t*)current + size);
    }
}
}   // namespace f4m_141b19420

// @f4 0x141b19560
// CompactingStore::BatchDeallocateOperation::BatchDeallocateOperation   compactingstore.cpp:1857
namespace f4m_141b19570 {
// src: PC_PDB_2019 0x141b19570

// Base allocator whose constructor is shared with the other arena types.
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    void* arenaStorage;  // +0x00
};

class CompactingStore;
class IMemoryTracker;

// The handle arena kept by a batch-deallocate operation.  Its fields form a
// small intrusive list headed by the node at offset eight.
class BatchDeallocateHandleArena : public BSTObjectArenaScrapAllocBase {
public:
    BatchDeallocateHandleArena()
        : node(nullptr),
          head(&node),
          tail(nullptr),
          field20(nullptr),
          field28(nullptr),
          field30(nullptr),
          count(0) {}

    void* node;         // +0x08
    void* head;         // +0x10
    void* tail;         // +0x18
    void* field20;      // +0x20
    void* field28;      // +0x28
    void* field30;      // +0x30
    uint32_t count;     // +0x38
};

class CompactingStore {
public:
    class BatchDeallocateOperation {
    public:
        BatchDeallocateOperation();  // src: PC_PDB_2019 0x141b19570

        BatchDeallocateHandleArena HandleArena;  // +0x00
        CompactingStore* pStore;                 // +0x40
        IMemoryTracker* pTrack;                  // +0x48
        bool bTrack;                             // +0x50
    };
};

CompactingStore::BatchDeallocateOperation::BatchDeallocateOperation()
    : HandleArena(), pStore(nullptr), pTrack(nullptr), bTrack(false) {}
}   // namespace f4m_141b19570

// @f4 0x141b195b0
// CompactingStore::BatchDeallocateOperation::~BatchDeallocateOperation   compactingstore.cpp:1861
namespace f4m_141b195c0 {
// Kernel32 thread-local slot store (the SDK headers are not part of this build).
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long index, void* value);

struct ThreadRecord;

// Registry of threads: the thread-local slot that points at the calling thread's record.
struct ThreadRegistry
{
    uint8_t unk000[0x298];
    unsigned long tlsSlot;  // 0x298
};

// Per-thread record linked to its registry.
struct ThreadRecord
{
    uint8_t unk00[0x40];
    ThreadRegistry* registry;  // 0x40

    void CompactingStore_BatchDeallocateOperation_dtor();
};

void CompactingStore_Store_ProcessBatchDeallocate(ThreadRegistry* registry, ThreadRecord* record);
void BSTObjectArena_dtor(ThreadRecord* record);

// Unregisters the record from its registry and clears the thread's slot, then finishes the teardown.
void ThreadRecord::CompactingStore_BatchDeallocateOperation_dtor()
{
    ThreadRegistry* owner = registry;
    if (owner)
    {
        CompactingStore_Store_ProcessBatchDeallocate(owner, this);
        TlsSetValue(owner->tlsSlot, 0);
    }
    BSTObjectArena_dtor(this);
}
}   // namespace f4m_141b195c0

// @f4 0x141b19650
// CompactingStore::ExecuteMove   compactingstore.cpp:99
namespace f4m_141b19660 {
// src: PC_PDB_2019 0x141b19660
// Moves one compacting-store allocation. The size word carries flags in its low two bits; the block has a 16-byte
// header. Blocks with a move callback (flag 2) keep the callback pointer in their last 8 bytes: the callback moves the
// payload and the pointer is carried over to the new place. Plain blocks are moved with memmove_s.

namespace CompactingStore
{
    // src: RTTI (CompactingStore::MoveCallback)
    class MoveCallback
    {
    public:
        virtual void Move(void* apDest, void* apSrc, size_t auiSize) = 0;
        virtual ~MoveCallback();
    };

    void ExecuteMove(void* apDest, void* apSrc, unsigned __int64 auiSizeFlags);
}

void CompactingStore::ExecuteMove(void* apDest, void* apSrc, unsigned __int64 auiSizeFlags)
{
    size_t uiSize = (auiSizeFlags & ~3u) - 0x10;
    if (auiSizeFlags & 2)
    {
        size_t uiPayload = uiSize - 8;
        MoveCallback* pCallback = *(MoveCallback**)((char*)apSrc + uiPayload);
        pCallback->Move(apDest, apSrc, uiPayload);
        *(MoveCallback**)((char*)apDest + uiPayload) = pCallback;
    }
    else
    {
        memmove_s(apDest, uiSize, apSrc, uiSize);
    }
}
}   // namespace f4m_141b19660

// @f4 0x141b196c0
// BSTObjectArena<CompactingStore::HandleType,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<CompactingStore::HandleType,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_141b196d0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141b196d0

// @f4 0x141b19790
// BSTObjectArena<CompactingStore::HandleType,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<CompactingStore::HandleType,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_141b197a0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item_141b197a0 {
    void* ptr;

    ~Item_141b197a0() {
        ptr = NULL;
    }
};

struct Page_141b197a0 {
    Item_141b197a0 items[32];
    Page_141b197a0* next;
};

struct ChunkQueue_141b197a0 {
    uint64_t unk00;
    Page_141b197a0* head;
    Page_141b197a0** tailNext;
    Page_141b197a0* tail;
    Page_141b197a0* freeList;
    Item_141b197a0* headPtr;
    Item_141b197a0* curItem;
    uint32_t count;

    void PopFrontPage(Page_141b197a0* cur, Page_141b197a0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_141b197a0();
};

// Clears queued pointer slots and frees all active and free-list pages.
// src: reasoned name
ChunkQueue_141b197a0::~ChunkQueue_141b197a0() {
    while (count != 0) {
        curItem->~Item_141b197a0();
        Page_141b197a0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_141b197a0* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_141b197a0

// @f4 0x141b19960
// CompactingStore::NoopMoveCallback::operator()   compactingstore.cpp:119
namespace f4m_141b19970 {
// Does nothing (an empty override or callback).
void CompactingStore_NoopMoveCallback_op_call()
{
}
}   // namespace f4m_141b19970

// @f4 0x141b19970
// CompactingStore::HandleType::`scalar deleting destructor'
namespace f4m_141b19980 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141b19980 {
    void* ptr;
};

extern "C" Cls_141b19980* CompactingStore_HandleType_scalar_deleting_destructor(Cls_141b19980* self, uint8_t flags)
{
    self->ptr = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b19980

// @f4 0x141b199c0
// CompactingStore::MoveCallback::`scalar deleting destructor'
namespace f4m_141b199d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e0afb8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CompactingStore_MoveCallback_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142e0afb8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b199d0

// @f4 0x141b19a10
// CompactingStore::NoopMoveCallback::`scalar deleting destructor'
namespace f4m_141b19a20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e0afb8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CompactingStore_NoopMoveCallback_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142e0afb8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b19a20

// @f4 0x141b19a60
// CompactingStore::Store::`scalar deleting destructor'
namespace f4m_141b19a70 {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, size_t size, unsigned long freeType);
extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long index);

struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class StoreBase;
void IMemoryStoreBase_dtor(StoreBase* store) throw();

// The base of the store.  Its own destructor is out of line in the game; here it is the one call.
class __declspec(novtable) StoreBase {
public:
    virtual ~StoreBase() throw() { IMemoryStoreBase_dtor(this); }

    uint64_t unk08;
};

class CompactingStore {
public:
    // The memory store behind a compacting heap: one reserved address range and a thread-local slot.  src: RTTI
    class Store : public StoreBase {
    public:
        enum { ReleaseRange = 0x8000 };

        Store();

        // Gives back the address range and the thread-local slot.
        virtual ~Store() throw()
        {
            VirtualFree(range, 0, ReleaseRange);
            TlsFree(tlsIndex);
        }

        void operator delete(void* block) { MemoryManager_Deallocate(GetMemoryManager(), block, false); }

        void* range;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
        uint64_t unkD0;
        uint64_t unkD8;
        uint64_t unkE0;
        uint64_t unkE8;
        uint64_t unkF0;
        uint64_t unkF8;
        uint64_t unk100;
        uint64_t unk108;
        uint64_t unk110;
        uint64_t unk118;
        uint64_t unk120;
        uint64_t unk128;
        uint64_t unk130;
        uint64_t unk138;
        uint64_t unk140;
        uint64_t unk148;
        uint64_t unk150;
        uint64_t unk158;
        uint64_t unk160;
        uint64_t unk168;
        uint64_t unk170;
        uint64_t unk178;
        uint64_t unk180;
        uint64_t unk188;
        uint64_t unk190;
        uint64_t unk198;
        uint64_t unk1A0;
        uint64_t unk1A8;
        uint64_t unk1B0;
        uint64_t unk1B8;
        uint64_t unk1C0;
        uint64_t unk1C8;
        uint64_t unk1D0;
        uint64_t unk1D8;
        uint64_t unk1E0;
        uint64_t unk1E8;
        uint64_t unk1F0;
        uint64_t unk1F8;
        uint64_t unk200;
        uint64_t unk208;
        uint64_t unk210;
        uint64_t unk218;
        uint64_t unk220;
        uint64_t unk228;
        uint64_t unk230;
        uint64_t unk238;
        uint64_t unk240;
        uint64_t unk248;
        uint64_t unk250;
        uint64_t unk258;
        uint64_t unk260;
        uint64_t unk268;
        uint64_t unk270;
        uint64_t unk278;
        uint64_t unk280;
        uint64_t unk288;
        uint64_t unk290;
        uint32_t tlsIndex;
    };
};

// The destructor above is virtual, so deleting a store goes through the function the compiler writes for it:
// destroy, then free when asked to.  That function is the one at this address.  Nothing else in this file uses the
// class, so the template below exists only to have the class's virtual functions emitted; it is not game code.
template <class Tag>
void EmitStore()
{
    CompactingStore::Store store;
}

template void EmitStore<int>();
}   // namespace f4m_141b19a70

// @f4 0x141b19ae0
// BSTObjectArena<CompactingStore::HandleType,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_141b19af0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_141b19af0

// @f4 0x141b19b70
// BSTObjectArena<CompactingStore::HandleType,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_141b19b80 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141b19b80

// @f4 0x141b19be0
// BSTObjectArena<CompactingStore::HandleType,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_141b19bf0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Page_141b19bf0 {
    uint64_t items[32];
    Page_141b19bf0* next;
};

struct ChunkQueue_141b19bf0 {
    uint64_t unk00;
    Page_141b19bf0* head;
    Page_141b19bf0** tailNext;
    Page_141b19bf0* tail;
    Page_141b19bf0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_141b19bf0* cur, Page_141b19bf0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears queued uint64 items and optionally releases active and free-list pages.
// src: reasoned name
void ChunkQueue_141b19bf0::Clear(bool freePages) {
    while (count != 0) {
        *curItem = 0;
        Page_141b19bf0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_141b19bf0* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_141b19bf0

// @f4 0x141b19d30
// BSTObjectArena<CompactingStore::HandleType,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_141b19d40 {
extern "C" void BSTObjectArena_RemoveHeadPage(void* self);

struct Cls_141b19d40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t* unk30;
    uint32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront(Cls_141b19d40* self)
{
    *self->unk30 = 0;
    uint64_t limit = self->unk08 + 0x100;
    self->unk30 = self->unk30 + 1;
    if (self->unk30 >= reinterpret_cast<uint64_t*>(limit)) {
        BSTObjectArena_RemoveHeadPage(self);
    }
    --self->unk38;
}
}   // namespace f4m_141b19d40

// @f4 0x141b19df0
// BSTObjectArena<CompactingStore::HandleType,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141b19e00 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_141b19e00

// @f4 0x141b19e70
// BSTObjectArena<CompactingStore::HandleType,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_141b19e80 {
struct PoolBlock_141b19e80
{
    void* items[32];
    PoolBlock_141b19e80* next;
};

struct BlockPool_141b19e80
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_141b19e80** tailLink;
    PoolBlock_141b19e80* current;
    PoolBlock_141b19e80* freeList;
    void** cursor;
    PoolBlock_141b19e80* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_141b19e80* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_141b19e80* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_141b19e80* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_141b19e80*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_141b19e80));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_141b19e80

// @f4 0x142aece00
// `dynamic initializer for 'CompactingStore::NoopMoveCallback::instance''   compactingstore.cpp:122
namespace f4m_142aece10 {
void destroy_instance();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object CompactingStore_NoopMoveCallback_instance is statically initialised with the CompactingStore::NoopMoveCallback vtable)
// Registers the exit-time destructor of that CompactingStore::NoopMoveCallback object.
int RegisterExitDestructor_CompactingStore_NoopMoveCallback()
{
    return atexit_f(destroy_instance);
}
}   // namespace f4m_142aece10

// @f4 0x142aece10
// CompactingStore::`dynamic initializer for 'NullAccessor''   compactingstore.cpp:68
namespace f4m_142aece20 {
void CompactingStore_destroy_NullAccessor();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142aece20()
{
    return atexit_f(CompactingStore_destroy_NullAccessor);
}
}   // namespace f4m_142aece20

// @f4 0x142bfd3a0
// `dynamic atexit destructor for 'CompactingStore::NoopMoveCallback::instance''
namespace f4m_142bfd3b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142e0afb8;
extern void* CompactingStore_NoopMoveCallback_instance;

void destroy_instance_2()
{
    CompactingStore_NoopMoveCallback_instance = &DAT_142e0afb8;
}
}   // namespace f4m_142bfd3b0

// @f4 0x142bfd3b0
// CompactingStore::`dynamic atexit destructor for 'NullAccessor''
namespace f4m_142bfd3c0 {
struct Record_142bfd3c0 { unsigned char unknown[8]; volatile long refs; };
extern Record_142bfd3c0* CompactingStore_NullAccessor;

void CompactingStore_destroy_NullAccessor_2()
{
    Record_142bfd3c0* object = CompactingStore_NullAccessor;
    if (object)
        _InterlockedDecrement(&object->refs);
}
}   // namespace f4m_142bfd3c0
