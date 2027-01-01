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
