#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSSimpleList.h"
#include <ctype.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <emmintrin.h>
#include <cstdint>
#include "TESForm.h"
#include "BSScrapArray.h"
#include <functional>
#include <memory>
#include <stdio.h>
#include <stdarg.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14011f6e0
// AddUnique<unsigned int,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_14011f6f0 {
// src: PC_PDB_2019 0x14011f6f0
// Shared/FileIO/TESDataHandler.cpp

// The scrap-heap block of a BSTArray.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    virtual void* Allocate(uint32_t count, uint32_t itemSize);
    virtual void Deallocate();

    void* data;             // 0x08
    uint32_t capacity;      // 0x10
};

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // after the allocator
};

typedef BSTArray<unsigned int, BSScrapArrayAllocator> UIntScrapArray;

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
            *pEntry = arValue;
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

template unsigned int AddUnique<unsigned int, BSScrapArrayAllocator>(
    UIntScrapArray& arArray, unsigned int const& arValue);
}   // namespace f4m_14011f6f0

// @f4 0x14011fdd0
// Find<unsigned int,BSScrapArrayAllocator,unsigned int>   bstarrayalg.h:220
namespace f4m_14011fde0 {
uint32_t Find_2(uint8_t* arr, const uint32_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 0x18);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint32_t* buf = *reinterpret_cast<const uint32_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_14011fde0

// @f4 0x140121e40
// IsInArray<BSFixedString,ArrayEqualFunctor<BSFixedString,BSFixedString>,BSTArrayHeapAllocator,BSFixedString>   bstarrayalg.h:305
namespace f4m_140121e50 {
// IsInArray_9: reports whether a pointer array contains a_item.

struct PointerArray
{
    bool IsInArray_9(void* const& a_item) const;

    void** data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

bool PointerArray::IsInArray_9(void* const& a_item) const
{
    unsigned int count = size;
    int found = -1;
    for (unsigned int i = 0; i < count && found == -1; ++i) {
        if (data[i] == a_item) {
            found = i;
        }
    }
    return found != -1;
}
}   // namespace f4m_140121e50

// @f4 0x140121ea0
// IsInArray<BSFixedString,BSTArrayHeapAllocator,BSFixedString>   bstarrayalg.h:310
namespace f4m_140121eb0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_f(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140121eb0

// @f4 0x140121fc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned in   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140121fd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_2(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140121fd0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140122300
// BSTGlobalEvent::Notify<AnimationDataCleanupEvent>   bstglobalevent.h:86
namespace f4m_140122310 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_1458cec80;
extern Owner* DAT_1458cec18;
extern Pool DAT_1458ced00;
Owner* BSTGlobalEvent_EventSource_ctor(Pool* pool, Part* part);
void BSTEventSource_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify(Item* item)
{
    if (!DAT_1458cec80)
        DAT_1458cec80 = BSTGlobalEvent_EventSource_ctor(&DAT_1458ced00, &DAT_1458cec18->part);
    BSTEventSource_Notify(&DAT_1458cec80->part, item);
}
}   // namespace f4m_140122310

// @f4 0x140122350
// BSTGlobalEvent::Notify<AnimationDataSetupEvent>   bstglobalevent.h:86
namespace f4m_140122360 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_1458cec78;
extern Owner* DAT_1458cec18;
extern Pool DAT_1458cec90;
Owner* BSTGlobalEvent_EventSource_ctor_2(Pool* pool, Part* part);
void BSTEventSource_Notify_2(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_2(Item* item)
{
    if (!DAT_1458cec78)
        DAT_1458cec78 = BSTGlobalEvent_EventSource_ctor_2(&DAT_1458cec90, &DAT_1458cec18->part);
    BSTEventSource_Notify_2(&DAT_1458cec78->part, item);
}
}   // namespace f4m_140122360

// @f4 0x1401227a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned    bstscattertable.h:438
namespace f4m_1401227b0 {
struct ScatterEntry_1401227b0 {
    uint32_t key;
    uint8_t value;
    ScatterEntry_1401227b0* next;

