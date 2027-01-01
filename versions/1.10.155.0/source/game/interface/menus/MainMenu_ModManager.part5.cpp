#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include "BSSimpleList.h"
#include <functional>
#include <new>
#include <windows.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include <vector>
#include <memory>
#include <type_traits>
#include <intrin.h>

// @f4 0x140b74ff0
// ClearArray<ModManager::AsyncModRequest,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140b75000 {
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
}   // namespace f4m_140b75000

// @f4 0x140b75760
// Find<ModManager::DownloadImageRequest *,ArrayEqualFunctor<ModManager::DownloadImageRequest *,ModManager::DownloadImageRequest *>,BSTArrayHeapAllocator,ModManager::DownloadImageRequest *>   bstarrayalg.h:197
namespace f4m_140b75770 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b75770

// @f4 0x140b757b0
// Find<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator,ModManager::DownloadImageRequest *>   bstarrayalg.h:220
namespace f4m_140b757c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b757c0

// @f4 0x140b75940
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<ModManager::AsyncModRequest> >   bstarray.h:676
namespace f4m_140b75950 {
class Object_140b75950
{
public:
    virtual void* Destroy(uint32_t flags);
};

struct PointerArray_140b75950
{
    Object_140b75950** data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10

    Object_140b75950** begin() { return base.size == 0 ? 0 : data; }
    Object_140b75950** end() { return base.size == 0 ? 0 : data + base.size; }
};

int BSTArray_ForEach(PointerArray_140b75950* array)
{
    Object_140b75950** it = array->begin();
    Object_140b75950** last = array->end();
    for (; it != last; ++it)
    {
        if (*it)
            (*it)->Destroy(1);
    }
    return 1;
}
}   // namespace f4m_140b75950

// @f4 0x140b76750
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b76760 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b76760

// @f4 0x140b76770
// BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>::BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b76780 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140b76780

// @f4 0x140b774e0
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::~BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b774f0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor_2(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140b774f0

// @f4 0x140b77520
// BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>::~BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b77530 {
struct ModManager_DownloadImageRequest;  // ModManager::DownloadImageRequest
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ModManager::DownloadImageRequest*, BSTArrayHeapAllocator>
struct ModManager_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ModManager_DownloadImageRequestPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b77530

// @f4 0x140b78310
// BSContainer::ArrayElementDeleter<ModManager::AsyncModRequest>::operator()   bstarrayalg.h:114
namespace f4m_140b78320 {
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
}   // namespace f4m_140b78320

// @f4 0x140b79130
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b79140 {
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
}   // namespace f4m_140b79140

// @f4 0x140b79390
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b793a0 {
struct ModManager_AsyncModRequest;  // ModManager::AsyncModRequest

// BSTArray<ModManager::AsyncModRequest*, BSTArrayHeapAllocator>
struct ModManager_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ModManager_AsyncModRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ModManager_AsyncModRequest*));
}
}   // namespace f4m_140b793a0

// @f4 0x140b793d0
// BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b793e0 {
struct ModManager_DownloadImageRequest;  // ModManager::DownloadImageRequest

// BSTArray<ModManager::DownloadImageRequest*, BSTArrayHeapAllocator>
struct ModManager_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ModManager_DownloadImageRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ModManager_DownloadImageRequest*));
}
}   // namespace f4m_140b793e0

// @f4 0x140b79550
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b79560 {
struct ModManager_AsyncModRequest;  // ModManager::AsyncModRequest

// BSTArray<ModManager::AsyncModRequest*, BSTArrayHeapAllocator>
struct ModManager_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ModManager_AsyncModRequestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b79560

// @f4 0x140b79580
// BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b79590 {
struct ModManager_DownloadImageRequest;  // ModManager::DownloadImageRequest

// BSTArray<ModManager::DownloadImageRequest*, BSTArrayHeapAllocator>
struct ModManager_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ModManager_DownloadImageRequestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b79590

// @f4 0x140b79750
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b79760 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140b79760

// @f4 0x140b79760
// BSTArray<ModManager::DownloadImageRequest *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b79770 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140b79770

// @f4 0x140b799f0
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::GetIndex   bstarray.inl:865
namespace f4m_140b79a00 {
int64_t BSTArray_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_140b79a00

// @f4 0x140b79b60
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b79b70 {
struct ModManager_AsyncModRequest;  // ModManager::AsyncModRequest

// BSTArray<ModManager::AsyncModRequest*, BSTArrayHeapAllocator>
struct ModManager_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ModManager_AsyncModRequestPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(ModManager_AsyncModRequest*));
}
}   // namespace f4m_140b79b70

// @f4 0x140b79d20
// BSTArray<ModManager::AsyncModRequest *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140b79d30 {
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
}   // namespace f4m_140b79d30
