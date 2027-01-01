#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x1412aee90
// ClearArray<MessageBoxData,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_1412aeea0 {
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
}   // namespace f4m_1412aeea0

// @f4 0x1412aef50
// FindFirstGreaterEqualSorted<MessageBoxData *,int __cdecl(MessageBoxData const *,MessageBoxData const *),BSTArrayHeapAllocator,MessageBoxData *>   bstarrayalg.inl:262
namespace f4m_1412aef60 {
// addr: 0x140cf51f0
// src: Fallout 4 PC_PDB_2019 0x140cf51f0 (FindFirstGreaterEqualSorted, BGSSaveLoadFileEntry pointer array with a comparison function)

class BGSSaveLoadFileEntry;

struct BSTArray_140cf51f0 {
    BGSSaveLoadFileEntry** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    BGSSaveLoadFileEntry* const& operator[](uint32_t auiIndex) const { return data[auiIndex]; }
};

// Binary search of a sorted array with a three-way comparison (value against element): the index of an equal
// element, else the index where the value would be inserted.
unsigned int FindFirstGreaterEqualSorted_f(const BSTArray_140cf51f0& arArray, BGSSaveLoadFileEntry* const& arValue,
                           int (&arFunctor)(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*))
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            const int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0) {
                iLow = iMid + 1;
            } else if (iResult < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}
}   // namespace f4m_1412aef60

// @f4 0x1412aeff0
// FindFirstGreaterEqualSorted<MessageBoxData *,int __cdecl(MessageBoxData const *,MessageBoxData const *),BSTArrayHeapAllocator,MessageBoxData *>   bstarrayalg.inl:210
namespace f4m_1412af000 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

class BGSSaveLoadFileEntry;
typedef int CompareSaveEntries(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*);

// src: PC_PDB_2019 0x1412af000
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted_1412af000(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted_1412af000<BGSSaveLoadFileEntry*, CompareSaveEntries, BSTArrayHeapAllocator, BGSSaveLoadFileEntry*>(const BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>& arArray,
    BGSSaveLoadFileEntry* const& arValue, CompareSaveEntries& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_1412af000

// @f4 0x1412af090
// BSTArray<MessageBoxData *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<MessageBoxData> >   bstarray.h:676
namespace f4m_1412af0a0 {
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

    uint32_t BSTArray_ForEach();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_1412af0a0

// @f4 0x1412af0f0
// SortedInsert<MessageBoxData *,int __cdecl(MessageBoxData const *,MessageBoxData const *),BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_1412af100 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_f(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_f(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_1412af100

// @f4 0x1412af1f0
// BSTArray<MessageBoxData *,BSTArrayHeapAllocator>::BSTArray<MessageBoxData *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1412af200 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor: construct the array allocator and base, then return it.
void* BSTArray_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412af200

// @f4 0x1412af3f0
// BSTArray<MessageBoxData *,BSTArrayHeapAllocator>::~BSTArray<MessageBoxData *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1412af400 {
void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// A BSTArray whose elements need no destruction.
struct Array_1412af400 : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_dtor();
};

// Destructor: frees the storage.
void Array_1412af400::BSTArray_dtor()
{
    if (data)
    {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1412af400

// @f4 0x1412af640
// BSContainer::ArrayElementDeleter<MessageBoxData>::operator()   bstarrayalg.h:114
namespace f4m_1412af650 {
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
}   // namespace f4m_1412af650

// @f4 0x1412af7b0
// BSTArray<MessageBoxData *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1412af7c0 {
struct MessageBoxData;  // MessageBoxData

// BSTArray<MessageBoxData*, BSTArrayHeapAllocator>
struct MessageBoxDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MessageBoxDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412af7c0

// @f4 0x1412af880
// BSTArray<MessageBoxData *,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_1412af890 {
struct PtrArray_1412af890 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(PtrArray_1412af890* array, uint32_t index, void** value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->data, array->capacity, index, sizeof(void*));
    if (inserted)
        new (&((void**)array->data)[index]) (void*)(*value);
    return inserted;
}
}   // namespace f4m_1412af890

// @f4 0x1412af8f0
// BSTArray<MessageBoxData *,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1412af900 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_1412af900
