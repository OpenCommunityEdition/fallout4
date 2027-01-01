#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <type_traits>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141d01290
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::CopyTo<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_141d012a0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141d012a0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown141d012a0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A point.  src: PC_PDB_2019 (NiPoint3)
struct Unknown141d012a0Point {
    float x;
    float y;
    float z;
};

// A rotation, translation and scale.  src: PC_PDB_2019 (NiTransform)
struct Unknown141d012a0Transform {
    __m128 rotate[3];
    Unknown141d012a0Point translate;
    float scale;
};

// A bounding sphere.  src: PC_PDB_2019 (NiBound)
struct Unknown141d012a0Bound {
    Unknown141d012a0Point center;
    float radius;
};

class NiNode;

// The world placement data of one combined shape.  src: PC_PDB_2019 (BSCombinedTriShape::WorldData layout)
struct Unknown141d012a0Record {
    Unknown141d012a0Transform NiLocalTransform;
    Unknown141d012a0Transform CachedParentWorldTransform;
    Unknown141d012a0Transform CachedParentPreviousWorldTransform;
    Unknown141d012a0Bound WorldBound;
    Unknown141d012a0Bound ModelBound;
    // operator= (folded with CopyVectorRecord).  src: f4decomp_symbols.json
    Unknown141d012a0Record& BSCombinedTriShape_WorldData_op_assign(const Unknown141d012a0Record& other);

    const NiNode* pParentNode;
};
// A position in the array.
class Unknown141d012a0Iterator {
public:
    explicit Unknown141d012a0Iterator(Unknown141d012a0Record* item) : item(item) {}
    Unknown141d012a0Record& operator*() const { return *item; }
    Unknown141d012a0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown141d012a0Iterator& other) const { return item != other.item; }

    Unknown141d012a0Record* item;
};

class Unknown141d012a0Array;

// BSTArray<BSCombinedTriShape::WorldData>::SetSize and ConstructItems.  src: f4decomp_symbols.json
bool BSTArray_SetSize(Unknown141d012a0Array* array, uint32_t size);
void BSTArray_ConstructItems(Unknown141d012a0Array* array, uint32_t index, uint32_t count, const Unknown141d012a0Record& item);

// A BSTArray<BSCombinedTriShape::WorldData> on the heap allocator.
class Unknown141d012a0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown141d012a0Iterator begin()
    {
        Unknown141d012a0Record* first = nullptr;
        if (size) {
            first = static_cast<Unknown141d012a0Record*>(data);
        }
        return Unknown141d012a0Iterator(first);
    }
    Unknown141d012a0Iterator end()
    {
        Unknown141d012a0Record* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown141d012a0Record*>(data) + size;
        }
        return Unknown141d012a0Iterator(last);
    }

    Unknown141d012a0Record& operator[](uint32_t index) { return static_cast<Unknown141d012a0Record*>(data)[index]; }

    // Copies every record of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo(Unknown141d012a0Array& arDestArray);
};

bool Unknown141d012a0Array::BSTArray_CopyTo(Unknown141d012a0Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++].BSCombinedTriShape_WorldData_op_assign(item);
        }
        BSTArray_SetSize(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown141d012a0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown141d012a0Record))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++].BSCombinedTriShape_WorldData_op_assign(item);
            } else {
                Unknown141d012a0Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown141d012a0Record));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    BSTArray_ConstructItems(&arDestArray, added, 1, item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_141d012a0

// @f4 0x141d01490
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>   bstarray.inl:72
namespace f4m_141d014a0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator); // constructor
void BSTArrayBase_ctor(BSTArrayBase* base);               // constructor

struct Array_141d014a0
{
    Array_141d014a0* BSTArray_ctor_3(uint32_t count, uint32_t unk);
    void             BSTArray_InitialSetup(uint32_t count, uint32_t unk); // fills the array

    BSTArrayHeapAllocator allocator; // 0x00
    BSTArrayBase          base;      // 0x10
};

// Constructor: an empty array, then filled.
Array_141d014a0* Array_141d014a0::BSTArray_ctor_3(uint32_t count, uint32_t unk)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    BSTArray_InitialSetup(count, unk);
    return this;
}
}   // namespace f4m_141d014a0

// @f4 0x141d014e0
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141d014f0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d014f0

