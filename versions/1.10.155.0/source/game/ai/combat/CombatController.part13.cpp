#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Actor.h"
#include "BSTArray_inst.h"
#include <new>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSPathingLocation.h"
#include "AITimer.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include <string.h>
#include "BSTSmallArrayHeapAllocator_48.h"
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x1408a3cd0
// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator>::Add<CombatArea *>   bstarray.inl:629
namespace f4m_1408a3ce0 {
// A reference-counted object: the count at +8.
struct RefCounted
{
	void* m_vtable00;
	volatile long m_refCount;
};

// A counted pointer: taking the object adds a reference.
struct CountedPtr
{
	CountedPtr(RefCounted* a_object) : m_object(a_object)
	{
		if (m_object)
			_InterlockedIncrement(&m_object->m_refCount);
	}

	RefCounted* m_object;
};

// A BSTArray of counted pointers.
struct CountedPtrArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	uint32_t BSTArray_Add_3(RefCounted* a_object);
};

// Appends a counted pointer to the object; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t CountedPtrArray::BSTArray_Add_3(RefCounted* a_object)
{
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
	uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(CountedPtr));
	if (index != 0xFFFFFFFF)
		new (static_cast<CountedPtr*>(allocator.data) + index) CountedPtr(a_object);
	return index;
}
}   // namespace f4m_1408a3ce0

