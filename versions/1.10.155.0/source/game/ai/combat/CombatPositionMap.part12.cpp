#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "TESForm.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x1408c29f0
// BSTScatterTableKernel<BSTScatterTableTraits<CombatPositionMap::Key,CombatPosition,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatPositionMap::Key>,BSTScatterTableHeapAllocator<   bstscattertable.h:342
namespace f4m_1408c2a00 {
struct CombatPosition_1408c2a00
{
    float x;
    float y;
    float z;
    float data;
};

struct Key_1408c2a00
{
    uint32_t a;
    uint32_t b;
};

struct Entry_1408c2a00
{
    Key_1408c2a00 key;
    CombatPosition_1408c2a00 value;
    Entry_1408c2a00* next;
};

struct Table_1408c2a00
{
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08;
    Entry_1408c2a00* sentinel;
    uint64_t pad18;
    Entry_1408c2a00* entries;
};

bool BSTScatterTableKernel_GetAt(Table_1408c2a00* table, Entry_1408c2a00* entries, uint32_t hashValue, const Key_1408c2a00& key, CombatPosition_1408c2a00& out)
{
    Entry_1408c2a00* result = 0;
    if (entries) {
        Entry_1408c2a00* e = &entries[hashValue & (table->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key.a == key.a && e->key.b == key.b) {
                    result = e;
                    break;
                }
                    e = e->next;
                
            } while (e && e != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        out.x = result->value.x;
        out.y = result->value.y;
        out.z = result->value.z;
        out.data = result->value.data;
    }
    return found;
}
}   // namespace f4m_1408c2a00

// @f4 0x1408c3ac0
// BSTHashMapBase<BSTHashMapTraits<CombatPositionMap::Key,CombatPosition,BSTDefaultScatterTable<CombatPositionMap::Key,CombatPosition> > >::GetAt   bsthashmap.h:388
namespace f4m_1408c3ad0 {
struct Vec2_1408c3ad0 {
    uint32_t x;
    uint32_t y;
};

struct Vec4_1408c3ad0 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t w;
};

struct Src_1408c3ad0 {
    Vec2_1408c3ad0 a;
    Vec4_1408c3ad0 b;
};

extern "C" void BSTHashMapBase_GetAt(void* unused, Src_1408c3ad0** srcPtr, Vec2_1408c3ad0* outA, Vec4_1408c3ad0* outB)
{
    Src_1408c3ad0* src = *srcPtr;
    if (src == nullptr) {
        return;
    }
    if (src != reinterpret_cast<Src_1408c3ad0*>(outA)) {
        outA->x = src->a.x;
        outA->y = src->a.y;
    }
    Src_1408c3ad0* src2 = *srcPtr;
    outB->x = src2->b.x;
    outB->y = src2->b.y;
    outB->z = src2->b.z;
    outB->w = src2->b.w;
}
}   // namespace f4m_1408c3ad0

// @f4 0x1408c3b00
// BSTHashMapBase<BSTHashMapTraits<CombatPositionMap::Key,CombatPosition,BSTDefaultScatterTable<CombatPositionMap::Key,CombatPosition> > >::GetAt   bsthashmap.h:211
namespace f4m_1408c3b10 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_2(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1408c3b10

// @f4 0x1408c3bf0
// BSTScatterTableBase<BSTScatterTableTraits<CombatPositionMap::Key,CombatPosition,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatPositionMap::Key>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1133
namespace f4m_1408c3c00 {
// BSTScatterTableBase_GetAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1408c3c00
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value);
};

void Table_1408c3c00::BSTScatterTableBase_GetAtImpl(void* const& a_key, void* a_value)
{
	Table_1408c3c00* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1408c3c00
