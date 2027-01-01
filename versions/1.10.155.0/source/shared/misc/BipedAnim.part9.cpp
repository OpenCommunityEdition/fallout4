#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include <emmintrin.h>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include "NiPoint4.h"
#include <stdint.h>
#include <string.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x1401c5ed0
// BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>::Add<NiAVObject *>   bstarray.inl:629
namespace f4m_1401c5ee0 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_3(ObjectPointerArray* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(object);
    return index;
}
}   // namespace f4m_1401c5ee0

// @f4 0x1401c5f40
// AllocateSufficient<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarrayalg.h:162
namespace f4m_1401c5f50 {
struct EightByteArrayStorage {
    uint64_t* data;
    uint32_t capacity;
};
struct EightByteArray : EightByteArrayStorage {
    uint32_t size;
};
struct HeapAllocatorView {
    const void* dispatch;
    EightByteArray* array;
};
extern "C" const void* const DAT_142c4a948[];
extern "C" bool BSTArrayBase_SetAllocSize(uint32_t* size, HeapAllocatorView* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t elementSize);

extern "C" void AllocateSufficient_f(EightByteArray* array, uint32_t additional)
{
    const uint32_t requested = array->size + additional;
    if (requested > array->capacity) {
        HeapAllocatorView allocator = { DAT_142c4a948, array };
        BSTArrayBase_SetAllocSize(&array->size, &allocator, array->capacity, requested, sizeof(uint64_t));
    }
}
}   // namespace f4m_1401c5f50

// @f4 0x1401c6070
// BSTArray<BGSObjectInstance,BSTArrayHeapAllocator>::ConstructItems<BGSObjectInstance const &>   bstarray.inl:1352
namespace f4m_1401c6080 {
void BGSObjectInstance_ctor_2(void* item, void* context);

struct Slot
{
    void* unk00;
    void* unk08;
};

struct SlotArray
{
    Slot* slots;
};

void BSTArray_ConstructItems(SlotArray* array, uint32_t index, uint32_t count, void* context)
{
    Slot* slot = &array->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
            BGSObjectInstance_ctor_2(slot, context);
        ++slot;
    }
}
}   // namespace f4m_1401c6080

// @f4 0x1401c7220
// BGSObjectInstanceT<TESObjectARMO>::BGSObjectInstanceT<TESObjectARMO>   bgsobjectinstance.h:63
namespace f4m_1401c7230 {
void BGSObjectInstance_ctor(void* apThis);

void* BGSObjectInstanceT_ctor(void* apThis)
{
	BGSObjectInstance_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1401c7230

// @f4 0x1401c7260
// BSScrapArray<NiPointer<NiAVObject> >::BSScrapArray<NiPointer<NiAVObject> >   bsscraparray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1401c7270 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1401c7270
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401c72d0
// BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>::BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1401c72e0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1401c72e0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401c7670
// BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>::~BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1401c7680 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// The base of reference-counted engine objects.  src: RTTI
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

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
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


// BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>
struct NiPointerNiAVObjectArray : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerNiAVObjectArray::BSTArray_dtor()
{
    if (data) {
        NiPointer<NiAVObject>* items = (NiPointer<NiAVObject>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<NiAVObject>();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1401c7680

// @f4 0x1401c7970
// NiPointer<NiObject>::operator=   nismartpointer.h:155
namespace f4m_1401c7980 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_4(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1401c7980

// @f4 0x1401c79b0
// NiPointer<NiTexture>::operator=   nismartpointer.h:143
namespace f4m_1401c79c0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign_5(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1401c79c0

// @f4 0x1401c8060
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1401c8070 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSConnectPoint {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class Parent : public BSIntrusiveRefCounted {
};
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> BSConnectPoint_ParentPtr;

// BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSConnectPoint_ParentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSConnectPoint_ParentPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSConnectPoint_ParentPtrArray::Add(const BSConnectPoint_ParentPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSConnectPoint_ParentPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSConnectPoint_ParentPtr*>(data)[index]) BSConnectPoint_ParentPtr(item);
    }
    return index;
}
}   // namespace f4m_1401c8070

// @f4 0x1401c8150
// BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,6>::Add   bstobjectarena.h:176
namespace f4m_1401c8160 {
extern "C" void* BSTObjectArena_Reserve(void* self);
extern "C" void BSFixedString_ctor(void* self, const void* other);

extern "C" uint32_t BSTObjectArena_Add(void* self, const void* other)
{
    void* result = BSTObjectArena_Reserve(self);
    if (result != nullptr) {
        BSFixedString_ctor(result, other);
    }
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38) - 1;
}
}   // namespace f4m_1401c8160

// @f4 0x1401c83c0
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401c83d0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1401c83d0

// @f4 0x1401c8400
// BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401c8410 {
struct NiPointerNiAVObject;  // NiPointer<NiAVObject>
class ScrapHeap;

// BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>
struct NiPointerNiAVObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiAVObjectArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiAVObject>) */);
}
}   // namespace f4m_1401c8410

// @f4 0x1401c8440
// BSTArray<BGSObjectInstance,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401c8450 {
struct BGSObjectInstance;  // BGSObjectInstance

// BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>
struct BGSObjectInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSObjectInstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSObjectInstance) */);
}
}   // namespace f4m_1401c8450

// @f4 0x1401c8520
// BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1401c8530 {
struct RefCountedObject {
    virtual void DeleteThis();
    virtual void DeleteThisWithFlag();
    uint32_t refCount;

