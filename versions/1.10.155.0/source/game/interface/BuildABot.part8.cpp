#include "f4_common.h"
#include <windows.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include "TESForm.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <cstring>
#include "BSTArray_inst.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <string.h>
#include <utility>

// @f4 0x1409ee560
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::Add<std::nullptr_t>   bstarray.inl:629
namespace f4m_1409ee570 {
// Append one uninitialised pair-sized element to an engine array and clear it.
// src: reasoned name (engine array append idiom, measured at 0x141041bd0).
struct PairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_5(PairArray* array) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        void** slot = static_cast<void**>(array->allocator.data) + index;
        if (slot) {
            *slot = 0;
        }
    }
    return index;
}
}   // namespace f4m_1409ee570

// @f4 0x1409ee640
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::Add<BGSMod::Attachment::Mod *>   bstarray.inl:629
namespace f4m_1409ee650 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_3(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1409ee650

// @f4 0x1409ee6a0
// AddUnique<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1409ee6b0 {
// src: PC_PDB_2019 0x1409ee6b0

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T, class U>
bool operator==(BSTTuple<T, U> const& lhs, BSTTuple<T, U> const& rhs)
{
    return lhs.first == rhs.first && lhs.second == rhs.second;
}

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

typedef BSTTuple<BGSMod::Attachment::Mod const*, unsigned char> ModIndexPair;
typedef BSTArray<ModIndexPair, BSTArrayHeapAllocator> ModIndexArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
        {
            pEntry->first = arValue.first;
            pEntry->second = arValue.second;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}

template unsigned int AddUnique<ModIndexPair, BSTArrayHeapAllocator>(
    ModIndexArray& arArray, ModIndexPair const& arValue);
}   // namespace f4m_1409ee6b0

// @f4 0x1409ee990
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::CopyTo<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_1409ee9a0 {
class Unknown1409ee9a0Mod;

// A pair of a mod and its index.  src: PC_PDB_2019 0x1409ee9a0 (BSTTuple<const BGSMod::Attachment::Mod*, unsigned char>)
struct Unknown1409ee9a0Tuple {
    Unknown1409ee9a0Tuple(const Unknown1409ee9a0Tuple& other) : first(other.first), second(other.second) {}
    Unknown1409ee9a0Tuple& operator=(const Unknown1409ee9a0Tuple& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    const Unknown1409ee9a0Mod* first;
    uint8_t second;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1409ee9a0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown1409ee9a0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSScrapArray of the tuples.
class Unknown1409ee9a0ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool BSTArray_SetSize(uint32_t auiSize);

    Unknown1409ee9a0Tuple& operator[](uint32_t index) { return static_cast<Unknown1409ee9a0Tuple*>(data)[index]; }
};

// A position in the array.
class Unknown1409ee9a0Iterator {
public:
    explicit Unknown1409ee9a0Iterator(Unknown1409ee9a0Tuple* item) : item(item) {}
    Unknown1409ee9a0Tuple& operator*() const { return *item; }
    Unknown1409ee9a0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1409ee9a0Iterator& other) const { return item != other.item; }

    Unknown1409ee9a0Tuple* item;
};

// A BSTArray of the tuples on the heap allocator.
class Unknown1409ee9a0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1409ee9a0Iterator begin() const
    {
        Unknown1409ee9a0Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown1409ee9a0Tuple*>(data);
        }
        return Unknown1409ee9a0Iterator(first);
    }
    Unknown1409ee9a0Iterator end() const
    {
        Unknown1409ee9a0Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1409ee9a0Tuple*>(data) + size;
        }
        return Unknown1409ee9a0Iterator(last);
    }

    // Copies every tuple of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo(Unknown1409ee9a0ScrapArray& arDestArray) const;
};

