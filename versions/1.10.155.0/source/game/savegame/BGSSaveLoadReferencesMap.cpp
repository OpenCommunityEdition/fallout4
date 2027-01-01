#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>
#include <atomic>
#include <windows.h>
#include <new>
#include <intrin.h>

// @f4 0x140cfc8d0
// BGSCellNumericIDArrayMap::~BGSCellNumericIDArrayMap   bgssaveloadreferencesmap.cpp:24
namespace f4m_140cfc8e0 {
extern "C" {
    void BGSCellNumericIDArrayMap_Clear(void* param);
    void BSTScatterTableBase_dtor(void* param2);
}

void BGSCellNumericIDArrayMap_dtor(void* param) {
    BGSCellNumericIDArrayMap_Clear(param);
    BSTScatterTableBase_dtor((uint8_t*)param + 8);
}
}   // namespace f4m_140cfc8e0

// @f4 0x140cfc900
// BGSCellNumericIDArrayMap::Clear   bgssaveloadreferencesmap.cpp:29
namespace f4m_140cfc910 {
struct OwnedObject;

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_Deallocate(uint64_t*, OwnedObject*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

// The heap-allocated array owned by one slot of the owner below.
struct SlotArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct SlotEntry
{
    uint64_t unk00;
    SlotArray* array;
    int64_t unk10;
};

struct SlotOwner
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t count;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    SlotEntry* entries;
};

void BGSCellNumericIDArrayMap_Clear(OwnedObject* object)
{
    SlotOwner* owner = (SlotOwner*)object;
    SlotEntry* entry = owner->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = owner->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                SlotArray* array = entry->array;
                if (array != nullptr)
                {
                    if (array->data != nullptr)
                    {
                        array->Deallocate();
                        array->size = 0;
                    }
                    BSTArrayBase_dtor(&array->size);
                    BSTArrayHeapAllocator_dtor(array);
                    if (DAT_1438cce00 != 2)
                    {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)array, 0);
                }
                entry->unk10 = 0;
            }
            ++entry;
        }
    }
    else
    {
        owner->count = 0;
    }
    owner->unk10 = owner->count;
    owner->unk14 = owner->count;
}
}   // namespace f4m_140cfc910

// @f4 0x140cfcb80
// BGSCellNumericIDArrayMap::RemoveReference   bgssaveloadreferencesmap.cpp:53
namespace f4m_140cfcb90 {
// BGSCellNumericIDArrayMap::RemoveReference
// src: PC_PDB_2019 0x140cfcb90
// src: New Vegas twin BGSCellNumericIDArrayMap::RemoveReference (fnv_decomp fallout/misc/saveload/bgssaveloadreferencesmap.cpp), CC0

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* GetData() { return static_cast<T*>(Allocator::data); }
	const T* GetData() const { return static_cast<const T*>(Allocator::data); }

	void Find(const T& item, uint32_t& uiResult) const
	{
		for (int i = 0; (uint32_t)i < size && uiResult == (uint32_t)-1; ++i)
			uiResult = (GetData()[i] == item) ? i : uiResult;
	}
	uint32_t GetIndex(const T& item) const
	{
		uint32_t uiIndex = (uint32_t)-1;
		Find(item, uiIndex);
		return uiIndex;
	}

	void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
	{
		uint32_t uiRemaining = size - auiIndex - auiCount;
		uint32_t uiMove = uiRemaining < auiCount ? uiRemaining : auiCount;
		MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
		size -= auiCount;
	}
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

typedef BSTArray<unsigned int> NumericIDArray;
typedef BSTScatterTableEntry<unsigned int, NumericIDArray*, BSTScatterTableDefaultKVStorage> NumericIDArrayEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NumericIDArray*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<NumericIDArrayEntry>, 8> > NumericIDArrayKernel;

class BGSCellNumericIDArrayMap
{
public:
	void RemoveReference(unsigned int aiCellID, unsigned int aiReferenceID);

	unsigned __int64 uiPad00;
	NumericIDArrayKernel kMap;   // 08
};

void BGSCellNumericIDArrayMap::RemoveReference(unsigned int aiCellID, unsigned int aiReferenceID)
{
	NumericIDArray* pnumericIDArray;
	if (kMap.GetAt(aiCellID, pnumericIDArray))
	{
		uint32_t iindex = pnumericIDArray->GetIndex(aiReferenceID);
		if (iindex != (uint32_t)-1)
			pnumericIDArray->RemoveFast(iindex);
	}
}
}   // namespace f4m_140cfcb90

