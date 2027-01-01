#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <type_traits>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "NiExtraData.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include <cstring>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x1402bb790
// BSScrapArray<NiNode *>::BSScrapArray<NiNode *>   bsscraparray.inl:23
namespace f4m_1402bb7a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402bb7a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402bb7a0* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1402bb7a0* Cls1402bb7a0::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1402bb7a0

// @f4 0x1402bb7e0
// BSTArray<NiNode *,BSScrapArrayAllocator>::BSTArray<NiNode *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1402bb7f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402bb7f0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402bb7f0* BSTArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls1402bb7f0* Cls1402bb7f0::BSTArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1402bb7f0

// @f4 0x1402bb870
// BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402bb880 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1402bb880

// @f4 0x1402bbe60
// BSTAlignedHeapArrayAllocator<16>::Allocator::Allocator   bstalignedheaparrayallocator.h:118
namespace f4m_1402bbe70 {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* apThis);

void* BSTAlignedHeapArrayAllocator_Allocator_ctor(void* apThis)
{
	BSTAlignedHeapArrayAllocatorBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1402bbe70

// @f4 0x1402bc3f0
// BSTArray<NiNode *,BSScrapArrayAllocator>::~BSTArray<NiNode *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1402bc400 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1402bc400

// @f4 0x1402bc4a0
// BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402bc4b0 {
struct RefBase_1402bc4b0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1402bc4b0 { RefBase_1402bc4b0* obj; };

struct ScrapArr_1402bc4b0 {
    Elem_1402bc4b0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_4();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1402bc4b0::BSTArray_dtor_4() {
    Elem_1402bc4b0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_1402bc4b0

// @f4 0x1402bc790
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::~BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>   bstobjectarena.h:149
namespace f4m_1402bc7a0 {
// The page allocator of an object arena: pages from the game heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc {
    // BSTObjectArenaHeapAlloc::Deallocate  // src: PC_PDB_2019 0x141b137e0
    void Deallocate(void* block) const;
};

// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A pointer that holds a reference to a Gamebryo object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    T* object;
};

// src: PC_PDB_2019 (class name)
class NiAVObject : public NiRefObject {
};
// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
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

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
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

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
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
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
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

// Frees every item and page.  src: PC_PDB_2019 0x1402bc7a0
template <>
BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_1402bc7a0

// @f4 0x1402bc8a0
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::~BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>   bstobjectarena.h:149
namespace f4m_1402bc8b0 {
struct Slot56_1402bc8b0 {
    uint64_t f0, f1, f2, f3, f4, f5, f6;
};

struct Block_1402bc8b0 {
    Slot56_1402bc8b0 slots[0x380 / 0x38];
    Block_1402bc8b0* next;
};

struct BlockQueue_1402bc8b0 {
    Block_1402bc8b0* head;
    Block_1402bc8b0** tailPtr;
    Block_1402bc8b0* tail;
    Block_1402bc8b0* freeList;
    Slot56_1402bc8b0* writeCur;
    Slot56_1402bc8b0* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block_1402bc8b0* blk);
    inline void pop_block() {
        Block_1402bc8b0* blk = head;
        Block_1402bc8b0* next = blk->next;
        if (blk == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(blk);
        head = next;
    }
    void BSTObjectArena_dtor();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_1402bc8b0::BSTObjectArena_dtor() {
    while (count != 0) {
        ++readCur;
        Slot56_1402bc8b0* end = reinterpret_cast<Slot56_1402bc8b0*>(&head->next);
        if (readCur >= end) {
            Block_1402bc8b0* next = *reinterpret_cast<Block_1402bc8b0**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_1402bc8b0* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_1402bc8b0* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace f4m_1402bc8b0

// @f4 0x1402bc9a0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>::~BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>   bstobjectarena.h:149
namespace f4m_1402bc9b0 {
struct RefObj_1402bc9b0 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_1402bc9b0 {
    RefObj_1402bc9b0* ptr;
    ~QueueElem_1402bc9b0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1402bc9b0 {
    QueueElem_1402bc9b0 items[16];
    QueuePage_1402bc9b0* next;
};

struct PagedQueue_1402bc9b0 {
    QueuePage_1402bc9b0* headPage;
    QueuePage_1402bc9b0** tailNextPtr;
    QueuePage_1402bc9b0* tailPage;
    QueuePage_1402bc9b0* freePages;
    QueueElem_1402bc9b0* writePtr;
    QueueElem_1402bc9b0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_1402bc9b0* queue, QueuePage_1402bc9b0* page);

inline void PagedQueue_1402bc9b0::ReleaseHeadPage(bool freeMem) {
    QueuePage_1402bc9b0* next = headPage->next;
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
void DestroyPagedQueue_1402bc9b0(PagedQueue_1402bc9b0* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1402bc9b0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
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
        QueuePage_1402bc9b0* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_1402bc9b0

// @f4 0x1402bd460
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::Iterator::operator->   bstobjectarena.h:511
namespace f4m_1402bd470 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd470 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTObjectArena_Iterator_op_arrow(Owner_1402bd470* p) { return p->value; }
}   // namespace f4m_1402bd470

// @f4 0x1402bd470
// BSTArrayConstIterator<NiPointer<BSSubIndexTriShape> >::operator*   bstarray.inl:1602
namespace f4m_1402bd480 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd480 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayConstIterator_op_times(Owner_1402bd480* p) { return p->value; }
}   // namespace f4m_1402bd480

// @f4 0x1402bd490
// BSTArrayIterator<NiNode *>::operator*   bstarray.inl:1707
namespace f4m_1402bd4a0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd4a0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_op_times_2(Owner_1402bd4a0* p) { return p->value; }
}   // namespace f4m_1402bd4a0

// @f4 0x1402bd4b0
// BSTArrayIterator<NiPointer<BSSubIndexTriShape> >::operator*   bstarray.inl:1707
namespace f4m_1402bd4c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bd4c0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTArrayIterator_op_times_4(Owner_1402bd4c0* p) { return p->value; }
}   // namespace f4m_1402bd4c0

// @f4 0x1402bd4d0
// BSTArrayConstIterator<NiPointer<BSSubIndexTriShape> >::operator++   bstarray.inl:1627
namespace f4m_1402bd4e0 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayConstIterator_op_increment(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1402bd4e0

// @f4 0x1402bd4f0
// BSTArrayIterator<NiNode *>::operator++   bstarray.inl:1729
namespace f4m_1402bd500 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment_2(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1402bd500

// @f4 0x1402bd510
// BSTArrayIterator<NiPointer<BSSubIndexTriShape> >::operator++   bstarray.inl:1729
namespace f4m_1402bd520 {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_op_increment_4(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1402bd520

// @f4 0x1402bd520
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::Iterator::operator++   bstobjectarena.h:491
namespace f4m_1402bd530 {
// One block of a block chain; the next block follows the fixed-size payload.
// src: reasoned name (0x380-byte payload and a next link, as in BlockChain)
struct ChainBlock
{
    char payload[0x380];   // 0x000
    ChainBlock* next;      // 0x380
};

// A walk position: the current element and the block that holds it.
// src: reasoned name (BlockChain iterator)
struct ChainCursor
{
    char* pos;             // 0x00
    ChainBlock* block;     // 0x08
};

// Steps the cursor one element (0x38 bytes) forward, moving to the next block
// when the current one is exhausted.  src: reasoned name
ChainCursor* Advance(ChainCursor* cursor)
{
    ChainBlock* block = cursor->block;
    cursor->pos += 0x38;
    if (cursor->pos >= (char*)&block->next)
    {
        cursor->block = block->next;
        if (cursor->block != 0)
            cursor->pos = (char*)cursor->block;
    }
    return cursor;
}
}   // namespace f4m_1402bd530

// @f4 0x1402bd610
// BSTTuple<NiPointer<NiAVObject>,bool>::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1402bd620 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** BSTTuple_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402bd620
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402bdb50
// BSTArray<NiNode *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1402bdb60 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_6(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1402bdb60

// @f4 0x1402bdd10
// BSTObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,BSTObjectArenaScrapAlignAlloc<16>,32>::Add   bstobjectarena.h:176
namespace f4m_1402bdd20 {
void* BSTObjectArena_Reserve(void*, void*);

int BSTObjectArena_Add_4(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace f4m_1402bdd20

// @f4 0x1402bdeb0
// BSTArray<NiNode *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402bdec0 {
struct NiNode;  // NiNode
class ScrapHeap;

// BSTArray<NiNode*, BSScrapArrayAllocator>
struct NiNodePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiNodePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiNode*));
}
}   // namespace f4m_1402bdec0

// @f4 0x1402be070
// BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Allocate   bstalignedheaparrayallocator.h:86
namespace f4m_1402be080 {
uint64_t BSTAlignedHeapArrayAllocatorBase_Allocate(uint64_t, uint8_t, uint32_t, uint32_t);

uint64_t BSTAlignedHeapArrayAllocator_AllocatorFunctor_Allocate(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    return BSTAlignedHeapArrayAllocatorBase_Allocate(value1, 16, static_cast<uint32_t>(arg2), static_cast<uint32_t>(arg3));
}
}   // namespace f4m_1402be080

// @f4 0x1402be190
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::Begin   bstobjectarena.h:554
namespace f4m_1402be1a0 {
struct BlockIterator1402be1a0 {
    char* current;
    void* block;

    BlockIterator1402be1a0(char* current, void* block) : current(current), block(block) {}
    BlockIterator1402be1a0(const BlockIterator1402be1a0& other) : current(other.current), block(other.block) {}
};

// A chain of fixed-size blocks; the last pointer of each block links to the next one.
struct BlockChain1402be1a0 {
    void* firstBlock;
    void* unknown08;
    char* currentBlock;
    void* unknown18;
    char* start;
    char* current;

    char* GetStart() const
    {
        char* at = start;
        if (currentBlock) {
            char** link = reinterpret_cast<char**>(currentBlock + 0x380);
            if (at >= reinterpret_cast<char*>(link) && *link)
                at = *link;
        }
        return at;
    }

    BlockIterator1402be1a0 GetPosition() const;
};

// src: reasoned name (returns the position of the chain's cursor, stepping into the next block at a block's end)
BlockIterator1402be1a0 BlockChain1402be1a0::GetPosition() const
{
    return current == start ? BlockIterator1402be1a0(GetStart(), 0)
                            : BlockIterator1402be1a0(firstBlock ? current : 0, firstBlock);
}
}   // namespace f4m_1402be1a0

// @f4 0x1402be2b0
// BSTArray<NiNode *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402be2c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1402be2c0

// @f4 0x1402be360
// BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402be370 {
struct RefBase_1402be370 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1402be370 {
    RefBase_1402be370* obj;
};
struct Elem16_1402be370 {
    RefBase_1402be370* obj;
    uint64_t unk08;
};

struct ScrapArr_1402be370 {
    Elem8_1402be370* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_3(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1402be370::BSTArray_Clear_3(bool freeMem) {
    Elem8_1402be370* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402be370

// @f4 0x1402be3e0
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::Clear   bstobjectarena.h:367
namespace f4m_1402be3f0 {
struct RefObj_1402be3f0 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_1402be3f0 {
    RefObj_1402be3f0* ptr;
    uint64_t tailData[1];
    ~QueueElem_1402be3f0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1402be3f0 {
    QueueElem_1402be3f0 items[16];
    QueuePage_1402be3f0* next;
};

struct PagedQueue_1402be3f0 {
    QueuePage_1402be3f0* headPage;
    QueuePage_1402be3f0** tailNextPtr;
    QueuePage_1402be3f0* tailPage;
    QueuePage_1402be3f0* freePages;
    QueueElem_1402be3f0* writePtr;
    QueueElem_1402be3f0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_1402be3f0* queue, QueuePage_1402be3f0* page);

inline void PagedQueue_1402be3f0::ReleaseHeadPage(bool freeMem) {
    QueuePage_1402be3f0* next = headPage->next;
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
void ClearPagedQueue_1402be3f0(PagedQueue_1402be3f0* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1402be3f0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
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
            QueuePage_1402be3f0* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_1402be3f0

// @f4 0x1402be660
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>::Clear   bstobjectarena.h:367
namespace f4m_1402be670 {
struct RefObj_1402be670 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_1402be670 {
    RefObj_1402be670* ptr;
    ~QueueElem_1402be670() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1402be670 {
    QueueElem_1402be670 items[16];
    QueuePage_1402be670* next;
};

struct PagedQueue_1402be670 {
    QueuePage_1402be670* headPage;
    QueuePage_1402be670** tailNextPtr;
    QueuePage_1402be670* tailPage;
    QueuePage_1402be670* freePages;
    QueueElem_1402be670* writePtr;
    QueueElem_1402be670* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_1402be670* queue, QueuePage_1402be670* page);

inline void PagedQueue_1402be670::ReleaseHeadPage(bool freeMem) {
    QueuePage_1402be670* next = headPage->next;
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
void ClearPagedQueue_1402be670(PagedQueue_1402be670* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1402be670();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 16) {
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
            QueuePage_1402be670* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_1402be670

// @f4 0x1402be7f0
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::ClearFront   bstobjectarena.h:346
namespace f4m_1402be800 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One 16-byte entry of the queue: a reference-counted pointer and an 8-byte value.
struct PointerQueueEntryE800
{
	NiPointer<NiRefObject> m_object;  // 00
	void*                  m_value;   // 08
};

// One page of the queue: 16 entries, then the link to the next page.
struct PointerQueuePageE800
{
	PointerQueueEntryE800  m_items[16];  // 000
	PointerQueuePageE800*  m_next;       // 100
};

struct PointerQueueE800;

void BSTObjectArena_RemoveHeadPage(PointerQueueE800* a_queue, bool a_arg);

// A queue of 16-byte entries kept in pages; BSTObjectArena_ClearFront drops the front entry.
struct PointerQueueE800
{
	PointerQueuePageE800*  m_frontPage;  // 00
	void*                  unk08;        // 08
	void*                  unk10;        // 10
	void*                  unk18;        // 18
	void*                  unk20;        // 20
	PointerQueueEntryE800* m_front;      // 28
	int                    m_count;      // 30

	void BSTObjectArena_ClearFront(bool a_arg);
};

void PointerQueueE800::BSTObjectArena_ClearFront(bool a_arg)
{
	m_front->m_object.Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 16) {
		BSTObjectArena_RemoveHeadPage(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_1402be800

// @f4 0x1402be8e0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>::ClearFront   bstobjectarena.h:346
namespace f4m_1402be8f0 {
uint64_t BSTObjectArena_RemoveHeadPage_2(uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1402be8f0_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSTObjectArena_ClearFront_3(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101);
    if (!(value201 == 0)) {
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value201)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<DispatchInterface1402be8f0_25*>(value201)->Invoke();
        }
    }
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x28) + 8);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value521 < (value401 - 0xffffffffffffff80ULL)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x30) - 1);
        return (value401 - 0xffffffffffffff80ULL);
    } else {
        const uint64_t callResult651 = BSTObjectArena_RemoveHeadPage_2(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x30) - 1);
        return callResult651;
    }
}
}   // namespace f4m_1402be8f0

// @f4 0x1402bea90
// BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Deallocate   bstalignedheaparrayallocator.h:95
namespace f4m_1402beaa0 {
class PinnedArrayAllocator;
void BSTAlignedHeapArrayAllocatorBase_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTAlignedHeapArrayAllocator_AllocatorFunctor_Deallocate()
{
    BSTAlignedHeapArrayAllocatorBase_Deallocate(allocator);
}
}   // namespace f4m_1402beaa0

// @f4 0x1402bebe0
// BSTArray<NiPointer<BSSubIndexTriShape>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1402bebf0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems_2(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1402bebf0

// @f4 0x1402bf220
// NiMatrix3::GetRow   nimatrix3.inl:154
namespace f4m_1402bf230 {
// Reasoned: three parallel arrays of four; reads all three values at an index.
struct FUN_1402bf230_Table
{
    void NiMatrix3_GetRow(uint32_t index, uint32_t* a, uint32_t* b, uint32_t* c) const;

    uint32_t first[4];  // 0x00
    uint32_t second[4]; // 0x10
    uint32_t third[4];  // 0x20
};

void FUN_1402bf230_Table::NiMatrix3_GetRow(uint32_t index, uint32_t* a, uint32_t* b, uint32_t* c) const
{
    *a = first[index];
    *b = second[index];
    *c = third[index];
}
}   // namespace f4m_1402bf230

// @f4 0x1402bf240
// NiMatrix3::GetRow   nimatrix3.inl:143
namespace f4m_1402bf250 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

// Copies one column of the matrix into the point.
void NiMatrix3_GetRow_2(const NiMatrix3* matrix, uint32_t column, NiPoint3* out)
{
    out->x = matrix->entry[0][column];
    out->y = matrix->entry[1][column];
    out->z = matrix->entry[2][column];
}
}   // namespace f4m_1402bf250

// @f4 0x1402bf330
// NiMatrix3::Inverse   nimatrix3.inl:316
namespace f4m_1402bf340 {
uint64_t NiMatrix3_Inverse();

uint64_t NiMatrix3_Inverse_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = NiMatrix3_Inverse();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return arg2;
    }
    _mm_store_ps(reinterpret_cast<float*>(arg2), _mm_setzero_ps());
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0x10), _mm_setzero_ps());
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0x20), _mm_setzero_ps());
    return arg2;
}
}   // namespace f4m_1402bf340

// @f4 0x1402bf460
// NiMatrix3::MakeYRotation   nimatrix3.inl:510
namespace f4m_1402bf470 {
namespace DirectX {
void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

extern "C" const __m128 DirectX_g_XMIdentityR1;
extern "C" const __m128 DirectX_g_XMNegateZ;

struct XMMATRIX3_ { __m128 r[3]; };
struct XMMATRIX_ { __m128 r[4]; };
extern "C" const __m128 DirectX_g_XMMaskX;

inline XMMATRIX_ XMMatrixRotationY_(float Angle)
{
    float fSinAngle;
    float fCosAngle;
    DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3, 0, 3, 0));
    XMMATRIX_ M;
    M.r[2] = vSin;
    M.r[1] = DirectX_g_XMIdentityR1;
    vSin = _mm_shuffle_ps(vSin, vSin, _MM_SHUFFLE(3, 0, 1, 2));
    vSin = _mm_mul_ps(vSin, DirectX_g_XMNegateZ);
    M.r[0] = vSin;
    M.r[3] = DirectX_g_XMMaskX;
    return M;
}

class NiPoint4 {
public:
    __m128 m_kVector;
};

class NiMatrix3 {
public:
    void MakeYRotation(float fAngle);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x1402bf470
void NiMatrix3::MakeYRotation(float fAngle)
{
    XMMATRIX_ kRot = XMMatrixRotationY_(-fAngle);
    *(XMMATRIX3_*)this = *(XMMATRIX3_*)&kRot;
}
}   // namespace f4m_1402bf470

// @f4 0x1402bf730
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::PageEnd   bstobjectarena.h:66
namespace f4m_1402bf740 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1402bf740

// @f4 0x1402bf770
// BSTObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,BSTObjectArenaScrapAlignAlloc<16>,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1402bf780 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_5(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_1402bf780

// @f4 0x1402bf780
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::PageEndT   bstobjectarena.h:68
namespace f4m_1402bf790 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1402bf790

// @f4 0x1402bf790
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaHeapAlloc,16>::PageEndT   bstobjectarena.h:68
namespace f4m_1402bf7a0 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_2(Obj* self) { return (Obj*)((char*)self + 0x380); }
}   // namespace f4m_1402bf7a0

// @f4 0x1402bf7b0
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>::PageEndT   bstobjectarena.h:68
namespace f4m_1402bf7c0 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_4(Obj* self) { return (Obj*)((char*)self + 0x80); }
}   // namespace f4m_1402bf7c0

// @f4 0x1402bf7c0
// BSTAlignedHeapArrayAllocatorBase::QAllocSize   bstalignedheaparrayallocator.h:57
namespace f4m_1402bf7d0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402bf7d0 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTAlignedHeapArrayAllocatorBase_QAllocSize(Owner_1402bf7d0* p) { return p->value; }
}   // namespace f4m_1402bf7d0

// @f4 0x1402bfb80
// BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor::Reallocate   bstalignedheaparrayallocator.h:92
namespace f4m_1402bfb90 {
struct Object {
    uint8_t unknown000[8];
    void* target;
};

void BSTAlignedHeapArrayAllocatorBase_Reallocate(void* object, uint8_t flag, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth);

void BSTAlignedHeapArrayAllocator_AllocatorFunctor_Reallocate(Object* object, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth)
{
    BSTAlignedHeapArrayAllocatorBase_Reallocate(object->target, 0x10, first, second, third, fourth, fifth);
}
}   // namespace f4m_1402bfb90

// @f4 0x1402bfe40
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1402bfe50 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x100];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_1402bfe50

// @f4 0x1402bff40
// BSTObjectArena<NiPointer<NiAVObject>,BSTObjectArenaHeapAlloc,16>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1402bff50 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x80];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_2(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_1402bff50

// @f4 0x1402bffc0
// BSTObjectArena<BSTTuple<NiPointer<NiAVObject>,bool>,BSTObjectArenaHeapAlloc,16>::Reserve   bstobjectarena.h:72
namespace f4m_1402bffd0 {
extern "C" uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* alloc, uint32_t sz);

void* BSTObjectArena_Reserve_3(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 0x100) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 0x100);
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 0x108);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 0x100) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 0x100;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 0x10;
    return res;
}
}   // namespace f4m_1402bffd0