    void Set(const uint32_t& newKey, const uint8_t& newValue, ScatterEntry_1401227b0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1401227b0;
extern ScatterEntry_1401227b0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1401227b0* table, ScatterEntry_1401227b0* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1401227b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1401227b0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1401227b0* entries, uint32_t hash, const uint32_t* key, const uint8_t* value);
};

bool ScatterTable_1401227b0::InsertEntry(ScatterEntry_1401227b0* entries, uint32_t hash, const uint32_t* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1401227b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1401227b0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1401227b0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_1401227b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1401227b0), entry, sizeof(ScatterEntry_1401227b0));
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
}   // namespace f4m_1401227b0

// @f4 0x140122dc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned in   bstscattertable.h:1058
namespace f4m_140122dd0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_140122dd0

// @f4 0x140122f70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:1058
namespace f4m_140122f80 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_4(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140122f80

// @f4 0x1401233a0
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::BSTArray<BSFixedString,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1401233b0 {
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
PointerEntryArray* BSTArray_ctor_10(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1401233b0

// @f4 0x140123500
// BSTDefaultScatterTable<unsigned int,bool>::BSTDefaultScatterTable<unsigned int,bool>   bstscattertable.h:1679
namespace f4m_140123510 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140123510

// @f4 0x140123720
// BSTScatterTable<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<unsigned int,bool,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:1593
namespace f4m_140123730 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140123730

// @f4 0x140123760
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned in   bstscattertable.h:1012
namespace f4m_140123770 {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char DAT_1436d5504;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&DAT_1436d5504);
    HashEntry* entries;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&DAT_1438cc980, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace f4m_140123770

// @f4 0x140123910
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> >::BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSResource::Stream,B   bstscattertable.h:1611
namespace f4m_140123920 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    void* data;
};

struct TESForm {
    __forceinline void IncRefCount() {
        long current = refFlags;
        for (;;) {
            long expected = current;
            current = _InterlockedCompareExchange(&refFlags, expected + 0x1000, expected);
            if (current == expected) {
                break;
            }
        }
    }

    uint8_t unk00[0xc];
    volatile long refFlags;
};

struct NamedFormRef {
    __forceinline NamedFormRef(const BSFixedString& name, TESForm* const& form) : name(name), form(form) {
        if (form) {
            form->IncRefCount();
        }
    }

    NamedFormRef* BSTScatterTableDefaultKVStorage_ctor_2(const BSFixedString& name, TESForm* const& form);

    BSFixedString name;
    TESForm* form;
};

// Constructs the entry in place.
NamedFormRef* NamedFormRef::BSTScatterTableDefaultKVStorage_ctor_2(const BSFixedString& name, TESForm* const& form) {
    this->NamedFormRef::NamedFormRef(name, form);
    return this;
}
}   // namespace f4m_140123920

// @f4 0x140124990
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned in   bstscattertable.h:1024
namespace f4m_1401249a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSTScatterTableKernel_NoOpFunctor(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_dtor(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_1401249a0

// @f4 0x140124b20
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> >::~BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSResource::Stream,
namespace f4m_140124b30 {
extern "C" long _InterlockedCompareExchange(long* destination, long exchange, long comparand);

struct BSFixedString
{
    ~BSFixedString();
};

struct RefCounted
{
    virtual void unknown000(int);
    uint8_t unknown008[4];
    long refCount;
};

struct Object
{
    BSFixedString string;
    RefCounted* refCounted;
};

void BSTScatterTableDefaultKVStorage_dtor(Object* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL)
    {
        long value = refCounted->refCount;
        long comparand;
        long newRef;
        long result;
        do
        {
            comparand = value;
            newRef = comparand - 0x1000;
            result = _InterlockedCompareExchange(&refCounted->refCount, newRef, comparand);
            value = result;
        } while (result != comparand);
        if ((newRef & 0xfffff000) == 0)
            refCounted->unknown000(1);
    }
    object->string.~BSFixedString();
}
}   // namespace f4m_140124b30

// @f4 0x140124bb0
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSResource   bstscattertable.h:73
namespace f4m_140124bc0 {
extern "C" long _InterlockedCompareExchange(long* destination, long exchange, long comparand);

struct BSFixedString
{
    ~BSFixedString();
};

struct RefCounted
{
    virtual void unknown000(int value);
    uint8_t unknown008[4];
    long refCount;
};

struct Object
{
    BSFixedString string;
    RefCounted* refCounted;
    uint64_t unknown010;
};

void BSTScatterTableEntry_dtor(Object* object)
{
    object->unknown010 = 0;
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL)
    {
        long oldValue = refCounted->refCount;
        long newValue;
        long previous;
        do
        {
            previous = oldValue;
            newValue = oldValue - 0x1000;
            oldValue = _InterlockedCompareExchange(&refCounted->refCount, newValue, oldValue);
        } while (oldValue != previous);
        if ((newValue & 0xfffff000) == 0)
            refCounted->unknown000(1);
    }
    object->string.~BSFixedString();
}
}   // namespace f4m_140124bc0

// @f4 0x140124c60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:753
namespace f4m_140124c70 {
void BSTScatterTableKernel_dtor()
{
}
}   // namespace f4m_140124c70

// @f4 0x140126570
// BSTArray<unsigned int,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140126580 {
class ScrapHeap;

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(uint32_t&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t UintArrayScrap::Add(uint32_t&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint32_t));
    new (&static_cast<uint32_t*>(data)[index]) uint32_t(static_cast<uint32_t&&>(item));
    return index;
}
}   // namespace f4m_140126580

