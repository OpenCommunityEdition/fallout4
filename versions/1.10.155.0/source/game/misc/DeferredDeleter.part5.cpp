#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include <Windows.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <new>

// @f4 0x140d26990
// BSTLocklessQueue::ObjMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64,0>::ObjMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRef
namespace f4m_140d269a0 {
void BSTLocklessQueue_ObjQueueBase_ctor_2(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_6(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_140d269a0

// @f4 0x140d28450
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRe   bstlocklessqueue.h:193
namespace f4m_140d28460 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_5(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace f4m_140d28460

// @f4 0x140d28840
// QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>::QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>   ideferreddeleter.h:261
namespace f4m_140d28850 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_2(void* self);

struct _140d28850_Base {
    _140d28850_Base() { BSTLocklessQueue_ObjQueueBase_ctor_2(this); }
    uint8_t pad[0xe00];
};

struct _140d28850_Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    _140d28850_Lock() : threadId(0), lockCount(0) {}
};

struct _140d28850_Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    _140d28850_Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class _140d28850_Cls : public _140d28850_Base {
public:
    // src: reasoned name
    _140d28850_Cls();
private:
    _140d28850_Lock lock_;
    _140d28850_Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
_140d28850_Cls::_140d28850_Cls() : _140d28850_Base(), lock_(), sub_() {}
}   // namespace f4m_140d28850

// @f4 0x140d29320
// BSTObjectArena<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveR   bstobjectarena.h:149
namespace f4m_140d29330 {
struct RefObj_140d29330 {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem_140d29330 {
    RefObj_140d29330* ptr;
    ~QueueElem_140d29330() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d29330 {
    QueueElem_140d29330 items[256];
    QueuePage_140d29330* next;
};

struct PagedQueue_140d29330 {
    QueuePage_140d29330* headPage;
    QueuePage_140d29330** tailNextPtr;
    QueuePage_140d29330* tailPage;
    QueuePage_140d29330* freePages;
    QueueElem_140d29330* writePtr;
    QueueElem_140d29330* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d29330* queue, QueuePage_140d29330* page);

inline void PagedQueue_140d29330::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d29330* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue_140d29330(PagedQueue_140d29330* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d29330();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140d29330* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140d29330

// @f4 0x140d2a610
// BSTLocklessQueue::ObjMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64,0>::~ObjMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRe
namespace f4m_140d2a620 {
class RefCountedObject
{
public:
    virtual void unknown000(int value) = 0;
    long refCount;
};

struct HandleEntry
{
    RefCountedObject* object;
};

void BSTLocklessQueue_ObjMultiProdCons_dtor(HandleEntry* entries)
{
    HandleEntry* entry = entries + 0x40;
    for (int count = 0x3f; count >= 0; --count)
    {
        RefCountedObject* object = (--entry)->object;
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
            object->unknown000(1);
    }
}
}   // namespace f4m_140d2a620

// @f4 0x140d2a800
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>,BSTSmartPointer<BSAnimationGraphManager,BSTSmartPoint
namespace f4m_140d2a810 {
class RefCountedObject
{
public:
    virtual void unknown000(int value) = 0;
    long refCount;
};

struct HandleEntry
{
    RefCountedObject* object;
};

void BSTLocklessQueue_ObjQueueBase_dtor_2(HandleEntry* entries)
{
    HandleEntry* entry = entries + 0x40;
    for (int count = 0x3f; count >= 0; --count)
    {
        RefCountedObject* object = (--entry)->object;
        if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
            object->unknown000(1);
    }
}
}   // namespace f4m_140d2a810

// @f4 0x140d2b7b0
// BSTObjectArena<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_140d2b7c0 {
char* BSTObjectArena_Reserve_5();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_5(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_5();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
    }
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value7 = value6 - 1;
    return value7;
}
}   // namespace f4m_140d2b7c0

// @f4 0x140d2c020
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>::Add   bstlocklessqueue.h:218
namespace f4m_140d2c030 {
struct LockFreeQueue_140d2c030 {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_10(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c030::BSTLocklessQueue_PtrMultiProdCons_Add_10(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_140d2c030

// @f4 0x140d2c750
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>,BSTSmartPointer<BSAnimationGraphManager,BSTSmartPoint   bstlocklessqueue.h:358
namespace f4m_140d2c760 {
struct DshRing_140d30b60;

void* RingQueuePop_140d30b60(DshRing_140d30b60* ring);

struct RefObj_140d2c760 {
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct Slot_140d2c760 {
    RefObj_140d2c760* obj;
};

struct Container_140d2c760 {
    char unk000[0x200];
    char unk200[0x600];
    char ring[8];
};

void BSTLocklessQueue_PtrMultiProdCons_Add_10(void* queue, Slot_140d2c760* slot);

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_4(Container_140d2c760* self, RefObj_140d2c760** source)
{
    Slot_140d2c760* slot = (Slot_140d2c760*)RingQueuePop_140d30b60((DshRing_140d30b60*)self->ring);
    if (slot == 0)
        return false;

    RefObj_140d2c760* incoming = *source;
    RefObj_140d2c760* previous = slot->obj;
    if (incoming != previous) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        slot->obj = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk00(1);
    }

    BSTLocklessQueue_PtrMultiProdCons_Add_10(&self->unk200, slot);
    return true;
}
}   // namespace f4m_140d2c760

// @f4 0x140d2dbb0
// BSTObjectArena<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_140d2dbc0 {
struct RefObj_140d2dbc0 {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem_140d2dbc0 {
    RefObj_140d2dbc0* ptr;
    ~QueueElem_140d2dbc0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_140d2dbc0 {
    QueueElem_140d2dbc0 items[256];
    QueuePage_140d2dbc0* next;
};

struct PagedQueue_140d2dbc0 {
    QueuePage_140d2dbc0* headPage;
    QueuePage_140d2dbc0** tailNextPtr;
    QueuePage_140d2dbc0* tailPage;
    QueuePage_140d2dbc0* freePages;
    QueueElem_140d2dbc0* writePtr;
    QueueElem_140d2dbc0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140d2dbc0* queue, QueuePage_140d2dbc0* page);

inline void PagedQueue_140d2dbc0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140d2dbc0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_140d2dbc0(PagedQueue_140d2dbc0* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140d2dbc0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140d2dbc0* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140d2dbc0

// @f4 0x140d2e510
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140d2e520 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_5(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e520

// @f4 0x140d2e910
// BSTObjectArena<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2e920 {
extern "C" void BSTObjectArena_RemoveHeadPage(void* self, uint8_t flag);

struct RefCounted_140d2e920 {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[4];
};

struct Cls_140d2e920 {
    void* vtable;
    uint8_t unk08[0x20];
    RefCounted_140d2e920** cur;
    uint32_t count;
};

extern "C" void BSTObjectArena_ClearFront_2(Cls_140d2e920* self, uint8_t flag)
{
    RefCounted_140d2e920* p = *self->cur;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p, 1);
        }
    }
    self->cur = self->cur + 1;
    if (self->cur >= reinterpret_cast<RefCounted_140d2e920**>(self->vtable) + 0x100) {
        BSTObjectArena_RemoveHeadPage(self, flag);
    }
    --self->count;
}
}   // namespace f4m_140d2e920

// @f4 0x140d2efe0
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_140d2eff0 {
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,
// BSTSmartPointerIntrusiveRefCount>,128,0>::GetNumElements  // src: PDB 1.10.155
struct LocklessQueueState
{
    unsigned char pad0[0x400];
    unsigned int uiQueueStart; // 0x400 // src: PDB 1.10.155
    unsigned char pad1[0xFC];
    unsigned int uiQueueEnd;   // 0x500 // src: PDB 1.10.155
};

__int64 __fastcall BSTLocklessQueue_PtrMultiProdCons_GetNumElements(LocklessQueueState* queue)
{
    struct RawIndices { unsigned int end; unsigned int start; };
    RawIndices raw = { queue->uiQueueEnd, queue->uiQueueStart };
    signed int start = (signed int)(raw.start & 0x7F);
    signed int end = (signed int)(raw.end & 0x7F);
    if (end >= start)
        return (unsigned int)(end - start);
    return (unsigned int)(end - start + 128);
}
}   // namespace f4m_140d2eff0

// @f4 0x140d2f180
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>,BSTSmartPointer<BSAnimationGraphManager,BSTSmartPoint   bstlocklessqueue.h:373
namespace f4m_140d2f190 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700_140d2f190(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f190

// @f4 0x140d30220
// QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>::ItemCount   ideferreddeleter.h:338
namespace f4m_140d30230 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_ItemCount_6() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::QueueWithOverflow_ItemCount_6() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d30230

// @f4 0x140d30b50
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,128,0>::Next   bstlocklessqueue.h:289
namespace f4m_140d30b60 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct DshRing_140d30b60 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30b60(DshRing_140d30b60* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_140d30b60

// @f4 0x140d33c10
// QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>::Push   ideferreddeleter.h:275
namespace f4m_140d33c20 {
extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_4(void* self, void* a);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t a);
extern "C" void* BSTObjectArena_Reserve_5(void* self);

struct Cls_140d33c20 {
    uint8_t unk00[0xe00];
    BSSpinLock lock;
    uint8_t unk_e08[8];
};

struct RefCounted_140d33c20 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void QueueWithOverflow_Push_8(Cls_140d33c20* self, void** value)
{
    if (BSTLocklessQueue_ObjQueueBase_AllocAndProduce_4(self, value)) {
        return;
    }
    BSSpinLock* lock = &self->lock;
    BSSpinLock_Lock(lock, 0);
    void* slot = BSTObjectArena_Reserve_5(&self->unk_e08);
    if (slot != nullptr) {
        *static_cast<void**>(slot) = *value;
        void* obj = *value;
        if (obj != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_140d33c20*>(obj)->refCount);
        }
    }
    if (lock != nullptr) {
        uint32_t count = lock->lockCount;
        uint32_t next = count - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, static_cast<long>(next), static_cast<long>(count));
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_140d33c20

// @f4 0x140d34b90
// BSTObjectArena<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d34ba0 {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct PagedPointerQueue2048 {
    QueuePage2048* first;
    QueuePage2048** tailLink;
    QueuePage2048* last;
    QueuePage2048* recycled;
    void** writeCursor;
    QueuePage2048* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(PagedPointerQueue2048* queue, bool releaseMemory)
{
    QueuePage2048* page = queue->first;
    QueuePage2048* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_140d34ba0

// @f4 0x140d350d0
// BSTObjectArena<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_140d350e0 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_5(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_140d350e0
