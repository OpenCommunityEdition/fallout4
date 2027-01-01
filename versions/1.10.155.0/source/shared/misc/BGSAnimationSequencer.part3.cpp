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
