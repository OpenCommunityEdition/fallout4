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

// @f4 0x140d28490
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>   bstlocklessqueue.h:193
namespace f4m_140d284a0 {
struct CounterBlock
{
    uint32_t count;
    uint32_t slots[31];
};

struct CounterTable
{
    uint32_t values[256];
    CounterBlock pending;
    CounterBlock available;
    CounterBlock completed;
    CounterBlock recycled;

    CounterTable* BSTLocklessQueue_PtrMultiProdCons_ctor_6();
};

CounterTable* CounterTable::BSTLocklessQueue_PtrMultiProdCons_ctor_6()
{
    memset(values, 0, sizeof(values));
    pending.count = 0;
    completed.count = 0;
    available.count = 0;
    recycled.count = 0;
    return this;
}
}   // namespace f4m_140d284a0

// @f4 0x140d29440
// BSTObjectArena<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapA   bstobjectarena.h:149
namespace f4m_140d29450 {
// The page allocator of an object arena: pages from the game heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc {
    // BSTObjectArenaHeapAlloc::Deallocate  // src: PC_PDB_2019 0x141b137e0
    void Deallocate(void* block) const;
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// A reference count kept inside the object.  src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// The release policy of BSTSmartPointer for objects with their own reference count.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->~T();
            T::operator delete(object);
        }
    }
};

// A pointer that holds a reference to its object.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefManager::Release(object);
        }
    }
    T* object;
};

// The biped animation data of an actor.  src: PC_PDB_2019 (class name)
class BipedAnim : public BSIntrusiveRefCounted {
public:
    // BipedAnim::~BipedAnim  // src: PC_PDB_2019 0x1401bdc10
    ~BipedAnim();
    void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x140d29450
template <>
BSTObjectArena<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaHeapAlloc, 256>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_140d29450

// @f4 0x140d2b7f0
// BSTObjectArena<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_140d2b800 {
char* BSTObjectArena_Reserve_6();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_6(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_6();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>(value3));
        }
    }
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value7 = value6 - 1;
    return value7;
}
}   // namespace f4m_140d2b800

// @f4 0x140d2c0e0
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>::Add   bstlocklessqueue.h:218
namespace f4m_140d2c0f0 {
struct LockFreeQueue_140d2c0f0 {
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

    void BSTLocklessQueue_PtrMultiProdCons_Add_3(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c0f0::BSTLocklessQueue_PtrMultiProdCons_Add_3(void* item) {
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
}   // namespace f4m_140d2c0f0

// @f4 0x140d2c7e0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>,BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64,0>::   bstlocklessqueue.h:358
namespace f4m_140d2c7f0 {
uint64_t BSTLocklessQueue_PtrMultiProdCons_Next_6(uint64_t);
void BSTSmartPointer_op_assign(uint64_t, uint64_t);
void BSTLocklessQueue_PtrMultiProdCons_Add_3(uint64_t, uint64_t);

uint8_t BSTLocklessQueue_ObjQueueBase_AllocAndProduce_5(int64_t argument1,uint64_t argument2)

{
  int64_t value1;
  
  value1 = BSTLocklessQueue_PtrMultiProdCons_Next_6((uint64_t)(argument1 + 0x800));
  if (value1 == 0) {
    return 0;
  }
  BSTSmartPointer_op_assign((uint64_t)(value1),(uint64_t)(argument2));
  BSTLocklessQueue_PtrMultiProdCons_Add_3((uint64_t)(argument1 + 0x200),(uint64_t)(value1));
  return 1;
}
}   // namespace f4m_140d2c7f0

// @f4 0x140d2dd00
// BSTObjectArena<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_140d2dd10 {
// The page allocator of an object arena: pages from the game heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc {
    // BSTObjectArenaHeapAlloc::Deallocate  // src: PC_PDB_2019 0x141b137e0
    void Deallocate(void* block) const;
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// A reference count kept inside the object.  src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// The release policy of BSTSmartPointer for objects with their own reference count.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->~T();
            T::operator delete(object);
        }
    }
};

// A pointer that holds a reference to its object.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefManager::Release(object);
        }
    }
    T* object;
};

// The biped animation data of an actor.  src: PC_PDB_2019 (class name)
class BipedAnim : public BSIntrusiveRefCounted {
public:
    // BipedAnim::~BipedAnim  // src: PC_PDB_2019 0x1401bdc10
    ~BipedAnim();
    void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x140d2dd10
template <>
void BSTObjectArena<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaHeapAlloc, 256>::Clear(bool freePages)
{
    while (size) {
        front->~BSTSmartPointer();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace f4m_140d2dd10

// @f4 0x140d2e550
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140d2e560 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_6(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_140d2e560

// @f4 0x140d2e970
// BSTObjectArena<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_140d2e980 {
extern "C" void BipedAnim_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void BSTObjectArena_RemoveHeadPage_2(void* self, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_140d2e980 {
    volatile long refCount;
};

struct Cls_140d2e980 {
    uint8_t unk00[0x28];
    void** unk28;
    uint32_t unk30;
};

extern "C" void BSTObjectArena_ClearFront_3(Cls_140d2e980* self, bool flag)
{
    RefCounted_140d2e980* rdi = static_cast<RefCounted_140d2e980*>(*self->unk28);
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&rdi->refCount) == 0) {
            BipedAnim_dtor(rdi);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
        }
    }
    void* base = *reinterpret_cast<void**>(self);
    self->unk28 = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 8);
    if (reinterpret_cast<uint8_t*>(self->unk28) >= reinterpret_cast<uint8_t*>(base) + 0x800) {
        BSTObjectArena_RemoveHeadPage_2(self, flag);
    }
    --self->unk30;
}
}   // namespace f4m_140d2e980

// @f4 0x140d2f000
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_140d2f010 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500_140d2f010(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f010

// @f4 0x140d2f1a0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>,BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,64,0>::   bstlocklessqueue.h:373
namespace f4m_140d2f1b0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700_140d2f1b0(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f1b0

// @f4 0x140d30c00
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,128,0>::Next   bstlocklessqueue.h:289
namespace f4m_140d30c10 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_140d30c10 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_140d30c10(RingQueue_140d30c10* q)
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
}   // namespace f4m_140d30c10

// @f4 0x140d34c10
// BSTObjectArena<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140d34c20 {
struct QueuePage2048140d34c20 {
    void* entries[256];
    QueuePage2048140d34c20* next;
};

struct PagedPointerQueue2048140d34c20 {
    QueuePage2048140d34c20* first;
    QueuePage2048140d34c20** tailLink;
    QueuePage2048140d34c20* last;
    QueuePage2048140d34c20* recycled;
    void** writeCursor;
    QueuePage2048140d34c20* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048140d34c20* queue, QueuePage2048140d34c20* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_140d34c20(PagedPointerQueue2048140d34c20* queue, bool releaseMemory)
{
    QueuePage2048140d34c20* page = queue->first;
    QueuePage2048140d34c20* next = page->next;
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
        QueuePage2048140d34c20* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_140d34c20

// @f4 0x140d35160
// BSTObjectArena<BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_140d35170 {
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
void* BSTObjectArena_Reserve_6(Queue* q) {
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
}   // namespace f4m_140d35170
