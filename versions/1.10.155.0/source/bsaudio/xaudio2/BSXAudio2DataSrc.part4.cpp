#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <math.h>
#include <xmmintrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141af8c70
// BSTEventSource<BSXAudio2StreamEvent>::~BSTEventSource<BSXAudio2StreamEvent>
namespace f4m_141af8c80 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141af8c80

// @f4 0x141af98a0
// BSTHashMapBase<BSTHashMapTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTDefaultScatterTable<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *>    bsthashmap.h:211
namespace f4m_141af98b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_141af98b0

// @f4 0x141af9910
// BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc cons   bstscattertable.h:1133
namespace f4m_141af9920 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_141af9920

// @f4 0x141af9ae0
// BSTArray<BSXAudio2DataSrc::StreamPacket *,BSScrapArrayAllocator>::Insert   bstarray.inl:745
namespace f4m_141af9af0 {
class BSScrapArrayAllocator {
public:
    void* heap;
    void** data;
    uint32_t capacity;
};

struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase {
    bool InsertPointer(uint32_t index, void* const& value);
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// src: RTTI BSScrapArrayAllocator; REASONED inserts a pointer into the scrap-allocated array.
bool ScrapPointerArray::InsertPointer(uint32_t index, void* const& value) {
    const uint32_t currentCapacity = capacity;
    void** entries = data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    const bool inserted = BSTArrayBase_InsertUninitialized(this, allocator, entries, currentCapacity, index, sizeof(void*));
    if (inserted) {
        void** destination = data + index;
        if (destination) {
            *destination = value;
        }
    }
    return inserted;
}
}   // namespace f4m_141af9af0

// @f4 0x141afa790
// BSTScatterTableBase<BSTScatterTableTraits<BSXAudio2DataSrc const *,BSResource::AsyncStream::PacketAlignedBuffer *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSXAudio2DataSrc cons   bstscattertable.h:1077
namespace f4m_141afa7a0 {
struct HashMap_141afa7a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141afa7a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_141afa7a0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_141afa7a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_141afa7a0
