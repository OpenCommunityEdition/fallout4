#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x1418ea9a0
// hknpConvexCompositeCollisionCache::construct   hknpconvexcompositecollisioncache.cpp:18
namespace f4m_1418ea9b0 {
struct TableEntry_1418ea9b0 {
    int32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct EntryFields_1418ea9b0 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15[0xb];
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint8_t unk30[0x20];
};

struct EntryWords_1418ea9b0 {
    uint8_t unk00[0xe];
    uint16_t unk0e;
    uint8_t unk10[0x42];
};

struct EntryBlocks_1418ea9b0 {
    __m128 block0;
    __m128 block1;
    __m128 block2;
    __m128 block3;
    __m128 block4;
};

union Entry_1418ea9b0 {
    EntryBlocks_1418ea9b0 blocks;
    EntryFields_1418ea9b0 fields;
    EntryWords_1418ea9b0 words;
};

struct Subject_1418ea9b0 {
    uint8_t unk000[0x60];
    uint32_t unk60;
    uint8_t unk64[0xe];
    uint8_t unk72;
};

struct BufferManager_1418ea9b0 {
    uint64_t unk00;
    uint8_t* buffer;
    int32_t offset;
    uint32_t count;
};

struct Owner_1418ea9b0 {
    uint8_t unk000[0x5d8];
    TableEntry_1418ea9b0* table;
    uint8_t unk5e0[0xb0];
    uint8_t unk690[1];
};

extern __m128 DAT_143828470;

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(BufferManager_1418ea9b0* manager);
void hknpQueryAabbNmpUtil_clearNmp(void* data);
void hknpThreadSafetyCheck_acquireReadAccess(void* subObject);
void hknpThreadSafetyCheck_releaseReadAccess(void* subObject);

void hknpConvexCompositeCollisionCache_construct(Owner_1418ea9b0* owner, Subject_1418ea9b0* first, Subject_1418ea9b0* second, BufferManager_1418ea9b0* manager)
{
    int32_t offset = manager->offset;
    Entry_1418ea9b0* entry;
    if (offset + 0x50 <= 0xfe0)
        entry = (Entry_1418ea9b0*)(manager->buffer + 0x20 + offset);
    else
        entry = (Entry_1418ea9b0*)hkBlockStreamBase_Writer_allocateAndAccessNewBlock(manager);

    __m128 value = DAT_143828470;
    entry->blocks.block0 = value;
    (&entry->blocks.block1)[0] = value;
    entry->blocks.block2 = value;
    (&entry->blocks.block3)[0] = value;
    entry->blocks.block4 = value;

    entry->fields.unk08 = 0x503;
    entry->fields.unk20 = 0;
    entry->fields.unk2c = 0;
    hknpQueryAabbNmpUtil_clearNmp(entry->fields.unk30);

    uint32_t firstValue = first->unk60;
    entry->fields.unk14 = 0;
    entry->fields.unk00 = firstValue;
    uint32_t secondValue = second->unk60;
    entry->fields.unk10 = 0;
    entry->fields.unk04 = secondValue;

    hknpThreadSafetyCheck_acquireReadAccess(owner->unk690);
    TableEntry_1418ea9b0* table = owner->table;
    hknpThreadSafetyCheck_releaseReadAccess(owner->unk690);

    uint64_t firstIndex = (uint64_t)first->unk72 + 2;
    uint64_t secondIndex = (uint64_t)second->unk72 + 2;
    uint32_t combined;
    int32_t* w1 = (int32_t*)&table[firstIndex];
    int32_t* w2 = (int32_t*)&table[secondIndex];
    if (w1[0] >= w2[0])
        combined = (uint32_t)w2[1] & (uint32_t)w1[2];
    else
        combined = (uint32_t)w2[2] & (uint32_t)w1[1];

    manager->offset += 0x50;
    ++manager->count;
    entry->words.unk0e = (uint16_t)combined;
}
}   // namespace f4m_1418ea9b0

// @f4 0x1418eaab0
// hknpConvexCompositeCollisionCache::init   hknpconvexcompositecollisioncache.inl:11
namespace f4m_1418eaac0 {
class hkAabb;
struct Object;

class hknpQueryAabbNmpUtil {
    friend void hknpConvexCompositeCollisionCache_init(Object* object);
protected:
    static void clearNmp(hkAabb* aabb);
};

struct Object {
    uint8_t pad0[0x8];
    uint64_t m08;
    uint32_t m10;
    uint8_t m14;
    uint8_t pad15[0xB];
    uint64_t m20;
    uint8_t pad28[0x4];
    uint32_t m2c;
    uint8_t aabb[0x20];
};

void hknpConvexCompositeCollisionCache_init(Object* object) {
    uint64_t* typePtr = &object->m08;
    *typePtr = 0x503;
    uint64_t zero;
    memset(&zero, 0, sizeof(zero));
    object->m20 = zero;
    object->m2c = (uint32_t)zero;
    hknpQueryAabbNmpUtil::clearNmp((hkAabb*)object->aabb);
    object->m14 = (uint8_t)zero;
    object->m10 = (uint32_t)zero;
}
}   // namespace f4m_1418eaac0

// @f4 0x1418eaaf0
// hknpCompositeCollisionCache::resetNmpState   hknpcollisioncache.h:189
namespace f4m_1418eab00 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0x1b];
    unsigned char m30; // +0x30
};

void hknpQueryAabbNmpUtil_clearNmp(void*);

void hknpCompositeCollisionCache_resetNmpState(Object* apArg1)
{
    hknpQueryAabbNmpUtil_clearNmp(&apArg1->m30);
    apArg1->m14 = 0;
    apArg1->m10 = 0;
}
}   // namespace f4m_1418eab00