// @f4 0x140126880
// BSTArray<BSFixedStringCS,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140126890 {
extern const void* DAT_142c49db8;
extern const void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BSFixedStringCS_ctor(void* a1, const void* a2);

struct Functor_140039980 {
    const void* vftable;
    void* allocator;
};

uint32_t BSTArray_Add_12(void* a1, const void* a2) {
    Functor_140039980 functor;
    functor.vftable = &DAT_142c49db8;
    functor.allocator = a1;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<char*>(a1) + 0x18, &functor, *reinterpret_cast<uint32_t*>(static_cast<char*>(a1) + 0x10), 8);
    functor.vftable = &DAT_142c496c8;
    char* elem = *reinterpret_cast<char**>(static_cast<char*>(a1) + 8) + static_cast<uint64_t>(idx) * 8;
    if (elem) {
        BSFixedStringCS_ctor(elem, a2);
    }
    return idx;
}
}   // namespace f4m_140126890

// @f4 0x140127020
// BSTArray<BSFixedStringCS,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140127030 {
struct BSFixedStringCS;  // BSFixedStringCS
class ScrapHeap;

// BSTArray<BSFixedStringCS, BSScrapArrayAllocator>
struct BSFixedStringCSArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFixedStringCSArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSFixedStringCS) */);
}
}   // namespace f4m_140127030

// @f4 0x140127060
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,bool,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140127070 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_140127070

