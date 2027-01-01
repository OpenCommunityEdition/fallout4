#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"

// @f4 0x141f64b50
// hkArray<hkbBlenderGenerator *,hkContainerHeapAllocator>::~hkArray<hkbBlenderGenerator *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f64b60 {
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
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141f64b60

// @f4 0x141f64eb0
// hkArrayBase<hkbBlenderGenerator *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f64ec0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141f64ec0

// @f4 0x141f64f20
// hkArray<hkbBlenderGenerator *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f64f30 {
// Forward declarations // src: PDB 1.10.155
struct hkbBlenderGenerator; // src: PDB 1.10.155

// Havok array layout // src: PDB 1.10.155
struct hkArray_hkbBlenderGenerator {
    hkbBlenderGenerator* m_data;              // offset 0x0 // src: PDB 1.10.155
    uint32_t m_size;                          // offset 0x8 // src: PDB 1.10.155
    int m_capacityAndFlags;                   // offset 0xC // src: PDB 1.10.155
};

// hkContainerHeapAllocator singleton data // src: reasoned
extern __int64 hkContainerHeapAllocator_s_alloc[];

// hkArray<hkbBlenderGenerator*,hkContainerHeapAllocator>::clearAndDeallocate // src: PDB 1.10.155
void hkArray_clearAndDeallocate(hkArray_hkbBlenderGenerator* thisPtr)
{
    int capacityAndFlags = thisPtr->m_capacityAndFlags;
    thisPtr->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        void* vtable = (void*)hkContainerHeapAllocator_s_alloc[0];
        void* data = thisPtr->m_data;
        ((void(__fastcall*)(__int64*, void*, uint32_t))((void**)vtable)[4])((__int64*)hkContainerHeapAllocator_s_alloc, data, (capacityAndFlags & 0x3FFFFFFF) * 8);
        thisPtr->m_data = nullptr;
        thisPtr->m_capacityAndFlags = 0x80000000;
    }
    else
    {
        thisPtr->m_data = nullptr;
        thisPtr->m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace f4m_141f64f30