// @f4 0x1402c0170
// BSTObjectArena<enum BGSBodyPartDefs::LIMB_ENUM,BSTObjectArenaScrapAlignAlloc<16>,32>::Reserve   bstobjectarena.h:72
namespace f4m_1402c0180 {
extern "C" void* ScrapHeap_Allocate(void* allocator, uint32_t size, uint32_t align);

struct FUN_1402c0180_Struct
{
    void* unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void* BSTObjectArena_Reserve(FUN_1402c0180_Struct* self)
{
    void* node = self->unk18;
    if (node != nullptr)
    {
        if (self->unk28 != (uint8_t*)node + 0x80)
        {
            goto have_node;
        }
    }

    {
        void* next = self->unk20;
        if (next != nullptr)
        {
            self->unk20 = *(void**)((uint8_t*)next + 0x80);
            node = next;
        }
        else
        {
            node = ScrapHeap_Allocate(self->unk00, 0x88, 0x10);
        }

        if (node != nullptr)
        {
            void* link = (uint8_t*)node + 0x80;
            *(void**)link = nullptr;
            *(void**)(self->unk10) = node;
            self->unk10 = link;
        }

        self->unk18 = node;
        self->unk28 = node;
        if (self->unk30 == nullptr)
        {
            self->unk30 = node;
        }
    }

have_node:
    void* result = self->unk28;
    ++self->unk38;
    self->unk28 = (uint8_t*)result + 4;
    return result;
}
}   // namespace f4m_1402c0180

// @f4 0x1402c0830
// BSDismember::BSShaderDismembermentExtraData::Tag   bsshaderdismembermentdata.h:71
namespace f4m_1402c0840 {
// src: reasoned name

extern unsigned char BSDismember_BSShaderDismembermentExtraData_sTag[];

void* BSDismember_BSShaderDismembermentExtraData_Tag()
{
    return BSDismember_BSShaderDismembermentExtraData_sTag;
}
}   // namespace f4m_1402c0840

// @f4 0x1402c09a0
// BSTObjectArena<HavokBodySaveLoad,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1402c09b0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary700_1402c09b0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x700) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x700);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1402c09b0

// @f4 0x1429bfd30
// BSDismember::`dynamic initializer for 'bDebugDismemberments''   bsdismember.cpp:187
namespace f4m_1429bfd40 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSDismember_bDebugDismemberments;   // INISetting "bDebugDismemberments:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void BSDismember_destroy_bDebugDismemberments();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDebugDismemberments:General": registers it with the INISettingCollection.
// src: STRING "bDebugDismemberments:General" (the key of the setting at BSDismember_bDebugDismemberments)
void InitINISetting_bDebugDismemberments_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSDismember_bDebugDismemberments);
    etMemContextS = uiSaved;
    atexit_f(BSDismember_destroy_bDebugDismemberments);
}
}   // namespace f4m_1429bfd40

// @f4 0x142b62090
// BSDismember::`dynamic atexit destructor for 'bDebugDismemberments''
namespace f4m_142b620a0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDebugDismemberments:General".
extern SettingT<INISettingCollection> BSDismember_bDebugDismemberments;

// Exit-time destructor of the INI setting "bDebugDismemberments:General".  src: STRING "bDebugDismemberments:General" (the setting's key)
void DestroyINISetting_bDebugDismemberments_General()
{
    BSDismember_bDebugDismemberments.~SettingT();
}
}   // namespace f4m_142b620a0
