#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdio.h>
#include <atomic>
#include <new>
#include <stddef.h>
#include "BSScrapArray.h"

// @f4 0x142728f90
// BSTScatterTableDefaultKVStorage<BSFixedString,unsigned char>::BSTScatterTableDefaultKVStorage<BSFixedString,unsigned char>   bstscattertable.h:1611
namespace f4m_142728fa0 {
extern "C" {
    void BSFixedString_ctor_3(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* BSTScatterTableDefaultKVStorage_ctor(BSFixedString* self, void* arg_rdx, const BSFixedString* source) {
    BSFixedString_ctor_3(self);
    uint8_t val = static_cast<uint8_t>(source->unk_field_0 & 0xFF);
    self->unk_field_8 = val;
    return self;
}
}   // namespace f4m_142728fa0

// @f4 0x142729100
// BSTScatterTableEntry<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_142729110 {
struct BSFixedString
{
    uint8_t unknown000[0x8];
};

struct Object
{
    BSFixedString first;
    uint8_t flag;
    uint8_t unknown009[0x7];
    uint64_t value;
};

void BSFixedString_ctor_3(BSFixedString* self, BSFixedString* source);

Object* BSTScatterTableEntry_ctor(Object* object, uint64_t value, BSFixedString* source, const bool& flag)
{
    BSFixedString_ctor_3(&object->first, source);
    object->flag = flag;
    object->value = value;
    return object;
}
}   // namespace f4m_142729110

// @f4 0x14272c340
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:209
namespace f4m_14272c350 {
struct TargetObject
{
    uint8_t unknown000[8];
    uint8_t unknown008;
    uint8_t unknown009[7];
    void* unknown010;
};

void BSFixedString_ctor_3(TargetObject* object, void* data);

void BSTScatterTableKernel_ConstructEntry(TargetObject* object, void* value, void* data, uint8_t* source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_3(object, data);
    uint8_t byte = *source;
    object->unknown010 = value;
    object->unknown008 = byte;
}
}   // namespace f4m_14272c350

// @f4 0x14272f770
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,unsigned char,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:1077
namespace f4m_14272f780 {
struct HashMap_14272f780
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_14272f780* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_4(HashMap_14272f780* map);

void BSTScatterTableBase_SetAtImpl_5(HashMap_14272f780* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_4(map);
}
}   // namespace f4m_14272f780
