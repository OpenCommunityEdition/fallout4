#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>
#include <stdlib.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include <functional>
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include <type_traits>
#include <new>
#include <vector>
#include <stdint.h>
#include <cstdint>
#include <memory>
#include <intrin.h>

// @f4 0x140b57c80
// ClearArray<CreationClub::AsyncModRequest,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140b57c90 {
// ClearArray_f: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class Item
{
public:
    virtual ~Item();
};

struct ItemArray
{
    Item** begin() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    void ClearArray_f(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::ClearArray_f(bool release)
{
    for (Item* item : *this)
        delete item;
    if (allocator.data)
    {
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_140b57c90

// @f4 0x140b58530
// Find<CreationClub::DownloadImageRequest *,ArrayEqualFunctor<CreationClub::DownloadImageRequest *,CreationClub::DownloadImageRequest *>,BSTArrayHeapAllocator,CreationClub::DownloadImageRequest *>   bstarrayalg.h:197
namespace f4m_140b58540 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_4(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b58540

// @f4 0x140b58580
// Find<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator,CreationClub::DownloadImageRequest *>   bstarrayalg.h:220
namespace f4m_140b58590 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_5(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b58590

// @f4 0x140b585d0
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<CreationClub::AsyncModRequest> >   bstarray.h:676
namespace f4m_140b585e0 {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_2();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_2()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140b585e0

// @f4 0x140b59b40
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b59b50 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b59b50

// @f4 0x140b59b60
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b59b70 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b59b70

// @f4 0x140b59b80
// BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>::BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b59b90 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b59b90

// @f4 0x140b5a870
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::~BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b5a880 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140b5a880

// @f4 0x140b5a8b0
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::~BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b5a8c0 {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CreationClub_DownloadCreationDataPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b5a8c0

// @f4 0x140b5a8f0
// BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>::~BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b5a900 {
struct CreationClub_DownloadImageRequest;  // CreationClub::DownloadImageRequest
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CreationClub::DownloadImageRequest*, BSTArrayHeapAllocator>
struct CreationClub_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CreationClub_DownloadImageRequestPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b5a900

// @f4 0x140b5bbc0
// BSContainer::ArrayElementDeleter<CreationClub::AsyncModRequest>::operator()   bstarrayalg.h:114
namespace f4m_140b5bbd0 {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int BSContainer_ArrayElementDeleter_op_call(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140b5bbd0

// @f4 0x140b5c920
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b5c930 {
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
}   // namespace f4m_140b5c930

// @f4 0x140b5c980
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140b5c990 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add_2(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140b5c990

// @f4 0x140b5c9e0
// BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b5c9f0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140b5c9f0

// @f4 0x140b5cc60
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b5cc70 {
struct CreationClub_AsyncModRequest;  // CreationClub::AsyncModRequest

// BSTArray<CreationClub::AsyncModRequest*, BSTArrayHeapAllocator>
struct CreationClub_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CreationClub_AsyncModRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CreationClub_AsyncModRequest*));
}
}   // namespace f4m_140b5cc70

// @f4 0x140b5cca0
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b5ccb0 {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CreationClub_DownloadCreationDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CreationClub_DownloadCreationData*));
}
}   // namespace f4m_140b5ccb0

// @f4 0x140b5cce0
// BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b5ccf0 {
struct CreationClub_DownloadImageRequest;  // CreationClub::DownloadImageRequest

// BSTArray<CreationClub::DownloadImageRequest*, BSTArrayHeapAllocator>
struct CreationClub_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CreationClub_DownloadImageRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CreationClub_DownloadImageRequest*));
}
}   // namespace f4m_140b5ccf0

// @f4 0x140b5ce20
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b5ce30 {
struct CreationClub_AsyncModRequest;  // CreationClub::AsyncModRequest

// BSTArray<CreationClub::AsyncModRequest*, BSTArrayHeapAllocator>
struct CreationClub_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CreationClub_AsyncModRequestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b5ce30

// @f4 0x140b5ce50
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b5ce60 {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CreationClub_DownloadCreationDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b5ce60

// @f4 0x140b5ce80
// BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b5ce90 {
struct CreationClub_DownloadImageRequest;  // CreationClub::DownloadImageRequest

// BSTArray<CreationClub::DownloadImageRequest*, BSTArrayHeapAllocator>
struct CreationClub_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CreationClub_DownloadImageRequestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b5ce90

// @f4 0x140b5d200
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b5d210 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140b5d210

// @f4 0x140b5d210
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b5d220 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140b5d220

// @f4 0x140b5d220
// BSTArray<CreationClub::DownloadImageRequest *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b5d230 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140b5d230

// @f4 0x140b5d5c0
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_140b5d5d0 {
int64_t BSTArray_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_140b5d5d0

// @f4 0x140b5d720
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b5d730 {
struct CreationClub_AsyncModRequest;  // CreationClub::AsyncModRequest

// BSTArray<CreationClub::AsyncModRequest*, BSTArrayHeapAllocator>
struct CreationClub_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CreationClub_AsyncModRequestPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(CreationClub_AsyncModRequest*));
}
}   // namespace f4m_140b5d730

// @f4 0x140b5d750
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b5d760 {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CreationClub_DownloadCreationDataPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(CreationClub_DownloadCreationData*));
}
}   // namespace f4m_140b5d760

// @f4 0x140b5d9e0
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140b5d9f0 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140b5d9f0

// @f4 0x140b5da40
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140b5da50 {
void BSTArray_Remove_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140b5da50

// @f4 0x140b5daa0
// BSTArray<CreationClub::AsyncModRequest *,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140b5dab0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140b5dab0

// @f4 0x140b5db60
// BSTArray<CreationClub::DownloadCreationData *,BSTArrayHeapAllocator>::RemoveFirst   bstarray.h:588
namespace f4m_140b5db70 {
void BSTArrayBase_MoveItems(char*, char*, uint32_t, uint32_t, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTArray_RemoveFirst(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    if (value1 == 1) {
        char* value5 = *reinterpret_cast<char**>(arg0);
        if (value5 != 0) {
            *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0;
            return;
        }
        return;
    }
    char* value2 = *reinterpret_cast<char**>(arg0);
    uint32_t value3 = value1 - 1;
    BSTArrayBase_MoveItems((arg0 + 0x10), value2, 0, 1, value3, 0x8);
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) -= 1;
}
}   // namespace f4m_140b5db70
