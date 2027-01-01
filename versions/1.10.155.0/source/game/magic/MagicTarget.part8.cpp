#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "MagicTarget.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "Setting.h"
#include <string.h>

// @f4 0x140c6f800
// Find<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,ActiveEffect *>,BSTArrayHeapAllocator,ActiveEffect    bstarrayalg.h:197
namespace f4m_140c6f810 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c6f810

// @f4 0x140c6f850
// Find<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,ActiveEffect *>   bstarrayalg.h:220
namespace f4m_140c6f860 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140c6f860

// @f4 0x140c71ed0
// RemoveFirstEqual<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,ArrayEqualFunctor<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,ActiveEffect *>,BSTArrayHeapAllocator,A   bstarrayalg.h:409
namespace f4m_140c71ee0 {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_Remove(PointerArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_f(PointerArray* array, void* const* item)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->heap.data)[i] == *item) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        BSTArray_Remove(array, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_140c71ee0

// @f4 0x140c71f40
// RemoveFirstEqual<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,ActiveEffect *>   bstarrayalg.h:417
namespace f4m_140c71f50 {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_Remove(PointerArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_2(PointerArray* array, void* const* item)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->heap.data)[i] == *item) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        BSTArray_Remove(array, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace f4m_140c71f50

// @f4 0x140c71ff0
// BSScrapArray<ActiveEffect *>::BSScrapArray<ActiveEffect *>   bsscraparray.inl:35
namespace f4m_140c72000 {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSScrapArray_ctor(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace f4m_140c72000

// @f4 0x140c72060
// BSTArray<ActiveEffect *,BSScrapArrayAllocator>::BSTArray<ActiveEffect *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_140c72070 {
class ActiveEffect;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<ActiveEffect*, BSScrapArrayAllocator>
class ActiveEffectPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    ActiveEffectPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ActiveEffectPtrScrapBSTArray* ActiveEffectPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(ActiveEffect*));
    return this;
}
}   // namespace f4m_140c72070

// @f4 0x140c720d0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140c720e0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140c720e0

// @f4 0x140c722e0
// BSTArray<ActiveEffect *,BSScrapArrayAllocator>::~BSTArray<ActiveEffect *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140c722f0 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140c722f0

// @f4 0x140c72310
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140c72320 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_140c72320 {
    virtual ~RefCountedItem_140c72320();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_140c72320 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_2(RefCountedItemArray_140c72320* array)
{
    RefCountedItem_140c72320** items = static_cast<RefCountedItem_140c72320**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_140c72320* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_140c72320

// @f4 0x140c72480
// BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140c72490 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140c72490 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140c72490 {
    RefCounted140c72490* object;

    SmartPointer140c72490* BSTSmartPointer_op_assign(const SmartPointer140c72490& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140c72490* SmartPointer140c72490::BSTSmartPointer_op_assign(const SmartPointer140c72490& other)
{
    RefCounted140c72490* newObject = other.object;
    RefCounted140c72490* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_140c72490

// @f4 0x140c724c0
// BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140c724d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_2(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140c724d0

// @f4 0x140c72af0
// BSTArray<ActiveEffect *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140c72b00 {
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
uint32_t BSTArray_Add_2(ScrapPointerArray* array, void* const& value)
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
}   // namespace f4m_140c72b00

// @f4 0x140c72b50
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140c72b60 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_140c72b60

// @f4 0x140c72be0
// BSTArray<ActiveEffect *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c72bf0 {
struct ActiveEffect;  // ActiveEffect
class ScrapHeap;

// BSTArray<ActiveEffect*, BSScrapArrayAllocator>
struct ActiveEffectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActiveEffectPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ActiveEffect*));
}
}   // namespace f4m_140c72bf0

// @f4 0x140c72c20
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c72c30 {
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140c72c30

// @f4 0x140c72c60
// BSTArray<ActiveEffect *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c72c70 {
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
}   // namespace f4m_140c72c70

// @f4 0x140c72c90
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140c72ca0 {
// Intrusively reference-counted object (count at +8, scalar deleting destructor in slot 0).
class RefCounted_140c72ca0
{
public:
    virtual void* DeleteScalar(uint32_t flags);
    

    uint32_t refCount;              // 0x08
};

template <class T>
class SmartPointer_140c72ca0
{
public:
    ~SmartPointer_140c72ca0()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
            object->DeleteScalar(1);
    }

    T* pointer;
};