// @f4 0x140cfcc80
// BGSSaveLoadReferencesMap::BGSSaveLoadReferencesMap   bgssaveloadreferencesmap.cpp:66
namespace f4m_140cfcc90 {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t DAT_1436cdad4;
extern uint32_t DAT_143789f00;
extern uint32_t DAT_143789f04;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// The references a save knows, by form ID and by cell.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
class BGSSaveLoadReferencesMap {
public:
    BGSSaveLoadReferencesMap();

    BSTHashMap<&DAT_1436cdad4> references;
    BSTHashMap<&DAT_143789f00> cellReferences;
    BSTHashMap<&DAT_143789f04> worldReferences;
    BSReadWriteLock lock;
};

// src: modding community (Buffout 4 PDB)
BGSSaveLoadReferencesMap::BGSSaveLoadReferencesMap()
{
}
}   // namespace f4m_140cfcc90

// @f4 0x140cfcd40
// BGSSaveLoadReferencesMap::Clear   bgssaveloadreferencesmap.cpp:76
namespace f4m_140cfcd50 {
// addr: 0x140cfcd50
// src: PC_PDB_2019 0x140cfcd50
// src: public symbol name, PC_PDB_2019 0x140cfcd50

// NoOpFunctor
void BSTScatterTableKernel_NoOpFunctor(const uint32_t& key, const uint32_t& value);
// scatter table destructor
void BSTScatterTableBase_dtor(void* self);

struct ScatterTableBase_140cfcd50 {
    uint32_t hashState;    // 0x00
    uint32_t capacity;     // 0x04
    uint32_t freeCount;    // 0x08
    uint32_t freeOffset;   // 0x0c
    void* endOfChain;      // 0x10
    void* allocator;       // 0x18
    void* entries;         // 0x20
};

struct UIntToUIntMap_140cfcd50 {
    uint32_t hashPolicy;   // 0x00
    uint32_t hashSeed;     // 0x04
    ScatterTableBase_140cfcd50 table;  // 0x08

    struct Entry_140cfcd50 {
        uint32_t key;
        uint32_t value;
        void* link;
    };
};

struct CellReferenceTable_140cfcd50 {
    uint32_t hashState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    void* endOfChain;
    void* allocator;
    void* entries;
};

struct BGSCellNumericIDArrayMap_140cfcd50 {
    uint32_t cellId;
    uint32_t referenceCount;
    CellReferenceTable_140cfcd50 table;  // 0x08

    // Clear
    void BGSCellNumericIDArrayMap_Clear();
};

struct WorldspaceCellMap_140cfcd50 {
    uint32_t hashPolicy;
    uint32_t hashSeed;
    ScatterTableBase_140cfcd50 table;  // 0x08

    struct Entry_140cfcd50 {
        uint32_t key;
        uint32_t pad04;
        BGSCellNumericIDArrayMap_140cfcd50* value;  // 0x08
        void* link;                       // 0x10
    };
};

class MemoryManager_140cfcd50 {
public:
    // Deallocate
    void MemoryManager_Deallocate(void* p, bool aligned);

