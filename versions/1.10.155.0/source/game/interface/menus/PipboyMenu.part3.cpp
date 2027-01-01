#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <utility>
#include <string.h>
#include "Setting.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x140b972a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:438
namespace f4m_140b972b0 {
struct ScatterEntry_140b972b0 {
    uint16_t key;
    uint64_t value;
    ScatterEntry_140b972b0* next;

    void Set(const uint16_t& newKey, const uint64_t& newValue, ScatterEntry_140b972b0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_140b972b0;
extern ScatterEntry_140b972b0* BSTScatterTableKernel_GetNewEntry(ScatterTable_140b972b0* table, ScatterEntry_140b972b0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_140b972b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140b972b0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_140b972b0* entries, uint32_t hash, const uint16_t* key, const uint64_t* value);
};

bool ScatterTable_140b972b0::InsertEntry(ScatterEntry_140b972b0* entries, uint32_t hash, const uint16_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140b972b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140b972b0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140b972b0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140b972b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140b972b0), entry, sizeof(ScatterEntry_140b972b0));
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
}   // namespace f4m_140b972b0

// @f4 0x140b97410
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1058
namespace f4m_140b97420 {
extern "C" void BSCRC32_GenerateCRC(void* out, uint32_t value, uint32_t zero);
extern "C" bool BSTScatterTableKernel_SetAt(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash(void* self);

extern "C" void BSTScatterTableBase_SetAtImpl(void* self, void* a, void* b, void* c)
{
    uint32_t local;
    BSCRC32_GenerateCRC(&local, *reinterpret_cast<uint16_t*>(a), 0);
    uint32_t r14d = local;
    while (!BSTScatterTableKernel_SetAt(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), r14d, a, b, c)) {
        BSTScatterTableBase_Rehash(self);
    }
}
}   // namespace f4m_140b97420

// @f4 0x140b97b40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1133
namespace f4m_140b97b50 {
void BSCRC32_GenerateCRC(uint32_t *hash, uint32_t key, uint32_t seed);

struct HashEntry_140b97b50 {
    uint16_t key;       
    uint16_t unk02;     
    uint32_t unk04;     
    uint64_t value;     
    HashEntry_140b97b50 *next;    
};

struct HashTable_140b97b50 {
    uint32_t unk000;      
    uint32_t mask;        
    uint32_t unk008;      
    uint32_t unk00c;      
    HashEntry_140b97b50 *end;       
    uint64_t unk018;      
    HashEntry_140b97b50 *buckets;   
};

bool BSTScatterTableBase_GetAtImpl(HashTable_140b97b50 *table, const uint16_t *key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry_140b97b50 *found = 0;
    HashEntry_140b97b50 *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry_140b97b50 *entry = &buckets[index];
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
}   // namespace f4m_140b97b50

// @f4 0x140b983f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1077
namespace f4m_140b98400 {
void BSCRC32_GenerateCRC(unsigned int* a_hash, unsigned short a_key, unsigned int a_seed);

struct HashTable_140748940_140b98400
{
    void* unk00;    // 0x00
    void* unk08;    // 0x08
    void* unk10;    // 0x10
    void* unk18;    // 0x18
    void* entries;  // 0x20

    bool BSTScatterTableKernel_SetAt(void* a_entries, unsigned int a_hash, const unsigned short* a_key, void* a_value, bool* a_existed);
    void BSTScatterTableBase_Rehash();

    static unsigned int HashKey(unsigned short a_key)
    {
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, a_key, 0);
        return crc;
    }

    void BSTScatterTableBase_SetAtImpl_2(const unsigned short* a_key, void* a_value);
};

void HashTable_140748940_140b98400::BSTScatterTableBase_SetAtImpl_2(const unsigned short* a_key, void* a_value)
{
    const unsigned int hash = HashKey(*a_key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(entries, hash, a_key, a_value, &existed)) {
        BSTScatterTableBase_Rehash();
    }
}
}   // namespace f4m_140b98400
