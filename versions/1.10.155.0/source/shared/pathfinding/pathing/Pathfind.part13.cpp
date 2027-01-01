#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <atomic>
#include <float.h>
#include <new>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <string.h>
#include <stddef.h>
#include "BSPathingLocation.h"
#include <windows.h>
#include <cstdint>

// @f4 0x1407722d0
// BSScrapArray<BSFastNavmeshTriLocation>::BSScrapArray<BSFastNavmeshTriLocation>   bsscraparray.inl:48
namespace f4m_1407722e0 {
void BSTArray_ctor_3(void* apThis);

void* BSScrapArray_ctor_5(void* apThis)
{
	BSTArray_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_1407722e0

// @f4 0x1407723b0
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointe   bstarray.inl:56
namespace f4m_1407723c0 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_1407723c0

// @f4 0x1407724d0
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_1407724e0 {
extern "C" {
    extern void* DAT_142c49db8[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _1407724e0_Functor {
    void* vtbl;
    void* target;
};

struct _1407724e0_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _1407724e0_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_1407724e0_Arr* __fastcall _1407724e0_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    _1407724e0_Functor fn;
    fn.vtbl = DAT_142c49db8;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (a > b) ? a : b, 32)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace f4m_1407724e0

// @f4 0x140772580
// BSTDefaultScatterTable<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >::BSTDefaultScatterTable<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCo   bstscattertable.h:1679
namespace f4m_140772590 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140772590

// @f4 0x1407725f0
// BSTScatterTable<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatt   bstscattertable.h:1593
namespace f4m_140772600 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140772600

// @f4 0x140772610
// BSTScatterTableBase<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellInfo   bstscattertable.h:1012
namespace f4m_140772620 {
extern char DAT_143744554;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_143744554;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_140772620

// @f4 0x140772e10
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::~BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140772e20 {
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

    void BSTArray_dtor_4();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_4()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140772e20

// @f4 0x140774810
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140774820 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140774820

// @f4 0x140774960
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140774970 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_4(bool enable);
};

void NiCamera::BSTArray_Clear_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140774970

// @f4 0x140774f80
// BSTArray<BSTTuple<unsigned __int64,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount> >,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140774f90 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_140774f90

// @f4 0x140775000
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140775010 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_4(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_4(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace f4m_140775010

// @f4 0x140775100
// BSTArray<BSFastNavmeshTriLocation,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_140775110 {
extern const void* const DAT_142c49db8[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor20ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x20) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_140775110

// @f4 0x140775410
// BSTScatterTableKernel<BSTScatterTableTraits<PathingCellInfo,BSTSmartPointer<PathingCell,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<PathingCellIn   bstscattertable.h:148
namespace f4m_140775420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140775420
