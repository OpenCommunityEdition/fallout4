#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1416aba20
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:342
namespace f4m_1416aba30 {
// BSTScatterTableKernel_GetAt_3: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); the counted object
// and its pointer are private stand-ins (BSTSmartPointer-style: the last release deletes the object).

class RefCounted
{
public:
    virtual ~RefCounted();

    long refCount;
};

template <class T>
class CountedPointer
{
public:
    CountedPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    CountedPointer& operator=(const CountedPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        CountedPointer<RefCounted> value;
        Entry* next;
    };

    bool BSTScatterTableKernel_GetAt_3(Entry* table, uint32_t hash, const uint64_t& key, CountedPointer<RefCounted>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::BSTScatterTableKernel_GetAt_3(Entry* table, uint32_t hash, const uint64_t& key,
                                 CountedPointer<RefCounted>& value) const
{
    Entry* result = 0;
    if (table)
    {
        Entry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1416aba30

// @f4 0x1416acec0
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Sub   bstscattertable.h:1133
namespace f4m_1416aced0 {
struct Resource;
struct ResourceRef {
    Resource* resource;
};

struct ResourceEntry {
    uint64_t key;
    ResourceRef value;
    ResourceEntry* next;
};

struct ResourceMap {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ResourceEntry* endOfChain;
    void* allocator;
    ResourceEntry* entries;

    bool BSTScatterTableKernel_GetAt_3(ResourceEntry* bucketArray, uint32_t hash,
                       const uint64_t& key, ResourceRef* output);
    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, ResourceRef* output);
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t value, uint32_t seed);

bool ResourceMap::BSTScatterTableBase_GetAtImpl(const uint64_t& key, ResourceRef* output) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return BSTScatterTableKernel_GetAt_3(entries, hash, key, output);
}
}   // namespace f4m_1416aced0

// @f4 0x1416ad940
// BSTScatterTableKernel<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<S   bstscattertable.h:681
namespace f4m_1416ad950 {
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
}   // namespace f4m_1416ad950

// @f4 0x1416ad970
// BSTScatterTableBase<BSTScatterTableTraits<SubgraphIdentifier,BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<Sub   bstscattertable.h:1150
namespace f4m_1416ad980 {
struct FUN_1416ad980_Table {
    uint8_t base[0x20];
    void* entries;
};

struct FUN_1416ad980_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC(FUN_1416ad980_Hash* result, uint64_t key, int seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(FUN_1416ad980_Table* table, void* entries, uint32_t hash, const uint64_t* key, const uint64_t* value);

// Hashes the key and looks it up in the table's entry storage together with the supplied value.
void* BSTScatterTableBase_RemoveAtImpl(FUN_1416ad980_Table* table, const uint64_t* key, uint64_t value)
{
    FUN_1416ad980_Hash hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    uint64_t pending = value;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash.value, key, &pending);
}
}   // namespace f4m_1416ad980