    uint32_t DecRefCount()
    {
        uint32_t count = static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&refCount)));
        if (count == 0) {
            DeleteThisWithFlag();
        }
        return count;
    }
};

struct RefCountedArray {
    uint64_t field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSScrapArrayAllocator_Deallocate(void*);

void BSTArray_Clear(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object) {
                    object->DecRefCount();
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            BSScrapArrayAllocator_Deallocate(array);
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_1401c8530

// @f4 0x1401c8670
// NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > >::Compact   nitarray.inl:400
namespace f4m_1401c8680 {
// Source: disassembly of 0x1401c8680 + PDB layouts (NiTArray<NiPointer<NiAVObject>,...>, NiPointer<NiAVObject>) + NiRefObject.h

// src: PC_PDB_2019 NiAVObject (class name; only used through pointers here)
class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 NiPointer<NiAVObject> (one field, m_pObject at +0)
template <class T>
class NiPointer
{
public:
    // Holding a pointer means holding a reference: the same add / drop steps the assignment shows at +0x75 and +0x82..+0x91.
    NiPointer(T* object = 0) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // The game tests element i with a separate true/false value (setne / test at +0x52..+0x55) and an unused
    // element address before it (+0x4b): the compare is a bool member against a short-lived pointer object for 0,
    // whose end of life (nothing to release for 0) sits between the compare and the branch.
    bool operator!=(const NiPointer& other) const { return m_pObject != other.m_pObject; }

    // Assignment as the game's code does it (+0x65..+0x91 and +0xd7..+0x10a): the held object is read first
    // (+0x65, +0xd7) and compared with the source's; only then is the source's pointer taken as the new object
    // (the separate copy at +0x68). Add a reference to the new one, store it, then drop the reference on the old one.
    NiPointer& operator=(const NiPointer& other)
    {
        T* oldObject = m_pObject;   // src: reasoned (the object held before the store)
        if (oldObject != other.m_pObject)
        {
            T* newObject = other.m_pObject;   // src: reasoned (the object being stored)
            if (newObject)
                newObject->IncRefCount();
            m_pObject = newObject;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;   // +0x00
};

// src: PC_PDB_2019 NiTNewInterface<NiPointer<NiAVObject> > (static Allocate / Deallocate, bound in the shared map)
template <class T>
class NiTNewInterface
{
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* items);
};

// src: PC_PDB_2019 NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > > (size 0x18, vtable at +0)
template <class T, class Alloc>
class NiTArray
{
public:
    virtual ~NiTArray();
    void Compact();

    T* m_pBase;                  // +0x08
    unsigned short m_usMaxSize;  // +0x10
    unsigned short m_usSize;     // +0x12
    unsigned short m_usESize;    // +0x14
    unsigned short m_usGrowBy;   // +0x16
};

// Moves the set slots to the front, then copies them into a new block of exactly m_usESize slots and frees the old block.
// src: PC_PDB_2019 0x1401c8680
template <class T, class Alloc>
void NiTArray<T, Alloc>::Compact()
{
    if (m_usESize == m_usSize)
        return;

    if (m_usESize)
    {
        unsigned short dest = 0;   // src: reasoned (next slot to fill)
        for (unsigned short i = 0; i < m_usSize; i++)
        {
            if (m_pBase[i] != T(0))   // T(0): the empty element of the generic array
            {
                if (m_pBase[dest] != m_pBase[i])
                    m_pBase[dest] = m_pBase[i];
                dest++;
            }
        }
    }

    T* oldBase = m_pBase;   // src: reasoned (block freed at the end)
    m_usMaxSize = m_usSize = m_usESize;
    if (m_usMaxSize)
    {
        m_pBase = Alloc::Allocate(m_usMaxSize);
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = oldBase[i];
    }
    else
    {
        m_pBase = 0;
    }
    Alloc::Deallocate(oldBase);
}

template void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::Compact();
}   // namespace f4m_1401c8680

// @f4 0x1401c87f0
// NiTNewInterface<NiPointer<NiAVObject> >::Deallocate   nitcollection.h:42
namespace f4m_1401c8800 {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_Deallocate(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, header, false);
    }
}
}   // namespace f4m_1401c8800

// @f4 0x1401c88c0
// BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1401c88d0 {
class RefCounted_1401c88d0 { public: virtual ~RefCounted_1401c88d0(); virtual void DeleteThis(); volatile long refCount; };
struct RefPtrArray_1401c88d0 { void* owner; RefCounted_1401c88d0** data; void ReleaseRange(uint32_t index, uint32_t count); };
void RefPtrArray_1401c88d0::ReleaseRange(uint32_t index, uint32_t count) { RefCounted_1401c88d0** p = data + index; for (uint32_t i = 0; i < count; i++) { RefCounted_1401c88d0* o = p[i]; if (o && _InterlockedDecrement(&o->refCount) == 0) o->DeleteThis(); } }
}   // namespace f4m_1401c88d0

// @f4 0x1401c8ae0
// BSTArray<NiPointer<NiAVObject>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401c8af0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1401c8af0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1401c8af0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1401c8af0

// @f4 0x1401c8dc0
// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1401c8dd0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1401c8dd0

// @f4 0x1401c8f10
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_1401c8f20 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401c8f20 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin(Owner_1401c8f20* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401c8f20

// @f4 0x1401c8f30
// BSTArray<NiAVObject const *,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_1401c8f40 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1401c8f40
