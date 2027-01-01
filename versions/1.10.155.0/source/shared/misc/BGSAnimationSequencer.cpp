#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include <string.h>
#include <new>
#include "BSTArray.h"

// @f4 0x14016ade0
// BGSAnimationSequencer::~BGSAnimationSequencer   bgsanimationsequencer.cpp:48
namespace f4m_14016adf0 {
class OwnedRecord
{
public:
    virtual ~OwnedRecord();
};

struct TableEntry
{
    const char* key;
    OwnedRecord* value;
    TableEntry* next;
};

struct RecordTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* allocator;
    TableEntry* chainEnd;
    TableEntry* entries;
};

struct RecordRegistry
{
    void* owner;
    void* context;
    RecordTable table;
};

void BSFixedString_dtor(const char** key);
void BSTScatterTableBase_dtor(RecordTable* table);

void BGSAnimationSequencer_dtor(RecordRegistry* registry)
{
    RecordTable& table = registry->table;
    TableEntry* entry = table.entries;
    if (entry)
    {
        for (uint32_t remaining = table.capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                delete entry->value;
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
        }
    }
    else
    {
        table.capacity = 0;
    }
    table.freeCount = table.capacity;
    table.freeIndex = table.capacity;
    BSTScatterTableBase_dtor(&table);
}
}   // namespace f4m_14016adf0

// @f4 0x14016ae80
// BGSAnimationSequencer::EvaluateSequence   bgsanimationsequencer.cpp:59
namespace f4m_14016ae90 {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* a, const char* b, size_t n);
extern const char DAT_142c5a670[];

class BGSAnimationSequencer;
class BGSActionData;

struct ActionOutput
{
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    void* pSequence;
    const void* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

class BGSAnimationSequencer
{
public:
    static bool EvaluateSequence(BGSActionData& arData);
private:
    void AddSequence(const BGSActionData& arData) throw();
};

class BGSActionData
{
public:
    virtual void Fn0();
    virtual void Fn1();
    virtual void Fn2();
    virtual BGSAnimationSequencer* GetAnimationSequencer();
    char pad[0x20];
    ActionOutput Output;             // 0x28
    unsigned int uiFlags;            // 0x58
};

// src: PC_PDB_2019 0x14016ae90
bool BGSAnimationSequencer::EvaluateSequence(BGSActionData& arData)
{
    int result = 0;
    arData.Output.iResult = result;
    ActionOutput* out = &arData.Output;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (out->pSequence && out->iResult >= result)
    {
        if (_strnicmp(out->AnimEvent.QString(), DAT_142c5a670, 3) == 0)
        {
            arData.Output.iResult = 2;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            return arData.Output.iResult > result;
        }
        BGSAnimationSequencer* sequencer = arData.GetAnimationSequencer();
        if (sequencer)
        {
            arData.Output.iResult = 1;
            sequencer->AddSequence(arData);
        }
    }
    return arData.Output.iResult > result;
}
}   // namespace f4m_14016ae90

// @f4 0x14016b140
// BGSAnimationSequencer::AddSequence   bgsanimationsequencer.cpp:174
namespace f4m_14016b150 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int aSeed);
}

class TESObjectREFR;
class BGSAction;

class BGSActionData
{
public:
    virtual ~BGSActionData();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BGSActionData* CreateCopy() const;

    TESObjectREFR* pSource;
    TESObjectREFR* pTarget;
    BGSAction* pAction;
    uint32_t eInputType;
    BSFixedString strAnimEvent;
    BSFixedString strTargetEvent;
};

struct ActionMapEntry
{
    BSFixedString key;
    BGSActionData* value;
    ActionMapEntry* next;
};

struct NoOpPreviousValueFunctor
{
};

