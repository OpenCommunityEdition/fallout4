#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <stdlib.h>

// @f4 0x140caa1f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:1133
namespace f4m_140caa200 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_140caa200

// @f4 0x140caa900
// BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:1077
namespace f4m_140caa910 {
struct HashMap_140caa910
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140caa910* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140caa910* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140caa910* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140caa910
