#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <stddef.h>

// @f4 0x141046a00
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::Add<CombatInventoryItem *>   bstarray.inl:629
namespace f4m_141046a10 {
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
unsigned int BSTArray_Add_5(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_141046a10

// @f4 0x141046b70
// ArrayPartitionRecursive<NiPointer<CombatInventoryItem>,int (__cdecl*)(NiPointer<CombatInventoryItem> const &,NiPointer<CombatInventoryItem> const &),BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_141046b80 {
class CombatInventoryItem;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef NiPointer<CombatInventoryItem> ItemPtr;
typedef int (*ItemOrder)(const ItemPtr&, const ItemPtr&);

// src: PC_PDB_2019 0x141046b80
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
            CombatInventoryItem* temp = lower->m_pObject;
            lower->m_pObject = upper->m_pObject;
            upper->m_pObject = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    CombatInventoryItem* temp = first.m_pObject;
    first.m_pObject = end.m_pObject;
    end.m_pObject = temp;
    return last;
}
}   // namespace f4m_141046b80

// @f4 0x141046c40
// ArrayQuickSortRecursive<NiPointer<CombatInventoryItem>,int (__cdecl*)(NiPointer<CombatInventoryItem> const &,NiPointer<CombatInventoryItem> const &),BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_141046c50 {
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
}   // namespace f4m_141046c50

// @f4 0x141047930
// FindFirstGreaterEqualSorted<NiPointer<CombatInventoryItem>,int (__cdecl*)(NiPointer<CombatInventoryItem> const &,NiPointer<CombatInventoryItem> const &),BSTArrayHeapAllocator,NiPointer<CombatInventory   bstarrayalg.inl:262
namespace f4m_141047940 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T* GetData() const { return static_cast<const T*>(this->data); }
};

class CombatInventoryItem;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray,
                                                           const Value& arValue,
                                                           const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }

    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) {
            return iFound;
        }

        const T* items = arArray.GetData();
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        const int comparison = arFunctor(arValue, items[static_cast<uint32_t>(iMid)]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }

    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
                                         const Value& arValue,
                                         const Functor& arFunctor);

typedef NiPointer<CombatInventoryItem> SearchKey;
typedef int (*CompareKeys)(const SearchKey&, const SearchKey&);

// Returns the index of an equal value or the insertion index.
// src: PC_PDB_2019 0x141047940
template <>
unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arArray,
    const SearchKey& arValue,
    const CompareKeys& arFunctor)
{
    bool foundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, foundExact);
}
}   // namespace f4m_141047940

// @f4 0x1410479d0
// FindFirstGreaterEqualSorted<NiPointer<CombatInventoryItem>,int (__cdecl*)(NiPointer<CombatInventoryItem> const &,NiPointer<CombatInventoryItem> const &),BSTArrayHeapAllocator,NiPointer<CombatInventory   bstarrayalg.inl:210
namespace f4m_1410479e0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) return iFound;
        const T* items = static_cast<const T*>(arArray.data);
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, items[static_cast<uint32_t>(iMid)]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1410479e0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class CombatInventoryItem;
template<class T> class NiPointer { public: T* ptr; };
typedef NiPointer<CombatInventoryItem> SearchKey;
typedef int (*CompareKeys)(const SearchKey&, const SearchKey&);
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const SearchKey& key, const CompareKeys& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace f4m_1410479e0

// @f4 0x141048f70
// CombatObjectT<CombatFormObject,CombatObjectSaveLoadManager,BGSSaveFormBuffer,BGSLoadFormBuffer>::Load<CombatInventoryItem>   combatobject.h:47
namespace f4m_141048f80 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* CombatObjectT_Load(void* apThis);

void CombatObjectT_Load_2(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = CombatObjectT_Load(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace f4m_141048f80

// @f4 0x141048fb0
// QuickSort<NiPointer<CombatInventoryItem>,int (__cdecl*)(NiPointer<CombatInventoryItem> const &,NiPointer<CombatInventoryItem> const &),BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_141048fc0 {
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
}   // namespace f4m_141048fc0

// @f4 0x141049640
// SortedInsert<NiPointer<CombatInventoryItem>,int (__cdecl*)(NiPointer<CombatInventoryItem> const &,NiPointer<CombatInventoryItem> const &),BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_141049650 {
class SortedArray;
struct ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry& left, const ArrayEntry& right);

