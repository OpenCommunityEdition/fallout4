#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x140738730
// BSTScatterTableBase<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatter   bstscattertable.h:1133
namespace f4m_140738740 {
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
}   // namespace f4m_140738740

// @f4 0x140738c70
// BSTScatterTableBase<BSTScatterTableTraits<BGSShaderParticleGeometryData *,BSTempEffectSPG *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSShaderParticleGeometryData *>,BSTScatter   bstscattertable.h:1077
namespace f4m_140738c80 {
// The key and value object types are opaque here: only their addresses are used.
struct BGSShaderParticleGeometryData;         // src: PDB 1.10.155
struct BSTempEffectSPG;                       // src: PDB 1.10.155

// src: PDB 1.10.155 (BSTScatterTableBase for BGSShaderParticleGeometryData keys)
struct SpgScatterTable
{
    char reserved[0x20];
    void* pTable;                             // +0x20
};

struct NoOpPreviousValueFunctor {};           // src: PDB 1.10.155

unsigned int* BSCRC32_GenerateCRC(unsigned int* out, unsigned __int64 data, unsigned int seed);  // src: PDB 1.10.155 (BSCRC32::GenerateCRC)
bool BSTScatterTableKernel_SetAt(SpgScatterTable* self, void* table, unsigned int crc,
                   const BGSShaderParticleGeometryData** key, BSTempEffectSPG** value,
                   NoOpPreviousValueFunctor* functor);  // src: PDB 1.10.155 (SetAt)
void BSTScatterTableBase_Rehash(SpgScatterTable* self);     // src: PDB 1.10.155 (Rehash)

// BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl_2(SpgScatterTable* self, const BGSShaderParticleGeometryData** aKey,
                   BSTempEffectSPG** aValue)
{
    unsigned int aiCRC;
    BSCRC32_GenerateCRC(&aiCRC, (unsigned __int64)*aKey, 0);
    unsigned int v6 = aiCRC;
    NoOpPreviousValueFunctor functor;
    bool result = BSTScatterTableKernel_SetAt(self, self->pTable, v6, aKey, aValue, &functor);
    while ( !result )
    {
        BSTScatterTableBase_Rehash(self);
        result = BSTScatterTableKernel_SetAt(self, self->pTable, v6, aKey, aValue, &functor);
    }
    return result;
}
}   // namespace f4m_140738c80
