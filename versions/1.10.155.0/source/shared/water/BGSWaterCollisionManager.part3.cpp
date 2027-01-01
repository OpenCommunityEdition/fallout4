#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <memory>
#include <stdint.h>
#include "BSTArray_inst.h"
#include <type_traits>
#include <new>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x1407d9820
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:606
namespace f4m_1407d9830 {
struct ScatterTableEntry1407d9830
{
    uint32_t key;
    ScatterTableEntry1407d9830* next;
};

struct ScatterTable1407d9830
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1407d9830* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1407d9830(ScatterTable1407d9830* table, ScatterTableEntry1407d9830* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1407d9830* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1407d9830* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1407d9830* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1407d9830

// @f4 0x1407d9910
// Find<BGSWaterCollisionManager::RefInWater *,bool __cdecl(BGSWaterCollisionManager::RefInWater const *,hknpBodyId),BSTArrayHeapAllocator,hknpBodyId>   bstarrayalg.h:197
namespace f4m_1407d9920 {
// Finds, from a start index on, the first element of an array that a test function accepts for a given value, and
// answers its index (-1 when there is none). Here: the water collision manager's references in water, tested
// against a physics body id.
// Names from the PDB (src: PDB 1.10.155): the Find template, QBuffer, BGSWaterCollisionManager::RefInWater, hknpBodyId and its
// handle value; the array is a private stand-in over include/ BSTArray.h until the BSTArray template arrives.

// src: PDB 1.10.155 (a Havok physics body handle)
struct hknpBodyId
{
    uint32_t m_value;
};

// src: PDB 1.10.155
class BGSWaterCollisionManager
{
public:
    class RefInWater;
};

// BSTArray<T, Allocator>: only what this function reads.
template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    const T* QBuffer() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t index) const { return QBuffer()[index]; }
};

// src: PDB 1.10.155 (function template name)
template <class T, class Function, class Allocator, class Key>
uint32_t Find(const BSTArray<T, Allocator>& array, const Key& value, uint32_t startIndex, Function* test)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = array.QSize();
    for (uint32_t i = startIndex; i < count && index == static_cast<uint32_t>(-1); ++i)
    {
        if (test(array[i], value))
            index = i;
    }
    return index;
}

template uint32_t Find<BGSWaterCollisionManager::RefInWater*,
                       bool(const BGSWaterCollisionManager::RefInWater*, hknpBodyId), BSTArrayHeapAllocator,
                       hknpBodyId>(const BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>& array,
                                   const hknpBodyId& value, uint32_t startIndex,
                                   bool (*test)(const BGSWaterCollisionManager::RefInWater*, hknpBodyId));
}   // namespace f4m_1407d9920

// @f4 0x1407d9e40
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1407d9e50 {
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
}   // namespace f4m_1407d9e50

// @f4 0x1407da0f0
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::~BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407da100 {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSWaterCollisionManager_RefInWaterPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1407da100

// @f4 0x1407da710
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1407da720 {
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
}   // namespace f4m_1407da720

// @f4 0x1407da860
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1407da870 {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSWaterCollisionManager_RefInWaterPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSWaterCollisionManager_RefInWater*));
}
}   // namespace f4m_1407da870

// @f4 0x1407da8a0
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407da8b0 {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSWaterCollisionManager_RefInWaterPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407da8b0

// @f4 0x1407da980
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1133
namespace f4m_1407da990 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace f4m_1407da990

// @f4 0x1407daad0
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1407daae0 {
struct BGSWaterCollisionManager_RefInWater;  // BGSWaterCollisionManager::RefInWater

// BSTArray<BGSWaterCollisionManager::RefInWater*, BSTArrayHeapAllocator>
struct BGSWaterCollisionManager_RefInWaterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSWaterCollisionManager_RefInWaterPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSWaterCollisionManager_RefInWater*));
}
}   // namespace f4m_1407daae0

// @f4 0x1407daba0
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:691
namespace f4m_1407dabb0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, entries, count, key, &removed);
}
}   // namespace f4m_1407dabb0

// @f4 0x1407dac90
// BSTSetBase<BSTSetTraits<hknpBodyId,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_1407daca0 {
struct UnkMap_1407daca0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1407daca0
{
    uint64_t unk00;
    UnkMap_1407daca0 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1407daca0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTSetBase_RemoveElement(UnkOwner_1407daca0* a_this, const uint32_t* a_key)
{
    UnkMap_1407daca0* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1407daca0

// @f4 0x1407dace0
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1407dacf0 {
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
}   // namespace f4m_1407dacf0

// @f4 0x1407dad40
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1159
namespace f4m_1407dad50 {
struct UnkMap_1407dad50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1407dad50* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_1407dad50* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1407dad50

// @f4 0x1407db230
// BSTArray<BGSWaterCollisionManager::RefInWater *,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_1407db240 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1407db240

// @f4 0x1407db420
// hkRefPtr<hknpMotionPropertiesLibrary>::val   hkrefptr.inl:127
namespace f4m_1407db430 {
// Holds the pointer this accessor returns.
struct Holder_1407db430
{
    void* value; // 00
};

// Returns the held pointer.
void* hkRefPtr_val(Holder_1407db430* self)
{
    return self->value;
}
}   // namespace f4m_1407db430

// @f4 0x1407db430
// hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>::value   hkhandle.h:67
namespace f4m_1407db440 {
// Holds the word this accessor returns.
struct Holder_1407db440
{
    uint16_t value; // 00
};

// Returns the held word.
uint16_t hkHandle_value(Holder_1407db440* self)
{
    return self->value;
}
}   // namespace f4m_1407db440
