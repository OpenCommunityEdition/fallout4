#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14056d500
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSMovementType *>::BSTScatterTableDefaultKVStorage<BSFixedString,BGSMovementType *>   bstscattertable.h:1611
namespace f4m_14056d510 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_14056d510

// @f4 0x14056d530
// BSTScatterTableEntry<BSFixedString,BGSMovementType *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BGSMovementType *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_14056d540 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct BSTScatterTableEntry_ctor
{
	BSFixedString kName;
	void* pB;
	void* pA;
	BSTScatterTableEntry_ctor(void* apA, const BSFixedString& aName, void* const& apB);
};

BSTScatterTableEntry_ctor::BSTScatterTableEntry_ctor(void* apA, const BSFixedString& aName, void* const& apB) :
	kName(aName),
	pB(apB),
	pA(apA)
{
}
}   // namespace f4m_14056d540

// @f4 0x14056da30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSMovementType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:209
namespace f4m_14056da40 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_14056da40

// @f4 0x14056db90
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSMovementType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1133
namespace f4m_14056dba0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14056dba0
{
    uint64_t key;
    uint64_t value;
    HashEntry_14056dba0* next;
};

struct HashMap_14056dba0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14056dba0* sentinel;
    uint64_t unk18;
    HashEntry_14056dba0* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_14056dba0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_14056dba0* found = nullptr;
    if (map->entries) {
        HashEntry_14056dba0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14056dba0

// @f4 0x14056e150
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSMovementType *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:1077
namespace f4m_14056e160 {
struct HashMap_14056e160
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14056e160* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14056e160* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14056e160* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14056e160