struct ActionMapKernel
{
    bool BSTScatterTableKernel_SetAt(ActionMapEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, BGSActionData* const& arValue, NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash();
    void Insert(const BSFixedString& arKey, BGSActionData* const& arValue)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        unsigned int hash = crc;
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt(pEntries, hash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash();
    }

    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    ActionMapEntry* pSentinel;
    uint64_t uiAllocator;
    ActionMapEntry* pEntries;
};

struct ActionMap
{
    uint64_t unk00;
    ActionMapKernel kernel;
    void Insert(const BSFixedString& arKey, BGSActionData* const& arValue)
    {
        kernel.Insert(arKey, arValue);
    }
};

class BGSAnimationSequencer
{
public:
    uint32_t uiNumSequences;
    ActionMap ActionsM;

private:
    void AddSequence(const BGSActionData& arData);
};

// src: PC_PDB_2019 0x14016b150
void BGSAnimationSequencer::AddSequence(const BGSActionData& arData)
{
    BGSActionData* pCopy = arData.CreateCopy();
    ActionsM.Insert(arData.strAnimEvent, pCopy);
    ++uiNumSequences;
}
}   // namespace f4m_14016b150

// @f4 0x14016b1f0
// BGSAnimationSequencer::NoAnimationEvent   bgsanimationsequencer.cpp:214
namespace f4m_14016b200 {
class BSFixedString;
const char* BSFixedString_QString(const BSFixedString* name);

// src: compares the first three characters to the literal "NA_" without case sensitivity.
bool HasNAPrefix(const BSFixedString* name)
{
    return _strnicmp(BSFixedString_QString(name), "NA_", 3) == 0;
}
}   // namespace f4m_14016b200

// @f4 0x14016b220
// BGSAnimationSequencer::RemoveSequence   bgsanimationsequencer.cpp:188
namespace f4m_14016b230 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int aSeed);
}

class BSFixedString
{
public:
    const void* pData;
};

class ActionOutput
{
public:
    void ClearAnimEvent();
};

class BGSActionData
{
public:
    char pad00[0x28];
    ActionOutput Output;    // 0x28 (ActionOutput base)
};

struct ActionsEntry_14016b230;

// BSTScatterTableKernel<...>::AlwaysMatchExtractValueFunctor
struct AlwaysMatchExtractValueFunctor_14016b230
{
    BGSActionData** pValue;
};

struct ActionsTable_14016b230;

// BSTScatterTableKernel<...>::ConditionalRemoveAt<AlwaysMatchExtractValueFunctor>
bool BSTScatterTableKernel_ConditionalRemoveAt(ActionsTable_14016b230* apThis, ActionsEntry_14016b230* apEntries, unsigned int auiHash,
                   const BSFixedString& aKey, AlwaysMatchExtractValueFunctor_14016b230& arFunctor);

// BSTHashMap<BSFixedString, BGSActionData*> scatter table
struct ActionsTable_14016b230
{
    bool Remove(const BSFixedString& aKey, BGSActionData*& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey.pData, 0);
        AlwaysMatchExtractValueFunctor_14016b230 functor = { &arValue };
        return BSTScatterTableKernel_ConditionalRemoveAt(this, pEntries, uiHash, aKey, functor);
    }

    uint32_t uiPad00;
    uint32_t uiCapacity;            // 0x04
    uint32_t uiFree;                // 0x08
    uint32_t uiLastFree;            // 0x0c
    ActionsEntry_14016b230* pEOL;   // 0x10
    void* pAllocator;               // 0x18
    ActionsEntry_14016b230* pEntries;   // 0x20
};

class BGSAnimationSequencer
{
public:
    BGSActionData* RemoveSequence(const BSFixedString& arEvent);

    unsigned int uiNumSequences;    // 0x00
    char pad04[0x10 - 0x04];
    ActionsTable_14016b230 ActionsM;   // 0x08 BSTHashMap (table at 0x10)
};