extern int32_t FindFirstGreaterEqualSorted_3(const SortedArray* entries, const ArrayEntry& entry, EntryCompare const& compare);
extern void BSTArray_Insert_3(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_3(SortedArray* entries, const ArrayEntry& entry, EntryCompare const& compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_3(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert_3(entries, index, entry);
    return index;
}
}   // namespace f4m_141049650

// @f4 0x141049850
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141049860 {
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
PointerEntryArray* BSTArray_ctor_4(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_141049860

// @f4 0x1410498b0
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1410498c0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_5(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_1410498c0

// @f4 0x14104a180
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14104a190 {
struct RefBase_14104a190 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_14104a190 { RefBase_14104a190* obj; };

struct ScrapArr_14104a190 {
    Elem_14104a190* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_2();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_14104a190::BSTArray_dtor_2() {
    Elem_14104a190* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_14104a190

// @f4 0x14104acb0
// NiPointer<CombatInventoryItem>::`scalar deleting destructor'
namespace f4m_14104acc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* NiPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14104acc0

// @f4 0x14104ae90
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14104aea0 {
struct NiPointerCombatInventoryItem;  // NiPointer<CombatInventoryItem>

// BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>
struct NiPointerCombatInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerCombatInventoryItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<CombatInventoryItem>) */);
}
}   // namespace f4m_14104aea0

// @f4 0x14104b1b0
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14104b1c0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class CombatInventoryItem : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>
struct NiPointerCombatInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: releases every item; frees the block too when freeMemory is set.
void NiPointerCombatInventoryItemArray::Clear(bool freeMemory)
{
    if (data) {
        NiPointer<CombatInventoryItem>* items = (NiPointer<CombatInventoryItem>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<CombatInventoryItem>();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14104b1c0

// @f4 0x14104b690
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14104b6a0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_14104b6a0

// @f4 0x14104bdf0
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14104be00 {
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
    BSTArrayBase_InitialReserve(&base, functor, count, 8);
}
}   // namespace f4m_14104be00

// @f4 0x14104bfa0
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_14104bfb0 {
struct RefCountedObject
{
    const void* const* vtable;
    long refCount;
};

struct RefPointer
{
    RefCountedObject* object;

    RefPointer(const RefPointer& other) : object(other.object)
    {
        Attach(other.object);
    }

    void Attach(RefCountedObject* incoming)
    {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        object = incoming;
    }
};

struct RefPointerArrayBase : BSTArrayBase
{
    bool BSTArrayBase_InsertUninitialized(IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);
};

struct RefPointerArray : BSTArrayHeapAllocator, RefPointerArrayBase
{
    bool BSTArray_Insert_3(uint32_t index, const RefPointer& item);
};

bool RefPointerArray::BSTArray_Insert_3(uint32_t index, const RefPointer& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    bool inserted = BSTArrayBase_InsertUninitialized(functor, data, capacity, index, sizeof(RefPointer));
    if (inserted)
        new (static_cast<RefPointer*>(data) + index) RefPointer(item);
    return inserted;
}
}   // namespace f4m_14104bfb0

// @f4 0x14104c1c0
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_14104c1d0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_3(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_3(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_14104c1d0

// @f4 0x14104c270
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14104c280 {
struct NiPointerCombatInventoryItem;  // NiPointer<CombatInventoryItem>

// BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>
struct NiPointerCombatInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerCombatInventoryItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<CombatInventoryItem>) */);
}
}   // namespace f4m_14104c280

// @f4 0x14104c880
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14104c890 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class CombatInventoryItem : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>
struct NiPointerCombatInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x14104c890
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerCombatInventoryItemArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<CombatInventoryItem>* items = (NiPointer<CombatInventoryItem>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<CombatInventoryItem>();
            }
            size = 0;
        }
    } else {
        NiPointer<CombatInventoryItem>* items = (NiPointer<CombatInventoryItem>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<CombatInventoryItem>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<CombatInventoryItem>));
        size -= count;
    }
}
}   // namespace f4m_14104c890

// @f4 0x14104cb60
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_14104cb70 {
class CombatInventoryItem;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14104cb70
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<CombatInventoryItem> > BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<CombatInventoryItem> >);
}   // namespace f4m_14104cb70

// @f4 0x14104cc90
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_14104cca0 {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr_14104cca0 {
    ~SmartPtr_14104cca0()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr_14104cca0* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr_14104cca0* ptr;
};

struct SmartPtrArray {
    Iterator BSTArray_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr_14104cca0* Data() { return static_cast<SmartPtr_14104cca0*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::BSTArray_RemoveFast(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr_14104cca0();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr_14104cca0));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14104cca0

// @f4 0x14104cd50
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14104cd60 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_14104cd60 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_RemoveFast_2(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_14104cd60::BSTArray_RemoveFast_2(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_14104cd60

// @f4 0x14104d3c0
// BSTArray<NiPointer<CombatInventoryItem>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14104d3d0 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class CombatInventoryItem : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x14104d3d0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<CombatInventoryItem> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_14104d3d0

// @f4 0x142ab90f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab9100 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab9100

// @f4 0x142ab9130
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab9140 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab9140

// @f4 0x142ab9150
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab9160 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab9160
