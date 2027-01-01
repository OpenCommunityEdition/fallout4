#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <DirectXMath.h>
#include <float.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <stddef.h>
#include <cstdint>
#include "BSSpinLock.h"
#include <atomic>
#include <utility>
#include <xlocale>

// @f4 0x1424b9ad0
// BSTArray<NiPointer<BSNavmeshObstacleUndoData>,BSTArrayHeapAllocator>::Add<BSNavmeshObstacleUndoData *>   bstarray.inl:629
namespace f4m_1424b9ae0 {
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
}   // namespace f4m_1424b9ae0

// @f4 0x1424b9bf0
// AddUnique<BSNavmeshClosedDoorInfo,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1424b9c00 {
void BSTArray_Add_4(void*, void*);
uint32_t Find_f();

void AddUnique_2(void* object, void* object2)
{
    if (Find_f() == -1) {
        BSTArray_Add_4(object, object2);
    }
}
}   // namespace f4m_1424b9c00

// @f4 0x1424bc9d0
// BSPathingStreamRead::Read<BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator> >   bspathingstream.h:122
namespace f4m_1424bc9e0 {
extern "C" void BSTArray_SetSize(void* self, uint32_t count);
extern "C" void BSNavmeshTriangleDoorPortal_Read(void* item, void* src);

struct Cls_1424bc9e0 {
    void** vtable;
};

struct Arr_1424bc9e0 {
    void* data;
    uint32_t size;
};

extern "C" bool BSPathingStreamRead_Read(Cls_1424bc9e0* self, Arr_1424bc9e0* arr)
{
    uint32_t count;
    void (*fn)(Cls_1424bc9e0*, uint32_t*) = reinterpret_cast<void (*)(Cls_1424bc9e0*, uint32_t*)>(self->vtable[4]);
    fn(self, &count);
    BSTArray_SetSize(arr, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arr->data) + (static_cast<uint64_t>(i) << 4);
            BSNavmeshTriangleDoorPortal_Read(item, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_1424bc9e0

// @f4 0x1424bca50
// BSPathingStreamRead::Read<BSTArray<BSNavmeshCoverEdge,BSTArrayHeapAllocator> >   bspathingstream.h:122
namespace f4m_1424bca60 {
extern "C" void BSTArray_SetSize_2(void* self, uint32_t count);
extern "C" void BSNavmeshCoverEdge_Read(void* item, void* arg);

struct Cls_1424bca60 {
    void** vtable;
};

extern "C" bool BSPathingStreamRead_Read_2(Cls_1424bca60* self, void* list)
{
    uint32_t count;
    void** vtable = self->vtable;
    typedef void (*GetCountFn)(Cls_1424bca60*, uint32_t*);
    reinterpret_cast<GetCountFn>(vtable[4])(self, &count);
    BSTArray_SetSize_2(list, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = *reinterpret_cast<void***>(list);
            BSNavmeshCoverEdge_Read(data + i, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_1424bca60

// @f4 0x1424bcf50
// BSPathingStreamWrite::Write<BSTArray<BSNavmeshEdgeExtraInfo,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_1424bcf60 {
extern "C" void BSNavmeshEdgeExtraInfo_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshEdgeExtraInfo_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 12;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424bcf60

// @f4 0x1424bcfb0
// BSPathingStreamWrite::Write<BSTArray<BSNavmeshTriangle,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_1424bcfc0 {
extern "C" void BSNavmeshTriangle_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write_2(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshTriangle_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 24;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424bcfc0

// @f4 0x1424bd010
// BSPathingStreamWrite::Write<BSTArray<BSNavmeshTriangleDoorPortal,BSTArrayHeapAllocator> >   bspathingstream.h:215
namespace f4m_1424bd020 {
extern "C" void BSNavmeshTriangleDoorPortal_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write_3(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshTriangleDoorPortal_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 16;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424bd020