typedef SmartPointer_140c72ca0<RefCounted_140c72ca0> Pointer_140c72ca0;

class PointerArray_140c72ca0 : public BSTArrayHeapAllocator
{
public:
    void BSTArray_Clear_2(bool freeMemory);

    BSTArrayBase base;      // 0x10
};

// Releases every element, optionally frees the block, and empties the array.
void PointerArray_140c72ca0::BSTArray_Clear_2(bool freeMemory)
{
    Pointer_140c72ca0* element = (Pointer_140c72ca0*)data;
    if (element)
    {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            element[i].~Pointer_140c72ca0();
        if (freeMemory)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_140c72ca0

// @f4 0x140c72d50
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140c72d60 {
// Reference-counted engine object (NiRefObject layout).
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 0x08
};

// Counted pointer (NiPointer): releasing the last reference deletes the object.
struct RefPointer
{
    NiRefObject* object;

    ~RefPointer()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
};

// BSTArray<RefPointer>: the shared heap block followed by the element count.
struct RefPointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    RefPointer* items() const { return static_cast<RefPointer*>(data); }

    void BSTArray_DestructItems(uint32_t first, uint32_t count);
};

// Destroys count elements starting at index first.
void RefPointerArray::BSTArray_DestructItems(uint32_t first, uint32_t count)
{
    RefPointer* elements = &items()[first];
    for (uint32_t index = 0; index < count; ++index)
        elements[index].~RefPointer();
}
}   // namespace f4m_140c72d60

// @f4 0x140c72dd0
// BSTArray<ActiveEffect *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140c72de0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140c72de0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140c72de0::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140c72de0

// @f4 0x140c72e10
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140c72e20 {
// addr: 0x140c72e20
// src: PC_PDB_2019 0x140c72e20
// src: public symbol name BSTArray<BSTSmartPointer<ActiveEffect> >::Insert


// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct ActiveEffect_140c72e20
{
    void* vtable;
    long refCount;
};

struct ActiveEffectPtr_140c72e20
{
    ActiveEffectPtr_140c72e20(const ActiveEffectPtr_140c72e20& rhs)
    {
        ptr = rhs.ptr;
        ActiveEffect_140c72e20* p = rhs.ptr;
        if (p)
            _InterlockedIncrement(&p->refCount);
    }

    ActiveEffect_140c72e20* ptr;
};

struct ActiveEffectArray_140c72e20
{
    bool BSTArray_Insert(uint32_t aiIndex, const ActiveEffectPtr_140c72e20& aValue);

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

bool ActiveEffectArray_140c72e20::BSTArray_Insert(uint32_t aiIndex, const ActiveEffectPtr_140c72e20& aValue)
{
    bool inserted = BSTArrayBase_InsertUninitialized(&base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&alloc), alloc.data, alloc.capacity, aiIndex, sizeof(ActiveEffectPtr_140c72e20));
    if (inserted)
        new (&((ActiveEffectPtr_140c72e20*)alloc.data)[aiIndex]) ActiveEffectPtr_140c72e20(aValue);
    return inserted;
}
}   // namespace f4m_140c72e20

// @f4 0x140c72e90
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140c72ea0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140c72ea0

