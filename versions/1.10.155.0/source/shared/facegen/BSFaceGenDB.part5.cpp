#include "f4_common.h"
#include <vector>
#include <string.h>
#include <string>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include <new>
#include <type_traits>
#include "BSSpinLock.h"

// @f4 0x14066eb90
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:145
namespace f4m_14066eba0 {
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
}   // namespace f4m_14066eba0

// @f4 0x14066ebd0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:145
namespace f4m_14066ebe0 {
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

void* BSTObjectArena_ctor_2(void* apArg1)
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
}   // namespace f4m_14066ebe0

// @f4 0x14066ed70
// BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CAr   bsresourceentry.h:140
namespace f4m_14066ed80 {
void BSResource_EntryBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor(void* apArg1)
{
    BSResource_EntryBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_14066ed80

// @f4 0x14066eda0
// BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CA   bsresourceentry.h:140
namespace f4m_14066edb0 {
void BSResource_EntryBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_2(void* apArg1)
{
    BSResource_EntryBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_14066edb0

// @f4 0x14066f590
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:341
namespace f4m_14066f5a0 {
// addr: 0x14066f5a0
// src: public symbol (BSResource::REntryCache constructor, DAP allocator, 64 buckets)

void* BSResource_DAP_Allocate(uint32_t size);

// src: reasoned name
struct AtomicValue_14066f5a0
{
    AtomicValue_14066f5a0(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue_14066f5a0& rhs) { value = rhs.value; return value; }

    volatile uint32_t value;
};

// src: reasoned name
struct EntryCache_14066f5a0
{
    EntryCache_14066f5a0* BSResource_REntryCache_ctor();

    AtomicValue_14066f5a0 lock;     // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t reserved;              // 0x20
};

EntryCache_14066f5a0* EntryCache_14066f5a0::BSResource_REntryCache_ctor()
{
    lock = AtomicValue_14066f5a0(0);
    void* mem = BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    tombstones = 0;
    count = 0;
    buckets = mem;
    growAt = 0x10;
    reserved = 0;
    memset(mem, 0, 0x200);
    return this;
}
}   // namespace f4m_14066f5a0

// @f4 0x14066f5f0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:341
namespace f4m_14066f600 {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable14066f600 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable14066f600();
};

SlotTable14066f600::SlotTable14066f600()
    : counter(CounterInit(0))
{
    slots = (void**)BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace f4m_14066f600

// @f4 0x14066fff0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:149
namespace f4m_140670000 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace f4m_140670000

// @f4 0x140670110
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:149
namespace f4m_140670120 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor_2(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace f4m_140670120

// @f4 0x140670330
// CSArray<FR2Vect3TC<float> >::~CSArray<FR2Vect3TC<float> >
namespace f4m_140670340 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CSArray_dtor_3(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140670340

// @f4 0x1406706c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:346
namespace f4m_1406706d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor(NiAVObject* object)
{
    BSResource_REntryCache_Clear(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace f4m_1406706d0

// @f4 0x1406706e0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:346
namespace f4m_1406706f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_2(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_2(NiAVObject* object)
{
    BSResource_REntryCache_Clear_2(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace f4m_1406706f0

// @f4 0x140670d00
// BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140670d10 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void TRI_TriData_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign_2(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            TRI_TriData_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_140670d10

// @f4 0x140670d80
// BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140670d90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void TRI_TriData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign_3(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            TRI_TriData_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_140670d90

// @f4 0x140671760
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:534
namespace f4m_140671770 {
struct _140671770_VolInt {
    volatile long v;
    _140671770_VolInt() {}
    explicit _140671770_VolInt(long x) : v(x) {}
};

static __forceinline long _140671770_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _140671770_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfAvailImpl(_140671770_Lock* self, void* arg);
}


struct _140671770_Lock {
    _140671770_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _140671770_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _140671770_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_140671770(void* arg);
};


void _140671770_Lock::WithReadLock_140671770(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_140671770

// @f4 0x140671890
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:548
namespace f4m_1406718a0 {
struct _1406718a0_VolInt {
    volatile long v;
    _1406718a0_VolInt() {}
    explicit _1406718a0_VolInt(long x) : v(x) {}
};

static __forceinline long _1406718a0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1406718a0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl(_1406718a0_Lock* self, void* arg);
}


struct _1406718a0_Lock {
    _1406718a0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1406718a0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1406718a0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1406718a0(void* arg);
};


void _1406718a0_Lock::WithReadLock_1406718a0(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailOrBusyImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1406718a0

// @f4 0x1406719c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:562
namespace f4m_1406719d0 {
struct _1406719d0_VolInt {
    volatile long v;
    _1406719d0_VolInt() {}
    explicit _1406719d0_VolInt(long x) : v(x) {}
};

static __forceinline long _1406719d0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1406719d0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl(_1406719d0_Lock* self, void* arg);
}


struct _1406719d0_Lock {
    _1406719d0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1406719d0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1406719d0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1406719d0(void* arg);
};


void _1406719d0_Lock::WithReadLock_1406719d0(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1406719d0

// @f4 0x140671a70
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:562
namespace f4m_140671a80 {
struct _140671a80_VolInt {
    volatile long v;
    _140671a80_VolInt() {}
    explicit _140671a80_VolInt(long x) : v(x) {}
};

static __forceinline long _140671a80_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _140671a80_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_2(_140671a80_Lock* self, void* arg);
}


struct _140671a80_Lock {
    _140671a80_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _140671a80_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _140671a80_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_140671a80(void* arg);
};


void _140671a80_Lock::WithReadLock_140671a80(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_2(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_140671a80

// @f4 0x140671c20
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:92
namespace f4m_140671c30 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireReadCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace f4m_140671c30

// @f4 0x140671cb0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:92
namespace f4m_140671cc0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireReadCtrl_2(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace f4m_140671cc0

// @f4 0x140671d40
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:167
namespace f4m_140671d50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_140671d50

// @f4 0x140671dc0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:167
namespace f4m_140671dd0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_2(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_140671dd0

// @f4 0x140671ff0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:176
namespace f4m_140672000 {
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
}   // namespace f4m_140672000

// @f4 0x140672020
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:176
namespace f4m_140672030 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_2(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_2(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_2(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140672030

// @f4 0x1406721a0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::AddUninitialized   bstarray.inl:731
namespace f4m_1406721b0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_1406721b0

// @f4 0x140672200
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:554
namespace f4m_140672210 {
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
        char* limit = container->field_18 + 0x400;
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
}   // namespace f4m_140672210

// @f4 0x140672270
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:554
namespace f4m_140672280 {
// A pair of pointers handed back by the query.  src: reasoned name
struct PointerPair
{
    void* m_pFirst;   // +0x00
    void* m_pSecond;  // +0x08

    PointerPair() {}
    PointerPair(const PointerPair& aOther)
        : m_pFirst(aOther.m_pFirst), m_pSecond(aOther.m_pSecond) {}
};

// The structure the query walks: a payload pointer, a block, a limit and an
// end pointer.  src: reasoned name
struct PointerStore
{
    void* m_unknown00;  // +0x00
    void* m_pValue;     // +0x08
    void* m_unknown10;  // +0x10
    void* m_pBlock;     // +0x18
    void* m_unknown20;  // +0x20
    void* m_pLimit;     // +0x28
    void* m_pEnd;       // +0x30

    PointerPair GetPair() const;
};

// Builds the pair for the exhausted end of the block chain.  src: reasoned name
inline PointerPair MakeEmptyPair(void* apLimit, void* apBlock)
{
    PointerPair result;
    if (apBlock)
    {
        void* pNext = (char*)apBlock + 0x400;
        if (apLimit >= pNext)
        {
            void* pValue = *(void**)pNext;
            if (pValue)
                apLimit = pValue;
        }
    }
    result.m_pFirst = apLimit;
    result.m_pSecond = 0;
    return result;
}

// Builds the pair for a populated store.  src: reasoned name
inline PointerPair MakeEntryPair(void* apValue, void* apEnd)
{
    PointerPair result;
    result.m_pSecond = apValue;
    result.m_pFirst = apValue ? apEnd : 0;
    return result;
}

// Picks the pair that describes the store's current position.  src: reasoned name
PointerPair PointerStore::GetPair() const
{
    return m_pEnd == m_pLimit
               ? MakeEmptyPair(m_pLimit, m_pBlock)
               : MakeEntryPair(m_pValue, m_pEnd);
}
}   // namespace f4m_140672280

// @f4 0x1406726a0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:367
namespace f4m_1406726b0 {
struct ChunkSlot {
    ChunkSlot* link;
};

struct ChunkQueue {
    uint64_t field_00;
    ChunkSlot* head;
    ChunkSlot** headLink;
    ChunkSlot* current;
    ChunkSlot* freeList;
    uint64_t field_28;
    ChunkSlot* cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(ChunkQueue* queue, ChunkSlot* block);

void BSTObjectArena_Clear(ChunkQueue* queue, bool release)
{
    if (queue->count != 0) {
        do {
            ChunkSlot* block = queue->head;
            queue->cursor += 1;
            ChunkSlot* end = block + 128;
            if (queue->cursor >= end) {
                ChunkSlot* next = end->link;
                if (block == queue->current) {
                    queue->field_28 = 0;
                    queue->cursor = 0;
                    queue->headLink = &queue->head;
                    queue->current = 0;
                } else {
                    queue->cursor = next;
                }
                if (release) {
                    BSTObjectArenaScrapAlloc_Deallocate(queue, block);
                } else {
                    end->link = queue->freeList;
                    queue->freeList = queue->head;
                }
                queue->head = next;
            }
            --queue->count;
        } while (queue->count != 0);
    }
    if (queue->head) {
        do {
            ChunkSlot* next = queue->head[128].link;
            if (queue->head == queue->current) {
                queue->field_28 = 0;
                queue->cursor = 0;
                queue->headLink = &queue->head;
                queue->current = 0;
            } else {
                queue->cursor = next;
            }
            if (release) {
                BSTObjectArenaScrapAlloc_Deallocate(queue, queue->head);
            } else {
                queue->head[128].link = queue->freeList;
                queue->freeList = queue->head;
            }
            queue->head = next;
        } while (queue->head);
    }
    queue->current = 0;
    queue->field_28 = 0;
    queue->cursor = 0;
    queue->headLink = &queue->head;
    if (release && queue->freeList) {
        do {
            ChunkSlot* next = queue->freeList[128].link;
            BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeList);
            queue->freeList = next;
        } while (queue->freeList);
    }
}
}   // namespace f4m_1406726b0

// @f4 0x1406727f0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:367
namespace f4m_140672800 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_2(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_140672800

// @f4 0x1406729c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:756
namespace f4m_1406729d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_1406729d0

// @f4 0x140672a80
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:756
namespace f4m_140672a90 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_2(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_140672a90

// @f4 0x140672e00
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:770
namespace f4m_140672e10 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_140672e10

// @f4 0x140672e80
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:770
namespace f4m_140672e90 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create_2(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_140672e90

// @f4 0x140673ea0
// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140673eb0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459de828;
extern SingletonSource DAT_1459f0330;
Singleton* BSResource_EntryDB_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_1459de828)
        DAT_1459de828 = BSResource_EntryDB_ctor(&DAT_1459f0330);
}
}   // namespace f4m_140673eb0

// @f4 0x140673ed0
// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140673ee0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d08a0;
extern SingletonSource DAT_1459de830;
Singleton* BSResource_EntryDB_ctor_2(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_2()
{
    if (!DAT_1458d08a0)
        DAT_1458d08a0 = BSResource_EntryDB_ctor_2(&DAT_1459de830);
}
}   // namespace f4m_140673ee0

// @f4 0x140673f00
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > > >::InitSDM   bstsingleton.h:101
namespace f4m_140673f10 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459de828;
extern SingletonSource DAT_1459f0330;
Singleton* BSResource_EntryDB_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_1459de828)
        DAT_1459de828 = BSResource_EntryDB_ctor(&DAT_1459f0330);
}
}   // namespace f4m_140673f10

// @f4 0x140673f30
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > > >::InitSDM   bstsingleton.h:101
namespace f4m_140673f40 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d08a0;
extern SingletonSource DAT_1459de830;
Singleton* BSResource_EntryDB_ctor_2(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_2()
{
    if (!DAT_1458d08a0)
        DAT_1458d08a0 = BSResource_EntryDB_ctor_2(&DAT_1459de830);
}
}   // namespace f4m_140673f40

// @f4 0x140674170
// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140674180 {
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_FG_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_FG_DBTraits* g_1459de828;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSingleton::KillSDM()
{
    if (g_1459de828) {
        g_1459de828->~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
        g_1459de828 = nullptr;
    }
}
}   // namespace f4m_140674180

// @f4 0x1406741a0
// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1406741b0 {
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_TRI_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_TRI_DBTraits* g_1458d08a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSingleton::KillSDM()
{
    if (g_1458d08a0) {
        g_1458d08a0->~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
        g_1458d08a0 = nullptr;
    }
}
}   // namespace f4m_1406741b0

// @f4 0x1406741d0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > > >::KillSDM   bstsingleton.h:128
namespace f4m_1406741e0 {
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_FG_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_FG_DBTraits* g_1459de828;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>>>>
struct BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSDMBase::KillSDM()
{
    if (g_1459de828) {
        g_1459de828->~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
        g_1459de828 = nullptr;
    }
}
}   // namespace f4m_1406741e0

// @f4 0x140674200
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140674210 {
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_TRI_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_TRI_DBTraits* g_1458d08a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>>>
struct BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSDMBase::KillSDM()
{
    if (g_1458d08a0) {
        g_1458d08a0->~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
        g_1458d08a0 = nullptr;
    }
}
}   // namespace f4m_140674210

// @f4 0x1406744a0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:69
namespace f4m_1406744b0 {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_3()
{
}
}   // namespace f4m_1406744b0

// @f4 0x1406744b0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:69
namespace f4m_1406744c0 {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_4()
{
}
}   // namespace f4m_1406744c0

// @f4 0x140674600
// BSResource::EntryQueue<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenD   bsresourceentryqueue.h:71
namespace f4m_140674610 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_140674610

// @f4 0x1406746a0
// BSResource::EntryQueue<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenD   bsresourceentryqueue.h:71
namespace f4m_1406746b0 {
extern "C" __declspec(dllimport) void Sleep(unsigned long dwMilliseconds);

struct WaitNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    WaitNode* next;
};

struct SpinQueue {
    volatile long lock;
    uint32_t unk04;
    WaitNode* head;
    WaitNode** tail;
};

// Pop the first queued node while holding the queue's spin lock.
bool BSResource_EntryQueue_Pop_2(SpinQueue* q, WaitNode** out) {
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&q->lock, 1, 0) != 0) {
        if (spins < 10000u) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    WaitNode* node = q->head;
    bool got;
    if (node != nullptr) {
        *out = node;
        q->head = node->next;
        node->next = nullptr;
        got = true;
        if (q->head == nullptr)
            q->tail = &q->head;
    } else {
        got = false;
    }
    _mm_mfence();
    _InterlockedExchange(&q->lock, 0);
    return got;
}
}   // namespace f4m_1406746b0

// @f4 0x140675cc0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:105
namespace f4m_140675cd0 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_140675cd0

// @f4 0x140675d40
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:105
namespace f4m_140675d50 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_2(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_140675d50

// @f4 0x1406762c0
// BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CAr   bsresourceentry.h:207
namespace f4m_1406762d0 {
class NiTexture_1406762d0;

template <class T>
struct BSTAtomicValue_1406762d0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture_1406762d0
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture_1406762d0* BSResource_Entry_ReplicateIfAvailable();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_1406762d0<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x1406762d0
EntryTexture_1406762d0* EntryTexture_1406762d0::BSResource_Entry_ReplicateIfAvailable()
{
    EntryTexture_1406762d0* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace f4m_1406762d0

// @f4 0x140676310
// BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CA   bsresourceentry.h:207
namespace f4m_140676320 {
class NiTexture_140676320;

template <class T>
struct BSTAtomicValue_140676320
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture_140676320
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture_140676320* BSResource_Entry_ReplicateIfAvailable_2();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_140676320<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x140676320
EntryTexture_140676320* EntryTexture_140676320::BSResource_Entry_ReplicateIfAvailable_2()
{
    EntryTexture_140676320* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace f4m_140676320

// @f4 0x140676360
// BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CAr   bsresourceentry.h:223
namespace f4m_140676370 {
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits; } }
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy> class BSTSmartPointer;

namespace BSResource {

    inline unsigned int CompareExchange(volatile long& arDest, volatile unsigned int auiNew, volatile unsigned int auiOld)
    {
        return _InterlockedCompareExchange(&arDest, auiNew, auiOld);
    }

    template <class T_DBTraits>
    class EntryDB;

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class T_CArgs>
    class Entry {
     public:
        enum {
            STATE_MASK = 0x70000000
        };

        Entry* ReplicateIfAvailableOrBusy();

        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        volatile long uiCtrl;
    };

}  // namespace BSResource

// src: PC_PDB_2019 0x140676370
template <>
BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,
                  BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,
                                            BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>*
BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,
                  BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,
                                            BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy()
{
    Entry* pResult = 0;
    unsigned int uiCtrl = this->uiCtrl;
    unsigned int uiState = uiCtrl & STATE_MASK;
    while (uiState == 0x10000000 || uiState == 0x20000000 || uiState == 0x30000000 || uiState == 0x40000000) {
        unsigned int uiPrev = CompareExchange(this->uiCtrl, uiCtrl + 1, uiCtrl);
        if (uiPrev == uiCtrl)
            pResult = this;
        uiCtrl = uiPrev;
        uiState = uiCtrl & STATE_MASK;
        if (pResult)
            break;
    }
    return pResult;
}
}   // namespace f4m_140676370

// @f4 0x1406772d0
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::D   bstobjectarena.h:72
namespace f4m_1406772e0 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1406772e0

// @f4 0x140677360
// BSTObjectArena<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::   bstobjectarena.h:72
namespace f4m_140677370 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve_2(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140677370

// @f4 0x140677c40
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryD   bsresourceentrycache.h:156
namespace f4m_140677c50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_140677c50 {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl(LockVal_140677c50* lockVal, uint32_t* spinCount) {
    LockVal_140677c50 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_140677c50 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_140677c50

// @f4 0x140677ce0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryD   bsresourceentrycache.h:156
namespace f4m_140677cf0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_140677cf0 {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_2(LockVal_140677cf0* lockVal, uint32_t* spinCount) {
    LockVal_140677cf0 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_140677cf0 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_140677cf0
