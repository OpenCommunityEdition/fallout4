#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <new>
#include "BSTSmallArrayHeapAllocator_8.h"
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x140035400
// BSTArrayConstIterator<SubGraphData>::operator*   bstarray.inl:1602
namespace f4m_140035400 {
// Object read by this accessor: the pointer it holds sits at 0.
struct BackLink
{
    void* unk00;
};

void* BSTArrayConstIterator_op_times_2(BackLink* self)
{
    return self->unk00;
}
}   // namespace f4m_140035400

// @f4 0x140035410
// BSTArrayIterator<BGSKeyword const *>::operator*   bstarray.inl:1707
namespace f4m_140035410 {
// The object this reads from; only the pointer it returns is known.
struct SlotObject
{
    void* unk00;
};

void* BSTArrayIterator_op_times(SlotObject* self)
{
    return self->unk00;
}
}   // namespace f4m_140035410

// @f4 0x140035420
// BSTArrayIterator<SubGraphData>::operator*   bstarray.inl:1707
namespace f4m_140035420 {
// src: reasoned; reads the pointer the object starts with.
void* BSTArrayIterator_op_times_2(void* const* self)
{
    return self[0];
}
}   // namespace f4m_140035420

// @f4 0x140035430
// BSTArrayIterator<RaceSubGraphData>::operator*   bstarray.inl:1707
namespace f4m_140035430 {
// Holds one pointer as its first member.
struct FirstPointer
{
    void* unk00;   // 00
};

void* BSTArrayIterator_op_times_3(FirstPointer* self)
{
    return self->unk00;
}
}   // namespace f4m_140035430

// @f4 0x140035460
// BSTArrayConstIterator<SubGraphData>::operator++   bstarray.inl:1627
namespace f4m_140035460 {
// Advances the stride counter by a full record and returns the owning block.
unsigned long long* BSTArrayConstIterator_op_increment_2(unsigned long long* self)
{
    *self += 0x70;
    return self;
}
}   // namespace f4m_140035460

// @f4 0x140035470
// BSTArrayIterator<BGSKeyword const *>::operator++   bstarray.inl:1729
namespace f4m_140035470 {
// Steps a cursor over 8-byte entries to the next entry and hands the cursor back.
void*** BSTArrayIterator_op_increment(void*** cursor)
{
    ++*cursor;
    return cursor;
}
}   // namespace f4m_140035470

// @f4 0x140035480
// BSTArrayIterator<SubGraphData>::operator++   bstarray.inl:1729
namespace f4m_140035480 {
// Second instance of the record-stride bump for its own block type.
unsigned long long* BSTArrayIterator_op_increment_2(unsigned long long* self)
{
    *self += 0x70;
    return self;
}
}   // namespace f4m_140035480

// @f4 0x140035490
// BSTArrayIterator<RaceSubGraphData>::operator++   bstarray.inl:1729
namespace f4m_140035490 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};



Object* BSTArrayIterator_op_increment_3(Object* apThis)
{
	apThis->u0 = apThis->u0 + 0x200;
	return apThis;
}
}   // namespace f4m_140035490

// @f4 0x140035fa0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1133
namespace f4m_140035fa0 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_140035fa0

// @f4 0x140036710
// BSTHashMapBase<BSTHashMapTraits<unsigned int,unsigned int,BSTDefaultScatterTable<unsigned int,unsigned int> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140036710 {
extern "C" {
    void BSCRC32_GenerateCRC(uint32_t* out, uint32_t v, uint32_t z);
    void BSTScatterTableKernel_ConditionalRemoveAt(void* a, void* b, uint32_t c, void* d, void* e);
}

void BSTHashMapBase_RemoveAt(char* self, uint32_t* p, void* v)
{
    char* q = self + 8;
    uint32_t out;
    BSCRC32_GenerateCRC(&out, *p, 0);
    void* local = v;
    BSTScatterTableKernel_ConditionalRemoveAt(q, *(void**)(q + 0x20), out, p, &local);
}
}   // namespace f4m_140036710

// @f4 0x140036770
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:681
namespace f4m_140036770 {
void BSTScatterTableKernel_ConditionalRemoveAt(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt(object, source, count, context, copy);
}
}   // namespace f4m_140036770

// @f4 0x1400367a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1150
namespace f4m_1400367a0 {
extern "C" {
    void BSCRC32_GenerateCRC(uint32_t* out, uint32_t v, uint32_t z);
    void BSTScatterTableKernel_ConditionalRemoveAt(void* a, void* b, uint32_t c, void* d, void* e);
}

void BSTScatterTableBase_RemoveAtImpl(char* self, uint32_t* p, void* v)
{
    uint32_t out;
    BSCRC32_GenerateCRC(&out, *p, 0);
    void* local = v;
    BSTScatterTableKernel_ConditionalRemoveAt(self, *(void**)(self + 0x20), out, p, &local);
}
}   // namespace f4m_1400367a0

// @f4 0x140036d30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<uns   bstscattertable.h:1077
namespace f4m_140036d30 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140036d30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140036d30* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140036d30* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_140036d30* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140036d30
