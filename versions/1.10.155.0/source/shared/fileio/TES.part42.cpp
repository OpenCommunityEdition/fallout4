#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x140104460
// IsInArray<BSTEventSink<CellAttachDetachEvent> *,ArrayEqualFunctor<BSTEventSink<CellAttachDetachEvent> *,BSTEventSink<CellAttachDetachEvent> *>,BSTArrayHeapAllocator,BSTEventSink<CellAttachDetachEvent>   bstarrayalg.h:305
namespace f4m_140104470 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CellAttachDetachEvent>*, BSTEventSink<CellAttachDetachEvent>*>: tells whether two items are the same.
struct BSTEventSinkCellAttachDetachEventEqualFunctor {
    bool operator()(const BSTEventSinkCellAttachDetachEvent* a, const BSTEventSinkCellAttachDetachEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkCellAttachDetachEventPtrArray& array, BSTEventSinkCellAttachDetachEvent*& key, BSTEventSinkCellAttachDetachEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCellAttachDetachEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140104470

// @f4 0x1401044c0
// IsInArray<BSTEventSink<CellAttachDetachEvent> *,BSTArrayHeapAllocator,BSTEventSink<CellAttachDetachEvent> *>   bstarrayalg.h:310
namespace f4m_1401044d0 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkCellAttachDetachEventPtrArray& array, BSTEventSinkCellAttachDetachEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCellAttachDetachEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401044d0

// @f4 0x1401045e0
// IsInArray<TESObjectCELL *,ArrayEqualFunctor<TESObjectCELL *,TESObjectCELL *>,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:305
namespace f4m_1401045f0 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESObjectCELL*, TESObjectCELL*>: tells whether two items are the same.
struct TESObjectCELLEqualFunctor {
    bool operator()(const TESObjectCELL* a, const TESObjectCELL* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_5(TESObjectCELLPtrArray& array, TESObjectCELL*& key, TESObjectCELLEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESObjectCELL**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401045f0

// @f4 0x140104640
// IsInArray<TESObjectCELL *,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:310
namespace f4m_140104650 {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_6(TESObjectCELLPtrArray& array, TESObjectCELL*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESObjectCELL**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140104650

// @f4 0x1401049e0
// RemoveFirstEqualFast<TESObjectCELL *,ArrayEqualFunctor<TESObjectCELL *,TESObjectCELL *>,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:454
namespace f4m_1401049f0 {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_f(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1401049f0

// @f4 0x140104a80
// RemoveFirstEqualFast<TESObjectCELL *,BSTArrayHeapAllocator,TESObjectCELL *>   bstarrayalg.h:462
namespace f4m_140104a90 {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_2(ObjectArray* array, ListedObject** object)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(array->allocator.data)[i] == *object) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = array->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        array->base.MoveItems(array->allocator.data, index, array->base.size - count, count, sizeof(ListedObject*));
        --array->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_140104a90
