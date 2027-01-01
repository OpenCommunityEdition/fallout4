#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <cstdint>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include <float.h>
#include "NiObject.h"
#include <stddef.h>
#include <string.h>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ba03a0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSFixedString,BSTDefaultScatterTable<unsigned int,BSFixedString> > >::RemoveAt   bsthashmap.h:228
namespace f4m_141ba03b0 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ba03b0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ba03b0
{
	void*           vtbl;   // 00
	Table_141ba03b0 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_141ba03b0::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_141ba03b0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ba03b0

// @f4 0x141ba0430
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1442
namespace f4m_141ba0440 {
extern "C" {
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, int seed);
    void BSFixedString_op_assign(void* dst, const void* src);
    void BSFixedString_dtor(void* slot);
}

struct Entry_141ba0440 {
    uint32_t key;
    uint32_t pad04;
    uint64_t val;
    Entry_141ba0440* next;
};

struct Iter_141ba0440 {
    Entry_141ba0440* cur;
    Entry_141ba0440* end;
};

struct Table_141ba0440 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_141ba0440* sentinel;
    uint64_t pad18;
    Entry_141ba0440* entries;
    Iter_141ba0440 RemoveAtImpl(Iter_141ba0440 pos);
};

// Erases an occupied string-valued scatter-table entry and returns the next valid iterator.
// src: PC_PDB_2019 0x141ba0440
Iter_141ba0440 Table_141ba0440::RemoveAtImpl(Iter_141ba0440 pos) {
    Entry_141ba0440* cur = pos.cur;
    if (cur) {
        Entry_141ba0440* next = cur->next;
        if (next) {
            Entry_141ba0440* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                Entry_141ba0440* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                cur->key = next->key;
                BSFixedString_op_assign(&cur->val, &next->val);
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            BSFixedString_dtor(&toFree->val);
            ++freeCount;
        }
        bool go = true;
        Entry_141ba0440* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_141ba0440 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_141ba0440
