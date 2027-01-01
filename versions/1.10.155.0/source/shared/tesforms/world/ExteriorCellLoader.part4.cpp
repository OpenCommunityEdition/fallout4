#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <new>
#include <atomic>
#include "BSSimpleList.h"
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x140394030
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:342
namespace f4m_140394040 {
// Reference-counted object whose release goes through the vtable's first slot.
struct RefObject
{
    virtual void Delete(uint32_t flags);

    uint8_t reserved08[0x28];   // 0x08 - 0x2F
    long refCount;              // +0x30
};

// One entry of the chained bucket array: key, referenced object, chain link.
struct HashEntry
{
    uint32_t key;               // +0x00
    uint32_t reserved04;        // +0x04
    RefObject* value;           // +0x08
    HashEntry* next;            // +0x10
};

// The owner of the bucket array.
struct HashTable
{
    uint32_t reserved00;        // +0x00
    uint32_t bucketCount;       // +0x04
    uint32_t reserved08;        // +0x08
    uint32_t reserved0C;        // +0x0C
    HashEntry* lastEntry;       // +0x10
};

bool BSTScatterTableKernel_GetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, RefObject** out)
{
    HashEntry* found = 0;
    if (entries)
    {
        uint64_t index = (uint64_t)(table->bucketCount - 1) & hash;
        HashEntry* entry = &entries[index];
        if (entry)
        {
            if (entry->next)
            {
                uint32_t id = *key;
                do
                {
                    if (entry->key == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != table->lastEntry);
            }
        }
    }

    bool result = found != 0;
    if (result)
    {
        RefObject* value = found->value;
        RefObject* old = *out;
        if (old != value)
        {
            if (value)
                _InterlockedIncrement(&value->refCount);
            *out = value;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Delete(1);
        }
    }
    return result;
}
}   // namespace f4m_140394040

// @f4 0x140395480
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CellLoaderTask>,BSTDefaultScatterTable<unsigned int,NiPointer<CellLoaderTask> > > >::GetAt   bsthashmap.h:211
namespace f4m_140395490 {
// BSTHashMapBase_GetAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140395490
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_140395490
{
	void*           vtbl;   // 00
	Table_140395490 table;  // 08

	void BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value);
};
void Owner_140395490::BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value)
{
	Table_140395490* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_2(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140395490

// @f4 0x140395540
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1133
namespace f4m_140395550 {
// BSTScatterTableBase_GetAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140395550
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_140395550::BSTScatterTableBase_GetAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_140395550* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_2(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140395550

// @f4 0x140395aa0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<CellLoaderTask>,BSTDefaultScatterTable<unsigned int,NiPointer<CellLoaderTask> > > >::RemoveAt   bsthashmap.h:228
namespace f4m_140395ab0 {
void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);

struct RefCounted;

struct RefPointer {
    RefCounted* object;
};

struct ScatterEntry {
    uint32_t key;
    RefPointer value;
    ScatterEntry* next;
};

struct CopyValue {
    RefPointer* out;
};

struct RefScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0C;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterEntry* table, uint32_t hash, const uint32_t& key, const CopyValue& copy);
};

struct RefScatterOwner {
    const void* const* vtable;
    RefScatterTable table;

    bool BSTHashMapBase_RemoveAt_2(const uint32_t& key, RefPointer& out);
};

bool RefScatterOwner::BSTHashMapBase_RemoveAt_2(const uint32_t& key, RefPointer& out)
{
    RefScatterTable& map = table;
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    CopyValue copy = {&out};
    return map.BSTScatterTableKernel_ConditionalRemoveAt(map.entries, hash, key, copy);
}
}   // namespace f4m_140395ab0

// @f4 0x140395b00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatte   bstscattertable.h:681
namespace f4m_140395b10 {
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
}   // namespace f4m_140395b10

// @f4 0x140395c30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<CellLoaderTask>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:1150
namespace f4m_140395c40 {
// BSTScatterTableBase_RemoveAtImpl_2: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140395c40
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_2(const uint32_t& a_key, void* a_value);
};

void Table_140395c40::BSTScatterTableBase_RemoveAtImpl_2(const uint32_t& a_key, void* a_value)
{
	Table_140395c40* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140395c40