// @f4 0x141d017e0
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::~BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141d017f0 {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSCombinedTriShape_WorldDataArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141d017f0

// @f4 0x141d01840
// BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_141d01850 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BSCombinedTriShape_TextureFileNameArray_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSCombinedTriShape_TextureFileNameArray_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141d01850

// @f4 0x141d01950
// BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_141d01960 {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void BSCombinedTriShape_TextureFileNameArray_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_op_assign(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSCombinedTriShape_TextureFileNameArray_dtor(previous);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace f4m_141d01960

// @f4 0x141d019d0
// BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141d019e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSCombinedTriShape_TextureFileNameArray_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void** BSTSmartPointer_op_assign_2(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BSCombinedTriShape_TextureFileNameArray_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_141d019e0

// @f4 0x141d01a40
// NiPointer<BSTextureArray::StaticTexture>::operator=   nismartpointer.h:143
namespace f4m_141d01a50 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_141d01a50

// @f4 0x141d01a80
// NiPointer<BSTextureArray::StaticTexture>::operator=   nismartpointer.h:155
namespace f4m_141d01a90 {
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
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141d01a90

// @f4 0x141d01d30
// BSTArrayConstIterator<BSCombinedTriShape::WorldData>::operator!=   bstarray.inl:1595
namespace f4m_141d01d40 {
class NiObject {
public:
    bool BSTArrayConstIterator_op_differs(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTArrayConstIterator_op_differs(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_141d01d40

// @f4 0x141d01d50
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::operator[]   bstarray.inl:462
namespace f4m_141d01d60 {
uint64_t BSTArray_op_at(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    return ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 0xf0) + value1);
}
}   // namespace f4m_141d01d60

// @f4 0x141d01d60
// BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray,BSTSmartPointerIntrusiveRefCount>::operator->   bstsmartpointer.h:255
namespace f4m_141d01d70 {
struct Object_141d01d70
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTSmartPointer_op_arrow(const Object_141d01d70* object)
{
    return object->value;
}
}   // namespace f4m_141d01d70

// @f4 0x141d01d70
// BSTArrayConstIterator<BSCombinedTriShape::WorldData>::operator*   bstarray.inl:1602
namespace f4m_141d01d80 {
__int64 BSTArrayConstIterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d01d80

// @f4 0x141d01d80
// BSTArrayIterator<BSCombinedTriShape::WorldData>::operator*   bstarray.inl:1707
namespace f4m_141d01d90 {
__int64 BSTArrayIterator_op_times(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141d01d90

// @f4 0x141d01d90
// BSTArrayConstIterator<BSCombinedTriShape::WorldData>::operator++   bstarray.inl:1627
namespace f4m_141d01da0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};



Object* BSTArrayConstIterator_op_increment(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0xf0;
	return apThis;
}
}   // namespace f4m_141d01da0

// @f4 0x141d01da0
// BSTArrayIterator<BSCombinedTriShape::WorldData>::operator++   bstarray.inl:1729
namespace f4m_141d01db0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};



Object* BSTArrayIterator_op_increment(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0xf0;
	return apThis;
}
}   // namespace f4m_141d01db0

// @f4 0x141d01ef0
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141d01f00 {
uint64_t BSTArray_ConstructItems(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_Add_2(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0xf0));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace f4m_141d01f00

// @f4 0x141d01fa0
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d01fb0 {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSCombinedTriShape_WorldDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 240  /* sizeof(BSCombinedTriShape::WorldData) */);
}
}   // namespace f4m_141d01fb0

// @f4 0x141d02080
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d02090 {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSCombinedTriShape_WorldDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d02090

// @f4 0x141d02250
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141d02260 {
// BSTArray_InitialReserve_2: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 240-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141d02260 {
    void BSTArray_InitialReserve_2(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_141d02260::BSTArray_InitialReserve_2(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 240);
}
}   // namespace f4m_141d02260

// @f4 0x141d02290
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_141d022a0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of physics records.  src: reasoned name
class PhysicsRecordArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

void BSTArray_ConstructDefaultItems(PhysicsRecordArray* array, uint32_t first, uint32_t last);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t count, uint32_t itemSize);

bool BSTArray_InitialSetup(PhysicsRecordArray* array, uint32_t capacity, uint32_t size)
{
    uint32_t reserveSize = size;
    if (capacity > size)
        reserveSize = capacity;

    array->base.size = 0;
    HeapAllocatorFunctor allocator(array);
    bool allocated = BSTArrayBase_InitialReserve(&array->base, allocator, reserveSize, 240);
    if (allocated && size)
    {
        BSTArray_ConstructDefaultItems(array, 0, size);
        array->base.size = size;
    }
    return allocated;
}
}   // namespace f4m_141d022a0

// @f4 0x141d02330
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_141d02340 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141d02340

// @f4 0x141d02340
// BSTSmartPointerIntrusiveRefCount<BSCombinedTriShape::TextureFileNameArray>::Release   bstsmartpointer.h:428
namespace f4m_141d02350 {
class MemoryManager;

struct ReferencedResourceStorag141d02350 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSCombinedTriShape_TextureFileNameArray_dtor(ReferencedResourceStorag141d02350* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_141d02350(ReferencedResourceStorag141d02350* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BSCombinedTriShape_TextureFileNameArray_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_141d02350

// @f4 0x141d023b0
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141d023c0 {
struct BSCombinedTriShape_WorldData;  // BSCombinedTriShape::WorldData
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>
struct BSCombinedTriShape_WorldDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSCombinedTriShape_WorldDataArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 240  /* sizeof(BSCombinedTriShape::WorldData) */);
}
}   // namespace f4m_141d023c0

// @f4 0x141d02490
// BSTArray<BSCombinedTriShape::WorldData,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141d024a0 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

class BSCombinedTriShape
{
public:
    // An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
    struct WorldData
    {
        uint64_t unk00;
        uint64_t unk08;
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
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x141d024a0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_141d024a0