// @f4 0x140127100
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140127110 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>>>
struct BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_3(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate_3(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace f4m_140127110

// @f4 0x140127650
// BSTArray<BSFixedStringCS,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140127660 {
extern "C" void BSFixedStringCS_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_6(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedStringCS_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140127660

// @f4 0x140127cb0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:209
namespace f4m_140127cc0 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct RefCounted_140127cc0 {
    uint8_t unk00[0xc];
    volatile long refCount;
};

struct Cls_140127cc0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_2(Cls_140127cc0* self, void* a2, void* a3, RefCounted_140127cc0** a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_2(self, a3);
    self->unk08 = *a4;
    RefCounted_140127cc0* r8 = *a4;
    if (r8 != nullptr) {
        long eax = r8->refCount;
        long edx;
        do {
            edx = eax;
            long ecx = eax + 0x1000;
            eax = _InterlockedCompareExchange(&r8->refCount, ecx, eax);
        } while (eax != edx);
    }
    self->unk10 = a2;
}
}   // namespace f4m_140127cc0

// @f4 0x140127da0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,bool,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140127db0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140127db0

// @f4 0x140127e20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140127e30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140127e30

// @f4 0x140128100
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:211
namespace f4m_140128110 {
extern "C" long _InterlockedCompareExchange(long* destination, long exchange, long comparand);

struct BSFixedString
{
    ~BSFixedString();
};

struct RefCounted
{
    virtual void unknown000(int value);
    uint8_t unknown008[4];
    long refCount;
};

struct Object
{
    BSFixedString string;
    RefCounted* refCounted;
    uint64_t unknown010;
};

void BSTScatterTableKernel_DestructEntry(Object* object)
{
    object->unknown010 = 0;
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL)
    {
        long oldValue = refCounted->refCount;
        long newValue;
        long previous;
        do
        {
            previous = oldValue;
            newValue = oldValue - 0x1000;
            oldValue = _InterlockedCompareExchange(&refCounted->refCount, newValue, oldValue);
        } while (oldValue != previous);
        if ((newValue & 0xfffff000) == 0)
            refCounted->unknown000(1);
    }
    object->string.~BSFixedString();
}
}   // namespace f4m_140128110

// @f4 0x140128240
// BSTArray<BSFixedStringCS,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140128250 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

class BSFixedStringCS;
extern void BSFixedStringCS_dtor(BSFixedStringCS* string);

class BSFixedStringCS {
    const char* text;
public:
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140128250
void BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BSFixedStringCS* first = static_cast<BSFixedStringCS*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~BSFixedStringCS();
}
}   // namespace f4m_140128250

// @f4 0x140128990
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:301
namespace f4m_1401289a0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FindEntry(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FindEntry(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1401289a0

// @f4 0x140129260
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned    bstscattertable.h:217
namespace f4m_140129270 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_3(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_140129270

// @f4 0x140129280
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned    bstscattertable.h:215
namespace f4m_140129290 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_4(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_140129290

// @f4 0x140129300
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:217
namespace f4m_140129310 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_8(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140129310

// @f4 0x140129320
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:215
namespace f4m_140129330 {
// Hash table header: capacity is a power of two.
struct HashTableHeader {
    uint32_t pad00;
    uint32_t capacity;   // 04
};

struct HashBucket {
    uint8_t data[0x18];
};

// Returns the bucket a hash falls into: buckets[hash & (capacity - 1)].
HashBucket* BSTScatterTableKernel_HashToEntry_9(HashTableHeader* table, HashBucket* buckets, uint32_t hash)
{
    return &buckets[hash & (table->capacity - 1)];
}
}   // namespace f4m_140129330

// @f4 0x140129350
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned    bstscattertable.h:213
namespace f4m_140129360 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140129360

// @f4 0x140129380
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:213
namespace f4m_140129390 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_5(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140129390

// @f4 0x140129510
// BSTSingletonSDM<Calendar,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140129520 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ac0;
extern SingletonSource DAT_1458d3310;
Singleton* Calendar_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_1458d0ac0)
        DAT_1458d0ac0 = Calendar_ctor(&DAT_1458d3310);
}
}   // namespace f4m_140129520

// @f4 0x140129540
// BSTSingletonSDMBase<BSTSDMTraits<Calendar,BSTSingletonSDMOpStaticBuffer<Calendar> > >::InitSDM   bstsingleton.h:101
namespace f4m_140129550 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ac0;
extern SingletonSource DAT_1458d3310;
Singleton* Calendar_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_1458d0ac0)
        DAT_1458d0ac0 = Calendar_ctor(&DAT_1458d3310);
}
}   // namespace f4m_140129550

