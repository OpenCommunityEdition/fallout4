#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1401ded40
// ArrayPartitionRecursive<TESObjectCELL *,int (__cdecl*)(TESObjectCELL *,TESObjectCELL *),BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_1401ded50 {
class TESObjectCELL;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESObjectCELL* ItemPtr;
typedef int (*ItemOrder)(TESObjectCELL*, TESObjectCELL*);

// src: PC_PDB_2019 0x1401ded50
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_1401ded50

// @f4 0x1401dee30
// ArrayQuickSortRecursive<TESObjectCELL *,int (__cdecl*)(TESObjectCELL *,TESObjectCELL *),BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_1401dee40 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1401dee40

// @f4 0x1401df070
// GridCellArray::ForEachAttachedCell<`anonymous namespace'::AccumulateSceneFunctor>   gridcell.h:118
namespace f4m_1401df080 {
// GridCellArray_ForEachAttachedCell: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to AccumulateSceneFunctor_op_call
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

class Visitor;

Occupant** GridCellArray_Get(Grid* grid, uint32_t column, uint32_t row);
uint32_t AccumulateSceneFunctor_op_call(Visitor* visitor, Occupant* occupant);

uint32_t GridCellArray_ForEachAttachedCell(Grid* grid, Visitor* visitor, Occupant* start)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->dimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension && result == 1; ++row)
        {
            Occupant* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                result = AccumulateSceneFunctor_op_call(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401df080

// @f4 0x1401df120
// GridCellArray::ForEachAttachedCell<BuildOverlayFunctor>   gridcell.h:118
namespace f4m_1401df130 {
// GridCellArray_ForEachAttachedCell_2: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to BuildOverlayFunctor_op_call
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

class Visitor;

Occupant** GridCellArray_Get(Grid* grid, uint32_t column, uint32_t row);
uint32_t BuildOverlayFunctor_op_call(Visitor* visitor, Occupant* occupant);

uint32_t GridCellArray_ForEachAttachedCell_2(Grid* grid, Visitor* visitor, Occupant* start)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->dimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension && result == 1; ++row)
        {
            Occupant* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                result = BuildOverlayFunctor_op_call(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401df130

// @f4 0x1401df1d0
// TES::ForEachLoadedCell<`anonymous namespace'::AccumulateSceneFunctor>   tes.h:522
namespace f4m_1401df1e0 {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult_140cf5760 { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda_140cf5760
{
    char data[8];
};

class TESObjectCELL_140cf5760
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class GridCellArray_140cf5760;
BSContainer::ForEachResult_140cf5760 GridCellArray_ForEachAttachedCell(GridCellArray_140cf5760* apGrid, const LoadedCellLambda_140cf5760& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_140cf5760 AccumulateSceneFunctor_op_call(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apCell);   // lambda operator()

class TES_140cf5760
{
public:
    BSContainer::ForEachResult_140cf5760 TES_ForEachLoadedCell(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const;

    char pad00[0x18];
    GridCellArray_140cf5760* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_140cf5760* pInteriorCell;
};

extern TES_140cf5760* tes_f;
TESObjectCELL_140cf5760* TES_GetSkyCell(const TES_140cf5760* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult_140cf5760 TES_140cf5760::TES_ForEachLoadedCell(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const
{
    BSContainer::ForEachResult_140cf5760 result;
    TESObjectCELL_140cf5760* cell = tes_f->pInteriorCell;
    if (cell)
        result = AccumulateSceneFunctor_op_call(arFunc, cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell(this);
            if (cell && cell->IsAttached())
                result = AccumulateSceneFunctor_op_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_1401df1e0

// @f4 0x1401df260
// TES::ForEachLoadedCell<BuildOverlayFunctor>   tes.h:522
namespace f4m_1401df270 {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult_140cf5760 { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda_140cf5760
{
    char data[8];
};

class TESObjectCELL_140cf5760
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class GridCellArray_140cf5760;
BSContainer::ForEachResult_140cf5760 GridCellArray_ForEachAttachedCell_2(GridCellArray_140cf5760* apGrid, const LoadedCellLambda_140cf5760& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_140cf5760 BuildOverlayFunctor_op_call(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apCell);   // lambda operator()

class TES_140cf5760
{
public:
    BSContainer::ForEachResult_140cf5760 TES_ForEachLoadedCell_2(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const;

    char pad00[0x18];
    GridCellArray_140cf5760* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_140cf5760* pInteriorCell;
};

extern TES_140cf5760* tes_f;
TESObjectCELL_140cf5760* TES_GetSkyCell(const TES_140cf5760* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult_140cf5760 TES_140cf5760::TES_ForEachLoadedCell_2(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const
{
    BSContainer::ForEachResult_140cf5760 result;
    TESObjectCELL_140cf5760* cell = tes_f->pInteriorCell;
    if (cell)
        result = BuildOverlayFunctor_op_call(arFunc, cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell_2(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell(this);
            if (cell && cell->IsAttached())
                result = BuildOverlayFunctor_op_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_1401df270

// @f4 0x1401df2f0
// QuickSort<TESObjectCELL *,int (__cdecl*)(TESObjectCELL *,TESObjectCELL *),BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_1401df300 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1401df300

// @f4 0x1401df370
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1401df380 {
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
PointerEntryArray* BSTArray_ctor(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1401df380

// @f4 0x1401df3d0
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1401df3e0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1401df3e0

// @f4 0x1401df5d0
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1401df5e0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_1401df5e0

// @f4 0x1401df7e0
// BSTSmartPointer<LocalMapCamera::DefaultState,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1401df7f0 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x8];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* BSTSmartPointer_op_assign(RefPointerSlot* self, RefObject* source)
{
    RefObject* previous = self->pointer;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->pointer = source;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace f4m_1401df7f0

// @f4 0x1401df820
// BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1401df830 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x8];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* BSTSmartPointer_op_assign_2(RefPointerSlot* self, RefObject* source)
{
    RefObject* previous = self->pointer;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->pointer = source;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace f4m_1401df830

// @f4 0x1401df860
// NiPointer<BSShaderAccumulator>::operator=   nismartpointer.h:155
namespace f4m_1401df870 {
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
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_1401df870

// @f4 0x1401df8a0
// NiPointer<NiCamera>::operator=   nismartpointer.h:155
namespace f4m_1401df8b0 {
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
}   // namespace f4m_1401df8b0

// @f4 0x1401df8f0
// NiPointer<BSShaderAccumulator>::operator BSShaderAccumulator *   nismartpointer.h:125
namespace f4m_1401df900 {
void *NiPointer_op_convert(void **self)
{
    return *self;
}
}   // namespace f4m_1401df900

// @f4 0x1401df900
// BSTSmartPointer<LocalMapCamera::DefaultState,BSTSmartPointerIntrusiveRefCount>::operator->   bstsmartpointer.h:255
namespace f4m_1401df910 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401df910 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_op_arrow(Owner_1401df910* p) { return p->value; }
}   // namespace f4m_1401df910

// @f4 0x1401df920
// NiPointer<BSShaderAccumulator>::operator->   nismartpointer.h:137
namespace f4m_1401df930 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401df930 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_op_arrow(Owner_1401df930* p) { return p->value; }
}   // namespace f4m_1401df930

// @f4 0x1401e00a0
// BSInputEventUser::`scalar deleting destructor'
namespace f4m_1401e00b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5fba8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSInputEventUser_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5fba8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401e00b0

// @f4 0x1401e00f0
// LocalMapCamera::DefaultState::`scalar deleting destructor'
namespace f4m_1401e0100 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5fba8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* LocalMapCamera_DefaultState_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5fba8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401e0100

// @f4 0x1401e01e0
// TESCameraState::`scalar deleting destructor'
namespace f4m_1401e01f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5fba8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESCameraState_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5fba8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401e01f0

// @f4 0x1401e0270
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1401e0280 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1401e0280

// @f4 0x1401e02d0
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401e02e0 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectCELLPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL*));
}
}   // namespace f4m_1401e02e0

// @f4 0x1401e0310
// BSGraphics::Renderer::AlphaBlendStateSetWriteMode   bsgraphicsrenderer.inl:352
namespace f4m_1401e0320 {
// The thread-local object at .tls offset 0xb20.  src: reasoned name
extern "C" __declspec(thread) void* BSGraphics_pCurContext;

// The process-wide fallback object.  src: reasoned name
extern "C" void* BSGraphics_pDefaultContext;

// The settings sub-object.  src: reasoned name
struct Obj
{
    unsigned int m_uFlags;   // 0x00
    char pad004[0xcc];
    int m_iMode;             // 0xd0
};

// The settings of the current object.  src: reasoned name
__forceinline Obj* GetSettings()
{
    char* base = (char*)BSGraphics_pCurContext;
    if (base)
        return (Obj*)(base + 0x1b70);
    return (Obj*)((char*)BSGraphics_pDefaultContext + 0x1b70);
}

// Sets the mode on the current object, marking it dirty.
// src: reasoned name
void BSGraphics_Renderer_AlphaBlendStateSetWriteMode(void* self, int a2)
{
    Obj* s = GetSettings();
    if (s->m_iMode != a2)
    {
        s->m_uFlags |= 0x10;
        s->m_iMode = a2;
    }
}
}   // namespace f4m_1401e0320

// @f4 0x1401e0360
// TESCameraState::Begin   tescamerastate.h:36
namespace f4m_1401e0370 {
// Does nothing (an empty override or callback).
void TESCameraState_Begin()
{
}
}   // namespace f4m_1401e0370

// @f4 0x1401e0370
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1401e0380 {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace f4m_1401e0380

// @f4 0x1401e05c0
// BSGraphics::Renderer::DepthStencilStateSetDepthMode   bsgraphicsrenderer.inl:374
namespace f4m_1401e05d0 {
struct Renderer;

struct RenderState
{
    uint32_t dirtyFlags;

    uint32_t& CachedMode()
    {
        const size_t modeOffset = 0xa8;
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + modeOffset);
    }
};

struct RenderContext
{
    RenderState& State()
    {
        const size_t stateOffset = 0x1b70;
        return *reinterpret_cast<RenderState*>(reinterpret_cast<char*>(this) + stateOffset);
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

void BSGraphics_Renderer_DepthStencilStateSetDepthMode(Renderer*, uint32_t mode)
{
    RenderContext* context = BSGraphics_pCurContext;
    RenderState& state = context ? context->State() : BSGraphics_pDefaultContext->State();
    if (state.CachedMode() != mode)
    {
        const uint32_t modeChanged = 4;
        state.dirtyFlags |= modeChanged;
        state.CachedMode() = mode;
    }
}
}   // namespace f4m_1401e05d0

// @f4 0x1401e0610
// BSDistantObjectInstanceRenderer::Enable   bsdistantobjectinstancerenderer.h:43
namespace f4m_1401e0620 {
struct ByteHolder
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
    uint8_t unk70;
};

void BSDistantObjectInstanceRenderer_Enable(ByteHolder *self, uint8_t value)
{
    self->unk70 = value;
}
}   // namespace f4m_1401e0620

// @f4 0x1401e0620
// TESCameraState::End   tescamerastate.h:37
namespace f4m_1401e0630 {
class TESCameraState;

// src: RTTI and CommonLibF4, TESCameraState::End, slot 0x0A.
extern "C" void TESCameraState_End(TESCameraState*)
{
}
}   // namespace f4m_1401e0630

// @f4 0x1401e0630
// NiTArray<ImageSpaceEffect *,NiTMallocInterface<ImageSpaceEffect *> >::GetAt   nitarray.inl:144
namespace f4m_1401e0640 {
void** NiTArray_GetAt(void** apThis, unsigned int auiIndex)
{
	return reinterpret_cast<void**>(apThis[1]) + auiIndex;
}
}   // namespace f4m_1401e0640

// @f4 0x1401e0640
// ShadowSceneNode::GetDisableLightUpdate   shadowscenenode.h:389
namespace f4m_1401e0650 {
// Stand-in for the object this getter reads. Only the byte at 0x225 is known;
// the preceding region is modelled with named fields at their offsets.
struct Unk1401e0650 {
    uintptr_t unk000;
    uintptr_t unk008;
    uintptr_t unk010;
    uintptr_t unk018;
    uintptr_t unk020;
    uintptr_t unk028;
    uintptr_t unk030;
    uintptr_t unk038;
    uintptr_t unk040;
    uintptr_t unk048;
    uintptr_t unk050;
    uintptr_t unk058;
    uintptr_t unk060;
    uintptr_t unk068;
    uintptr_t unk070;
    uintptr_t unk078;
    uintptr_t unk080;
    uintptr_t unk088;
    uintptr_t unk090;
    uintptr_t unk098;
    uintptr_t unk0a0;
    uintptr_t unk0a8;
    uintptr_t unk0b0;
    uintptr_t unk0b8;
    uintptr_t unk0c0;
    uintptr_t unk0c8;
    uintptr_t unk0d0;
    uintptr_t unk0d8;
    uintptr_t unk0e0;
    uintptr_t unk0e8;
    uintptr_t unk0f0;
    uintptr_t unk0f8;
    uintptr_t unk100;
    uintptr_t unk108;
    uintptr_t unk110;
    uintptr_t unk118;
    uintptr_t unk120;
    uintptr_t unk128;
    uintptr_t unk130;
    uintptr_t unk138;
    uintptr_t unk140;
    uintptr_t unk148;
    uintptr_t unk150;
    uintptr_t unk158;
    uintptr_t unk160;
    uintptr_t unk168;
    uintptr_t unk170;
    uintptr_t unk178;
    uintptr_t unk180;
    uintptr_t unk188;
    uintptr_t unk190;
    uintptr_t unk198;
    uintptr_t unk1a0;
    uintptr_t unk1a8;
    uintptr_t unk1b0;
    uintptr_t unk1b8;
    uintptr_t unk1c0;
    uintptr_t unk1c8;
    uintptr_t unk1d0;
    uintptr_t unk1d8;
    uintptr_t unk1e0;
    uintptr_t unk1e8;
    uintptr_t unk1f0;
    uintptr_t unk1f8;
    uintptr_t unk200;
    uintptr_t unk208;
    uintptr_t unk210;
    uintptr_t unk218;
    uint32_t unk220;
    uint8_t unk224;
    uint8_t unk225;
};

static_assert(offsetof(Unk1401e0650, unk225) == 0x225, "byte field offset");

// Returns the byte flag stored at offset 0x225 of the object.
uint8_t ShadowSceneNode_GetDisableLightUpdate(const Unk1401e0650* obj)
{
    return obj->unk225;
}
}   // namespace f4m_1401e0650

// @f4 0x1401e0660
// BSFadeNode::GetFadeEnabled   bsfadenode.h:172
namespace f4m_1401e0670 {
extern uint8_t BSFadeNode_bFadeEnabled;

uint32_t BSFadeNode_GetFadeEnabled()
{
    return BSFadeNode_bFadeEnabled;
}
}   // namespace f4m_1401e0670

// @f4 0x1401e0670
// BSTSmartPointer<LocalMapCamera::DefaultState,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_1401e0680 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401e0680 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_GetPtr(Owner_1401e0680* p) { return p->value; }
}   // namespace f4m_1401e0680

// @f4 0x1401e06b0
// TESCameraState::GetRotation   tescamerastate.h:40
namespace f4m_1401e06c0 {
struct CameraRotation {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t w;
};

extern uint32_t NiQuaternion_ZERO;
extern uint32_t DAT_145c0a03c;
extern uint32_t DAT_145c0a040;
extern uint32_t DAT_145c0a044;

void TESCameraState_GetRotation(const void*, CameraRotation* rotation)
{
    rotation->x = NiQuaternion_ZERO;
    rotation->y = DAT_145c0a03c;
    rotation->z = DAT_145c0a040;
    rotation->w = DAT_145c0a044;
}
}   // namespace f4m_1401e06c0

// @f4 0x1401e06e0
// TESCameraState::GetTranslation   tescamerastate.h:41
namespace f4m_1401e06f0 {
// A camera state's translation: the zero point.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern NiPoint3 NiPoint3_ZERO;           // the zero point

// src: RTTI (TESCameraState); the target is its GetTranslation (src: CommonLibF4 TESCamera.h, slot 0D).
class TESCameraState
{
public:
    void TESCameraState_GetTranslation(NiPoint3& translation) const;
};

void TESCameraState::TESCameraState_GetTranslation(NiPoint3& translation) const
{
    translation.x = NiPoint3_ZERO.x;
    translation.y = NiPoint3_ZERO.y;
    translation.z = NiPoint3_ZERO.z;
}
}   // namespace f4m_1401e06f0

// @f4 0x1401e0710
// BSInputEventUser::HandleEvent   bsinputevent.h:403
namespace f4m_1401e0720 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 8 of BSInputEventUser
void BSInputEventUser::OnButtonEvent(const ButtonEvent*)
{
}
}   // namespace f4m_1401e0720

// @f4 0x1401e0720
// BSInputEventUser::HandleEvent   bsinputevent.h:404
namespace f4m_1401e0730 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 07: character (text input) events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 7 of BSInputEventUser
void BSInputEventUser::OnCharacterEvent(const CharacterEvent*)
{
}
}   // namespace f4m_1401e0730

// @f4 0x1401e0730
// BSInputEventUser::HandleEvent   bsinputevent.h:406
namespace f4m_1401e0740 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 05: cursor move events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 5 of BSInputEventUser
void BSInputEventUser::OnCursorMoveEvent(const CursorMoveEvent*)
{
}
}   // namespace f4m_1401e0740

// @f4 0x1401e0740
// BSInputEventUser::HandleEvent   bsinputevent.h:408
namespace f4m_1401e0750 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.

// Vtable slot 03: device connect events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 3 of BSInputEventUser
void BSInputEventUser::OnDeviceConnectEvent(const DeviceConnectEvent*)
{
}
}   // namespace f4m_1401e0750

// @f4 0x1401e0750
// BSInputEventUser::HandleEvent   bsinputevent.h:409
namespace f4m_1401e0760 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 08: button events are ignored unless a subclass overrides this.

// Vtable slot 02: Kinect events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 2 of BSInputEventUser
void BSInputEventUser::OnKinectEvent(const KinectEvent*)
{
}
}   // namespace f4m_1401e0760

// @f4 0x1401e0760
// BSInputEventUser::HandleEvent   bsinputevent.h:405
namespace f4m_1401e0770 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 06: mouse move events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 6 of BSInputEventUser
void BSInputEventUser::OnMouseMoveEvent(const MouseMoveEvent*)
{
}
}   // namespace f4m_1401e0770

// @f4 0x1401e0770
// BSInputEventUser::HandleEvent   bsinputevent.h:407
namespace f4m_1401e0780 {
class InputEvent;
class KinectEvent;
class DeviceConnectEvent;
class ThumbstickEvent;
class CursorMoveEvent;
class MouseMoveEvent;
class CharacterEvent;
class ButtonEvent;

// Base for objects that receive input events; every handler defaults to doing nothing.
// src: RTTI (.?AVBSInputEventUser@@, vtable 0x142c5fba8); slot names from CommonLibF4 (modding community)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                                        // 00
    virtual bool ShouldHandleEvent(const InputEvent* event);            // 01
    virtual void OnKinectEvent(const KinectEvent* event);               // 02
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event); // 03
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);       // 04
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);       // 05
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);         // 06
    virtual void OnCharacterEvent(const CharacterEvent* event);         // 07
    virtual void OnButtonEvent(const ButtonEvent* event);               // 08

    bool inputEventHandlingEnabled;  // 08
};

// Vtable slot 04: thumbstick events are ignored unless a subclass overrides this.
// src: RTTI vtable slot 4 of BSInputEventUser
void BSInputEventUser::OnThumbstickEvent(const ThumbstickEvent*)
{
}
}   // namespace f4m_1401e0780

// @f4 0x1401e0780
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401e0790 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1401e0790 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_1401e0790::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 8);
}
}   // namespace f4m_1401e0790

// @f4 0x1401e07c0
// NiColor::Linearize   nicolor.inl:150
namespace f4m_1401e07d0 {
float powf_f(float, float);

extern float DAT_142c5fdb4;

uint64_t NiColor_Linearize(uint64_t arg1, uint64_t arg2)
{
    const float value1 = DAT_142c5fdb4;
    const float value2 = *reinterpret_cast<const float*>(arg1);
    const float callResult1 = powf_f(value2, value1);
    const float value4 = DAT_142c5fdb4;
    *reinterpret_cast<float*>(arg2) = callResult1;
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float callResult2 = powf_f(value6, value4);
    const float value8 = DAT_142c5fdb4;
    *reinterpret_cast<float*>(arg2 + 0x4) = callResult2;
    const float value10 = *reinterpret_cast<const float*>(arg1 + 0x8);
    const float callResult3 = powf_f(value10, value8);
    *reinterpret_cast<float*>(arg2 + 0x8) = callResult3;
    return arg2;
}
}   // namespace f4m_1401e07d0

// @f4 0x1401e0830
// TESCameraState::LoadGame   tescamerastate.h:44
namespace f4m_1401e0840 {
// Does nothing (an empty override or callback).
void TESCameraState_LoadGame()
{
}
}   // namespace f4m_1401e0840

// @f4 0x1401e0840
// NiMatrix3::MultiplyTranspose   nimatrix3.inl:419
namespace f4m_1401e0850 {
// src: PC_PDB_2019 0x1401e0850 (NiMatrix3)
class NiMatrix3
{
public:
    float m_pEntry[12];

    void NiMatrix3_MultiplyTranspose(const NiPoint3& arSrc, NiPoint3& arDest) const;
};

// NiMatrix3::MultiplyTranspose  // src: PC_PDB_2019 0x1401e0850
void NiMatrix3::NiMatrix3_MultiplyTranspose(const NiPoint3& arSrc, NiPoint3& arDest) const
{
    float fResX = arSrc.x * m_pEntry[0] + arSrc.y * m_pEntry[1] + arSrc.z * m_pEntry[2];
    float fResY = arSrc.x * m_pEntry[4] + arSrc.y * m_pEntry[5] + arSrc.z * m_pEntry[6];
    float fResZ = arSrc.x * m_pEntry[8] + arSrc.y * m_pEntry[9] + arSrc.z * m_pEntry[10];

    arDest.x = fResX;
    arDest.y = fResY;
    arDest.z = fResZ;
}
}   // namespace f4m_1401e0850

// @f4 0x1401e0bf0
// BSTObjectArena<TESObjectCELL *,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1401e0c00 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_1401e0c00

// @f4 0x1401e0df0
// TESCameraState::Revert   tescamerastate.h:45
namespace f4m_1401e0e00 {
// Does nothing (an empty override or callback).
void TESCameraState_Revert()
{
}
}   // namespace f4m_1401e0e00

// @f4 0x1401e0e00
// TESCameraState::SaveGame   tescamerastate.h:43
namespace f4m_1401e0e10 {
class TESCameraState;
class BGSSaveFormBuffer;

// src: RTTI and CommonLibF4, TESCameraState::SaveGame, slot 0x0E.
extern "C" void TESCameraState_SaveGame(TESCameraState*, BGSSaveFormBuffer*)
{
}
}   // namespace f4m_1401e0e10

// @f4 0x1401e0e30
// NiCullingProcess::SetCamera   nicullingprocess.h:116
namespace f4m_1401e0e40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void NiCullingProcess_SetCamera(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1401e0e40

// @f4 0x1401e0e40
// NiCullingProcess::SetCameraRelatedUpdates   nicullingprocess.h:125
namespace f4m_1401e0e50 {
struct Obj {
    char m_pad[0x11c];
    unsigned char m_value;
};

void NiCullingProcess_SetCameraRelatedUpdates(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1401e0e50

// @f4 0x1401e0e60
// BSShaderManager::SetCurrentSceneGraph   bsshadermanager.h:600
namespace f4m_1401e0e70 {
extern "C" char DAT_146721c19;

// src: reasoned - stores a byte into a global
void BSShaderManager_SetCurrentSceneGraph(char value)
{
    DAT_146721c19 = value;
}
}   // namespace f4m_1401e0e70

// @f4 0x1401e0e70
// BSGraphics::RendererShadowState::SetDirty   bsgraphicsrenderer_win32.h:842
namespace f4m_1401e0e80 {
// src: reasoned - sets the indexed bit in a 32-bit flag word.
void SetIndexedFlag(unsigned int* flags, unsigned int index)
{
    *flags |= 1u << index;
}
}   // namespace f4m_1401e0e80

// @f4 0x1401e0e90
// ImageSpaceEffect::SetDynamicResolution   imagespaceeffect.h:105
namespace f4m_1401e0ea0 {
struct Obj {
    char m_pad[0xa8];
    unsigned char m_value;
};

void ImageSpaceEffect_SetDynamicResolution(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1401e0ea0

// @f4 0x1401e0ed0
// BSShaderAccumulator::SetEyePosition   bsshaderaccumulator.h:368
namespace f4m_1401e0ee0 {
// BSShaderAccumulator_SetEyePosition: copies the given three floats (a point) into +0x570.
// src: reasoned (name unknown)
struct Point3_1401e0ee0 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct Object_1401e0ee0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    Point3_1401e0ee0 point;  // 570

    void BSShaderAccumulator_SetEyePosition(const Point3_1401e0ee0& a_point);
};

void Object_1401e0ee0::BSShaderAccumulator_SetEyePosition(const Point3_1401e0ee0& a_point)
{
    point = a_point;
}
}   // namespace f4m_1401e0ee0

// @f4 0x1401e0ef0
// BSFadeNode::SetFadeEnabled   bsfadenode.h:167
namespace f4m_1401e0f00 {
// Stores the byte argument into two global flags and clears a third global.
extern uint8_t BSFadeNode_bFadeEnabled;
extern uint8_t BSFadeNode_bDrawFadingEnabled;
extern uint32_t BSFadeNode_iFadeEnableCounter;

void BSFadeNode_SetFadeEnabled(uint8_t value)
{
    BSFadeNode_bFadeEnabled = value;
    BSFadeNode_bDrawFadingEnabled = value;
    BSFadeNode_iFadeEnableCounter = 0;
}
}   // namespace f4m_1401e0f00

// @f4 0x1401e0f50
// BSShaderAccumulator::SetRenderMode   bsshaderaccumulator.h:216
namespace f4m_1401e0f60 {
struct Obj {
    char m_pad[0x560];
    int m_value;
};

void BSShaderAccumulator_SetRenderMode(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1401e0f60

// @f4 0x1401e0f60
// NiTexture::SetRendererTexture   nitexture.h:138
namespace f4m_1401e0f70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void NiTexture_SetRendererTexture(UnkObject* self, void* value) {
    self->unk38 = value;
}
}   // namespace f4m_1401e0f70

// @f4 0x1401e0f70
// BSShaderAccumulator::SetShadowSceneNode   bsshaderaccumulator.h:198
namespace f4m_1401e0f80 {
void BSShaderAccumulator_SetShadowSceneNode(void* record, uintptr_t value)
{
    char* data = static_cast<char*>(record);
    *reinterpret_cast<uintptr_t*>(data + 0x558) = value;
}
}   // namespace f4m_1401e0f80

// @f4 0x1401e0f80
// BSShaderAccumulator::SetSilhouetteColor   bsshaderaccumulator.h:226
namespace f4m_1401e0f90 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Object
{
	char pad00[0xb4];
	unsigned int ub4;
	unsigned int ub8;
	unsigned int ubc;
	unsigned int uc0;
};



void BSShaderAccumulator_SetSilhouetteColor(Object* apThis, Arg1* apArg1)
{
	apThis->ub4 = apArg1->u0;
	apThis->ub8 = apArg1->u4;
	apThis->ubc = apArg1->u8;
	unsigned int v0 = apArg1->uc;
	apThis->uc0 = v0;
}
}   // namespace f4m_1401e0f90

// @f4 0x1401e0fb0
// BSShaderAccumulator::SetSimpleWaterMode   bsshaderaccumulator.h:229
namespace f4m_1401e0fc0 {
extern "C" char BSShaderAccumulator_bSimpleWaterMode;

// src: reasoned - stores a byte into a global
void BSShaderAccumulator_SetSimpleWaterMode(char value)
{
    BSShaderAccumulator_bSimpleWaterMode = value;
}
}   // namespace f4m_1401e0fc0

// @f4 0x1401e0fc0
// BSGraphics::RendererShadowState::SetTextureDirty   bsgraphicsrenderer_win32.h:851
namespace f4m_1401e0fd0 {
struct Object
{
    uint8_t unknown000[0x14];
    uint32_t flags;
};

void BSGraphics_RendererShadowState_SetTextureDirty(Object* object, uint32_t bit)
{
    object->flags |= 1u << bit;
}
}   // namespace f4m_1401e0fd0

// @f4 0x1401e1000
// BSShaderAccumulator::SetZPrePass   bsshaderaccumulator.h:150
namespace f4m_1401e1010 {
struct Obj {
    char m_pad[0xb1];
    unsigned char m_value;
};

void BSShaderAccumulator_SetZPrePass(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1401e1010

// @f4 0x1401e1020
// BSInputEventUser::ShouldHandleEvent   bsinputevent.h:401
namespace f4m_1401e1030 {
// BSInputEventUser_ShouldHandleEvent: virtual function slot 1 of BSInputEventUser (RTTI).
class BSInputEventUser {
public:
    virtual bool BSInputEventUser_ShouldHandleEvent();
};

bool BSInputEventUser::BSInputEventUser_ShouldHandleEvent()
{
    return false;
}
}   // namespace f4m_1401e1030

// @f4 0x1401e1030
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_1401e1040 {
// name: solver name, address-suffixed

// src: reasoned name (swaps two elements of a pointer array held by a container)
void SwapArrayElements_1401e1040(void* container, uint32_t indexA, uint32_t indexB)
{
    void** items = *static_cast<void***>(container);
    void** slotA = &items[indexA];
    void** slotB = &items[indexB];
    void* a = *slotA;
    void* b = *slotB;
    *slotA = b;
    *slotB = a;
}
}   // namespace f4m_1401e1040

// @f4 0x1401e1050
// BSTArrayInternal::SwapItems<TESObjectCELL *,8>::Swap   bstarray.inl:1286
namespace f4m_1401e1060 {
void BSTArrayInternal_SwapItems_Swap(void** a, void** b)
{
    void* temp = *a;
    *a = *b;
    *b = temp;
}
}   // namespace f4m_1401e1060

// @f4 0x1401e1060
// TESCameraState::Update   tescamerastate.h:38
namespace f4m_1401e1070 {
struct CameraState
{
    virtual ~CameraState();

    void* owningCamera;
    long referenceCount;
};

void TESCameraState_Update(CameraState*, CameraState** stateSlot)
{
    CameraState* state = *stateSlot;
    if (state)
    {
        *stateSlot = 0;
        if (_InterlockedDecrement(&state->referenceCount) == 0)
            delete state;
    }
}
}   // namespace f4m_1401e1070
