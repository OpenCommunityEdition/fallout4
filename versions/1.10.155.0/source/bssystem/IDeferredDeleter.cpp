#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdint.h>

// @f4 0x141b66d30
// IDDQueueCollection::RegisterQueue   ideferreddeleter.cpp:19
namespace f4m_141b66d40 {
struct IGCQueue; // src: PDB 1.10.155

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase // src: PDB 1.10.155
{
    void Add(T aValue)
    {
        uint32_t allocSize = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = BSTArrayBase::AddUninitialized(functor, allocSize, sizeof(T));
        T* slot = (T*)((char*)this->data + (uint64_t)index * sizeof(T));
        if (slot != nullptr)
        {
            *slot = aValue;
        }
    }
};

struct IDDQueueCollection // src: PDB 1.10.155
{
    void* vftable;
    BSTArray<IGCQueue*> QueuesToPumpA;

    void IDDQueueCollection_RegisterQueue(IGCQueue* arQueueToAdd); // src: PDB 1.10.155
};

// IDDQueueCollection::RegisterQueue  // src: PDB 1.10.155
void IDDQueueCollection::IDDQueueCollection_RegisterQueue(IGCQueue* arQueueToAdd)
{
    this->QueuesToPumpA.Add(arQueueToAdd);
}
}   // namespace f4m_141b66d40

// @f4 0x141b66d90
// IDDQueueCollection::UnregisterQueue   ideferreddeleter.cpp:26
namespace f4m_141b66da0 {
struct Table {};

struct Owner {
    char prefix[8];
    Table table;
};

void* RemoveFirstEqualFast_f(Table* table, void* const* key);

void* IDDQueueCollection_UnregisterQueue(Owner* owner, void* key)
{
    return RemoveFirstEqualFast_f(&owner->table, &key);
}
}   // namespace f4m_141b66da0

// @f4 0x141b66db0
// Find<IGCQueue *,ArrayEqualFunctor<IGCQueue *,IGCQueue *>,BSTArrayHeapAllocator,IGCQueue *>   bstarrayalg.h:197
namespace f4m_141b66dc0 {
struct ArrayItem;

// BSTArray<ArrayItem*>: the shared heap block followed by the element count.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ArrayItem** items() const { return static_cast<ArrayItem**>(data); }
};

// Index of the first element equal to item at or after start, or -1.
int Find_f(const ItemArray* array, ArrayItem* const* item, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i)
    {
        if (array->items()[i] == *item)
            index = i;
    }
    return index;
}
}   // namespace f4m_141b66dc0

// @f4 0x141b66e00
// RemoveFirstEqualFast<IGCQueue *,ArrayEqualFunctor<IGCQueue *,IGCQueue *>,BSTArrayHeapAllocator,IGCQueue *>   bstarrayalg.h:454
namespace f4m_141b66e10 {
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
}   // namespace f4m_141b66e10

// @f4 0x141b66ea0
// RemoveFirstEqualFast<IGCQueue *,BSTArrayHeapAllocator,IGCQueue *>   bstarrayalg.h:462
namespace f4m_141b66eb0 {
// Removes the first pointer equal to *key from a BSTArray by moving the last element into its slot; returns whether
// one was found.
// src: reasoned name unknown; kept as the placeholder.

struct PointerArray141b66eb0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool RemoveFirstEqualFast_f(PointerArray141b66eb0* array, void* const* key)
{
    int index = -1;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key)
            index = i;
    }
    if (index != -1) {
        uint32_t tail = array->base.size - index - 1;
        uint32_t moved = tail < 1 ? tail : 1;
        array->base.MoveItems(array->allocator.data, index, array->base.size - moved, moved, sizeof(void*));
        --array->base.size;
    }
    return index != -1;
}
}   // namespace f4m_141b66eb0

// @f4 0x141b66f70
// BSTArray<IGCQueue *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_141b66f80 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray_141b66f80
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add(KeywordPointerArray_141b66f80* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_141b66f80

// @f4 0x141b66fd0
// BSTArray<IGCQueue *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b66fe0 {
struct IGCQueue;  // IGCQueue

// BSTArray<IGCQueue*, BSTArrayHeapAllocator>
struct IGCQueuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IGCQueuePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IGCQueue*));
}
}   // namespace f4m_141b66fe0

// @f4 0x141b67010
// BSTArray<IGCQueue *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141b67020 {
struct IGCQueue;  // IGCQueue

// BSTArray<IGCQueue*, BSTArrayHeapAllocator>
struct IGCQueuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void IGCQueuePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(IGCQueue*));
}
}   // namespace f4m_141b67020

// @f4 0x141b67040
// BSTArray<IGCQueue *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_141b67050 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_141b67050