// @f4 0x1401295d0
// BSTArray<BSFixedString,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1401295e0 {
struct DispatchView1401295e0 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1401295e0* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_2(void* self, uint32_t index)
{
    DispatchView1401295e0 view = { DAT_142c4a948, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_1401295e0

// @f4 0x140129970
// BSTSingletonSDM<PlayerRegionState,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140129980 {
// PlayerRegionState: the singleton object (destroyed through its virtual destructor).
class PlayerRegionState {
public:
    virtual ~PlayerRegionState();
};

extern PlayerRegionState* g_1458d3300;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PlayerRegionState,BSTSingletonSDMOpStaticBuffer>
struct PlayerRegionStateSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PlayerRegionStateSingleton::KillSDM()
{
    if (g_1458d3300) {
        g_1458d3300->~PlayerRegionState();
        g_1458d3300 = nullptr;
    }
}
}   // namespace f4m_140129980

// @f4 0x1401299d0
// BSTSingletonSDMBase<BSTSDMTraits<PlayerRegionState,BSTSingletonSDMOpStaticBuffer<PlayerRegionState> > >::KillSDM   bstsingleton.h:128
namespace f4m_1401299e0 {
// PlayerRegionState: the singleton object (destroyed through its virtual destructor).
class PlayerRegionState {
public:
    virtual ~PlayerRegionState();
};

extern PlayerRegionState* g_1458d3300;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PlayerRegionState,BSTSingletonSDMOpStaticBuffer<PlayerRegionState>>>
struct PlayerRegionStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PlayerRegionStateSDMBase::KillSDM()
{
    if (g_1458d3300) {
        g_1458d3300->~PlayerRegionState();
        g_1458d3300 = nullptr;
    }
}
}   // namespace f4m_1401299e0

// @f4 0x140129be0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned    bstscattertable.h:148
namespace f4m_140129bf0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140129bf0

// @f4 0x140129c00
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:148
namespace f4m_140129c10 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_140129c10

// @f4 0x14012aa50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned    bstscattertable.h:360
namespace f4m_14012aa60 {
struct BSTScatterTableEntry12aa60 {
    unsigned int key;
    bool value;
    BSTScatterTableEntry12aa60* next;
};

struct BSTScatterTableKernel12aa60 {
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry12aa60* pTerminator;