    friend void operator delete(void* p);

protected:
    // UpdateInitState
    static void MemoryManager_UpdateInitState(char* pBuffer, unsigned int* pFence);
};

extern MemoryManager_140cfcd50 DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline void operator delete(void* p) {
    if (DAT_1438cce00 != 2)
        MemoryManager_140cfcd50::MemoryManager_UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.MemoryManager_Deallocate(p, false);
}

class BGSSaveLoadReferencesMap_140cfcd50 {
public:
    // Clear
    void BGSSaveLoadReferencesMap_Clear();

private:
    UIntToUIntMap_140cfcd50 MovedReferencesMap;                  // 0x00
    BGSCellNumericIDArrayMap_140cfcd50 InteriorReferencesMap;    // 0x30
    WorldspaceCellMap_140cfcd50 WorldspaceReferencesMap;         // 0x60
    BSSpinLock Lock;                                   // 0x90
};

// BGSSaveLoadReferencesMap::Clear
void BGSSaveLoadReferencesMap_140cfcd50::BGSSaveLoadReferencesMap_Clear()
{
    ScatterTableBase_140cfcd50& mtable = MovedReferencesMap.table;
    if (mtable.entries) {
        uint32_t remaining = mtable.capacity;
        if (remaining) {
            UIntToUIntMap_140cfcd50::Entry_140cfcd50* entry = static_cast<UIntToUIntMap_140cfcd50::Entry_140cfcd50*>(mtable.entries);
            do {
                --remaining;
                if (entry->link) {
                    BSTScatterTableKernel_NoOpFunctor(entry->key, entry->value);
                    entry->link = 0;
                }
                ++entry;
            } while (remaining);
        }
    }
    else {
        mtable.capacity = 0;
    }
    mtable.freeCount = mtable.capacity;
    mtable.freeOffset = mtable.capacity;

    InteriorReferencesMap.BGSCellNumericIDArrayMap_Clear();

    ScatterTableBase_140cfcd50& wtable = WorldspaceReferencesMap.table;
    if (wtable.entries) {
        uint32_t remaining = wtable.capacity;
        if (remaining) {
            WorldspaceCellMap_140cfcd50::Entry_140cfcd50* entry = static_cast<WorldspaceCellMap_140cfcd50::Entry_140cfcd50*>(wtable.entries);
            do {
                --remaining;
                if (entry->link) {
                    BGSCellNumericIDArrayMap_140cfcd50* cellMap = entry->value;
                    if (cellMap) {
                        cellMap->BGSCellNumericIDArrayMap_Clear();
                        BSTScatterTableBase_dtor(&cellMap->table);
                        operator delete(cellMap);
                    }
                    entry->link = 0;
                }
                ++entry;
            } while (remaining);
        }
    }
    else {
        wtable.capacity = 0;
    }
    wtable.freeCount = wtable.capacity;
    wtable.freeOffset = wtable.capacity;
}
}   // namespace f4m_140cfcd50

// @f4 0x140cfd340
// BGSSaveLoadReferencesMap::LoadChangedReference   bgssaveloadreferencesmap.cpp:157
namespace f4m_140cfd350 {
namespace {
struct GlobalData { uint8_t unk00[0x350]; void* unk350; };
struct Query { uint32_t unk00; void* unk08; };
struct Result { uint64_t unk00; uint32_t errorCode; uint32_t unk0C; uint32_t unk10; uint8_t unk14[0x20]; };
typedef void (*Reporter)(const char*, uint32_t);
}

extern "C" {
extern GlobalData* pSaveLoadGame;
static inline void* get_manager() { return pSaveLoadGame->unk350; }

extern const char DAT_142d38480[];
extern const char DAT_142d384e0[];
extern const char DAT_142d38540[];
bool BGSSaveLoadChangesMap_GetChanges(void* manager, uint32_t id, Query* query);
uint32_t BGSSaveLoadInitialData_GetInitialDataType(uint32_t id, uint32_t mode, uint32_t detail);
void SaveGameWarning(const char* message, uint32_t code, uint32_t detail);
void BGSSaveLoadInitialData_LoadInitialDataStruct(void** handle, uint32_t kind, Result* result);
void* BGSSaveLoadInitialData_CreateReference(uint32_t id, Result* result, uint32_t flags);
void BGSSaveLoadGame_LoadForm(GlobalData* global, void* object);
bool ReferenceInitialData_GetOriginalLocationCellAndWorld(Result* result, void** found, void** fallback);
void BGSConstructFormsInAllFilesMap_AddReference(void* target, void* found, uint32_t id, uint32_t flags);
void BGSConstructFormsInAllFilesMap_AddReference_2(void* target, void* fallback, uint32_t first, uint32_t second, uint32_t id, uint32_t flags);
}

// src: PC_PDB_2019 0x140cfd350

void BGSSaveLoadReferencesMap_LoadChangedReference(void* unused, uint32_t id, void* target)
{
    uint64_t zero = 0;
    Query query;
    query.unk00 = (uint32_t)zero;
    query.unk08 = (void*)zero;

    if (!BGSSaveLoadChangesMap_GetChanges(get_manager(), id, &query))
        return;

    uint32_t kind = BGSSaveLoadInitialData_GetInitialDataType(id, (uint32_t)(zero + 0x40), query.unk00);

    if ((uint32_t)(kind - 5) > 1) {
        ((Reporter)SaveGameWarning)(DAT_142d38480, id);
        goto cleanup;
    }

    if (query.unk08 == (void*)zero) {
        ((Reporter)SaveGameWarning)(DAT_142d384e0, id);
        goto cleanup;
    }

    Result result;
    BGSSaveLoadInitialData_LoadInitialDataStruct(&query.unk08, kind, &result);

    if (kind == 5) {
        void* created = BGSSaveLoadInitialData_CreateReference(id, &result, 0);
        if (created != 0)
            BGSSaveLoadGame_LoadForm(pSaveLoadGame, created);
        goto cleanup;
    }

    void* found = (void*)zero;
    void* fallback = (void*)zero;

    if (ReferenceInitialData_GetOriginalLocationCellAndWorld(&result, &found, &fallback)) {
        if (found != (void*)zero) {
            BGSConstructFormsInAllFilesMap_AddReference(target, found, id, (uint32_t)zero);
            goto cleanup;
        }
        BGSConstructFormsInAllFilesMap_AddReference_2(target, fallback, result.unk0C, result.unk10, id, (uint32_t)zero);
    } else {
        SaveGameWarning(DAT_142d38540, result.errorCode, id);
    }

cleanup:
    return;
}
}   // namespace f4m_140cfd350