bool Unknown1409ee9a0Array::BSTArray_CopyTo(Unknown1409ee9a0ScrapArray& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        arDestArray.BSTArray_SetSize(size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown1409ee9a0Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown1409ee9a0Tuple))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown1409ee9a0Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown1409ee9a0Tuple));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown1409ee9a0Tuple(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1409ee9a0

// @f4 0x1409eec10
// Find<BGSMod::Attachment::Mod const *,ArrayEqualFunctor<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *>,BSTArrayHeapAllocator,BGSMod::Attachment::Mod const *>   bstarrayalg.h:197
namespace f4m_1409eec20 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_2(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409eec20

// @f4 0x1409eec60
// Find<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator,BGSMod::Attachment::Mod const *>   bstarrayalg.h:220
namespace f4m_1409eec70 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_f(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1409eec70

// @f4 0x1409eecf0
// Find<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,ArrayEqualFunctor<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTTuple<BGSMod::Attachment::Mod const *,unsigned char> >,BSTObje   bstarrayalg.h:226
namespace f4m_1409eed00 {
// 16-byte element: a pointer and a byte tag.  src: reasoned layout (both compared)
struct TaggedPointer1409eed00 {
    void* pointer;
    uint8_t tag;
};
// Segmented array: blocks of 32 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block1409eed00 {
    TaggedPointer1409eed00 items[32];
    Block1409eed00* next;
};

struct SegmentIterator1409eed00 {
    TaggedPointer1409eed00* current;
    Block1409eed00* block;

    SegmentIterator1409eed00(TaggedPointer1409eed00* position, Block1409eed00* owner) : current(position), block(owner) {}
    SegmentIterator1409eed00(const SegmentIterator1409eed00& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray1409eed00 {
    void* unk00;
    Block1409eed00* readBlock;
    void* unk10;
    Block1409eed00* lastBlock;
    void* unk20;
    TaggedPointer1409eed00* writeCursor;
    TaggedPointer1409eed00* readCursor;

    inline TaggedPointer1409eed00* Normalize(TaggedPointer1409eed00* position) const
    {
        Block1409eed00* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (TaggedPointer1409eed00*)block->next;
        }
        return position;
    }

    inline SegmentIterator1409eed00 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator1409eed00(Normalize(writeCursor), 0)
                                         : SegmentIterator1409eed00(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedPairArray_IndexOf_1409eed00(SegmentedArray1409eed00* array, const TaggedPointer1409eed00* value)
{
    int index = 0;
    SegmentIterator1409eed00 it = array->Begin();
    TaggedPointer1409eed00* end = array->Normalize(array->writeCursor);
    TaggedPointer1409eed00* current = it.current;
    Block1409eed00* block = it.block;
    while (current != end) {
        if (current->pointer == value->pointer && current->tag == value->tag)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (TaggedPointer1409eed00*)block;
        }
    }
    return -1;
}
}   // namespace f4m_1409eed00

// @f4 0x1409eedd0
// Find<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,ArrayEqualFunctor<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTTuple<BGSMod::Attachment::Mod const *,unsigned char> >,BSTArra   bstarrayalg.h:197
namespace f4m_1409eede0 {
struct Object;

struct ObjectEntry
{
    Object* object;
    uint8_t kind;

    bool operator==(const ObjectEntry& other) const
    {
        return object == other.object && kind == other.kind;
    }
};

struct ObjectEntryArray
{
    ObjectEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    uint32_t Find_3(const ObjectEntry& key, uint32_t startIndex) const;
};

uint32_t ObjectEntryArray::Find_3(const ObjectEntry& key, uint32_t startIndex) const
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = startIndex; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (entries[index] == key)
            found = index;
    }
    return found;
}
}   // namespace f4m_1409eede0

// @f4 0x1409eee40
// Find<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator,BSTTuple<BGSMod::Attachment::Mod const *,unsigned char> >   bstarrayalg.h:220
namespace f4m_1409eee50 {
struct KeyedFlag {
    uint64_t key;
    uint8_t kind;
};

struct KeyedFlagArray {
    KeyedFlag* data;
    uint64_t unk08;
    uint32_t size;

    int32_t Find_4(const KeyedFlag& item) const;
};

// Index of the entry equal to item (key and kind), or -1.
int32_t KeyedFlagArray::Find_4(const KeyedFlag& item) const {
    int32_t found = -1;
    for (uint32_t i = 0; i < size && found == -1; ++i) {
        if (data[i].key == item.key && data[i].kind == item.kind) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_1409eee50

// @f4 0x1409f1050
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScat   bstscattertable.h:962
namespace f4m_1409f1060 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_3(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1409f1060

// @f4 0x1409f11e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:438
namespace f4m_1409f11f0 {
struct ScatterEntry_1409f11f0 {
    uint32_t key;
    uint8_t value;
    ScatterEntry_1409f11f0* next;

    void Set(const uint32_t& newKey, const uint8_t& newValue, ScatterEntry_1409f11f0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1409f11f0;
extern ScatterEntry_1409f11f0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1409f11f0* table, ScatterEntry_1409f11f0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1409f11f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1409f11f0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1409f11f0* entries, uint32_t hash, const uint32_t* key, const uint8_t* value);
};

bool ScatterTable_1409f11f0::InsertEntry(ScatterEntry_1409f11f0* entries, uint32_t hash, const uint32_t* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1409f11f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1409f11f0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1409f11f0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1409f11f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1409f11f0), entry, sizeof(ScatterEntry_1409f11f0));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1409f11f0

// @f4 0x1409f1710
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1058
namespace f4m_1409f1720 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_1409f1720

// @f4 0x1409f18c0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<BSGeometry>,NiPointer<BSGeometry>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<BSGeometry> >,BSTScatterTableHeapAllocator<BSTScat   bstscattertable.h:1058
namespace f4m_1409f18d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_1409f18d0

// @f4 0x1409f1cb0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1409f1cc0 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* BSTArray_ctor_3(ScrapArray10* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0x10);
    return array;
}
}   // namespace f4m_1409f1cc0

// @f4 0x1409f1d50
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1409f1d60 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries_1409f1d60(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_1409f1d60

// @f4 0x1409f1eb0
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_1409f1ec0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1409f1ec0

// @f4 0x1409f2650
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1409f2660 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1409f2660

// @f4 0x1409f2680
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1409f2690 {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSMod_Attachment_ModUcharArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1409f2690

// @f4 0x1409f2850
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32   bstobjectarena.h:149
namespace f4m_1409f2860 {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_2(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_1409f2860

// @f4 0x1409f2d90
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScat   bstscattertable.h:1024
namespace f4m_1409f2da0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_3(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_2(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1409f2da0

// @f4 0x1409f37e0
// BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_1409f37f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

extern void MemoryManager_UpdateInitState(void*, void*);
extern void MemoryManager_Deallocate(void*, void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1409f37f0 {
public:
    char pad1[8];           // Q4 debt (0x00-0x07)
    uint64_t f08;           // +0x08

    Cls1409f37f0* BSTScatterTableEntry_scalar_deleting_destructor_3(bool flags);
};

Cls1409f37f0* Cls1409f37f0::BSTScatterTableEntry_scalar_deleting_destructor_3(bool flags)
{
    f08 = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1409f37f0

// @f4 0x1409f3ba0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1409f3bb0 {
// BSTTuple<BGSMod::Attachment::Mod*,uchar>
struct BSTTupleBGSMod_Attachment_ModUchar {
    BSTTupleBGSMod_Attachment_ModUchar(const BSTTupleBGSMod_Attachment_ModUchar& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint8_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSScrapArrayAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSMod_Attachment_ModUchar& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSMod_Attachment_ModUcharArrayScrap::Add(const BSTTupleBGSMod_Attachment_ModUchar& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSMod_Attachment_ModUchar));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSMod_Attachment_ModUchar*>(data)[index]) BSTTupleBGSMod_Attachment_ModUchar(item);
    }
    return index;
}
}   // namespace f4m_1409f3bb0

// @f4 0x1409f3c10
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1409f3c20 {
// BSTTuple<BGSMod::Attachment::Mod*,uchar>
struct BSTTupleBGSMod_Attachment_ModUchar {
    BSTTupleBGSMod_Attachment_ModUchar(const BSTTupleBGSMod_Attachment_ModUchar& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint8_t value1;
};

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSMod_Attachment_ModUchar& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSMod_Attachment_ModUcharArray::Add(const BSTTupleBGSMod_Attachment_ModUchar& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSMod_Attachment_ModUchar));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSMod_Attachment_ModUchar*>(data)[index]) BSTTupleBGSMod_Attachment_ModUchar(item);
    }
    return index;
}
}   // namespace f4m_1409f3c20

// @f4 0x1409f3cb0
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_1409f3cc0 {
// src: reasoned name. A word and a byte.
struct WordAndByte {
    void* word;    // 00
    uint8_t byte;  // 08
};

// src: reasoned name. A table with a count at +0x38.
struct CountedSlotTable {
    char unk00[0x38];
    int32_t count;  // 38
};

WordAndByte* BSTObjectArena_Reserve_3(CountedSlotTable* table);  // the slot to fill (null when none)

// src: reasoned name. Copies the value into the table's slot, if any; returns the last index.
int32_t BSTObjectArena_Add_4(CountedSlotTable* table, const WordAndByte* value)
{
    WordAndByte* slot = BSTObjectArena_Reserve_3(table);
    if (slot) {
        slot->word = value->word;
        slot->byte = value->byte;
    }
    return table->count - 1;
}
}   // namespace f4m_1409f3cc0

// @f4 0x1409f3de0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1409f3df0 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_4(ScrapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_1409f3df0

// @f4 0x1409f3e20
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1409f3e30 {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_5(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_1409f3e30

// @f4 0x1409f3f00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_1409f3f10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1409f3f10

// @f4 0x1409f4010
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_1409f4020 {
// src: reasoned name. A block of a chunked queue: 0x200 bytes of items, then the link to the next block.
struct QueueBlock200 {
    char items[0x200];    // 000
    QueueBlock200* next;  // 200
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition200 {
    QueuePosition200(char* item, QueueBlock200* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock200* block;  // 08
};

// src: reasoned name. A chunked queue of 0x200-byte blocks.
struct ChunkedQueue200 {
    void* unk00;           // 00
    QueueBlock200* first;  // 08
    void* unk10;           // 10
    QueueBlock200* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue200Reader_1409f4020 : public ChunkedQueue200 {
public:
    QueuePosition200 BSTObjectArena_Begin_2();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition200 ChunkedQueue200Reader_1409f4020::BSTObjectArena_Begin_2()
{
    return writePosition == readPosition ? QueuePosition200(ReadStart(), 0)
                                         : QueuePosition200(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f4020

// @f4 0x1409f4280
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1409f4290 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1409f4290

// @f4 0x1409f42b0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1409f42c0 {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSMod_Attachment_ModUcharArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409f42c0

// @f4 0x1409f4430
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_1409f4440 {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_2(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1409f4440

// @f4 0x1409f4b90
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_1409f4ba0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1409f4ba0

// @f4 0x1409f4c90
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1409f4ca0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1409f4ca0

// @f4 0x1409f4ce0
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::End   bstobjectarena.h:535
namespace f4m_1409f4cf0 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200_1409f4cf0(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_1409f4cf0

// @f4 0x1409f4dd0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScat   bstscattertable.h:1340
namespace f4m_1409f4de0 {
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends_1409f4de0 : public ScatterTable10 {
public:
    ScatterIterator10 BSTScatterTableBase_EndImpl_2();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends_1409f4de0::BSTScatterTableBase_EndImpl_2()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}
}   // namespace f4m_1409f4de0

// @f4 0x1409f4e90
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTSc   bstscattertable.h:301
namespace f4m_1409f4ea0 {
namespace BGSMod { namespace Attachment { class Mod; } }

struct BSTSetKeyValuePolicy {};

template <class T>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Policy>
struct BSTScatterTableEntry {
    Key key;
    BSTScatterTableEntry* next;
};

template <class T>
struct BSTScatterTableHeapAllocator {};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Entry Entry;

    Entry const* GetAt(Entry const* apTable, unsigned int aHashValue,
                       BGSMod::Attachment::Mod const* const& aKey) const;
};

template <class KeyT, class ValueT, class Policy, class HashPolicy, class Allocator, unsigned int Buckets>
struct BSTScatterTableTraits {
    typedef KeyT Key;
    typedef ValueT Value;
    typedef BSTScatterTableEntry<KeyT, ValueT, Policy> Entry;
};

// src: PC_PDB_2019 0x1409f4ea0
BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> const*
BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> >, 8> >::GetAt(
    BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> const* apTable,
    unsigned int aHashValue,
    BGSMod::Attachment::Mod const* const& aKey) const
{
    typedef BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> Entry;

    Entry const* result = nullptr;
    BSTScatterTableKernel const* table = this;
    if (apTable) {
        uint64_t index = (uint64_t)(*(uint32_t*)((uint8_t*)table + 4) - 1) & (uint64_t)aHashValue;
        Entry const* entry = apTable + index;
        if (entry && entry->next) {
            BGSMod::Attachment::Mod const* key = aKey;
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != *(Entry const**)((uint8_t*)table + 0x10));
        }
    }
    return result;
}
}   // namespace f4m_1409f4ea0

// @f4 0x1409f4f70
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScat   bstscattertable.h:1133
namespace f4m_1409f4f80 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _1409f4f80_Entry {
    uint64_t val;
    _1409f4f80_Entry* next;
};

struct _1409f4f80_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _1409f4f80_Entry* sentinel;
    uint64_t f18;
    _1409f4f80_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_1409f4f80(const uint64_t* key, uint64_t* out);
};

bool _1409f4f80_Table::Find_1409f4f80(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    BSCRC32_GenerateCRC_2(&h, *key, 0);
    _1409f4f80_Entry* found = 0;
    if (entries) {
        _1409f4f80_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_1409f4f80

// @f4 0x1409f5170
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTSc   bstscattertable.h:236
namespace f4m_1409f5180 {
struct HashEntry_1409f5180
{
    uint64_t value;     // 00
    HashEntry_1409f5180* next;    // 08
};

struct HashTable_1409f5180
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1409f5180* BSTScatterTableKernel_GetNewEntry_3(HashTable_1409f5180* table, HashEntry_1409f5180* entries)
{
    HashEntry_1409f5180* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1409f5180* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1409f5180

// @f4 0x1409f5230
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTSc   bstscattertable.h:171
namespace f4m_1409f5240 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1409f5240 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1409f5240(const Entry_1409f5240* a_it, const Entry_1409f5240* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1409f5240* BSTScatterTableKernel_GetOccupied_2(Entry_1409f5240* a_begin, Entry_1409f5240* a_end)
{
    while (IsEmpty_1409f5240(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1409f5240

// @f4 0x1409f54b0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1409f54c0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_1409f54c0

// @f4 0x1409f54f0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1409f5500 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x10 bytes
// through a temporary heap-allocator functor.
void BSTArray_InitialReserve_2(HeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x10);
}
}   // namespace f4m_1409f5500

// @f4 0x1409f5690
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_1409f56a0 {
namespace BGSMod
{
namespace Attachment
{
struct Mod; // src: PDB 1.10.155
}
}

class ScrapHeap; // src: PDB 1.10.155

// BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>  // src: PDB 1.10.155
struct ModAttachmentTuple
{
    const BGSMod::Attachment::Mod* First;
    unsigned char Second;
};

// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ModAttachmentTupleArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapArrayAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::InsertUninitialized  // src: PDB 1.10.155
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* pBase, ScrapArrayAllocatorFunctor* pFunctor, void* pBuffer, uint32_t uiAllocSize, uint32_t uiIndex, uint32_t uiItemSize);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::Insert  // src: PDB 1.10.155
bool BSTArray_Insert_2(ModAttachmentTupleArray* pArray, uint32_t uiIndex, const ModAttachmentTuple* pValue)
{
    uint32_t uiAllocSize = pArray->allocator.capacity;
    void* pBuffer = pArray->allocator.data;
    ScrapArrayAllocatorFunctor functor;
    functor.__vftable = (const void*)DAT_142c49db8;
    functor.pAllocator = &pArray->allocator;
    bool result = BSTArrayBase_InsertUninitialized(&pArray->base, &functor, pBuffer, uiAllocSize, uiIndex, 0x10u);
    if (result)
    {
        ModAttachmentTuple* pDest = &((ModAttachmentTuple*)pArray->allocator.data)[uiIndex];
        if (pDest != nullptr)
        {
            pDest->First = pValue->First;
            pDest->Second = pValue->Second;
        }
    }
    return result;
}
}   // namespace f4m_1409f56a0

// @f4 0x1409f5750
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_1409f5760 {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x10-byte items, passing the current block and capacity with a scrap-allocator functor.
void BSTArray_InsertUninitialized_2(ScrapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x10);
}
}   // namespace f4m_1409f5760

// @f4 0x1409f5790
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1409f57a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1409f57a0

// @f4 0x1409f57c0
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1409f57d0 {
struct ScratchHeap;
struct RecordBuffer;

struct ArrayState
{
    uint32_t count;
};

struct ScratchArrayStorage
{
    ScratchHeap* heap;
    RecordBuffer* buffer;
    uint32_t capacity;
};

struct RecordArray : ScratchArrayStorage
{
    ArrayState state;
};

int BSTArrayBase_MoveItems(ArrayState* state, RecordBuffer* buffer, uint32_t destinationIndex,
                    uint32_t sourceIndex, uint32_t count, uint32_t elementSize);

int BSTArray_MoveItems_2(RecordArray* array, uint32_t destinationIndex, uint32_t sourceIndex, uint32_t count)
{
    return BSTArrayBase_MoveItems(&array->state, array->buffer, destinationIndex, sourceIndex, count, 16);
}
}   // namespace f4m_1409f57d0

// @f4 0x1409f5810
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTSc   bstscattertable.h:148
namespace f4m_1409f5820 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1409f5820

// @f4 0x1409f5840
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_1409f5850 {
// src: reasoned name. An owner with an embedded member at +0x200.
struct MemberOwner200 {
    char unk00[0x200];
    char member[1];  // 200
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_2(MemberOwner200* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f5850

// @f4 0x1409f5880
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_1409f5890 {
// src: reasoned name. An owner with an embedded member at +0x200.
struct MemberOwner200 {
    char unk00[0x200];
    char member[1];  // 200
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_2(MemberOwner200* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f5890

// @f4 0x1409f5f50
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::RRemoveAt   bstarray.inl:1098
namespace f4m_1409f5f60 {
// src: PC_PDB_2019 0x1409f5f60

// Private stand-ins until include/ has the types.

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType first;
    SecondType second;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, GetIndex, Remove, RRemoveAt with their
// parameters); the inline members with their bodies as the template defines them; an empty array gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany)
    {
        if (size == aiHowMany)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            MoveItems(this->QBuffer(), aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(T));
            size -= aiHowMany;
        }
    }

    BSTArrayIterator<T> RRemoveAt(BSTArrayIterator<T> aWhere);
};

// src: PDB 1.10.155
template <>
BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> >
BSTArray<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char>, BSScrapArrayAllocator>::RRemoveAt(
    BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> > aWhere)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    Remove(uiIndex, 1);
    if (QEmpty())
        return BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> >(0);
    return BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> >(
        static_cast<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char>*>(QBuffer()) + (uiIndex - 1));
}
}   // namespace f4m_1409f5f60

// @f4 0x1409f6430
// BSTArray<BGSMod::Attachment::Mod const *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1409f6440 {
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
}   // namespace f4m_1409f6440

// @f4 0x1409f6490
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_1409f64a0 {
void BSTArray_Remove_2(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x10);
        base->size -= count;
    }
}
}   // namespace f4m_1409f64a0

// @f4 0x1409f6580
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1409f6590 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_4(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_1409f6590

// @f4 0x1409f6790
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_1409f67a0 {
void* BSTObjectArenaScrapAlloc_Allocate(void* self, uint64_t size);

struct Chunk_1409f67a0
{
    uint8_t items[0x200];
    Chunk_1409f67a0* next;      // 0x200
};

struct ChunkQueue_1409f67a0
{
    void* BSTObjectArena_Reserve_3();

    uint8_t pad[0x10];
    Chunk_1409f67a0** tailLink; // 0x10
    Chunk_1409f67a0* chunk;     // 0x18
    Chunk_1409f67a0* freeList;  // 0x20
    uint8_t* cursor;            // 0x28
    Chunk_1409f67a0* first;     // 0x30
    uint32_t count;             // 0x38
};

void* ChunkQueue_1409f67a0::BSTObjectArena_Reserve_3()
{
    if (!chunk || cursor == chunk->items + 0x200) {
        Chunk_1409f67a0* newChunk = freeList;
        if (newChunk) {
            freeList = newChunk->next;
        } else {
            newChunk = (Chunk_1409f67a0*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Chunk_1409f67a0));
        }
        if (newChunk) {
            newChunk->next = 0;
            *tailLink = newChunk;
            tailLink = &newChunk->next;
        }
        chunk = newChunk;
        cursor = newChunk->items;
        if (!first)
            first = newChunk;
    }
    uint8_t* result = cursor;
    ++count;
    cursor = result + 0x10;
    return result;
}
}   // namespace f4m_1409f67a0

// @f4 0x1409f6960
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1409f6970 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1409f6970

// @f4 0x1409f7140
// BSTScatterTableBase<BSTScatterTableTraits<BGSMod::Attachment::Mod const *,BGSMod::Attachment::Mod const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const *>,BSTScat   bstscattertable.h:1077
namespace f4m_1409f7150 {
struct HashMap_1409f7150
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_1409f7150* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_4(HashMap_1409f7150* map);

void BSTScatterTableBase_SetAtImpl_7(HashMap_1409f7150* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_4(map);
}
}   // namespace f4m_1409f7150

// @f4 0x1409f7270
// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_1409f7280 {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSScrapArrayAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSMod_Attachment_ModUcharArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, 16  /* sizeof(BSTTuple<BGSMod::Attachment::Mod*,uchar>) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSMod::Attachment::Mod*,uchar>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1409f7280

// @f4 0x1409f74c0
// BSTObjectArena<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_1409f74d0 {
// src: reasoned name. A block of a chunked queue: 0x200 bytes of items, then the link to the next block.
struct QueueBlock200 {
    char items[0x200];    // 000
    QueueBlock200* next;  // 200
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition200 {
    QueuePosition200(char* item, QueueBlock200* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock200* block;  // 08
};

// src: reasoned name. A chunked queue of 0x200-byte blocks.
struct ChunkedQueue200 {
    void* unk00;           // 00
    QueueBlock200* first;  // 08
    void* unk10;           // 10
    QueueBlock200* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue200Reader_1409f74d0 : public ChunkedQueue200 {
public:
    QueuePosition200 BSTObjectArena_begin_2();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition200 ChunkedQueue200Reader_1409f74d0::BSTObjectArena_begin_2()
{
    return writePosition == readPosition ? QueuePosition200(ReadStart(), 0)
                                         : QueuePosition200(first ? writePosition : 0, first);
}
}   // namespace f4m_1409f74d0
