#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x1412e0430
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<unsigned int,BSTSmartPointer<BSScript::BoundScript,BSTSmartP   bsthashmap.h:238
namespace f4m_1412e0440 {
struct UnkMap_1412e0440
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1412e0440
{
    uint64_t unk00;
    UnkMap_1412e0440 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_1412e0440* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_2(UnkOwner_1412e0440* a_this, const uint32_t* a_key)
{
    UnkMap_1412e0440* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e0440