// @f4 0x140cfd4c0
// <lambda_4a6d2788928ddfe022d5940f806f8b87>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cfd4d0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4a6d2788_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cfd4d0

// @f4 0x140cfd590
// <lambda_5a8e17f4158b411ed2d7ec3e37536d22>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cfd5a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5a8e17f4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cfd5a0

// @f4 0x140cfd5b0
// <lambda_5a8e17f4158b411ed2d7ec3e37536d22>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cfd5c0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_5a8e17f4(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cfd5c0

// @f4 0x140cfd660
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:606
namespace f4m_140cfd670 {
struct ScatterTableEntry140cfd670
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140cfd670* next;
};

struct ScatterTable140cfd670
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140cfd670* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140cfd670(ScatterTable140cfd670* table, ScatterTableEntry140cfd670* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140cfd670* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140cfd670* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140cfd670* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140cfd670

// @f4 0x140cfd730
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:342
namespace f4m_140cfd740 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140cfd740

// @f4 0x140cfd7a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:342
namespace f4m_140cfd7b0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140cfd7b0

// @f4 0x140cfd810
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeap   bstscattertable.h:962
namespace f4m_140cfd820 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140cfd820

// @f4 0x140cfd8d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:962
namespace f4m_140cfd8e0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140cfd8e0

// @f4 0x140cfd990
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeap   bstscattertable.h:962
namespace f4m_140cfd9a0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TableEntry {
    uint64_t field_00;
    ArrayHolder* holder;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void BSTScatterTableBase_KillTable_3(Table* table, int unused, bool freeEntries) {
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            TableEntry* entry = entries;
            do {
                --remaining;
                if (entry->field_10) {
                    ArrayHolder* holder = entry->holder;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        BSTArrayBase_dtor(&holder->base);
                        BSTArrayHeapAllocator_dtor(&holder->allocator);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, holder, false);
                    }
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeEntries) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140cfd9a0

// @f4 0x140cfdab0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:962
namespace f4m_140cfdac0 {
struct OwnedObject;
struct PoolEntry;
struct PoolEntryObject;

void BGSCellNumericIDArrayMap_Clear(OwnedObject*);
void BSTScatterTableBase_dtor(uint64_t*);
void MemoryManager_Deallocate(uint64_t*, OwnedObject*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PoolTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry* entries;
};

struct PoolEntry {
    uint64_t unk00;
    PoolEntryObject* object;
    int64_t unk10;
};

struct PoolEntryObject {
    uint64_t unk00;
    uint64_t unk08;
};

int BSTScatterTableBase_KillTable_4(PoolTable* self, void* unused, bool freeAll)
{
    PoolEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                PoolEntryObject* object = entry->object;
                if (object != nullptr)
                {
                    BGSCellNumericIDArrayMap_Clear((OwnedObject*)object);
                    BSTScatterTableBase_dtor(&object->unk08);
                    if (DAT_1438cce00 != 2)
                    {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)object, 0);
                }
                entry->unk10 = 0;
            }
            ++entry;
        }
        if (freeAll)
        {
            PoolEntry* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_140cfdac0

// @f4 0x140cfdbc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:438
namespace f4m_140cfdbd0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140cfdbd0

// @f4 0x140cfdd30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:438
namespace f4m_140cfdd40 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140cfdd40

// @f4 0x140cfdea0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeap   bstscattertable.h:1058
namespace f4m_140cfdeb0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140cfdeb0

// @f4 0x140cfdf30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1058
namespace f4m_140cfdf40 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_140cfdf40

// @f4 0x140cfe250
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeap   bstscattertable.h:1024
namespace f4m_140cfe260 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140cfe260

// @f4 0x140cfe310
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1024
namespace f4m_140cfe320 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140cfe320

// @f4 0x140cfe450
// BSContainer::HashMapDeleter<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *>::operator()   bsthashmaputils.h:36
namespace f4m_140cfe460 {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Alloc_1403774c0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int BSContainer_HashMapDeleter_op_call(Alloc_1403774c0* self, void* unused, Alloc_1403774c0* obj)
{
    if (obj != nullptr) {
        if (obj->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(obj));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
        BSTArrayHeapAllocator_dtor(obj);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_140cfe460

// @f4 0x140cfe4c0
// BSContainer::HashMapDeleter<unsigned int,BGSCellNumericIDArrayMap *>::operator()   bsthashmaputils.h:36
namespace f4m_140cfe4d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BGSCellNumericIDArrayMap_Clear(char*);
void BSTScatterTableBase_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSContainer_HashMapDeleter_op_call_2(char* arg0, char* arg1, char* arg2)
{
    if (arg2 != 0) {
        BGSCellNumericIDArrayMap_Clear(arg2);
        BSTScatterTableBase_dtor((arg2 + 0x8));
        int value3 = DAT_1438cce00;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg2, false);
    }
    return 1;
}
}   // namespace f4m_140cfe4d0

// @f4 0x140cfe530
// BSTScatterTableEntry<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140cfe540 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140cfe540

// @f4 0x140cfe580
// BSTScatterTableEntry<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140cfe590 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object140cfe590 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object140cfe590* BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object140cfe590* Object140cfe590::BSTScatterTableEntry_scalar_deleting_destructor_2(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140cfe590

// @f4 0x140cfe5d0
// BGSCellNumericIDArrayMap::`scalar deleting destructor'
namespace f4m_140cfe5e0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
};
void BGSCellNumericIDArrayMap_Clear(Object* apThis);
void BSTScatterTableBase_dtor(void* apThis);

Object* BGSCellNumericIDArrayMap_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	BGSCellNumericIDArrayMap_Clear(apThis);
	BSTScatterTableBase_dtor(&apThis->k8);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140cfe5e0

// @f4 0x140cfe630
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cfe640 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cfe640

// @f4 0x140cfe680
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cfe690 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cfe690

// @f4 0x140cfe710
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cfe720 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cfe720

// @f4 0x140cfe750
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cfe760 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cfe760

// @f4 0x140cfe7d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:301
namespace f4m_140cfe7e0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cfe7e0

// @f4 0x140cfe830
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:301
namespace f4m_140cfe840 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cfe840

// @f4 0x140cfe890
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeap   bstscattertable.h:1133
namespace f4m_140cfe8a0 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140cfe8a0

// @f4 0x140cfe920
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1133
namespace f4m_140cfe930 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cfe930
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cfe930* next;
};

struct HashMap_140cfe930
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cfe930* sentinel;
    uint64_t unk18;
    HashMapEntry_140cfe930* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(const HashMap_140cfe930* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140cfe930* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cfe930* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140cfe930

// @f4 0x140cfe9c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:236
namespace f4m_140cfe9d0 {
// BSTScatterTableEntry<uint, BSTArray<uint,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UintBSTArrayUintBSTArrayHeapAllocatorEntry {
    uint32_t key;
    void* value;
    UintBSTArrayUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTArray<uint,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UintBSTArrayUintBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTArrayUintBSTArrayHeapAllocatorEntry* GetNewEntry(UintBSTArrayUintBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTArrayUintBSTArrayHeapAllocatorEntry* UintBSTArrayUintBSTArrayHeapAllocatorEntryKernel::GetNewEntry(UintBSTArrayUintBSTArrayHeapAllocatorEntry* entries)
{
    UintBSTArrayUintBSTArrayHeapAllocatorEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cfe9d0

// @f4 0x140cfea20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:236
namespace f4m_140cfea30 {
// BSTScatterTableEntry<uint, BGSCellNumericIDArrayMap*>: one slot of the hash table.
struct UintBGSCellNumericIDArrayMapEntry {
    uint32_t key;
    void* value;
    UintBGSCellNumericIDArrayMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSCellNumericIDArrayMap*: the counts of a hash table.
struct UintBGSCellNumericIDArrayMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSCellNumericIDArrayMapEntry* GetNewEntry(UintBGSCellNumericIDArrayMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSCellNumericIDArrayMapEntry* UintBGSCellNumericIDArrayMapEntryKernel::GetNewEntry(UintBGSCellNumericIDArrayMapEntry* entries)
{
    UintBGSCellNumericIDArrayMapEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cfea30

// @f4 0x140cfeb60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:148
namespace f4m_140cfeb70 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140cfeb70

// @f4 0x140cfeb70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:148
namespace f4m_140cfeb80 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140cfeb80

// @f4 0x140cfeb80
// BSTScatterTableDefaultKVStorage<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *>::QKey   bstscattertable.h:1615
namespace f4m_140cfeb90 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_140cfeb90

// @f4 0x140cfeb90
// BSTScatterTableDefaultKVStorage<unsigned int,BGSCellNumericIDArrayMap *>::QKey   bstscattertable.h:1615
namespace f4m_140cfeba0 {
void* BSTScatterTableDefaultKVStorage_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_140cfeba0

// @f4 0x140cfeba0
// BSTScatterTableEntry<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140cfebb0 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_140cfebb0

// @f4 0x140cfebb0
// BSTScatterTableEntry<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140cfebc0 {
void* BSTScatterTableEntry_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_140cfebc0

// @f4 0x140cfebc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:163
namespace f4m_140cfebd0 {
extern char DAT_143789f00;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_143789f00;
}
}   // namespace f4m_140cfebd0

// @f4 0x140cfebd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:163
namespace f4m_140cfebe0 {
extern char DAT_143789f04;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_2() const
{
    return &DAT_143789f04;
}
}   // namespace f4m_140cfebe0

// @f4 0x140cfebe0
// BSTScatterTableDefaultKVStorage<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *>::QValue   bstscattertable.h:1616
namespace f4m_140cfebf0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cfebf0

// @f4 0x140cfebf0
// BSTScatterTableDefaultKVStorage<unsigned int,BGSCellNumericIDArrayMap *>::QValue   bstscattertable.h:1616
namespace f4m_140cfec00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cfec00

// @f4 0x140cfec00
// BSTScatterTableEntry<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140cfec10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cfec10

// @f4 0x140cfec10
// BSTScatterTableEntry<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140cfec20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cfec20

// @f4 0x140cfec20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeap   bstscattertable.h:916
namespace f4m_140cfec30 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_3(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_3(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cfec30

// @f4 0x140cfed30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:916
namespace f4m_140cfed40 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_4(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_2() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cfed40

// @f4 0x140cfee40
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140cfee50 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140cfee50
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140cfee50
{
	void*           vtbl;   // 00
	Table_140cfee50 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_140cfee50::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_140cfee50* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cfee50

// @f4 0x140cfeea0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:681
namespace f4m_140cfeeb0 {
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
}   // namespace f4m_140cfeeb0

// @f4 0x140cfeed0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeap   bstscattertable.h:1150
namespace f4m_140cfeee0 {
// BSTScatterTableBase_RemoveAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cfeee0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_140cfeee0::BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_140cfeee0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140cfeee0

// @f4 0x140cfef50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:370
namespace f4m_140cfef60 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140cfef60

// @f4 0x140cff0a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:370
namespace f4m_140cff0b0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140cff0b0

// @f4 0x140cff1f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTArray<unsigned int,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeap   bstscattertable.h:1077
namespace f4m_140cff200 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cff200
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140cff200* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140cff200* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_140cff200* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140cff200

// @f4 0x140cff280
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCellNumericIDArrayMap *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatter   bstscattertable.h:1077
namespace f4m_140cff290 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cff290
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140cff290* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_140cff290* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_140cff290* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_140cff290

// @f4 0x142a9d880
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9d890 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9d890

// @f4 0x142a9d890
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a9d8a0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9d8a0

// @f4 0x142a9d8a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a9d8b0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9d8b0

// @f4 0x142bd8950
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd8960 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd8960

// @f4 0x142bd8960
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd8970 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd8970

// @f4 0x142bd8970
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd8980 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd8980
