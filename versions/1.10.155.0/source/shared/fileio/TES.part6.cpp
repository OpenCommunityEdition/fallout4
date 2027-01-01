#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"

// @f4 0x140101ff0
// AddUnique<TESObjectCELL *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_140102000 {
class ScrapHeap;

struct BSScrapArrayOfPointers_140102000 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers_140102000::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace f4m_140102000

// @f4 0x140102380
// Find<BSTEventSink<CellAttachDetachEvent> *,ArrayEqualFunctor<BSTEventSink<CellAttachDetachEvent> *,BSTEventSink<CellAttachDetachEvent> *>,BSTArrayHeapAllocator,BSTEventSink<CellAttachDetachEvent> *>   bstarrayalg.h:197
namespace f4m_140102390 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CellAttachDetachEvent>*, BSTEventSink<CellAttachDetachEvent>*>: tells whether two items are the same.
struct BSTEventSinkCellAttachDetachEventEqualFunctor {
    bool operator()(const BSTEventSinkCellAttachDetachEvent* a, const BSTEventSinkCellAttachDetachEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_f(BSTEventSinkCellAttachDetachEventPtrArray& array, BSTEventSinkCellAttachDetachEvent*& key, uint32_t start, BSTEventSinkCellAttachDetachEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCellAttachDetachEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140102390

// @f4 0x1401023d0
// Find<BSTEventSink<CellAttachDetachEvent> *,BSTArrayHeapAllocator,BSTEventSink<CellAttachDetachEvent> *>   bstarrayalg.h:220
namespace f4m_1401023e0 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkCellAttachDetachEventPtrArray& array, BSTEventSinkCellAttachDetachEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCellAttachDetachEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401023e0

// @f4 0x140102420
// Find<BSTEventSink<LoadingStatusChanged::Event> *,ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event> *,BSTEventSink<LoadingStatusChanged::Event> *>,BSTArrayHeapAllocator,BSTEventSink<LoadingSt   bstarrayalg.h:197
namespace f4m_140102430 {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event>*, BSTEventSink<LoadingStatusChanged::Event>*>: tells whether two items are the same.
struct BSTEventSinkLoadingStatusChanged_EventEqualFunctor {
    bool operator()(const BSTEventSinkLoadingStatusChanged_Event* a, const BSTEventSinkLoadingStatusChanged_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_3(BSTEventSinkLoadingStatusChanged_EventPtrArray& array, BSTEventSinkLoadingStatusChanged_Event*& key, uint32_t start, BSTEventSinkLoadingStatusChanged_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLoadingStatusChanged_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140102430

// @f4 0x140102470
// Find<BSTEventSink<LoadingStatusChanged::Event> *,BSTArrayHeapAllocator,BSTEventSink<LoadingStatusChanged::Event> *>   bstarrayalg.h:220
namespace f4m_140102480 {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_4(BSTEventSinkLoadingStatusChanged_EventPtrArray& array, BSTEventSinkLoadingStatusChanged_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLoadingStatusChanged_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140102480

// @f4 0x1401024c0
// Find<TESBoundObject *,ArrayEqualFunctor<TESBoundObject *,TESBoundObject *>,BSScrapArrayAllocator,TESBoundObject *>   bstarrayalg.h:197
namespace f4m_1401024d0 {
int32_t Find_5(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1401024d0

// @f4 0x140102510
// Find<TESBoundObject *,BSScrapArrayAllocator,TESBoundObject *>   bstarrayalg.h:220
namespace f4m_140102520 {
// Find_6: qword-key linear search, implicit start=0; address-unique stand-in (L11/L45).
struct ArrQword140102520 {
    void* vptr;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;
    uint32_t size;
};

int Find_6(const ArrQword140102520* self, const uint64_t* key) {
    int index = -1;
    for (uint32_t i = 0; i < self->size && index == -1; ++i)
        if (((const uint64_t*)self->data)[i] == *key) index = i;
    return index;
}
}   // namespace f4m_140102520

// @f4 0x140102560
// Find<TESObjectCELL *,ArrayEqualFunctor<TESObjectCELL *,TESObjectCELL *>,BSScrapArrayAllocator,TESObjectCELL *>   bstarrayalg.h:197
namespace f4m_140102570 {
int32_t Find_7(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140102570

// @f4 0x1401025b0
// Find<TESObjectCELL *,ArrayEqualFunctor<TESObjectCELL *,TESObjectCELL *>,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:197
namespace f4m_1401025c0 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESObjectCELL*, TESObjectCELL*>: tells whether two items are the same.
struct TESObjectCELLEqualFunctor {
    bool operator()(const TESObjectCELL* a, const TESObjectCELL* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_8(TESObjectCELLPtrArray& array, TESObjectCELL*& key, uint32_t start, TESObjectCELLEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESObjectCELL**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401025c0

// @f4 0x140102600
// Find<TESObjectCELL *,BSScrapArrayAllocator,TESObjectCELL *>   bstarrayalg.h:220
namespace f4m_140102610 {
// Find_9: qword-key linear search, implicit start=0; address-unique stand-in (L11/L45).
struct ArrQword140102610 {
    void* vptr;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;
    uint32_t size;
};

int Find_9(const ArrQword140102610* self, const uint64_t* key) {
    int index = -1;
    for (uint32_t i = 0; i < self->size && index == -1; ++i)
        if (((const uint64_t*)self->data)[i] == *key) index = i;
    return index;
}
}   // namespace f4m_140102610

// @f4 0x140102650
// Find<TESObjectCELL *,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:220
namespace f4m_140102660 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_10(TESObjectCELLPtrArray& array, TESObjectCELL*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESObjectCELL**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140102660

// @f4 0x1401026a0
// BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>,BSTArrayHeapAllocator>::ForEach<<lambda_48b4e6ef70b3e0f119d90c05d69bbed2> >   bstarray.h:700
namespace f4m_1401026b0 {
class BSCullingProcess;

class BSMultiBoundShape {
public:
    void* vtable;
    uint64_t unk08;
    uint32_t uiCullResult;
};

class BSMultiBound {
public:
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    BSMultiBoundShape* spShape;
};

class ShadowSceneNode {
public:
    void UpdateMultiboundVisibility(BSMultiBoundShape* apShape, const NiPoint3& arPoint, BSCullingProcess& arCuller);
};

namespace BSDeferredDecal {
    class BSDFDecal {
    public:
        void* vtable;
        uint64_t unk08[12];
        BSMultiBound* pMultiBound;
    };
}

template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// Updates the multibound visibility of every decal.
struct DecalVisibilityUpdate {
    ShadowSceneNode*& pSceneNode;
    const NiPoint3& kPoint;
    BSCullingProcess*& pCuller;

    BSContainer::ForEachResult operator()(NiPointer<BSDeferredDecal::BSDFDecal>& decal) const
    {
        BSDeferredDecal::BSDFDecal* pDecal = decal.m_pObject;
        if (pDecal->pMultiBound) {
            pDecal->pMultiBound->spShape->uiCullResult = 0;
            pSceneNode->UpdateMultiboundVisibility(pDecal->pMultiBound->spShape, kPoint, *pCuller);
        }
        return BSContainer::kContinue;
    }

private:
    DecalVisibilityUpdate& operator=(const DecalVisibilityUpdate&);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* first = 0;
        if (size)
            first = static_cast<T*>(this->data);
        return first;
    }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x1401026b0
template <>
template <>
BSContainer::ForEachResult BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::ForEach<DecalVisibilityUpdate>(const DecalVisibilityUpdate& functor)
{
    for (NiPointer<BSDeferredDecal::BSDFDecal>& element : *this) {
        if (functor(element) != BSContainer::kContinue)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1401026b0

// @f4 0x140102730
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::ForEach<<lambda_91663e76d646086c547dee74e961dd75> >   bstarray.h:700
namespace f4m_140102740 {
// Hands each item of an array of pointers to a visitor in order, until the visitor answers other than 1; returns
// that answer, or 1 when every item was visited.


class Item;

class ItemVisitor
{
public:
    uint32_t lambda_91663e76_op_call(Item* item);  // visits one item
};

// A BSTArray of item pointers; a private stand-in until include/ has the BSTArray template.
class ItemArray
{
public:
    bool empty() const { return items.size == 0; }
    Item** begin() const { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return empty() ? 0 : static_cast<Item**>(allocator.data) + items.size; }

    uint32_t BSTArray_ForEach(ItemVisitor* visitor) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

uint32_t ItemArray::BSTArray_ForEach(ItemVisitor* visitor) const
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->lambda_91663e76_op_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140102740

// @f4 0x1401027a0
// BSTArray<TESObjectCELL *,BSTArrayHeapAllocator>::ForEach<<lambda_9f930c2ec4450ec47e6cefc7b35cf98f> >   bstarray.h:700
namespace f4m_1401027b0 {
class TESObjectCELL
{
public:
    void QueueReferences(bool abForce);
};

// The closure that queues the references of every cell it is given.
struct QueueCellReferencesFunctor
{
    void operator()(TESObjectCELL* pCell) const { pCell->QueueReferences(false); }
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct CellPointerArray
{
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    TESObjectCELL** begin() const
    {
        TESObjectCELL** pBegin = nullptr;
        if (itemCount.size)
            pBegin = static_cast<TESObjectCELL**>(items.data);
        return pBegin;
    }
    TESObjectCELL** end() const
    {
        TESObjectCELL** pEnd = nullptr;
        if (itemCount.size)
            pEnd = static_cast<TESObjectCELL**>(items.data) + itemCount.size;
        return pEnd;
    }
};

// src: PC_PDB_2019 0x1401027b0
BSContainer::ForEachResult BSTArray_ForEach_2(const CellPointerArray* pArray, const QueueCellReferencesFunctor& functor)
{
    TESObjectCELL** pIter = pArray->begin();
    TESObjectCELL** pEnd = pArray->end();
    for (; pIter != pEnd; ++pIter)
        functor(*pIter);
    return BSContainer::kContinue;
}
}   // namespace f4m_1401027b0

// @f4 0x140102800
// GridCellArray::ForEachAttachedCell<TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesForAllKeywordsOfSet<`anonymous namespace'::CollectReference   gridcell.h:118
namespace f4m_140102810 {
// GridCellArray_ForEachAttachedCell: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to TES_FilterCellByAABB_op_call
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
uint32_t TES_FilterCellByAABB_op_call(Visitor* visitor, Occupant* occupant);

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
                result = TES_FilterCellByAABB_op_call(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_140102810

// @f4 0x1401028b0
// GridCellArray::ForEachAttachedCell<TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesForAllKeywordsOfSet<`anonymous namespace'::FindClosestRefer   gridcell.h:118
namespace f4m_1401028c0 {
// GridCellArray_ForEachAttachedCell_2: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to TES_FilterCellByAABB_op_call_2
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
uint32_t TES_FilterCellByAABB_op_call_2(Visitor* visitor, Occupant* occupant);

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
                result = TES_FilterCellByAABB_op_call_2(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401028c0

// @f4 0x140102960
// GridCellArray::ForEachAttachedCell<TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::CollectReferenc   gridcell.h:118
namespace f4m_140102970 {
struct D {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unk40;
    uint8_t unk44;
};

struct R {
    D* d;
};

struct A {
    uint64_t unk00, unk08;
    uint32_t count;
};

extern "C" {
    R* GridCellArray_Get(A* a, uint32_t i, uint32_t j);
    uint32_t TES_FilterCellByAABB_op_call_3(void* b, D* d);
}

uint32_t GridCellArray_ForEachAttachedCell_3(A* a, void* b, D* c) {
    uint32_t result = 1;
    for (uint32_t i = 0; i < a->count && result == 1; i++) {
        for (uint32_t j = 0; j < a->count && result == 1; j++) {
            D* d = GridCellArray_Get(a, i, j)->d;
            if (d && d->unk44 == 8) {
                bool doit = false;
                if (!c) {
                    doit = true;
                } else if (c == d) {
                    c = nullptr;
                    doit = true;
                }
                if (doit) result = TES_FilterCellByAABB_op_call_3(b, d);
            }
        }
    }
    return result;
}
}   // namespace f4m_140102970

// @f4 0x140102a10
// GridCellArray::ForEachAttachedCell<TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestRefe   gridcell.h:118
namespace f4m_140102a20 {
// GridCellArray_ForEachAttachedCell_4: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to TES_FilterCellByAABB_op_call_4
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
uint32_t TES_FilterCellByAABB_op_call_4(Visitor* visitor, Occupant* occupant);

uint32_t GridCellArray_ForEachAttachedCell_4(Grid* grid, Visitor* visitor, Occupant* start)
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
                result = TES_FilterCellByAABB_op_call_4(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_140102a20

// @f4 0x140102ac0
// GridCellArray::ForEachAttachedCell<TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfBaseObject<`anonymous namespace'::CollectReferences> > >    gridcell.h:118
namespace f4m_140102ad0 {
// GridCellArray_ForEachAttachedCell_5: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to TES_FilterCellByAABB_op_call_5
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
uint32_t TES_FilterCellByAABB_op_call_5(Visitor* visitor, Occupant* occupant);

uint32_t GridCellArray_ForEachAttachedCell_5(Grid* grid, Visitor* visitor, Occupant* start)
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
                result = TES_FilterCellByAABB_op_call_5(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_140102ad0

// @f4 0x140102b70
// GridCellArray::ForEachAttachedCell<TES::FilterCellByAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfBaseObject<`anonymous namespace'::FindClosestReference> >   gridcell.h:118
namespace f4m_140102b80 {
// GridCellArray_ForEachAttachedCell_6: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to TES_FilterCellByAABB_op_call_6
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
uint32_t TES_FilterCellByAABB_op_call_6(Visitor* visitor, Occupant* occupant);

uint32_t GridCellArray_ForEachAttachedCell_6(Grid* grid, Visitor* visitor, Occupant* start)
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
                result = TES_FilterCellByAABB_op_call_6(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_140102b80

// @f4 0x140102c20
// GridCellArray::ForEachAttachedCell<ForEachReferenceFunc<`anonymous namespace'::GatherQueuedRefFunctor> >   gridcell.h:118
namespace f4m_140102c30 {
struct GridEntry
{
    void* vtable_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    unsigned int field_40;
    unsigned char kind_44;
};

struct Grid
{
    void* field_00;
    void* field_08;
    unsigned int size_10;
};

GridEntry** GridCellArray_Get(Grid* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference(GridEntry* entry, void* target);

int GridCellArray_ForEachAttachedCell_7(Grid* grid, void** target, GridEntry* only)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->size_10 && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->size_10 && ok == 1; ++y)
        {
            GridEntry* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->kind_44 == 8)
            {
                if (only)
                {
                    if (only != entry)
                        continue;
                    only = 0;
                }
                ok = TESObjectCELL_ForEachReference(entry, *target);
            }
        }
    }
    return ok;
}
}   // namespace f4m_140102c30

// @f4 0x140102cd0
// GridCellArray::ForEachAttachedCell<<lambda_1476e22cf91a71e3a9fa5d3e4bd39d8f> >   gridcell.h:118
namespace f4m_140102ce0 {
// GridCellArray_ForEachAttachedCell_8: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to
// TESObjectCELL_SetAllRefsLoaded. When a start occupant is given, the walk begins at it (the occupants before it are passed over).
// Always returns 1; the second argument is not used. The grid and its occupants are private stand-ins in own words.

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

Occupant** GridCellArray_Get(Grid* grid, uint32_t column, uint32_t row);
void TESObjectCELL_SetAllRefsLoaded(Occupant* occupant);

uint32_t GridCellArray_ForEachAttachedCell_8(Grid* grid, void* context, Occupant* start)
{
    for (uint32_t column = 0; column < grid->dimension; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension; ++row)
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
                TESObjectCELL_SetAllRefsLoaded(occupant);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140102ce0

// @f4 0x140102d60
// ShadowSceneNode::ForEachDecal<<lambda_48b4e6ef70b3e0f119d90c05d69bbed2> >   shadowscenenode.h:244
namespace f4m_140102d70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Spin_140102d70
{
    uint32_t n;
    Spin_140102d70() throw() : n(0) {}
    void Yield() throw() { if (n < 10000) { ++n; Sleep(0); } else Sleep(1); }
};
struct G_140102d70
{
    volatile long* l;
    explicit G_140102d70(volatile long* p) throw() : l(p)
    {
        Spin_140102d70 s;
        while (_InterlockedCompareExchange(l, 1, 0) != 0) s.Yield();
        _mm_mfence();
    }
    ~G_140102d70() throw() { if (l) { _mm_mfence(); _InterlockedExchange(l, 0); } }
};
struct Inner_140102d70
{
    void BSTArray_ForEach_3(void* arg) throw();
};

struct Owner_140102d70
{
    char pad00[0x1d8];
    Inner_140102d70 inner;
    char pad1d8[0x1f0 - 0x1d9];
    volatile long lock;

    void ShadowSceneNode_ForEachDecal(void* arg);
};
void Owner_140102d70::ShadowSceneNode_ForEachDecal(void* arg)
{
    G_140102d70 g(&lock);
    inner.BSTArray_ForEach_3(arg);
}
}   // namespace f4m_140102d70

// @f4 0x140102df0
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::RunCellTestFunctor>   tesdatahandler.h:384
namespace f4m_140102e00 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int RunCellTestFunctor_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && RunCellTestFunctor_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140102e00

// @f4 0x140102e60
// TES::ForEachLoadedCell<ForEachReferenceFunc<`anonymous namespace'::GatherQueuedRefFunctor> >   tes.h:522
namespace f4m_140102e70 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class GatherQueuedRefFunctor;
typedef GatherQueuedRefFunctor LoadedRefFunc;

class TESWorldSpace {
public:
    class TESObjectCELL* GetSkyCell();
};
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_7(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESForm {
    virtual ~TESForm();
    void* pFormData;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sFormInfo;
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference(const GatherQueuedRefFunctor& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    char pad60[0xd8 - 0x60];
    TESWorldSpace* pWorldSpace;

    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_f;

// src: PC_PDB_2019 0x140102e70
template<> ForEachResult TES::ForEachLoadedCell(const ForEachReferenceFunc<LoadedRefFunc>& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_f->pInteriorCell;
    if (interior) {
        result = interior->TESObjectCELL_ForEachReference(arFunc.arFunc);
    } else {
        ForEachResult grid = pGridCellA->GridCellArray_ForEachAttachedCell_7(arFunc);
        result = grid;
        if (grid == BSContainer::kContinue) {
            TESObjectCELL* sky = pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
            if (sky && sky->cCellState == 8) {
                result = sky->TESObjectCELL_ForEachReference(arFunc.arFunc);
            }
        }
    }
    return result;
}
}   // namespace f4m_140102e70

// @f4 0x140102ef0
// TES::ForEachLoadedCell<<lambda_1476e22cf91a71e3a9fa5d3e4bd39d8f> >   tes.h:522
namespace f4m_140102f00 {
namespace BSContainer
{
    enum ForEachResult
    {
        ForEachResult_Continue = 0,
        ForEachResult_Stop = 1
    };
}

struct GridCellArray;
class TESObjectCELL;

struct TESFinishLoadGameLambda
{
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const;
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

class TES
{
public:
    uint8_t pad00[0x18];
    GridCellArray* gridCellArray;
    uint8_t pad20[0x38];
    TESObjectCELL* currentCell;
    uint8_t pad60[0x78];
    TESWorldSpace* worldSpace;
};

class TESObjectCELL
{
public:
    uint8_t pad00[0x44];
    uint8_t cellState;
};

extern "C" TES* tes_f;
void TESObjectCELL_SetAllRefsLoaded(TESObjectCELL* apCell);
BSContainer::ForEachResult GridCellArray_ForEachAttachedCell_8(
    GridCellArray* apGridCellArray,
    const TESFinishLoadGameLambda& arFunc,
    TESObjectCELL* apStartCell);


inline BSContainer::ForEachResult TESFinishLoadGameLambda::operator()(TESObjectCELL* apCell) const
{
    TESObjectCELL_SetAllRefsLoaded(apCell);
    return BSContainer::ForEachResult_Stop;
}

// src: PC_PDB_2019 0x140102f00
BSContainer::ForEachResult TES_ForEachLoadedCell(
    const TES* apThis,
    const TESFinishLoadGameLambda& arFunc,
    TESObjectCELL* apStartCell)
{
    BSContainer::ForEachResult result = BSContainer::ForEachResult_Continue;
    if (tes_f->currentCell)
    {
        result = arFunc(tes_f->currentCell);
    }
    else
    {
        result = GridCellArray_ForEachAttachedCell_8(apThis->gridCellArray, arFunc, apStartCell);
        if (result == BSContainer::ForEachResult_Stop)
        {
            TESWorldSpace* worldSpace = apThis->worldSpace;
            TESObjectCELL* skyCell = worldSpace ? worldSpace->GetSkyCell() : 0;
            if (skyCell && skyCell->cellState == 8)
            {
                result = arFunc(skyCell);
            }
        }
    }
    return result;
}
}   // namespace f4m_140102f00