// src: PC_PDB_2019 0x14016b230
BGSActionData* BGSAnimationSequencer::RemoveSequence(const BSFixedString& arEvent)
{
    BGSActionData* pdata = 0;
    if (uiNumSequences)
    {
        ActionsM.Remove(arEvent, pdata);
        if (pdata)
        {
            pdata->Output.ClearAnimEvent();
            --uiNumSequences;
        }
    }
    return pdata;
}
}   // namespace f4m_14016b230

// @f4 0x14016b2c0
// <lambda_1ea7fd10f999ed6fba09237e452171b9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14016b2d0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1ea7fd10_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14016b2d0

// @f4 0x14016b340
// <lambda_b665ccfdbbd96be56ceb8692b2fe1f6f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14016b350 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b665ccfd_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14016b350

// @f4 0x14016b3d0
// <lambda_d9fed0130c33a19796cb9128aea087f3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14016b3e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d9fed013_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14016b3e0

// @f4 0x14016b420
// <lambda_d9fed0130c33a19796cb9128aea087f3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14016b430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d9fed013(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14016b430

// @f4 0x14016b4a0
// <lambda_2490fbff37cfb7dde2464727fa0f06be>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14016b4b0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_2490fbff_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14016b4b0

// @f4 0x14016b4c0
// <lambda_2490fbff37cfb7dde2464727fa0f06be>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14016b4d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2490fbff(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14016b4d0

// @f4 0x14016b510
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:606
namespace f4m_14016b520 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry14016b520
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry14016b520* next;
};

struct ScatterTable14016b520
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14016b520* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove_14016b520(ScatterTable14016b520* table, ScatterTableEntry14016b520* entries, uint32_t hash, const BSFixedString* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14016b520* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14016b520* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry14016b520* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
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
}   // namespace f4m_14016b520

// @f4 0x14016b620
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:962
namespace f4m_14016b630 {
struct MemoryManager;
struct FixedString
{
    const char* text;
};

struct StoredValue
{
    virtual void Delete(uint32_t flags);
};

struct Bucket
{
    FixedString key;
    StoredValue* value;
    Bucket* next;

    void Clear()
    {
        if (next)
        {
            if (value)
                value->Delete(1);
            next = 0;
            BSFixedString_dtor(&key);
        }
    }

    static void BSFixedString_dtor(FixedString* key);
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Bucket* sentinel;
    void* allocator;
    Bucket* buckets;
};

extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

__forceinline void FreeBuckets(Bucket* buckets)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, buckets, false);
}

