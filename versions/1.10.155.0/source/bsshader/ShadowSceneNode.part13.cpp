#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPointer_NiTexture.h"
#include "NiTransform.h"
#include <type_traits>
#include <stdint.h>
#include <xmmintrin.h>
#include <math.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x1428142c0
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::Add<BSLight *>   bstarray.inl:629
namespace f4m_1428142d0 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_2(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1428142d0

// @f4 0x142814330
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::Add<BSPortalSharedNode *>   bstarray.inl:629
namespace f4m_142814340 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_3(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_142814340

// @f4 0x142814d90
// Find<NiPointer<BSLight>,ArrayEqualFunctor<NiPointer<BSLight>,NiPointer<BSLight> >,BSTArrayHeapAllocator,NiPointer<BSLight> >   bstarrayalg.h:197
namespace f4m_142814da0 {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_5(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::Find_5(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814da0

// @f4 0x142814de0
// Find<NiPointer<BSLight>,BSTArrayHeapAllocator,NiPointer<BSLight> >   bstarrayalg.h:220
namespace f4m_142814df0 {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_6(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814df0

// @f4 0x142814e30
// Find<NiPointer<NiAVObject>,ArrayEqualFunctor<NiPointer<NiAVObject>,BSPortalSharedNode *>,BSTArrayHeapAllocator,BSPortalSharedNode *>   bstarrayalg.h:197
namespace f4m_142814e40 {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_7(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::Find_7(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814e40

// @f4 0x142814e80
// Find<NiPointer<NiAVObject>,BSTArrayHeapAllocator,BSPortalSharedNode *>   bstarrayalg.h:215
namespace f4m_142814e90 {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_8(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::Find_8(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_142814e90

// @f4 0x142816920
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_142816930 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_5(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_142816930

// @f4 0x142816980
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_142816990 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_6: construct the array allocator and base, then return it.
void* BSTArray_ctor_6(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142816990

// @f4 0x142816b90
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_142816ba0 {
struct RefBase_142816ba0 {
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

struct Elem_142816ba0 { RefBase_142816ba0* obj; };

struct ScrapArr_142816ba0 {
    Elem_142816ba0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_5();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_142816ba0::BSTArray_dtor_5() {
    Elem_142816ba0* p = data;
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
}   // namespace f4m_142816ba0

// @f4 0x142817270
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_142817280 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class BSLight : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct BSLightNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<BSLight>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSLightNiPtrArray::Add(const NiPointer<BSLight>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<BSLight>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<BSLight>*>(data)[index]) NiPointer<BSLight>(item);
    }
    return index;
}
}   // namespace f4m_142817280

// @f4 0x142817420
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_142817430 {
struct NiPointerBSLight;  // NiPointer<BSLight>

// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct NiPointerBSLightArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSLightArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSLight>) */);
}
}   // namespace f4m_142817430

// @f4 0x1428175d0
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1428175e0 {
struct RefBase_1428175e0 {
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

struct Elem8_1428175e0 {
    RefBase_1428175e0* obj;
};
struct Elem16_1428175e0 {
    RefBase_1428175e0* obj;
    uint64_t unk08;
};

struct ScrapArr_1428175e0 {
    Elem8_1428175e0* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_4(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1428175e0::BSTArray_Clear_4(bool freeMem) {
    Elem8_1428175e0* p = data;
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
}   // namespace f4m_1428175e0

// @f4 0x142817700
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_142817710 {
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
}   // namespace f4m_142817710

// @f4 0x142817810
// NiPointLight::GetWorldLocation   nipointlight.inl:49
namespace f4m_142817820 {
struct Obj { char m_pad[1]; };
Obj* NiPointLight_GetWorldLocation(Obj* self) { return (Obj*)((char*)self + 0xa0); }
}   // namespace f4m_142817820

// @f4 0x142817820
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_142817830 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_142817830

// @f4 0x142817980
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_142817990 {
struct NiPointerBSLight;  // NiPointer<BSLight>

// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct NiPointerBSLightArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSLightArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSLight>) */);
}
}   // namespace f4m_142817990

// @f4 0x142817d30
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_142817d40 {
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
class BSLight : public NiRefObject {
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

// BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator>
struct NiPointerBSLightArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x142817d40
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSLightArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BSLight>* items = (NiPointer<BSLight>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSLight>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSLight>* items = (NiPointer<BSLight>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSLight>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BSLight>));
        size -= count;
    }
}
}   // namespace f4m_142817d40

// @f4 0x142817e10
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_142817e20 {
// A reference-counted light pointer: the element of the light array.
struct LightPtr {
    void* pObject;
};

// A light array: its heap block, then the element count at offset 0x10.
struct LightArray {
    LightPtr* pBuffer;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t iSize;
};

// A position in the array.
struct LightIterator {
    const LightPtr* pCurrent;
};

// An element index, narrowed to 32 bits where it is used.
struct ArrayIndex {
    __int64 value;

    operator unsigned int() const { return (unsigned int)value; }
};

void BSTArray_Remove_2(LightArray* array, unsigned int index, unsigned int count);

// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::RemoveAt  // src: PDB 1.10.155
// Removes the element at the given position and writes the position of its successor to the result,
// or null when the array became empty, and returns that result.
LightIterator* BSTArray_RemoveAt(LightArray* array, LightIterator* result, const LightIterator* aWhere)
{
    ArrayIndex index = { aWhere->pCurrent - array->pBuffer };
    BSTArray_Remove_2(array, index, 1u);
    if (array->iSize == 0) {
        result->pCurrent = nullptr;
    } else {
        result->pCurrent = array->pBuffer + index;
    }
    return result;
}
}   // namespace f4m_142817e20

// @f4 0x142817e80
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_142817e90 {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr_142817e90 {
    ~SmartPtr_142817e90()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr_142817e90* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr_142817e90* ptr;
};

struct SmartPtrArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr_142817e90* Data() { return static_cast<SmartPtr_142817e90*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr_142817e90();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr_142817e90));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_142817e90

// @f4 0x142817f40
// BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_142817f50 {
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

// A BSTArray of counted pointers.
struct PointerArray_142817f50 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_RemoveFast_2(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_142817f50::BSTArray_RemoveFast_2(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_142817f50
