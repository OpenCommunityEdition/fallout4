#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <stdint.h>
#include <windows.h>
#include <string.h>
#include <stddef.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141735e80
// BSTScatterTableBase<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatterTa   bstscattertable.h:1077
namespace f4m_141735e90 {
extern "C" {
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t val, uint32_t seed);
bool __fastcall BSTScatterTableKernel_SetAt(void* self, void* entries, uint32_t hash, const void* key, const void* val, void* functor);
void __fastcall BSTScatterTableBase_Rehash(void* self);
}

struct ScatterBaseNode {
    uint8_t pad00[0x20];
    void* entries;

    // src: PC_PDB_2019 0x141735e90
    bool SetAtImpl(const uint16_t* key, const void* val);
};

bool ScatterBaseNode::SetAtImpl(const uint16_t* key, const void* val) {
    uint8_t functor;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    uint32_t h = hash;
    bool ok = BSTScatterTableKernel_SetAt(this, entries, h, key, val, &functor);
    while (!ok) {
        BSTScatterTableBase_Rehash(this);
        ok = BSTScatterTableKernel_SetAt(this, entries, h, key, val, &functor);
    }
    return ok;
}
}   // namespace f4m_141735e90
