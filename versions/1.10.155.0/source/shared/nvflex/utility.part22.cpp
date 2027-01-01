#include "f4_common.h"
#include "MemoryManager.h"
#include <stdexcept>
#include <stdlib.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include <stdio.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <DirectXMath.h>

// @f4 0x14027ef30
// BSTHashMapBase<BSTHashMapTraits<NiPoint3,unsigned int,BSTDefaultScatterTable<NiPoint3,unsigned int> > >::GetAt   bsthashmap.h:211
namespace f4m_14027ef40 {
void BSCRC32_GenerateCRC(uint32_t& hash, const void* data, uint32_t size, uint32_t seed) throw();   // BSCRC32::GenerateCRC

struct Entry_14027ef40;

struct ScatterTable_14027ef40
{
    bool BSTScatterTableKernel_GetAt(Entry_14027ef40* entries, uint32_t hash, const NiPoint3& key, uint32_t& value) const throw();   // GetAt

    char pad00[0x20];
    Entry_14027ef40* entries;           // 0x20
};

class HashMap_14027ef40
{
public:
    bool BSTHashMapBase_GetAt(const NiPoint3& key, uint32_t& value) const;

    char pad00[8];
    ScatterTable_14027ef40 table;       // 0x08
};

bool HashMap_14027ef40::BSTHashMapBase_GetAt(const NiPoint3& key, uint32_t& value) const
{
    const ScatterTable_14027ef40* scatter = &table;
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, &key, sizeof(NiPoint3), 0);
    return scatter->BSTScatterTableKernel_GetAt(scatter->entries, hash, key, value);
}
}   // namespace f4m_14027ef40

// @f4 0x14027f000
// BSTScatterTableBase<BSTScatterTableTraits<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPoint3>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,un   bstscattertable.h:1133
namespace f4m_14027f010 {
extern "C" void BSCRC32_GenerateCRC(void* out, void* a, uint32_t b, uint32_t c);
extern "C" void BSTScatterTableKernel_GetAt(void* self, void* a, uint32_t b, void* c, void* d);

extern "C" void BSTScatterTableBase_GetAtImpl(void* self, void* a, void* b)
{
    uint32_t local;
    void* saved = a;
    BSCRC32_GenerateCRC(&local, saved, 0xC, 0);
    BSTScatterTableKernel_GetAt(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), local, saved, b);
}
}   // namespace f4m_14027f010

// @f4 0x14027f920
// BSTScatterTableBase<BSTScatterTableTraits<NiPoint3,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiPoint3>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiPoint3,un   bstscattertable.h:1077
namespace f4m_14027f930 {
// Object layout as used here: a pointer at +0x20 is passed on to the helper.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, void* key, uint32_t size, void* extra);
extern void BSTScatterTableBase_Rehash(Owner* owner);
extern bool BSTScatterTableKernel_SetAt(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// Retries the keyed lookup until it succeeds, resetting the owner between attempts.
bool BSTScatterTableBase_SetAtImpl_2(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    BSCRC32_GenerateCRC(&checksum, key, 12, 0);
    uint32_t value = checksum;
    uint8_t result;
    bool done = BSTScatterTableKernel_SetAt(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        BSTScatterTableBase_Rehash(owner);
        done = BSTScatterTableKernel_SetAt(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace f4m_14027f930