    bool QContainsKey(BSTScatterTableEntry12aa60 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const;
};

// src: PC_PDB_2019 0x14012aa60
bool BSTScatterTableKernel12aa60::QContainsKey(BSTScatterTableEntry12aa60 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const
{
    BSTScatterTableEntry12aa60 const* result = 0;
    if (apTable) {
        BSTScatterTableEntry12aa60 const* entry = &apTable[(uiSize - 1) & auiHashValue];
        if (entry && entry->next) {
            unsigned int wanted = aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_14012aa60

// @f4 0x14012aaa0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:360
namespace f4m_14012aab0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14012aab0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey(HashTableHeader_14012aab0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14012aab0

// @f4 0x14012ab10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned in   bstscattertable.h:1138
namespace f4m_14012ab20 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_14012ab20 { uint32_t key; Entry_14012ab20* next; };

struct Table_14012ab20 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_14012ab20* sentinel;
    uint8_t pad18[0x8];
    Entry_14012ab20* entries;

    __forceinline Entry_14012ab20* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry_14012ab20* result = 0;
        if (entries) {
            Entry_14012ab20* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_14012ab20(Table_14012ab20* table, const uint32_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_14012ab20

// @f4 0x14012ab90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:1138
namespace f4m_14012aba0 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry_14012aba0
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry_14012aba0* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable_14012aba0
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_14012aba0* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_14012aba0* m_entries;     // 20

	bool BSTScatterTableBase_QContainsKeyImpl_2(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable_14012aba0::BSTScatterTableBase_QContainsKeyImpl_2(const unsigned __int64& a_key) const
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	ScatterEntry_14012aba0* found = 0;
	if (m_entries)
	{
		ScatterEntry_14012aba0* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == a_key)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace f4m_14012aba0

// @f4 0x14012b140
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned    bstscattertable.h:163
namespace f4m_14012b150 {
// src: reasoned name

extern unsigned char DAT_1436d5504[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436d5504;
}
}   // namespace f4m_14012b150

// @f4 0x14012b160
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:163
namespace f4m_14012b170 {
// src: reasoned name

extern unsigned char DAT_1436d5508[];

void* BSTScatterTableKernel_QTerminatorAddr_3()
{
    return DAT_1436d5508;
}
}   // namespace f4m_14012b170

// @f4 0x14012b1e0
// BSTScatterTableDefaultKVStorage<unsigned int,bool>::QValue   bstscattertable.h:1616
namespace f4m_14012b1f0 {
int32_t* BSTScatterTableDefaultKVStorage_QValue_2(int32_t* value)
{
    return value + 1;
}
}   // namespace f4m_14012b1f0

// @f4 0x14012b200
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> >::QValue   bstscattertable.h:1616
namespace f4m_14012b210 {
char* BSTScatterTableDefaultKVStorage_QValue_4(char* block)
{
    return block + 8;
}
}   // namespace f4m_14012b210

// @f4 0x14012b230
// BSTScatterTableEntry<unsigned int,bool,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14012b240 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_14012b240

// @f4 0x14012b260
// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14012b270 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14012b270

// @f4 0x14012b2f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned in   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14012b300 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_5(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_5(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14012b300
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14012b5e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14012b5f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_8(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_8(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14012b5f0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14012bb80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedS   bstscattertable.h:681
namespace f4m_14012bb90 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_14012bb90

// @f4 0x14012bd00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:1442
namespace f4m_14012bd10 {
struct Key14012bd10 { uint64_t bits; };
struct Val14012bd10 { uint64_t bits; };

struct Entry14012bd10
{
    Key14012bd10 key;
    Val14012bd10 val;
    Entry14012bd10* next;
};

struct Iter14012bd10
{
    Entry14012bd10* cur;
    Entry14012bd10* end;
};

extern "C" {
    void BSCRC32_GenerateCRC(uint32_t& out, uint64_t data, uint32_t len);
    void BSFixedString_op_assign(Key14012bd10* dst, const Key14012bd10* src);
    void BSTSmartPointer_op_assign(Val14012bd10* dst, const Val14012bd10* src);
    void BSTScatterTableKernel_DestructEntry(Entry14012bd10* entry);
}

struct Table14012bd10
{
    uint8_t pad0[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t padC;
    Entry14012bd10* sentinel;
    uint8_t pad18[8];
    Entry14012bd10* table;
};

// src: PC_PDB_2019 0x14012bd10
Iter14012bd10* BSTScatterTableBase_RemoveAtImpl_2(Table14012bd10* self, Iter14012bd10* result, const Iter14012bd10* where)
{
    Entry14012bd10* entry = where->cur;
    if (entry)
    {
        Entry14012bd10* next = entry->next;
        if (next)
        {
            Entry14012bd10* destruct;
            if (next == self->sentinel)
            {
                uint32_t crc;
                BSCRC32_GenerateCRC(crc, entry->key.bits, 0);
                uint64_t idx = (uint64_t)(self->capacity - 1) & (uint64_t)crc;
                Entry14012bd10* head = &self->table[idx];
                if (head != entry)
                {
                    Entry14012bd10* prev = head;
                    if (prev->next != entry)
                    {
                        do
                        {
                            prev = prev->next;
                        } while (prev->next != entry);
                    }
                    prev->next = self->sentinel;
                }
                destruct = entry;
                ++entry;
            }
            else
            {
                BSFixedString_op_assign(&entry->key, &next->key);
                BSTSmartPointer_op_assign(&entry->val, &next->val);
                entry->next = next->next;
                destruct = next;
                if (next < entry)
                    ++entry;
            }
            BSTScatterTableKernel_DestructEntry(destruct);
            ++self->freeCount;
        }
        Entry14012bd10* end = where->end;
        while (entry < end ? !entry->next : false)
            ++entry;
    }
    result->end = where->end;
    result->cur = entry;
    return result;
}
}   // namespace f4m_14012bd10

// @f4 0x14012be00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:1150
namespace f4m_14012be10 {
// Owner record; the member read by the helper sits at +0x20.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

void BSCRC32_GenerateCRC(uint32_t* result, void* value, uint32_t mode);
int BSTScatterTableKernel_ConditionalRemoveAt(Owner* owner, void* member, uint32_t index, void** source, uint64_t* holder);

// Looks up an index from the value behind the source pointer and forwards it with a copy of the value.
int BSTScatterTableBase_RemoveAtImpl_3(Owner* owner, void** source, uint64_t value) {
    uint32_t index;
    BSCRC32_GenerateCRC(&index, *source, 0);
    uint64_t holder = value;
    return BSTScatterTableKernel_ConditionalRemoveAt(owner, owner->field_20, index, source, &holder);
}
}   // namespace f4m_14012be10

// @f4 0x14012c0a0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1621
namespace f4m_14012c0b0 {
extern "C" {
    void BSFixedString_op_assign(void* param);
    void BSTSmartPointer_op_assign(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set(void* param, void* param2) {
    BSFixedString_op_assign(param);
    BSTSmartPointer_op_assign((uint8_t*)param + 8, (uint8_t*)param2 + 8);
}
}   // namespace f4m_14012c0b0

// @f4 0x14012c0d0
// BSTScatterTableDefaultKVStorage<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> >::Set   bstscattertable.h:1619
namespace f4m_14012c0e0 {
extern "C" {
    void BSFixedString_op_assign(void* param);
    void BSTSmartPointer_op_assign(void* param1, void* param2);
}

void BSTScatterTableDefaultKVStorage_Set_2(void* param_rcx, void* param_rdx, void* param_r8) {
    void* rbx = param_rcx;
    void* rdi = param_r8;

    BSFixedString_op_assign(rbx);

    void* arg_rcx = (uint8_t*)rbx + 0x8;
    void* arg_rdx = rdi;

    BSTSmartPointer_op_assign(arg_rcx, arg_rdx);
}
}   // namespace f4m_14012c0e0

// @f4 0x14012c910
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,bool,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned in   bstscattertable.h:1077
namespace f4m_14012c920 {
// BSTScatterTableBase_SetAtImpl_5: inserts a_value under a 32-bit key, growing the table until the insert
// succeeds.

struct HashCode
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_2(HashCode* a_out, unsigned int a_key, int a_unk);

struct UIntKeyMap
{
    unsigned char pad00[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_3(UIntKeyMap* a_map, void* a_entries, unsigned int a_hash, unsigned int* a_key,
                   void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_2(UIntKeyMap* a_map);

void BSTScatterTableBase_SetAtImpl_5(UIntKeyMap* a_map, unsigned int* a_key, void* a_value)
{
    HashCode hash;
    BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
    unsigned int hashValue = hash.value;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_3(a_map, a_map->entries, hashValue, a_key, a_value, &inserted)) {
        BSTScatterTableBase_Rehash_2(a_map);
    }
}
}   // namespace f4m_14012c920

// @f4 0x14012cac0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedStr   bstscattertable.h:1077
namespace f4m_14012cad0 {
struct HashMap_14012cad0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14012cad0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14012cad0* map);

void BSTScatterTableBase_SetAtImpl_8(HashMap_14012cad0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14012cad0
