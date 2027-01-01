#include "f4_common.h"
#include "MemoryManager.h"
#include <type_traits>
#include <stdint.h>
#include <new>
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x1410885d0
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >   nitarray.inl:19
namespace f4m_1410885e0 {
// NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>> (Gamebryo array of 8-byte CombatGroup* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_CombatGroup {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>> (src: RTTI)
extern const void* const DAT_142d63e10[];
// NiTMallocInterface allocation
void* NiMalloc(size_t bytes);

// src: RTTI: constructor of NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>>(maxSize, growBy)
NiTArray_CombatGroup* ConstructNiTArray_CombatGroup(NiTArray_CombatGroup* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142d63e10;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)NiMalloc(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_1410885e0

// @f4 0x141088620
// NiTPrimitiveArray<CombatGroup *>::NiTPrimitiveArray<CombatGroup *>   nitarray.inl:471
namespace f4m_141088630 {
class CombatGroup;

void* NiMalloc(size_t size);

template <class T>
class NiTMallocInterface {};

template <class T, class Allocator>
class NiTArray {
public:
    virtual void Destroy();

    NiTArray(uint16_t initialCapacity, uint16_t growth)
        : capacity(initialCapacity), firstFree(0), size(0), growBy(growth)
    {
        if (initialCapacity)
            entries = static_cast<T*>(NiMalloc(size_t(initialCapacity) * sizeof(T)));
        else
            entries = 0;
    }

    T* entries;
    uint16_t capacity;
    uint16_t firstFree;
    uint16_t size;
    uint16_t growBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    virtual void Destroy();

    NiTPrimitiveArray(uint16_t capacity, uint16_t growBy)
        : NiTArray<T, NiTMallocInterface<T> >(capacity, growBy) {}

    NiTPrimitiveArray* NiTPrimitiveArray_ctor(uint16_t capacity, uint16_t growBy);
};

template <>
NiTPrimitiveArray<CombatGroup*>*
NiTPrimitiveArray<CombatGroup*>::NiTPrimitiveArray_ctor(uint16_t capacity, uint16_t growth)
{
    this->NiTPrimitiveArray::NiTPrimitiveArray(capacity, growth);
    return this;
}
}   // namespace f4m_141088630

// @f4 0x141088b20
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::`scalar deleting destructor'
namespace f4m_141088b30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d63e10;

struct ArrayObject {
    void* vtable;
    void* items;
};

void NiFree_f(void* memory);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* NiTArray_scalar_deleting_destructor(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142d63e10;
    NiFree_f(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141088b30

// @f4 0x141088b90
// NiTPrimitiveArray<CombatGroup *>::`scalar deleting destructor'
namespace f4m_141088ba0 {
// src: RTTI (the vftable ??_7?$NiTArray@PEAVCombatGroup@@V?$NiTMallocInterface@PEAVCombatGroup@@@@@@6B@).
// NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>> teardown entry point (virtual slot 0).
class CombatGroup;

template <class T> class NiTMallocInterface {};

template <class T, class Allocator>
class NiTArray {
public:
    NiTArray(unsigned int destroy);
    virtual ~NiTArray() {}

    void* m_pBase;
};

// The array's block is released with the engine's global allocator.
void NiFree(void* p);

// A lazily initialized, shared bookkeeping object and its initialization guard.
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];

extern "C" void MemoryManager_UpdateInitState(void* object, void* guard);
extern "C" void MemoryManager_Deallocate(void* object, void* array, int count);

// src: RTTI — NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*>>.
template <class T, class Allocator>
NiTArray<T, Allocator>::NiTArray(unsigned int destroy) {
    // Release the element block first; the low bit of the flag selects the
    // additional bookkeeping pass over the array.
    NiFree(m_pBase);
    if (destroy & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}

template class NiTArray<CombatGroup*, NiTMallocInterface<CombatGroup*> >;
}   // namespace f4m_141088ba0

// @f4 0x141088f50
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::AddFirstEmpty   nitarray.inl:209
namespace f4m_141088f60 {
// A sparse table of pointer slots: dense storage, a used extent, a live count
// and a growth step.  src: reasoned name
struct SlotTable
{
    void* m_pUnknown;       // +0x00
    void** m_pSlots;        // +0x08
    uint16_t m_uiCapacity;  // +0x10
    uint16_t m_uiSize;      // +0x12
    uint16_t m_uiCount;     // +0x14
    uint16_t m_uiGrow;      // +0x16
};

extern "C" void NiTArray_SetSize(SlotTable* self, uint32_t aCount);

// Inserts the pointer into the first free slot, or appends it; returns the
// slot index, or -1 for a null pointer.  src: reasoned name
int SlotTable_Insert(SlotTable* self, void* const& value)
{
    if (!value)
        return -1;

    for (uint16_t i = 0; i < self->m_uiSize; ++i)
    {
        if (!self->m_pSlots[i])
        {
            self->m_pSlots[i] = value;
            ++self->m_uiCount;
            return i;
        }
    }

    uint32_t index = self->m_uiSize;
    if (index >= self->m_uiCapacity)
        NiTArray_SetSize(self, index + self->m_uiGrow);

    if (index >= self->m_uiSize)
    {
        self->m_uiSize = index + 1;
        if (value)
            ++self->m_uiCount;
    }
    else
    {
        if (value)
        {
            if (!self->m_pSlots[index])
                ++self->m_uiCount;
        }
        else
        {
            if (self->m_pSlots[index])
                --self->m_uiCount;
        }
    }

    self->m_pSlots[index] = value;
    return index;
}
}   // namespace f4m_141088f60

// @f4 0x141089270
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::Compact   nitarray.inl:400
namespace f4m_141089280 {
void NiFree(void* p);
void* NiMalloc(size_t bytes);      // NiAlloc

// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray() {}

    void NiTArray_Compact()
    {
        if (usedSize == size)
            return;

        if (usedSize != 0)
        {
            for (uint16_t i = 0, newIndex = 0; i < size; ++i)
            {
                if (base[i] != T(0))
                {
                    if (base[newIndex] != base[i])
                        base[newIndex] = base[i];
                    ++newIndex;
                }
            }
        }
        SetSize(usedSize);
    }

    void SetSize(uint16_t newSize)
    {
        T* saved = base;
        size = newSize;
        maxSize = newSize;
        if (newSize != 0)
        {
            base = (T*)NiMalloc(newSize * sizeof(T));
            for (uint16_t i = 0; i < size; ++i)
                base[i] = saved[i];
        }
        else
        {
            base = 0;
        }
        NiFree(saved);
    }

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

class Item_141089280;

typedef NiTArray<Item_141089280*> NiTArray_141089280;
template class NiTArray<Item_141089280*>;
}   // namespace f4m_141089280

// @f4 0x14108a250
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::SetAt   nitarray.inl:151
namespace f4m_14108a260 {
struct SparsePointerArray
{
    void* allocator;
    void** entries;
    uint16_t capacity;
    uint16_t endIndex;
    uint16_t occupiedCount;
    uint16_t growth;
};

void NiTArray_SetAt(SparsePointerArray* array, uint32_t index, void* const& value)
{
    if (index >= array->endIndex)
    {
        array->endIndex = static_cast<uint16_t>(index + 1);
        if (value)
            ++array->occupiedCount;
    }
    else if (value)
    {
        if (!array->entries[index])
            ++array->occupiedCount;
    }
    else if (array->entries[index])
    {
        --array->occupiedCount;
    }
    array->entries[index] = value;
}
}   // namespace f4m_14108a260

// @f4 0x14108a2c0
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::SetAtGrow   nitarray.inl:189
namespace f4m_14108a2d0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_SetSize(Object* object, uint32_t index);
void NiTArray_SetAt(Object* object, uint32_t index, void* context);

uint32_t NiTArray_SetAtGrow(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        NiTArray_SetSize(object, object->offset + index);
    }
    NiTArray_SetAt(object, index, context);
    return index;
}
}   // namespace f4m_14108a2d0

// @f4 0x14108a3e0
// NiTArray<CombatGroup *,NiTMallocInterface<CombatGroup *> >::SetSize   nitarray.inl:77
namespace f4m_14108a3f0 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* NiMalloc(size_t size);
void NiFree_f(void* memory);

void NiTArray_SetSize(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(NiMalloc(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    NiFree_f(oldData);
}
}   // namespace f4m_14108a3f0
