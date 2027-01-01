#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <string.h>
#include <windows.h>
#include "Setting.h"
#include <atomic>
#include <xmmintrin.h>
#include <locale.h>

// @f4 0x1416f7c40
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>   bstlocklessqueue.h:193
namespace f4m_1416f7c50 {
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>
// src: PDB 1.10.155
struct GlobalTransitionDataQueue
{
    void* QueueA[128];             // 0x000
    unsigned int uiQueueStart;     // 0x400
    unsigned char pad_0x404[0x7C]; // 0x404
    unsigned int uiQueueFetched;   // 0x480
    unsigned char pad_0x484[0x7C]; // 0x484
    unsigned int uiQueueEnd;       // 0x500
    unsigned char pad_0x504[0x7C]; // 0x504
    unsigned int uiQueueAlloced;   // 0x580
};

// memset  // src: PDB 1.10.155
void memset_f(__int64, int, int);

// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::
// PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>  // src: PDB 1.10.155
GlobalTransitionDataQueue* BSTLocklessQueue_PtrMultiProdCons_ctor(GlobalTransitionDataQueue* queue)
{
    memset_f((__int64)queue, 0, 0x400);
    queue->uiQueueStart = 0;
    queue->uiQueueEnd = 0;
    queue->uiQueueFetched = 0;
    queue->uiQueueAlloced = 0;
    return queue;
}
}   // namespace f4m_1416f7c50

// @f4 0x1416f8750
// BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,BSTObjectArenaHeapAlloc,256>::~BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,BSTObjectArenaHeapAlloc,256>   bstobjectarena.h:149
namespace f4m_1416f8760 {
struct BSTObjectArenaHeapAlloc {
	void Deallocate(void* apBlock) const;
};

struct hkbBehaviorGraph {
	class GlobalTransitionData : public hkReferencedObject {};
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
	struct Page {
		T items[N];
		Page* next;
	};
	Page* head;
	Page** nextLink;
	Page* tail;
	Page* freePages;
	T* pEnd;
	T* pBegin;
	unsigned size;

	~BSTObjectArena();

	__forceinline void PopPage()
	{
		Page* n = head->next;
		if (head == tail) {
			pEnd = 0;
			pBegin = 0;
			nextLink = &head;
			tail = 0;
		} else {
			pBegin = reinterpret_cast<T*>(n);
		}
		this->Deallocate(head);
		head = n;
	}
	__forceinline void Clear()
	{
		for (; size; --size) {
			pBegin->~T();
			++pBegin;
			if (pBegin >= head->items + N)
				PopPage();
		}
		while (head)
			PopPage();
		nextLink = &head;
		tail = 0;
		pEnd = 0;
		pBegin = 0;
	}
};

typedef BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256> GlobalTransitionArena;

// src: PC_PDB_2019 0x1416f8760
template <>
GlobalTransitionArena::~BSTObjectArena()
{
	Clear();
	while (freePages) {
		Page* n = freePages->next;
		this->Deallocate(freePages);
		freePages = n;
	}
}
}   // namespace f4m_1416f8760

// @f4 0x1416f8b00
// hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator>::~hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1416f8b10 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 48-byte array element; its fields are not used here.
struct hkArrayElement1416f8b10 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // container heap allocator

template <typename T>
struct hkArray {
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: reasoned name (hkArray::clearAndDeallocate with the container heap, 48-byte element)
void hkArray_ClearAndDeallocate_1416f8b10(hkArray<hkArrayElement1416f8b10>* array)
{
    array->_clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}
}   // namespace f4m_1416f8b10

// @f4 0x1416f8b70
// hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>::~hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1416f8b80 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1416f8b80

// @f4 0x1416f8bd0
// hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator>::~hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_1416f8be0 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor_3(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_1416f8be0

