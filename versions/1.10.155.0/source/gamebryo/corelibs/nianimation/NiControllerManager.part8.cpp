#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include <cstdint>
#include <float.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141c0ff50
// BSTScatterTableDefaultKVStorage<BSFixedString,NiControllerSequence *>::BSTScatterTableDefaultKVStorage<BSFixedString,NiControllerSequence *>   bstscattertable.h:1611
namespace f4m_141c0ff60 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141c0ff60

// @f4 0x141c0ff80
// BSTScatterTableEntry<BSFixedString,NiControllerSequence *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,NiControllerSequence *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_141c0ff90 {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_141c0ff90

// @f4 0x141c10e30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,NiControllerSequence *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:209
namespace f4m_141c10e40 {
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
}   // namespace f4m_141c10e40

// @f4 0x141c11050
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiControllerSequence *,BSTDefaultScatterTable<BSFixedString,NiControllerSequence *> > >::GetAt   bsthashmap.h:388
namespace f4m_141c11060 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141c11060

// @f4 0x141c110a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiControllerSequence *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1406
namespace f4m_141c110b0 {
void BSFixedString_op_assign(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_op_assign(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace f4m_141c110b0

// @f4 0x141c111a0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiControllerSequence *,BSTDefaultScatterTable<BSFixedString,NiControllerSequence *> > >::GetValue   bsthashmap.h:394
namespace f4m_141c111b0 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTHashMapBase_GetValue(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_141c111b0

// @f4 0x141c111c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiControllerSequence *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1369
namespace f4m_141c111d0 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTScatterTableBase_GetValueImpl(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_141c111d0

// @f4 0x141c11770
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiControllerSequence *,BSTDefaultScatterTable<BSFixedString,NiControllerSequence *> > >::SetAt   bsthashmap.h:182
namespace f4m_141c11780 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_2(void*);

void BSTHashMapBase_SetAt(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_141c11780

// @f4 0x141c119f0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiControllerSequence *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTa   bstscattertable.h:1077
namespace f4m_141c11a00 {
struct HashMap_141c11a00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141c11a00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_141c11a00* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_141c11a00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_141c11a00
