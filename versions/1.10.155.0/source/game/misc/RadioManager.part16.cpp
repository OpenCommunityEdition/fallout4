#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include "MemoryManager.h"
#include <windows.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSPathingLocation.h"
#include "Setting.h"
#include <new>
#include "BSScrapArray.h"
#include <string.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <cstdint>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include <stdlib.h>

// @f4 0x140ccf9c0
// BSTSetBase<BSTSetTraits<float,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<BSTSetBase<BSTSetTraits<float,BSTScatterTableDefaultHashPolicy,BSTScatterTabl   bstset.h:155
namespace f4m_140ccf9d0 {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void BSTScatterTableBase_SetAtImpl_9(uint8_t* field, void* source, void* other);

int BSTSetBase_SetForEachConstShimFunctor_op_call(Outer* object, void* source)
{
    Inner* inner = object->unknown000;
    BSTScatterTableBase_SetAtImpl_9(&inner->unknown000->unknown008, source, source);
    return 1;
}
}   // namespace f4m_140ccf9d0

// @f4 0x140cd17b0
// BSTHashMapBase<BSTHashMapTraits<float,int,BSTDefaultScatterTable<float,int> > >::GetAt   bsthashmap.h:211
namespace f4m_140cd17c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_4(void*);

void BSTHashMapBase_GetAt_2(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_4(&apArg1->m8);
}
}   // namespace f4m_140cd17c0

// @f4 0x140cd5c60
// BSTScatterTableBase<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTableD   bstscattertable.h:1077
namespace f4m_140cd5c70 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cd5c70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_140cd5c70* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_4(HashMap_140cd5c70* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_11(HashMap_140cd5c70* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_4(map);
    }
}
}   // namespace f4m_140cd5c70