// @f4 0x1416f8c00
// hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::~hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>   hkrefptr.inl:61
namespace f4m_1416f8c10 {
class hkClass;

class hkReferencedObject1416f8c10 {
public:
    virtual ~hkReferencedObject1416f8c10();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1416f8c10 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1416f8c10 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1416f8c10(hkReferencedObject1416f8c10*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1416f8c10* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1416f8c10

// @f4 0x1416f8d80
// hkRefPtr<hkbStateMachine>::~hkRefPtr<hkbStateMachine>   hkrefptr.inl:61
namespace f4m_1416f8d90 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor_2(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_1416f8d90

// @f4 0x1416f92a0
// hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::operator=   hkrefptr.inl:73
namespace f4m_1416f92b0 {
// src: Havok (hkReferencedObject: reference count in the low 16 bits of the dword at 0x08, size in the high 16 bits;
// size 0 means not reference counted; deleteThisReferencedObject in slot 3)
class hkReferencedObject_1416f92b0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject(); // slot 3

    void AddReference()
    {
        if (memSize != 0)
        {
            long old;
            do
            {
                old = countAndSize;
            } while (_InterlockedCompareExchange(&countAndSize, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
        }
    }
    void RemoveReference()
    {
        if (memSize != 0)
        {
            long old;
            long updated;
            do
            {
                old = countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
            } while (_InterlockedCompareExchange(&countAndSize, updated, old) != old);
            if ((uint16_t)updated == 0)
                DeleteThisReferencedObject();
        }
    }

    union
    {
        volatile long countAndSize; // 0x08
        struct
        {
            uint16_t count;   // 0x08
            uint16_t memSize; // 0x0A
        };
    };
};

// src: Havok (hkRefPtr)
struct hkRefPtr_1416f92b0
{
    void hkRefPtr_op_assign(const hkRefPtr_1416f92b0& other);

    hkReferencedObject_1416f92b0* object;
};

// operator=: takes a reference to the other object, drops the old one.
void hkRefPtr_1416f92b0::hkRefPtr_op_assign(const hkRefPtr_1416f92b0& other)
{
    if (other.object)
        other.object->AddReference();
    if (object)
        object->RemoveReference();
    object = other.object;

}
}   // namespace f4m_1416f92b0

// @f4 0x1416f9810
// hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::`scalar deleting destructor'
namespace f4m_1416f9820 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1416f9820 {
    hkRefPtr_1416f9820& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_1416f9820& hkRefPtr_1416f9820::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_1416f9820

// @f4 0x1416f9d90
// BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,BSTObjectArenaHeapAlloc,256>::Add   bstobjectarena.h:176
namespace f4m_1416f9da0 {
class Shared_1416f9da0
{
public:
    char pad00[8];
    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }
};

struct Ref_1416f9da0
{
    Shared_1416f9da0* object;
};

struct Pool_1416fc080
{
    char pad00[0x30];
    int count;                      // 0x30
};

void* PoolAlloc_1416fc080(Pool_1416fc080* pool);

int BSTObjectArena_Add_4(Pool_1416fc080* pool, Ref_1416f9da0* ref)
{
    Ref_1416f9da0* slot = (Ref_1416f9da0*)PoolAlloc_1416fc080(pool);
    if (slot)
    {
        Shared_1416f9da0* p = ref->object;
        if (p)
            p->AddRef();
        slot->object = ref->object;
    }
    return pool->count - 1;
}
}   // namespace f4m_1416f9da0

// @f4 0x1416f9e40
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::Add   bstlocklessqueue.h:218
namespace f4m_1416f9e50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 128 pointers with separate reserve and publish cursors.
struct LockFreePointerRing1416f9e50 {
    void* slots[128];
    char pad400[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_1416f9e50(LockFreePointerRing1416f9e50* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x7f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x7f] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0x7f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_1416f9e50

// @f4 0x1416fa6d0
// BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,BSTObjectArenaHeapAlloc,256>::Clear   bstobjectarena.h:367
namespace f4m_1416fa6e0 {
struct BSTObjectArenaHeapAlloc {
	void Deallocate(void* apBlock) const;
};

struct hkbBehaviorGraph {
	class GlobalTransitionData : public hkReferencedObject {};
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
	struct Page {
		T items[N];
		Page* next;
	};
	Page* head;
	Page** nextLink;
	Page* tail;
	Page* freePages;
	T* pEnd;
	T* pBegin;
	unsigned size;

	void Clear(bool abFreeMemory);

	__forceinline void PopPage(bool abFreeMemory)
	{
		Page* n = head->next;
		if (head == tail) {
			pEnd = 0;
			pBegin = 0;
			nextLink = &head;
			tail = 0;
		} else {
			pBegin = reinterpret_cast<T*>(n);
		}
		if (abFreeMemory) {
			this->Deallocate(head);
		} else {
			head->next = freePages;
			freePages = head;
		}
		head = n;
	}
};

typedef BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>, BSTObjectArenaHeapAlloc, 256> GlobalTransitionArena;

// src: PC_PDB_2019 0x1416fa6e0
template <>
void GlobalTransitionArena::Clear(bool abFreeMemory)
{
	for (; size; --size) {
		pBegin->~hkRefPtr();
		++pBegin;
		if (pBegin >= head->items + 256)
			PopPage(abFreeMemory);
	}
	while (head)
		PopPage(abFreeMemory);
	nextLink = &head;
	tail = 0;
	pEnd = 0;
	pBegin = 0;
	if (abFreeMemory) {
		while (freePages) {
			Page* n = freePages->next;
			this->Deallocate(freePages);
			freePages = n;
		}
	}
}
}   // namespace f4m_1416fa6e0

// @f4 0x1416fa860
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::Clear   bstlocklessqueue.h:202
namespace f4m_1416fa870 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_1416fa870

// @f4 0x1416faa80
// BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,BSTObjectArenaHeapAlloc,256>::ClearFront   bstobjectarena.h:346
namespace f4m_1416faa90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    int m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x800];
    unsigned char m800; // +0x800
};


void* BSTObjectArena_RemoveHeadPage(Object*, int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BSTObjectArena_ClearFront_2(Object* apArg1, unsigned char apArg2)
{
    Object2* value2 = apArg1->m28;
    if (apArg1->m28->m0 != 0)
    {
        void* value = apArg1->m28;
        HkRemoveReference(apArg1->m28->m0);
        value2 = (Object2*)value;
    }
    value2->m0 = 0;
    Object3* value3 = apArg1->m0;
    (*(__int64*)&apArg1->m28) += 8;
    if ((void*)apArg1->m28 >= (void*)&value3->m800)
    {
        BSTObjectArena_RemoveHeadPage(apArg1, apArg2);
    }
    --apArg1->m30;
}
}   // namespace f4m_1416faa90

// @f4 0x1416faf30
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::GetNumElements   bstlocklessqueue.h:211
namespace f4m_1416faf40 {
uint32_t BSTLocklessQueue_PtrMultiProdCons_GetNumElements(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x500);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x400);
    if (!(static_cast<int32_t>((value1 & 0x7f)) < static_cast<int32_t>((value2 & 0x7f)))) {
        return ((value1 & 0x7f) - (value2 & 0x7f));
    }
    return (((value1 & 0x7f) - (value2 & 0x7f)) - 0xffffff80u);
}
}   // namespace f4m_1416faf40

// @f4 0x1416faf50
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>,hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,64,0>::GetNumQueuedElements   bstlocklessqueue.h:373
namespace f4m_1416faf60 {
uint32_t BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x700);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x600);
    if (!(static_cast<int32_t>((value1 & 0x7f)) < static_cast<int32_t>((value2 & 0x7f)))) {
        return ((value1 & 0x7f) - (value2 & 0x7f));
    }
    return (((value1 & 0x7f) - (value2 & 0x7f)) - 0xffffff80u);
}
}   // namespace f4m_1416faf60

