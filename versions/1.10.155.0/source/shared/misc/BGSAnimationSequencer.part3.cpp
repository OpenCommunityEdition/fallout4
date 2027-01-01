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