// @f4 0x140c72f60
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140c72f70 {
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140c72f70

// @f4 0x140c73030
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140c73040 {
struct RefCounted {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t refCount;
};

struct RefArray {
    RefCounted** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefCounted* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void BSTArray_Remove(RefArray* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        RefCounted** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefCounted** item = array->data + index;
        if (count != 0) {
            for (uint64_t remaining = count; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_140c73040

// @f4 0x140c73120
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140c73130 {
class ActiveEffect;

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140c73130
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_140c73130

// @f4 0x140c73190
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140c731a0 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void BSTArray_RemoveFast(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 BSTArray_RemoveFast_2(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::BSTArray_RemoveFast_2(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_140c731a0

// @f4 0x140c73200
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140c73210 {
struct _140c73210_Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _140c73210_Ptr {
    _140c73210_Ref* p;
    ~_140c73210_Ptr() {
        _140c73210_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _140c73210_Arr {
    _140c73210_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _140c73210_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _140c73210_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_140c73210_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace f4m_140c73210

// @f4 0x140c732c0
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveLast   bstarray.inl:1173
namespace f4m_140c732d0 {
class DispatchInterface140c732d0_28 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void BSTArray_RemoveLast(uint64_t arg1)
{
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(value91 + (static_cast<uint64_t>((value61 - 1)) * 8));
    if (!(value171 == 0)) {
        const uint32_t atomicValue261 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value171 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue261 != 0)) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value171);
            reinterpret_cast<DispatchInterface140c732d0_28*>(value171)->Invoke(1);
        }
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) - 1);
}
}   // namespace f4m_140c732d0

// @f4 0x140c73390
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140c733a0 {
// The reference-count policy of BSTSmartPointer: the object carries its own count.  src: RTTI
struct BSTSmartPointerIntrusiveRefCount
{
};

// A magic effect: the array holds smart pointers to one.  src: RTTI
class ActiveEffect
{
public:
	virtual ~ActiveEffect();   // 0x00: the vtable's first entry is the deleting destructor
	long m_lRefCount;          // 0x08
};

// A pointer that keeps its object alive while it is held.  src: RTTI
template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* m_pObject;   // 0x00
};

typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;

// The heap allocator's two operations.  Their real names are BSTArrayHeapAllocator::Allocate and
// BSTArrayHeapAllocator::Reallocate (src: PC_PDB_2019 0x141b10ff0 and 0x141b11070); the shared header declares neither.
bool BSTArrayHeapAllocator_Allocate(void* apAllocator, uint32_t aiCount, uint32_t aiItemSize);
bool BSTArrayHeapAllocator_Reallocate(void* apAllocator, uint32_t aiNewSize, uint32_t aiOldSize, uint32_t aiShiftCount, uint32_t aiBackCount,
                   uint32_t aiItemSize);

// The engine's dynamic array over a heap block: data at 0 and capacity at 8 (BSTArrayHeapAllocator), size at 0x10
// (BSTArrayBase).
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
private:
	// Releases the items [aiStart, aiStart + aiCount).  src: PC_PDB_2019 0x140c72d60 (defined elsewhere)
	void DestructItems(uint32_t aiStart, uint32_t aiCount);

	// Installs an empty item in each of the aiCount slots that follow item aiStart.
	void ConstructItems(uint32_t aiStart, uint32_t aiCount)
	{
		T* pItem = (T*)data + aiStart;
		for (uint32_t i = 0; i < aiCount; ++i)
		{
			if (pItem)
				pItem->m_pObject = 0;
			++pItem;
		}
	}

public:
	bool SetSize(uint32_t aiNewSize);
};

// Makes the array hold aiNewSize items: the items it already has keep their objects, the ones it gains are empty
// pointers, and the ones it loses drop their reference (the last one deletes the object).
// src: PC_PDB_2019 0x140c733a0
template <>
bool BSTArray<ActiveEffectPtr, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (!aiNewSize)
	{
		// Empty it: every item drops its reference, the block itself stays.
		if (data)
		{
			ActiveEffectPtr* pItem = (ActiveEffectPtr*)data;
			uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i)
			{
				ActiveEffect* pEffect = pItem->m_pObject;
				if (pEffect && _InterlockedDecrement(&pEffect->m_lRefCount) == 0)
					delete pEffect;
				++pItem;
			}
			size = 0;
		}
	}
	else if (aiNewSize == size)
	{
		bResult = true;
	}
	else if (aiNewSize > capacity)
	{
		// Grow the block, then fill the items past the old count.
		if (!capacity)
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(ActiveEffectPtr));
		else
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(ActiveEffectPtr));
		if (!bResult)
			goto done;
		ConstructItems(size, aiNewSize - size);
	}
	else if (aiNewSize < size)
	{
		// The block is big enough: release the items that fall off the end.
		DestructItems(aiNewSize, size - aiNewSize);
	}
	else
	{
		// The block is big enough: fill the items the new count adds.
		ConstructItems(size, aiNewSize - size);
	}
	size = aiNewSize;
done:
	return bResult;
}
}   // namespace f4m_140c733a0

// @f4 0x142a96e30
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a96e40 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a96e40

// @f4 0x142a96e50
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a96e60 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a96e60
