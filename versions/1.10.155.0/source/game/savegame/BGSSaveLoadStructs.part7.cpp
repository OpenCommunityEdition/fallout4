#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <atomic>
#include <windows.h>
#include <new>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <stdint.h>
#include "BSSimpleList.h"

// @f4 0x140d04600
// BSSimpleList<MiscSaveStat *>::AddHead   bssimplelist.inl:93
namespace f4m_140d04610 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140d04610

// @f4 0x140d046a0
// BSSimpleList<SavedFormData *>::AddHead   bssimplelist.inl:93
namespace f4m_140d046b0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead_2(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140d046b0

// @f4 0x140d04d00
// BSTHashMapBase<BSTHashMapTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTDefaultScatterTable<TESForm *,BGSSaveLoadBaseObjectStats> > >::GetAt   bsthashmap.h:211
namespace f4m_140d04d10 {
struct HashTable;

void BSCRC32_GenerateCRC_2(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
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
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_140d04d10

// @f4 0x140d04ec0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSFormChanges,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<   bstscattertable.h:1133
namespace f4m_140d04ed0 {
// Hash helper: writes the CRC32 of a key into a_crc.
void BSCRC32_GenerateCRC(uint32_t* a_crc, uint32_t a_key, uint32_t a_initial);

// src: PDB 1.10.155
struct BGSFormChanges
{
	struct ChangeFlags
	{
		uint64_t iFlags;
	};
	ChangeFlags iChangeFlags;
	struct UnloadedFormBufferState
	{
		struct BufferState
		{
			void* pBuffer;
		};
		BufferState Buffer;
	};
	UnloadedFormBufferState UnloadedFormBuffer;
};

// src: PDB 1.10.155
struct BSTScatterTableEntry
{
	uint32_t Key;
	BGSFormChanges Value;
	BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155
struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	void* unk08;
	BSTScatterTableEntry* pTerminator;
	void* unk18;
	BSTScatterTableEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl(BSTScatterTableBase* a_this, const uint32_t& a_key, BGSFormChanges& a_value)
{
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);

	BSTScatterTableEntry* found = nullptr;
	if (a_this->pTable != nullptr)
	{
		BSTScatterTableEntry* entry = &a_this->pTable[hash & (a_this->uiSize - 1)];
		if (entry != nullptr && entry->pNext != nullptr)
		{
		scan:
			if (entry->Key == a_key)
			{
				found = entry;
			}
			else
			{
				entry = entry->pNext;
				if (entry != nullptr && entry != a_this->pTerminator)
				{
					goto scan;
				}
			}
		}
	}

	const bool result = found != nullptr;
	if (result)
	{
		a_value = found->Value;
	}
	return result;
}
}   // namespace f4m_140d04ed0

// @f4 0x140d04f60
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSSaveLoadBaseObjectStats,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1133
namespace f4m_140d04f70 {
// BSTScatterTableBase_GetAtImpl_2: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140d04f70
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_2(void* const& a_key, void* a_value);
};

void Table_140d04f70::BSTScatterTableBase_GetAtImpl_2(void* const& a_key, void* a_value)
{
	Table_140d04f70* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140d04f70

// @f4 0x140d05450
// BSSimpleList<MiscSaveStat *>::Insert   bssimplelist.inl:478
namespace f4m_140d05460 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn_140d05460)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn_140d05460)(void* item, void* userData);

extern "C" void BSSimpleList_AddHead(BSSimpleList<void*>* self, void* const* item, AllocFn_140d05460 alloc, void* userData);

namespace sl_140d05460 {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
};

} // namespace sl_140d05460

extern "C" void BSSimpleList_Insert(BSSimpleList<void*>* self, void* const item, CmpFn_140d05460 cmp, AllocFn_140d05460 alloc, void* userData) {
    if (!item) {
        return;
    }
    void* val = item;
    bool inserted = false;
    BSSimpleList<void*>* prev = 0;
    BSSimpleList<void*>* cur = self;
    while (cur && !inserted) {
        if (!cur->m_item) {
            cur->m_item = val;
            inserted = true;
        } else if (cmp(val, cur->m_item) <= 0) {
            if (!prev) {
                BSSimpleList_AddHead(self, &item, alloc, userData);
            } else {
                BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05460::ListNode(val));
                prev->m_pkNext = n;
                n->m_pkNext = cur;
            }
            inserted = true;
        } else if (!cur->m_pkNext) {
            BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05460::ListNode(val));
            cur->m_pkNext = n;
            inserted = true;
        }
        prev = cur;
        cur = cur->m_pkNext;
    }
}
}   // namespace f4m_140d05460

// @f4 0x140d055f0
// BSSimpleList<SavedFormData *>::Insert   bssimplelist.inl:478
namespace f4m_140d05600 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool alignAligned);

typedef int32_t (*CmpFn_140d05600)(void* a, void* b);
typedef BSSimpleList<void*>* (*AllocFn_140d05600)(void* item, void* userData);

extern "C" void BSSimpleList_AddHead_2(BSSimpleList<void*>* self, void* const* item, AllocFn_140d05600 alloc, void* userData);

namespace sl_140d05600 {

struct ListNode : BSSimpleList<void*> {
    __forceinline ListNode(void* item) {
        m_item = item;
        m_pkNext = 0;
    }
    __forceinline static void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
};

} // namespace sl_140d05600

extern "C" void BSSimpleList_Insert_2(BSSimpleList<void*>* self, void* const item, CmpFn_140d05600 cmp, AllocFn_140d05600 alloc, void* userData) {
    if (!item) {
        return;
    }
    void* val = item;
    bool inserted = false;
    BSSimpleList<void*>* prev = 0;
    BSSimpleList<void*>* cur = self;
    while (cur && !inserted) {
        if (!cur->m_item) {
            cur->m_item = val;
            inserted = true;
        } else if (cmp(val, cur->m_item) <= 0) {
            if (!prev) {
                BSSimpleList_AddHead_2(self, &item, alloc, userData);
            } else {
                BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05600::ListNode(val));
                prev->m_pkNext = n;
                n->m_pkNext = cur;
            }
            inserted = true;
        } else if (!cur->m_pkNext) {
            BSSimpleList<void*>* n = alloc ? alloc(val, userData) : static_cast<BSSimpleList<void*>*>(new sl_140d05600::ListNode(val));
            cur->m_pkNext = n;
            inserted = true;
        }
        prev = cur;
        cur = cur->m_pkNext;
    }
}
}   // namespace f4m_140d05600