// @f4 0x1416faf70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,hkbStateMachine *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:171
namespace f4m_1416faf80 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1416faf80

// @f4 0x1416fb320
// BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>::Next   bstlocklessqueue.h:289
namespace f4m_1416fb330 {
// Lock-free ring of 128 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing1416fb330 {
    void* slots[128];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_1416fb330(LockFreePointerRing1416fb330* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x7f];
    ring->slots[reserved & 0x7f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x7f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_1416fb330

// @f4 0x1416fbed0
// BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1416fbee0 {
struct QueuePage20481416fbee0 {
    void* entries[256];
    QueuePage20481416fbee0* next;
};

struct PagedPointerQueue20481416fbee0 {
    QueuePage20481416fbee0* first;
    QueuePage20481416fbee0** tailLink;
    QueuePage20481416fbee0* last;
    QueuePage20481416fbee0* recycled;
    void** writeCursor;
    QueuePage20481416fbee0* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue20481416fbee0* queue, QueuePage20481416fbee0* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_1416fbee0(PagedPointerQueue20481416fbee0* queue, bool releaseMemory)
{
    QueuePage20481416fbee0* page = queue->first;
    QueuePage20481416fbee0* next = page->next;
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
        QueuePage20481416fbee0* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_1416fbee0

// @f4 0x1416fc070
// BSTObjectArena<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,BSTObjectArenaHeapAlloc,256>::Reserve   bstobjectarena.h:72
namespace f4m_1416fc080 {
struct Pool_1416fc080;

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(Pool_1416fc080* pool, unsigned int size);

struct Block_1416fc080
{
    unsigned char data[0x800];
    Block_1416fc080* next;
};

struct Pool_1416fc080
{
    unsigned char pad_0[0x8];
    Block_1416fc080** tail;
    Block_1416fc080* current;
    Block_1416fc080* recycled;
    unsigned char* cursor;
    Block_1416fc080* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_1416fc080(Pool_1416fc080* pool)
{
    Block_1416fc080* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x800)
    {
        Block_1416fc080* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_1416fc080*)BSTObjectArenaHeapAlloc_Allocate(pool, 0x808);
        }
        if (fresh != 0)
        {
            Block_1416fc080** link = &fresh->next;
            *link = 0;
            Block_1416fc080** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x8;
    return result;
}
}   // namespace f4m_1416fc080

// @f4 0x1416fc270
// hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1416fc280 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// src: RTTI (class key)
class hkbBehaviorGraph {
public:
    // class key unknown (no RTTI)
    struct StateMachineInfo {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbBehaviorGraph::StateMachineInfo)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1416fc280

// @f4 0x1416fc2c0
// hkArrayBase<hkbBehaviorGraph::StateMachineInfo>::_pushBack   hkarray.inl:274
namespace f4m_1416fc2d0 {
struct Elem_1416fc2d0 {
    uint64_t q[6];
};

inline void* operator new(size_t, void* p) throw() { return p; }

struct hkArray_1416fc2d0 {
    Elem_1416fc2d0* data;
    int size;
    int capacityAndFlags;

    void hkArrayBase_pushBack(void* allocator, const Elem_1416fc2d0* value);
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

void hkArray_1416fc2d0::hkArrayBase_pushBack(void* allocator, const Elem_1416fc2d0* value) {
    if (size == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, 0x30);
    new (&data[size]) Elem_1416fc2d0(*value);
    ++size;
}
}   // namespace f4m_1416fc2d0

// @f4 0x1416fc4d0
// hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1416fc4e0 {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct Element_1416fc4e0
{
    char data[0x30];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

void hkArray_clearAndDeallocate(hkArray<Element_1416fc4e0>* array)
{
    array->clearAndDeallocate();
}
}   // namespace f4m_1416fc4e0

// @f4 0x1416fc730
// hkArrayBase<hkbStateMachine::StateInfo *>::getSize   hkarray.inl:41
namespace f4m_1416fc740 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1416fc740

// @f4 0x1416fc740
// hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::getSize   hkarray.inl:41
namespace f4m_1416fc750 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_2(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_1416fc750

// @f4 0x1416fc7c0
// hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>::insert   hkpointermap.h:150
namespace f4m_1416fc7d0 {
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert(unsigned __int64, void*, unsigned int, unsigned __int64);

void hkPointerMap_insert(unsigned __int64 auiArg0, unsigned short auiArg1, unsigned __int64 auiArg2)
{
	hkMapBase_insert(auiArg0, hkContainerHeapAllocator_s_alloc, (unsigned short)auiArg1, auiArg2);
}
}   // namespace f4m_1416fc7d0

// @f4 0x1416fc820
// hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator>::insert   hkpointermap.h:150
namespace f4m_1416fc830 {
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void hkPointerMap_insert_4(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	hkMapBase_insert(auiArg0, hkContainerHeapAllocator_s_alloc, auiArg1, (int)((unsigned int)auiArg2));
}
}   // namespace f4m_1416fc830

// @f4 0x1416fc860
// hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1416fc870 {
struct SixQwordEntry_1416fc870
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct SixQwordEntryArray_1416fc870
{
    SixQwordEntry_1416fc870* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArray_pushBack(SixQwordEntryArray_1416fc870* array, const SixQwordEntry_1416fc870* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x30);

    SixQwordEntry_1416fc870* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_1416fc870

// @f4 0x1416fc930
// hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1416fc940 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1416fc940