// @f4 0x1408a3d40
// BSTArray<NiPointer<CombatObject>,BSTArrayHeapAllocator>::Add<CombatObject *>   bstarray.inl:629
namespace f4m_1408a3d50 {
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
unsigned int BSTArray_Add_4(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1408a3d50

// @f4 0x1408a4480
// Find<CombatAimController *,ArrayEqualFunctor<CombatAimController *,CombatAimController *>,BSTArrayHeapAllocator,CombatAimController *>   bstarrayalg.h:197
namespace f4m_1408a4490 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_f(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a4490

// @f4 0x1408a4650
// Find<CombatAimController *,BSTArrayHeapAllocator,CombatAimController *>   bstarrayalg.h:220
namespace f4m_1408a4660 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_5(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a4660

// @f4 0x1408a46a0
// Find<CombatTargetSelector *,ArrayEqualFunctor<CombatTargetSelector *,CombatTargetSelector *>,BSTArrayHeapAllocator,CombatTargetSelector *>   bstarrayalg.h:197
namespace f4m_1408a46b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_6(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a46b0

// @f4 0x1408a46f0
// Find<CombatViewController *,ArrayEqualFunctor<CombatViewController *,CombatViewController *>,BSTArrayHeapAllocator,CombatViewController *>   bstarrayalg.h:197
namespace f4m_1408a4700 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_7(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a4700

// @f4 0x1408a4740
// Find<CombatViewController *,BSTArrayHeapAllocator,CombatViewController *>   bstarrayalg.h:220
namespace f4m_1408a4750 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_8(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a4750

// @f4 0x1408a4790
// Find<NiPointer<CombatArea>,ArrayEqualFunctor<NiPointer<CombatArea>,CombatArea *>,BSTArrayHeapAllocator,CombatArea *>   bstarrayalg.h:197
namespace f4m_1408a47a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_9(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a47a0

// @f4 0x1408a48d0
// Find<NiPointer<CombatArea>,BSTArrayHeapAllocator,CombatArea *>   bstarrayalg.h:220
namespace f4m_1408a48e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_11(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a48e0

// @f4 0x1408a4920
// Find<NiPointer<CombatObject>,ArrayEqualFunctor<NiPointer<CombatObject>,CombatObject *>,BSTArrayHeapAllocator,CombatObject *>   bstarrayalg.h:197
namespace f4m_1408a4930 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_12(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1408a4930

// @f4 0x1408a6300
// QuickSort<CombatTargetSelector *,int (__cdecl*)(CombatTargetSelector const *,CombatTargetSelector const *),BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_1408a6310 {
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
}   // namespace f4m_1408a6310

// @f4 0x1408a63a0
// RemoveFirstEqual<CombatAimController *,ArrayEqualFunctor<CombatAimController *,CombatAimController *>,BSTArrayHeapAllocator,CombatAimController *>   bstarrayalg.h:409
namespace f4m_1408a63b0 {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool RemoveFirstEqual_4(ListedItemArray* array, ListedItem* const* item)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(array->data)[i] == *item) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (array->data) {
                array->size = 0;
            }
        } else {
            array->MoveItems(array->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --array->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1408a63b0

// @f4 0x1408a6440
// RemoveFirstEqual<CombatAimController *,BSTArrayHeapAllocator,CombatAimController *>   bstarrayalg.h:417
namespace f4m_1408a6450 {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool RemoveFirstEqual_2(ListedItemArray* array, ListedItem* const* item)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(array->data)[i] == *item) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (array->data) {
                array->size = 0;
            }
        } else {
            array->MoveItems(array->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --array->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1408a6450

// @f4 0x1408a64e0
// RemoveFirstEqual<CombatTargetSelector *,ArrayEqualFunctor<CombatTargetSelector *,CombatTargetSelector *>,BSTArrayHeapAllocator,CombatTargetSelector *>   bstarrayalg.h:409
namespace f4m_1408a64f0 {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool RemoveFirstEqual_5(ListedItemArray* array, ListedItem* const* item)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(array->data)[i] == *item) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (array->data) {
                array->size = 0;
            }
        } else {
            array->MoveItems(array->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --array->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1408a64f0

// @f4 0x1408a6580
// RemoveFirstEqual<CombatTargetSelector *,BSTArrayHeapAllocator,CombatTargetSelector *>   bstarrayalg.h:417
namespace f4m_1408a6590 {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool RemoveFirstEqual_f(ListedItemArray* array, ListedItem* const* item)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(array->data)[i] == *item) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (array->data) {
                array->size = 0;
            }
        } else {
            array->MoveItems(array->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --array->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1408a6590

// @f4 0x1408a6620
// RemoveFirstEqual<CombatViewController *,ArrayEqualFunctor<CombatViewController *,CombatViewController *>,BSTArrayHeapAllocator,CombatViewController *>   bstarrayalg.h:409
namespace f4m_1408a6630 {
class ListedItem;

// A BSTArray of item pointers on the engine heap.
struct ListedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::Remove, one instance of the template). Removes the first occurrence of the
// item, keeping the order of the rest; returns whether it was there.
bool RemoveFirstEqual_6(ListedItemArray* array, ListedItem* const* item)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (static_cast<ListedItem**>(array->data)[i] == *item) {
            index = i;
        }
    }
    if (index != static_cast<uint32_t>(-1)) {
        if (count == 1) {
            if (array->data) {
                array->size = 0;
            }
        } else {
            array->MoveItems(array->data, index, index + 1, count - index - 1, sizeof(ListedItem*));
            --array->size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1408a6630

// @f4 0x1408a66c0
// RemoveFirstEqual<CombatViewController *,BSTArrayHeapAllocator,CombatViewController *>   bstarrayalg.h:417
namespace f4m_1408a66d0 {
struct PathNode;

struct NodeArray
{
    PathNode** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void BSTArrayBase_MoveItems(uint32_t* count, PathNode** entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t stride);

bool RemoveFirstEqual_3(NodeArray* nodes, PathNode* const& target)
{
    uint32_t& count = nodes->count;
    const uint32_t length = count;
    int32_t found = -1;
    uint32_t index = 0;
    if (length)
    {
        size_t byteOffset = 0;
        do
        {
            if (found != -1)
                break;
            PathNode* const* entry = reinterpret_cast<PathNode* const*>(
                reinterpret_cast<const uint8_t*>(nodes->entries) + byteOffset);
            if (*entry == target)
                found = index;
            ++index;
            byteOffset += sizeof(PathNode*);
        } while (index < length);

        if (found != -1)
        {
            if (length == 1)
            {
                if (nodes->entries)
                    count = 0;
            }
            else
            {
                BSTArrayBase_MoveItems(&count, nodes->entries, found, found + 1,
                              length - found - 1, sizeof(PathNode*));
                --count;
            }
        }
    }
    return found != -1;
}
}   // namespace f4m_1408a66d0

// @f4 0x1408a6760
// RemoveFirstEqual<NiPointer<CombatObject>,ArrayEqualFunctor<NiPointer<CombatObject>,CombatObject *>,BSTArrayHeapAllocator,CombatObject *>   bstarrayalg.h:409
namespace f4m_1408a6770 {
// RemoveFirstEqual_7: removes the first element equal to the given pointer from a pointer array;
// returns whether one was found.

struct PointerBSTArray
{
    bool RemoveFirstEqual_7(void* const* a_item);
    void BSTArray_Remove(uint32_t a_index, uint32_t a_count);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool PointerBSTArray::RemoveFirstEqual_7(void* const* a_item)
{
    int found = -1;
    for (uint32_t i = 0; i < base.size && found == -1; ++i) {
        if (static_cast<void**>(allocator.data)[i] == *a_item) {
            found = i;
        }
    }
    if (found != -1) {
        BSTArray_Remove(found, 1);
    }
    return found != -1;
}
}   // namespace f4m_1408a6770

// @f4 0x1408a67d0
// RemoveFirstEqual<NiPointer<CombatObject>,BSTArrayHeapAllocator,CombatObject *>   bstarrayalg.h:417
namespace f4m_1408a67e0 {
class CombatObject;

template <class T>
class NiPointer {
public:
    T* m_pObject;

    bool operator==(const T* a_rhs) const {
        return m_pObject == a_rhs;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() const { return (T*)this->data; }
    T& operator[](uint32_t aIndex) { return GetData()[aIndex]; }
    const T& operator[](uint32_t aIndex) const { return GetData()[aIndex]; }

    void Remove(uint32_t aIndex, uint32_t aCount);
};

// src: PC_PDB_2019 0x1408a67e0
template <class T, class Allocator, class U>
bool RemoveFirstEqual(BSTArray<T, Allocator>& arArray, const U& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arArray[i] == arValue) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        arArray.Remove(index, 1);
    }
    return index != (uint32_t)-1;
}

template bool RemoveFirstEqual<NiPointer<CombatObject>, BSTArrayHeapAllocator, CombatObject*>(
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>&, CombatObject* const&);
}   // namespace f4m_1408a67e0

// @f4 0x1408a7410
// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1408a7420 {
struct RefBase_1408a7420 {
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

struct Elem_1408a7420 { RefBase_1408a7420* obj; };

struct ScrapArr_1408a7420 {
    Elem_1408a7420* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_4();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1408a7420::BSTArray_dtor_4() {
    Elem_1408a7420* p = data;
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
}   // namespace f4m_1408a7420

// @f4 0x1408a7480
// BSTArray<NiPointer<CombatObject>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<CombatObject>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1408a7490 {
struct RefBase_1408a7490 {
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

struct Elem_1408a7490 { RefBase_1408a7490* obj; };

struct ScrapArr_1408a7490 {
    Elem_1408a7490* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_5();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1408a7490::BSTArray_dtor_5() {
    Elem_1408a7490* p = data;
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
}   // namespace f4m_1408a7490

// @f4 0x1408a7b20
// NiPointer<CombatArea>::operator=   nismartpointer.h:155
namespace f4m_1408a7b30 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_op_assign(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408a7b30

// @f4 0x1408a7b60
// NiPointer<CombatObject>::operator=   nismartpointer.h:155
namespace f4m_1408a7b70 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_op_assign_2(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_1408a7b70

// @f4 0x1408a8140
// NiPointer<CombatArea>::`scalar deleting destructor'
namespace f4m_1408a8150 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
NiPointer* NiPointer_scalar_deleting_destructor(NiPointer* holder, uint32_t flags)
{
    NiRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1408a8150

// @f4 0x1408a81b0
// NiPointer<CombatObject>::`scalar deleting destructor'
namespace f4m_1408a81c0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
NiPointer* NiPointer_scalar_deleting_destructor_2(NiPointer* holder, uint32_t flags)
{
    NiRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1408a81c0

// @f4 0x1408a8760
// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1408a8770 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_4(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1408a8770

// @f4 0x1408a87a0
// BSTArray<NiPointer<CombatObject>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1408a87b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_5(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1408a87b0

// @f4 0x1408a89d0
// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1408a89e0 {
// Reference-counted combat area: vtable at offset 0, intrusive count at offset 8 // src: PDB 1.10.155
struct CombatArea
{
    virtual void FirstVirtual() {}
    virtual void ReleaseRef() {}
    long uiRefCount;
};

// BSTArrayHeapAllocator::Deallocate // src: PDB 1.10.155
struct CombatAreaArray;
void BSTArrayHeapAllocator_Deallocate(CombatAreaArray* apArray);

// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct CombatAreaArray
{
    CombatArea** pBuffer;
    unsigned __int64 reserved;
    unsigned int iSize;
};

// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator>::Clear // src: PDB 1.10.155
void BSTArray_Clear(CombatAreaArray* this_, bool abFreeMemory)
{
    CombatArea** pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                CombatArea* pObject = *pBuffer;
                if (pObject != nullptr)
                {
                    long oldCount = _InterlockedDecrement(&pObject->uiRefCount);
                    if (oldCount == 0)
                        pObject->ReleaseRef();
                }
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this_);
        this_->iSize = 0;
    }
}
}   // namespace f4m_1408a89e0

// @f4 0x1408a8a50
// BSTArray<NiPointer<CombatObject>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1408a8a60 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


// Intrusively reference-counted object (count at +8, DeleteThis in slot 1).
class RefCounted_1408a8a60
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    uint32_t refCount;              // 0x08
};

template <class T>
class SmartPointer_1408a8a60
{
public:
    ~SmartPointer_1408a8a60()
    {
        T* object = pointer;
        if (object && AtomicDecrement((long*)&object->refCount) == 0)
            object->DeleteThis();
    }

    T* pointer;
};

typedef SmartPointer_1408a8a60<RefCounted_1408a8a60> Pointer_1408a8a60;

class PointerArray_1408a8a60 : public BSTArrayHeapAllocator
{
public:
    void BSTArray_Clear_2(bool freeMemory);

    BSTArrayBase base;      // 0x10
};

// Releases every element, optionally frees the block, and empties the array.
void PointerArray_1408a8a60::BSTArray_Clear_2(bool freeMemory)
{
    Pointer_1408a8a60* element = (Pointer_1408a8a60*)data;
    if (element)
    {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            element[i].~Pointer_1408a8a60();
        if (freeMemory)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1408a8a60

// @f4 0x1408a8bc0
// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1408a8bd0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*> construct range, one instance of the template). Value-initializes count items
// from index start (null pointers).
void BSTArray_ConstructDefaultItems_4(PointerArray* array, uint32_t start, uint32_t count)
{
    void** items = static_cast<void**>(array->data) + start;
    for (uint32_t i = 0; i < count; ++i) {
        new (&items[i]) void*();
    }
}
}   // namespace f4m_1408a8bd0

// @f4 0x1408a8bf0
// BSTArray<NiPointer<CombatObject>,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1408a8c00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*> construct range, one instance of the template). Value-initializes count items
// from index start (null pointers).
void BSTArray_ConstructDefaultItems_5(PointerArray* array, uint32_t start, uint32_t count)
{
    void** items = static_cast<void**>(array->data) + start;
    for (uint32_t i = 0; i < count; ++i) {
        new (&items[i]) void*();
    }
}
}   // namespace f4m_1408a8c00

// @f4 0x1408a8db0
// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1408a8dc0 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedSlotObject {
public:
    virtual ~CountedSlotObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A slot holding a counted reference; destroying it releases the reference.
struct CountedSlot {
    ~CountedSlot()
    {
        CountedSlotObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    CountedSlotObject* object;  // 00
};

// src: reasoned name. An array of counted references whose block is at +0.
struct CountedSlotArray {
    CountedSlot* data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, each one
// releasing its reference).
void BSTArray_DestructItems(CountedSlotArray* array, uint32_t index, uint32_t count)
{
    CountedSlot* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            slot->~CountedSlot();
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_1408a8dc0

// @f4 0x1408a8e00
// BSTArray<NiPointer<CombatObject>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1408a8e10 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedSlotObject {
public:
    virtual ~CountedSlotObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A slot holding a counted reference; destroying it releases the reference.
struct CountedSlot {
    ~CountedSlot()
    {
        CountedSlotObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    CountedSlotObject* object;  // 00
};

// src: reasoned name. An array of counted references whose block is at +0.
struct CountedSlotArray {
    CountedSlot* data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, each one
// releasing its reference).
void BSTArray_DestructItems_2(CountedSlotArray* array, uint32_t index, uint32_t count)
{
    CountedSlot* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            slot->~CountedSlot();
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_1408a8e10

// @f4 0x1408a9320
// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1408a9330 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_4(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1408a9330

// @f4 0x1408a9350
// BSTArray<NiPointer<CombatObject>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1408a9360 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_5(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1408a9360

// @f4 0x1408a9c00
// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1408a9c10 {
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
class CombatArea : public NiRefObject {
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

// BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator>
struct NiPointerCombatAreaArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x1408a9c10
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerCombatAreaArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<CombatArea>* items = (NiPointer<CombatArea>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<CombatArea>();
            }
            size = 0;
        }
    } else {
        NiPointer<CombatArea>* items = (NiPointer<CombatArea>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<CombatArea>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<CombatArea>));
        size -= count;
    }
}
}   // namespace f4m_1408a9c10

// @f4 0x1408a9ce0
// BSTArray<NiPointer<CombatObject>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1408a9cf0 {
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
class CombatObject : public NiRefObject {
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

// BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator>
struct NiPointerCombatObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x1408a9cf0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerCombatObjectArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<CombatObject>* items = (NiPointer<CombatObject>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<CombatObject>();
            }
            size = 0;
        }
    } else {
        NiPointer<CombatObject>* items = (NiPointer<CombatObject>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<CombatObject>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<CombatObject>));
        size -= count;
    }
}
}   // namespace f4m_1408a9cf0

// @f4 0x1408aa3a0
// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1408aa3b0 {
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
class CombatArea : public NiRefObject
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
// src: PC_PDB_2019 0x1408aa3b0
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

template bool BSTArray<NiPointer<CombatArea> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_1408aa3b0

// @f4 0x1408aa4d0
// BSTArray<NiPointer<CombatObject>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1408aa4e0 {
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
class CombatObject : public NiRefObject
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
// src: PC_PDB_2019 0x1408aa4e0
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

template bool BSTArray<NiPointer<CombatObject> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_1408aa4e0
