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

// @f4 0x141b9fd80
// BSTScatterTableEntry<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage>::operator=   bstscattertable.h:75
namespace f4m_141b9fd90 {
// Stand-in for BSFixedString; its copy constructor is BSFixedString_op_assign.
class BSFixedString_FUN_141b41ed0
{
public:
    BSFixedString_FUN_141b41ed0(const BSFixedString_FUN_141b41ed0& other) throw();

    const char* data;
};

struct Entry_141b9fd90
{
    Entry_141b9fd90(const Entry_141b9fd90& other) throw();

    uint32_t id;                            // 0x00
    BSFixedString_FUN_141b41ed0 name;       // 0x08
    uint64_t value;                         // 0x10
};

Entry_141b9fd90::Entry_141b9fd90(const Entry_141b9fd90& other) throw() : id(other.id), name(other.name), value(other.value)
{
}
}   // namespace f4m_141b9fd90

// @f4 0x141b9ff80
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSFixedString,BSTDefaultScatterTable<unsigned int,BSFixedString> > >::CopyKV<BSTHashMapTraits<unsigned int,BSFixedString,BSTDefaultScatterTable<unsigned in   bsthashmap.h:435
namespace f4m_141b9ff90 {
void BSTScatterTableBase_SetAtImpl(void*);

int BSTHashMapBase_CopyKV_op_call(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl(v1);
    return 1;
}
}   // namespace f4m_141b9ff90

// @f4 0x141b9ffa0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:137
namespace f4m_141b9ffb0 {
void BSFixedString_op_assign(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_op_assign(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_141b9ffb0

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

// @f4 0x141ba0400
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<   bstscattertable.h:681
namespace f4m_141ba0410 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_141ba0410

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

// @f4 0x141ba0530
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<un   bstscattertable.h:1150
namespace f4m_141ba0540 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool BSTScatterTableBase_RemoveAtImpl(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    void* tmp = val;
    return BSTScatterTableKernel_ConditionalRemoveAt(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ba0540
