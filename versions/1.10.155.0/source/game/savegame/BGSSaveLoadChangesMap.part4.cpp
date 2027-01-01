#include "f4_common.h"
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140cd9670
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1133
namespace f4m_140cd9680 {
// One 0x20-byte chain node: the dword key, two qword payloads and the chain
// link.  src: reasoned name
struct HashEntry {
    uint32_t m_uiKey;    // +0x00
    char pad04[4];       // +0x04
    void* m_pValue0;     // +0x08
    void* m_pValue1;     // +0x10
    HashEntry* m_pNext;  // +0x18
};

// The hash table: the mask at +0x04, the end sentinel at +0x10 and the bucket
// array at +0x20.  src: reasoned name
struct HashTable {
    uint32_t m_uiCount;      // +0x00
    uint32_t m_uiMask;       // +0x04
    char pad08[8];           // +0x08
    HashEntry* m_pSentinel;  // +0x10
    char pad18[8];           // +0x18
    HashEntry* m_pData;      // +0x20
};

// The two qwords copied out of a found node.  src: reasoned name
struct LookupOut {
    void* m_pValue0;  // +0x00
    void* m_pValue1;  // +0x08
};

// Hashes the 32-bit key.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC(uint32_t* puiHash, uint32_t uiKey, uint32_t uiSeed);

// Looks the key up and copies its two payload pointers out.  src: reasoned name
bool BSTScatterTableBase_GetAtImpl(HashTable* pTable, uint32_t* pKey, LookupOut* pOut)
{
    uint32_t uiHash;
    BSCRC32_GenerateCRC(&uiHash, *pKey, 0);

    HashEntry* pFound = NULL;
    HashEntry* pData = pTable->m_pData;
    if (pData != NULL)
    {
        HashEntry* pEntry = &pData[((size_t)(pTable->m_uiMask - 1)) & (size_t)uiHash];
        if (pEntry != NULL && pEntry->m_pNext != NULL)
        {
            while (pEntry != NULL)
            {
                if (pEntry->m_uiKey == *pKey)
                {
                    pFound = pEntry;
                    break;
                }

                pEntry = pEntry->m_pNext;
                if (pEntry == NULL)
                    break;
                if (pEntry == pTable->m_pSentinel)
                    break;
            }
        }
    }

    bool bFound = pFound != NULL;
    if (bFound)
    {
        pOut->m_pValue0 = pFound->m_pValue0;
        pOut->m_pValue1 = pFound->m_pValue1;
    }
    return bFound;
}
}   // namespace f4m_140cd9680

// @f4 0x140cd9a20
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSFormChanges,BSTDefaultScatterTable<unsigned int,BGSFormChanges> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140cd9a30 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140cd9a30
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140cd9a30
{
	void*           vtbl;   // 00
	Table_140cd9a30 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_140cd9a30::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_140cd9a30* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd9a30

// @f4 0x140cd9a80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:681
namespace f4m_140cd9a90 {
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
}   // namespace f4m_140cd9a90

// @f4 0x140cd9ab0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<u   bstscattertable.h:1150
namespace f4m_140cd9ac0 {
// BSTScatterTableBase_RemoveAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cd9ac0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_140cd9ac0::BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_140cd9ac0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cd9ac0