void BSTScatterTableBase_KillTable(HashTable* table, void* allocator, bool releaseStorage)
{
    Bucket* bucket = table->buckets;
    if (bucket)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            bucket->Clear();
            ++bucket;
        }
        if (releaseStorage)
        {
            FreeBuckets(table->buckets);
            table->capacity = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace f4m_14016b630

// @f4 0x14016b6f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:438
namespace f4m_14016b700 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_14016b700
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_14016b700* m_next;     // 10

	ScatterEntry_14016b700(const BSFixedString& a_key, void* const& a_value, ScatterEntry_14016b700* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_14016b700* a_entry, ScatterEntry_14016b700* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_14016b700
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_14016b700* m_eolPtr;   // 10

	ScatterEntry_14016b700* BSTScatterTableKernel_GetNewEntry(ScatterEntry_14016b700* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_14016b700* Find(ScatterEntry_14016b700* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_14016b700* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_14016b700* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_14016b700::BSTScatterTableKernel_SetAt(ScatterEntry_14016b700* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_14016b700* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_14016b700(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_14016b700* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_14016b700* freeEntry = BSTScatterTableKernel_GetNewEntry(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_14016b700* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_14016b700* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_14016b700), entry, sizeof(ScatterEntry_14016b700));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_14016b700

// @f4 0x14016b860
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1058
namespace f4m_14016b870 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_14016b870

// @f4 0x14016b8f0
// BSTScatterTableDefaultKVStorage<BSFixedString,BGSActionData *>::BSTScatterTableDefaultKVStorage<BSFixedString,BGSActionData *>   bstscattertable.h:1611
namespace f4m_14016b900 {
void BSFixedString_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_14016b900

// @f4 0x14016b920
// BSTScatterTableEntry<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage>   bstscattertable.h:70
namespace f4m_14016b930 {
extern "C" {
void BSFixedString_ctor(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_14016b930

// @f4 0x14016b9b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14016b9c0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, BGSActionData*>: one slot of the hash table.
struct BSFixedStringBGSActionDataEntry {
    void* key;
    void* value;
    BSFixedStringBGSActionDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData*>>
struct BSFixedStringBGSActionDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBGSActionDataEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSFixedStringBGSActionDataEntry), 0, false);
}
}   // namespace f4m_14016b9c0

// @f4 0x14016ba00
// ActionOutput::ClearAnimEvent   bgsactiondata.h:110
namespace f4m_14016ba10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor_2(void*, void*);
void* BSFixedString_op_assign(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void ActionOutput_ClearAnimEvent(Object* apArg1)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(apArg1, DAT_1458d4170);
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor_2(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    BSFixedString_op_assign(&apArg1->m8, DAT_1458d4170);
}
}   // namespace f4m_14016ba10

// @f4 0x14016baa0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:209
namespace f4m_14016bab0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_14016bab0

// @f4 0x14016baf0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:236
namespace f4m_14016bb00 {
// BSTScatterTableEntry<BSFixedString, BGSActionData*>: one slot of the hash table.
struct BSFixedStringBGSActionDataEntry {
    void* key;
    void* value;
    BSFixedStringBGSActionDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BGSActionData*: the counts of a hash table.
struct BSFixedStringBGSActionDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBGSActionDataEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringBGSActionDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBGSActionDataEntry* BSFixedStringBGSActionDataEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringBGSActionDataEntry* entries)
{
    BSFixedStringBGSActionDataEntry* entry = nullptr;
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
}   // namespace f4m_14016bb00

// @f4 0x14016bbd0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14016bbe0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14016bbe0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14016bce0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BGSActionData *,BSTDefaultScatterTable<BSFixedString,BGSActionData *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_14016bcf0 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_14016bcf0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_14016bcf0
{
	void*           vtbl;   // 00
	Table_14016bcf0 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_14016bcf0::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_14016bcf0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_14016bcf0

// @f4 0x14016bd40
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:681
namespace f4m_14016bd50 {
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
}   // namespace f4m_14016bd50

// @f4 0x14016bd70
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1150
namespace f4m_14016bd80 {
struct FUN_14016bd80_Table {
    uint8_t base[0x20];
    void* entries;
};

struct FUN_14016bd80_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC(FUN_14016bd80_Hash* result, uint64_t key, int seed);
void* BSTScatterTableKernel_ConditionalRemoveAt(FUN_14016bd80_Table* table, void* entries, uint32_t hash, const uint64_t* key, const uint64_t* value);

// Hashes the key and looks it up in the table's entry storage together with the supplied value.
void* BSTScatterTableBase_RemoveAtImpl(FUN_14016bd80_Table* table, const uint64_t* key, uint64_t value)
{
    FUN_14016bd80_Hash hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    uint64_t pending = value;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash.value, key, &pending);
}
}   // namespace f4m_14016bd80

// @f4 0x14016bdf0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:370
namespace f4m_14016be00 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14016be00

// @f4 0x14016bf40
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSActionData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1077
namespace f4m_14016bf50 {
struct HashMap_14016bf50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14016bf50* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14016bf50* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14016bf50* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14016bf50

// @f4 0x1429ad0b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429ad0c0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429ad0c0

// @f4 0x1429ad0c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429ad0d0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429ad0d0

// @f4 0x1429ad0d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ad0e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429ad0e0

// @f4 0x142b58590
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b585a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b585a0

// @f4 0x142b585a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b585b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b585b0
