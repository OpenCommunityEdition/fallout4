#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include "hknpSolverInfo.h"
#include <new>

// @f4 0x141a73a30
// hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator>::~hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141a73a40 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141a73a40

// @f4 0x141a73aa0
// hkRefPtr<hknpCharacterRigidBodyListener>::~hkRefPtr<hknpCharacterRigidBodyListener>   hkrefptr.inl:61
namespace f4m_141a73ab0 {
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
void hkRefPtr_dtor(SharedObject** slot)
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
}   // namespace f4m_141a73ab0

// @f4 0x141a73d10
// hknpCharacterRigidBody::operator delete   hknpcharacterrigidbody.h:90
namespace f4m_141a73d20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: Havok SDK naming (reasoned from the slot this code calls)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};

// The slot of the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The per-thread set of allocators.
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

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
    hkMemoryAllocator* heap;
};

// The header of a reference-counted Havok object: the vtable, then the size it was allocated with.
struct hkReferencedHeader {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

// Frees an object's memory: with the size recorded in its header, or with `size` when none was recorded.
void hknpCharacterRigidBody_op_delete(hkReferencedHeader* object, size_t size)
{
    hkMemoryRouter::getInstance().heap->blockFree(
        object, static_cast<int>((object->memSize == 0xFFFF) ? size : object->memSize));
}
}   // namespace f4m_141a73d20

// @f4 0x141a73d70
// hkRefPtr<hknpCharacterRigidBodyListener>::operator=   hkrefptr.inl:109
namespace f4m_141a73d80 {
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

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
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
    *slot = object;
}
}   // namespace f4m_141a73d80

// @f4 0x141a74010
// hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141a74020 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a74020

// @f4 0x141a74070
// hkArrayBase<hkSurfaceConstraintInfo>::_expandOne   hkarray.inl:361
namespace f4m_141a74080 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141a74080

// @f4 0x141a740c0
// hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::_pushBack   hkarray.inl:274
namespace f4m_141a740d0 {
// Havok's memory allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void hkArrayUtil_reserveMore(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// A 64-byte item of four SIMD vectors (a 4x4 matrix or transform).
struct Matrix4_141a740d0 {
    __m128 m_col0;
    __m128 m_col1;
    __m128 m_col2;
    __m128 m_col3;
};

// Havok's dynamic array base with the allocator passed in.
struct Matrix4Array_141a740d0 {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArrayBase_pushBack(hkMemoryAllocator& a_allocator, const Matrix4_141a740d0& a_item);

    Matrix4_141a740d0* m_data;  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// Appends a copy of a_item, growing the storage through the allocator first when the array is full.
void Matrix4Array_141a740d0::hkArrayBase_pushBack(hkMemoryAllocator& a_allocator, const Matrix4_141a740d0& a_item)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(&a_allocator, this, sizeof(Matrix4_141a740d0));
    new (m_data + m_size) Matrix4_141a740d0(a_item);
    m_size++;
}
}   // namespace f4m_141a740d0

// @f4 0x141a74130
// hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::_reserve   hkarray.inl:76
namespace f4m_141a74140 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a74140

// @f4 0x141a741c0
// hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::clear   hkarray.inl:90
namespace f4m_141a741d0 {
// hkArrayBase_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a741d0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear();
};

void Object_141a741d0::hkArrayBase_clear()
{
    value = 0;
}
}   // namespace f4m_141a741d0

// @f4 0x141a741d0
// hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141a741e0 {
// src: reasoned name unknown; kept as the placeholder.

// Allocator interface whose fifth virtual releases a block of a given byte size.
struct Allocator141a741e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

// Array of 64-byte elements; the top bit of the capacity marks storage it does not own.
struct Array141a741e0 {
    void* data;
    uint32_t size;
    uint32_t capacity;

    void FreeBuffer() {
        if (!(capacity & 0x80000000)) {
            reinterpret_cast<Allocator141a741e0*>(hkContainerHeapAllocator_s_alloc)->Deallocate(data, (capacity & 0x3fffffff) * 64);
        }
        data = 0;
        capacity = 0x80000000;
    }

    void hkArray_clearAndDeallocate();
};

// Empties the array and releases its buffer when it owns one.
void Array141a741e0::hkArray_clearAndDeallocate()
{
    size = 0;
    FreeBuffer();
}
}   // namespace f4m_141a741e0

// @f4 0x141a74230
// hkArray<hkSurfaceConstraintInfo,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141a74240 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t d[8]; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_141a74240

// @f4 0x141a744e0
// hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141a744f0 {
struct Matrix
{
    __m128 columns[4];
};

struct MatrixArray
{
    Matrix* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

struct HeapAllocator;
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(HeapAllocator* allocator, MatrixArray* array, uint32_t elementSize);

void hkArray_pushBack(MatrixArray* array, const Matrix& value)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(Matrix));
    }
    new (array->entries + array->count) Matrix(value);
    ++array->count;
}
}   // namespace f4m_141a744f0

// @f4 0x141a74550
// hkArray<hknpCharacterRigidBody::ContactPointInfo,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141a74560 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a74560
