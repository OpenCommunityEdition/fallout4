#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <memory>
#include <string.h>
#include "BSSimpleList.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x14059ec80
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14059ec90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14059ec90

// @f4 0x14059ecd0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14059ece0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14059ece0

// @f4 0x14059ed20
// BGSScenePhase::BGSScenePhase   bgsscenephase.cpp:97
namespace f4m_14059ed30 {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    int32_t saved;
};

// A list of conditions.  src: PC_PDB_2019 0x14059ed30
class TESCondition {
public:
    TESCondition();

    void* head;
};

// A scene phase.  src: PC_PDB_2019 0x14059ed30
class BGSScenePhase {
public:
    BGSScenePhase();

    TESCondition StartConditions;
    TESCondition CompletionConditions;
    uint16_t iPhaseFlags;
    bool bActive;
    bool bScriptEndRun;
    bool bRunEnd;
};

// src: PC_PDB_2019 0x14059ed30
BGSScenePhase::BGSScenePhase()
{
    MemoryContextScope scope(0x1);
    iPhaseFlags = 0;
    bScriptEndRun = false;
    bRunEnd = false;
    bActive = false;
}
}   // namespace f4m_14059ed30

// @f4 0x14059ed80
// BGSScenePhase::~BGSScenePhase   bgsscenephase.cpp:115
namespace f4m_14059ed90 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void TESCondition_dtor(Object* obj);

void BGSScenePhase_dtor(Object* obj)
{
    TESCondition_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    TESCondition_dtor(obj);
}
}   // namespace f4m_14059ed90

// @f4 0x14059edb0
// BGSScenePhase::Load   bgsscenephase.cpp:119
namespace f4m_14059edc0 {
// Reads one scene phase from a plugin file: its start and completion conditions, flags and quest stages, until
// the phase's end marker.

// src: PC_PDB_2019 (enum name)
enum CHUNK_ID {
    kConditionChunk = 0x41445443,   // CTDA
    kFlagsChunk = 0x4D414E46,       // FNAM
    kPhaseEndChunk = 0x4D414E48,    // HNAM
    kQuestStagesChunk = 0x53514353, // SCQS
    kNextChunk = 0x5458454E         // NEXT
};

// A plugin file being loaded.  src: PC_PDB_2019 (class name)
class TESFile {
public:
    // src: PC_PDB_2019 0x1401316e0
    CHUNK_ID GetTESChunk();
    // src: PC_PDB_2019 0x140131730
    bool NextChunk();
    // src: PC_PDB_2019 0x1401317f0
    bool GetChunkData(void* data, uint32_t size);
};

// src: PC_PDB_2019 (class name)
class TESCondition {
public:
    // src: PC_PDB_2019 0x14072aa30
    void Load(TESFile* apFile);

    void* head;  // 00  src: reasoned name
};

// src: PC_PDB_2019 (struct name)
struct SCENE_QUESTSTAGEDATA {
    // src: PC_PDB_2019 0x14058a540
    SCENE_QUESTSTAGEDATA();

    uint16_t startStage;     // 00  src: reasoned name
    uint16_t completeStage;  // 02  src: reasoned name
};

// src: PC_PDB_2019 (class name)
class BGSScenePhase {
public:
    // src: PC_PDB_2019 0x14059edc0
    bool Load(TESFile* apFile);
    // src: PC_PDB_2019 0x14059f280
    void SetQuestStages(uint16_t aStartStage, uint16_t aCompleteStage);

    TESCondition startConditions;     // 00  src: reasoned name
    TESCondition completeConditions;  // 08  src: reasoned name
    uint16_t flags;                   // 10  src: reasoned name
};

// src: PC_PDB_2019 0x14059edc0
bool BGSScenePhase::Load(TESFile* apFile)
{
    uint32_t conditionSet = 0;
    bool result = true;
    bool done = false;
    while (!done && result) {
        apFile->NextChunk();
        switch (apFile->GetTESChunk()) {
        case kPhaseEndChunk:
            done = true;
            break;
        case 0:
            result = false;
            break;
        case kConditionChunk:
            if (conditionSet) {
                completeConditions.Load(apFile);
            } else {
                startConditions.Load(apFile);
            }
            break;
        case kFlagsChunk:
            apFile->GetChunkData(&flags, 2);
            break;
        case kQuestStagesChunk: {
            SCENE_QUESTSTAGEDATA data;
            apFile->GetChunkData(&data, 4);
            SetQuestStages(data.startStage, data.completeStage);
            break;
        }
        case kNextChunk:
            if (!conditionSet) {
                conditionSet = 1;
            }
            break;
        }
    }
    return result;
}
}   // namespace f4m_14059edc0

// @f4 0x14059eeb0
// BGSScenePhase::InitItem   bgsscenephase.cpp:195
namespace f4m_14059eec0 {
struct Owner;

struct Link {
    void TESCondition_InitItem(Owner* owner);

    void* target;
};

struct Owner {
    uint8_t unk00[0x30];
    struct Registration** registrations;
    uint64_t capacity;
    uint32_t count;
    uint8_t unk44[0xb0 - 0x44];
    void* active;
};

struct Registration {
    __forceinline bool IsPersistent() const {
        return (flags & 1) != 0;
    }
    __forceinline bool IsRegistered() const {
        return ((flags >> 2) & 1) != 0;
    }

    void BGSScenePhase_InitItem(Owner* owner);

    Link first;
    Link second;
    uint16_t flags;
};

// Detaches the registration from owner.
void Registration::BGSScenePhase_InitItem(Owner* owner) {
    first.TESCondition_InitItem(owner);
    second.TESCondition_InitItem(owner);
    if (!IsPersistent() || owner->active) {
        if (IsRegistered()) {
            uint32_t count = owner->count;
            int32_t index = -1;
            for (uint32_t i = 0; i < count; ++i) {
                if (index != -1) {
                    break;
                }
                if (owner->registrations[i] == this) {
                    index = i;
                }
            }
            flags &= 0xfffb;
        }
    }
}
}   // namespace f4m_14059eec0

// @f4 0x14059ef40
// BGSScenePhase::ClearData   bgsscenephase.cpp:219
namespace f4m_14059ef50 {
extern "C" void TESCondition_ClearAllConditionItems(void* self);
extern "C" void BGSScenePhase_SetQuestStages(void* self, uint16_t a, uint16_t b);
extern "C" uint16_t TESQuestStage_usInvalidStageIndexC;

struct Cls_14059ef50 {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

extern "C" void BGSScenePhase_ClearData(Cls_14059ef50* self)
{
    TESCondition_ClearAllConditionItems(self);
    TESCondition_ClearAllConditionItems(&self->unk08);
    self->unk10 = 0;
    uint16_t v = TESQuestStage_usInvalidStageIndexC;
    BGSScenePhase_SetQuestStages(self, v, v);
}
}   // namespace f4m_14059ef50

// @f4 0x14059ef80
// BGSScenePhase::Copy   bgsscenephase.cpp:272
namespace f4m_14059ef90 {
class TESForm;

struct SCENE_QUESTSTAGEDATA
{
    SCENE_QUESTSTAGEDATA() throw();

    uint16_t stage;     // 0x00
    uint16_t idx;       // 0x02
};

class TESCondition
{
public:
    void Copy(const TESCondition* src, TESForm* form);

    void* head;
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, unsigned __int64 data, uint32_t seed);
}

class BGSScenePhase;

struct Entry_14059ef90
{
    BGSScenePhase* key;                 // 0x00
    SCENE_QUESTSTAGEDATA value;         // 0x08
    char pad0c[4];
    Entry_14059ef90* next;              // 0x10
};

struct Table_14059ef90
{
    uint32_t pad00;
    uint32_t capacity;                  // 0x04
    uint32_t free;                      // 0x08
    uint32_t pad0c;
    Entry_14059ef90* sentinel;          // 0x10
    uint64_t pad18;
    Entry_14059ef90* entries;           // 0x20
};

extern Table_14059ef90 DAT_143714c10;

inline Entry_14059ef90* Find_14059ef90(Table_14059ef90* table, Entry_14059ef90* entries, uint32_t hash, BGSScenePhase* const& key)
{
    Entry_14059ef90* result = 0;
    if (entries)
    {
        Entry_14059ef90* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

inline SCENE_QUESTSTAGEDATA GetQuestStageData(BGSScenePhase* apPhase)
{
    SCENE_QUESTSTAGEDATA data;
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)apPhase, 0);
    Entry_14059ef90* found = Find_14059ef90(&DAT_143714c10, DAT_143714c10.entries, hash, apPhase);
    if (found)
        return found->value;
    return data;
}

class BGSScenePhase
{
public:
    void Copy(BGSScenePhase* apCopy);
    void SetQuestStages(uint16_t a, uint16_t b);

    TESCondition StartConditions;           // 0x00
    TESCondition CompletionConditions;      // 0x08
    uint16_t iPhaseFlags;                   // 0x10
    bool bActive;
    bool bScriptEndRun;
    bool bRunEnd;
};

// src: PC_PDB_2019 0x14059ef90
void BGSScenePhase::Copy(BGSScenePhase* apCopy)
{
    StartConditions.Copy(&apCopy->StartConditions, 0);
    CompletionConditions.Copy(&apCopy->CompletionConditions, 0);
    iPhaseFlags = apCopy->iPhaseFlags;

    SCENE_QUESTSTAGEDATA stages = GetQuestStageData(apCopy);
    SetQuestStages(stages.stage, stages.idx);
}
}   // namespace f4m_14059ef90

// @f4 0x14059f1c0
// BGSScenePhase::GetQuestStages   bgsscenephase.cpp:232
namespace f4m_14059f1d0 {
// Hash map at 0x143714c10: capacity +0x04, end sentinel +0x10, entry array +0x20.
extern unsigned char g_143714c14[]; // unsigned int capacity (power of two)
extern unsigned char g_143714c20[]; // Entry* end-of-chain sentinel
extern unsigned char g_143714c30[]; // Entry* bucket array
void SCENE_QUESTSTAGEDATA_ctor(int* outDefault);
void BSCRC32_GenerateCRC(int* outHash, __int64 key, int seed);

struct Entry {
    __int64 key;        // +0x00
    unsigned int value; // +0x08
    int pad;            // +0x0C
    Entry* next;        // +0x10
};
struct It { Entry* e; Entry* end; };

inline It Find(__int64 key, unsigned int hash)
{
    It r; r.e = 0; r.end = 0;
    Entry* entries = *(Entry**)g_143714c30;
    if (!entries) return r;
    Entry* e = &entries[(*(unsigned int*)g_143714c14 - 1) & hash];
    if (!e || !e->next) return r;
    Entry* sentinel = *(Entry**)g_143714c20;
    do {
        if (e->key == key) { r.e = e; return r; }
        e = e->next;
    } while (e && e != sentinel);
    return r;
}

int BGSScenePhase_GetQuestStages(__int64 form, unsigned short* outLow, unsigned short* outHigh)
{
    __int64 key = form; // Q14: copying the parameter frees its home slot for the locals below
    int hash;
    int defaultValue;
    SCENE_QUESTSTAGEDATA_ctor(&defaultValue);
    BSCRC32_GenerateCRC(&hash, key, 0);

    It it = Find(key, hash);
    unsigned int value = it.e ? it.e->value : defaultValue;

    *outLow = (unsigned short)value;
    *outHigh = (unsigned short)(value >> 16);
    return value >> 16;
}
}   // namespace f4m_14059f1d0

// @f4 0x14059f270
// BGSScenePhase::SetQuestStages   bgsscenephase.cpp:248
namespace f4m_14059f280 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor);
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};


class BGSScenePhase;

// src: PC_PDB_2019
struct SCENE_QUESTSTAGEDATA
{
    SCENE_QUESTSTAGEDATA();

    uint16_t usBeginStage;      // 00
    uint16_t usEndStage;        // 02
};

typedef BSTScatterTableTraits<const BGSScenePhase*, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BGSScenePhase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSScenePhase*, SCENE_QUESTSTAGEDATA,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    QuestStageDataTraits;

extern BSTScatterTable<QuestStageDataTraits> DAT_143714c10;     // scene phase -> begin/end quest stages
extern const uint16_t TESQuestStage_usInvalidStageIndexC;    // the "no quest stage" value (0xffff)

// src: PC_PDB_2019
class BGSScenePhase
{
public:
    void SetQuestStages(uint16_t ausBeginStage, uint16_t ausEndStage);
};

// src: PC_PDB_2019 0x14059f280
void BGSScenePhase::SetQuestStages(uint16_t ausBeginStage, uint16_t ausEndStage)
{
    if (ausBeginStage == TESQuestStage_usInvalidStageIndexC && ausEndStage == TESQuestStage_usInvalidStageIndexC) {
        DAT_143714c10.Remove(this);
    } else {
        SCENE_QUESTSTAGEDATA kstageData;
        kstageData.usBeginStage = ausBeginStage;
        kstageData.usEndStage = ausEndStage;
        DAT_143714c10.SetAt(this, kstageData);
    }
}
}   // namespace f4m_14059f280

// @f4 0x14059f5f0
// BGSScenePhase::EndPhase   bgsscenephase.cpp:349
namespace f4m_14059f600 {
// Forward declarations

// TESCondition: pHead at offset 0x00 (from PDB layout) // src: PDB 1.10.155
struct TESCondition
{
    void* pHead;
};

// ConditionCheckParams — local at [rsp+20h]
// Frame: 0x90 total, shadow 0x20, locals 0x70
// pParentQuest (8 bytes) + ConditionCheckParams = 0x70
// ConditionCheckParams = 0x68 bytes
struct ConditionCheckParams
{
    char pad[0x68];
};

// BGSScenePhase layout from PDB 1.10.155
struct BGSScenePhase
{
    TESCondition StartConditions;         // offset 0x00
    TESCondition CompletionConditions;    // offset 0x08
    unsigned __int16 iPhaseFlags;         // offset 0x10
    bool bActive;                         // offset 0x12
    bool bScriptEndRun;                   // offset 0x13
    bool bRunEnd;                         // offset 0x14
};

// BGSScene — pParentQuest at offset 0xa8
struct BGSScene
{
    char pad[0xa8];
    void* pParentQuest;
};

// Callee declarations
char __fastcall BGSScenePhase_RunEndScript(BGSScenePhase*, BGSScene*, unsigned int);
void __fastcall ConditionCheckParams_ctor(ConditionCheckParams*, void*, void*, void*);
char __fastcall TESCondition_IsTrue(TESCondition*, ConditionCheckParams*);

// pPlayer singleton pointer
extern void* pPlayer_f;

// BGSScenePhase::EndPhase // src: PDB 1.10.155
char __fastcall BGSScenePhase_EndPhase(
    BGSScenePhase* thisPtr,
    BGSScene* apParent,
    unsigned int auiPhaseIndex,
    bool abActionsDone)
{
    void* pParentQuest;
    ConditionCheckParams conditionParams;

    if (thisPtr->bActive)
    {
        if (apParent != nullptr)
            pParentQuest = apParent->pParentQuest;
        else
            pParentQuest = nullptr;
        ConditionCheckParams_ctor(&conditionParams, pPlayer_f, nullptr, pParentQuest);
        if (thisPtr->CompletionConditions.pHead != nullptr)
        {
            if (TESCondition_IsTrue(&thisPtr->CompletionConditions, &conditionParams))
                goto LABEL_9;
            if (thisPtr->CompletionConditions.pHead != nullptr)
                goto LABEL_13;
        }
        if (!abActionsDone)
            goto LABEL_13;
    LABEL_9:
        if (thisPtr->bScriptEndRun)
        {
        LABEL_13:
            if (thisPtr->bRunEnd)
            {
                thisPtr->bActive = 0;
                thisPtr->bScriptEndRun = 0;
                thisPtr->bRunEnd = false;
                return 1;
            }
            return 0;
        }
        BGSScenePhase_RunEndScript(thisPtr, apParent, auiPhaseIndex);
        return 0;
    }
    return 0;
}
}   // namespace f4m_14059f600

// @f4 0x14059f6d0
// BGSScenePhase::ScriptCallback   bgsscenephase.cpp:403
namespace f4m_14059f6e0 {
extern void *TESForm_GetFormByNumericID(uint32_t formID);
// src: reasoned — marks the indexed entry of an enabled form list.
void MarkIndexedFormListEntry(uint32_t formID, uint32_t index) {
  uint8_t *form = static_cast<uint8_t *>(TESForm_GetFormByNumericID(formID));
  if (form && (form[0x28] & 1) &&
      *reinterpret_cast<const uint32_t *>(form + 0x40) > index) {
    void **entries = *reinterpret_cast<void ***>(form + 0x30);
    uint8_t *entry = static_cast<uint8_t *>(entries[index]);
    if (entry)
      entry[0x14] = 1;
  }
}
}   // namespace f4m_14059f6e0

// @f4 0x14059f710
// BGSScenePhase::CheckStartConditions   bgsscenephase.cpp:298
namespace f4m_14059f720 {
extern "C" void* pPlayer_f;
extern "C" void ConditionCheckParams_ctor(void* self, void* a2, void* a3, void* a4);
extern "C" void TESCondition_IsTrue(void* self, void* a2);

extern "C" void BGSScenePhase_CheckStartConditions(void* self, void* obj)
{
    void* r9;
    if (obj != nullptr) {
        r9 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xA8);
    } else {
        r9 = nullptr;
    }
    uint8_t buffer[0x70];
    ConditionCheckParams_ctor(buffer, pPlayer_f, nullptr, r9);
    TESCondition_IsTrue(self, buffer);
}
}   // namespace f4m_14059f720

// @f4 0x14059f760
// BGSScenePhase::LoadGame   bgsscenephase.cpp:416
namespace f4m_14059f770 {
struct Object;

struct Member12_Object
{
	char data[0x1];
};

struct Member13_Object
{
	char data[0x1];
};

struct Member14_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x12];
	Member12_Object k12;
	Member13_Object k13;
	Member14_Object k14;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void BGSScenePhase_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k14, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k13, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k12, 1, 1);
}
}   // namespace f4m_14059f770

// @f4 0x14059f7c0
// BGSScenePhase::SaveGame   bgsscenephase.cpp:424
namespace f4m_14059f7d0 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Src_14059f7d0 {
    uint8_t unk00[0x12];
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
};

struct Dst_14059f7d0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void BGSScenePhase_SaveGame(Src_14059f7d0* src, Dst_14059f7d0* dst)
{
    uint32_t idx = dst->size;
    uint8_t b0 = src->unk14;
    ++idx;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b0;
    dst->size = idx;

    uint8_t b1 = src->unk13;
    ++idx;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b1;
    dst->size = idx;

    uint8_t b2 = src->unk12;
    ++idx;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b2;
    dst->size = idx;
}
}   // namespace f4m_14059f7d0

// @f4 0x14059f870
// BGSScenePhase::Revert   bgsscenephase.cpp:432
namespace f4m_14059f880 {
// Reasoned: clears three state bytes (0x12-0x14).
struct FUN_14059f880_Object
{
    void BGSScenePhase_Revert();

    uint8_t unk00[0x12];
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
};

void FUN_14059f880_Object::BGSScenePhase_Revert()
{
    unk13 = 0;
    unk14 = 0;
    unk12 = 0;
}
}   // namespace f4m_14059f880

// @f4 0x14059f890
// <lambda_c5a9fa573e541d19738b40553154eff5>::operator()   bgsbasealias.h:166
namespace f4m_14059f8a0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_c5a9fa57_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14059f8a0

// @f4 0x14059f8c0
// <lambda_c5a9fa573e541d19738b40553154eff5>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14059f8d0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_c5a9fa57(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14059f8d0

// @f4 0x14059f900
// <lambda_6f7afdf1b1b6c5d7070f88528b460a4d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14059f910 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_6f7afdf1_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14059f910

// @f4 0x14059f980
// <lambda_ed24befc76d65b1b97d005b6485f66c6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14059f990 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ed24befc_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14059f990

// @f4 0x14059fa10
// <lambda_35707c0fc2bcc7bf50d52bd0bb82d659>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14059fa20 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_35707c0f_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14059fa20

// @f4 0x14059fa60
// <lambda_35707c0fc2bcc7bf50d52bd0bb82d659>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14059fa70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_35707c0f(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14059fa70

// @f4 0x14059fae0
// <lambda_0980ae06361d958fb34b0cc3b812f107>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14059faf0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_0980ae06_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14059faf0

// @f4 0x14059fb00
// <lambda_0980ae06361d958fb34b0cc3b812f107>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14059fb10 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_0980ae06(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14059fb10

// @f4 0x14059fb50
// BSCRC32::CRC<BGSScenePhase const *>   bscrc32.h:107
namespace f4m_14059fb60 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14059fb60

// @f4 0x14059fb70
// BSCRC32::CRC<BGSScenePhase const *>   bscrc32.h:96
namespace f4m_14059fb80 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_14059fb80

// @f4 0x14059fb90
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAlloca   bstscattertable.h:606
namespace f4m_14059fba0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_14059fba0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14059fba0

// @f4 0x14059fc60
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAlloca   bstscattertable.h:342
namespace f4m_14059fc70 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_14059fc70

// @f4 0x14059fcd0
// BSTScatterTableBase<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAllocato   bstscattertable.h:962
namespace f4m_14059fce0 {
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
}   // namespace f4m_14059fce0

// @f4 0x14059fd90
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAlloca   bstscattertable.h:438
namespace f4m_14059fda0 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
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
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14059fda0

// @f4 0x14059ff00
// BSTScatterTableBase<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAllocato   bstscattertable.h:1058
namespace f4m_14059ff10 {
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
}   // namespace f4m_14059ff10

// @f4 0x1405a00a0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>::ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>   tesobjectrefr_events.h:92
namespace f4m_1405a00b0 {
extern "C" void* DAT_142cb7de0;
extern "C" void* imp_strncpy_s;
extern "C" void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* self);

struct Cls_1405a00b0 {
    void* vtable;
    char name[0x50];
    void* unk58;
};

extern "C" Cls_1405a00b0* REFREventCallbacks_ConcreteEventCallbackFactory_ctor(Cls_1405a00b0* self, const char* src)
{
    self->unk58 = nullptr;
    self->vtable = &DAT_142cb7de0;
    strncpy_s(self->name, 0x50, src, 0x4F);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(self);
    return self;
}
}   // namespace f4m_1405a00b0

// @f4 0x1405a0170
// BSTScatterTableBase<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAllocato   bstscattertable.h:1024
namespace f4m_1405a0180 {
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

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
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
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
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
}   // namespace f4m_1405a0180

// @f4 0x1405a0270
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>::~ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>   tesobjectrefr_events.h:96
namespace f4m_1405a0280 {
extern void* DAT_142cb7de0[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor(void** apThis)
{
	*apThis = DAT_142cb7de0;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace f4m_1405a0280

// @f4 0x1405a02d0
// `anonymous namespace'::ScenePhaseResultsCallBack::operator()   bgsscenephase.cpp:43
namespace f4m_1405a02e0 {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

struct Obj_1405a02e0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

struct Res_1405a02e0 {
    uint8_t unk00[0x28];
    uint8_t flags;
    uint8_t unk29[0x07];
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t count;
};

extern "C" void ScenePhaseResultsCallBack_op_call(Obj_1405a02e0* self)
{
    uint32_t index = self->unk14;
    Res_1405a02e0* res = static_cast<Res_1405a02e0*>(TESForm_GetFormByNumericID(self->unk10));
    if (res != nullptr && (res->flags & 1) != 0 && res->count > index) {
        void** items = static_cast<void**>(res->unk30);
        uint8_t* item = static_cast<uint8_t*>(items[index]);
        if (item != nullptr) {
            item[0x14] = 1;
        }
    }
}
}   // namespace f4m_1405a02e0

// @f4 0x1405a0310
// BSTScatterTableEntry<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1405a0320 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1405a0320

// @f4 0x1405a0360
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>::`scalar deleting destructor'
namespace f4m_1405a0370 {
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
extern const void* const DAT_142cb7de0[];
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfScenePhaseResultsCallBack; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfScenePhaseResultsCallBack(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb7de0;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(object);
    REFREventCallbacks_IEventCallbackFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405a0370

// @f4 0x1405a03d0
// `anonymous namespace'::ScenePhaseResultsCallBack::`scalar deleting destructor'
namespace f4m_1405a03e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void REFREventCallbacks_IEventCallback_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ScenePhaseResultsCallBack_scalar_deleting_destructor(void* object, uint32_t flags)
{
    REFREventCallbacks_IEventCallback_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405a03e0

// @f4 0x1405a0440
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1405a0450 {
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
}   // namespace f4m_1405a0450

// @f4 0x1405a04b0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>::Create   tesobjectrefr_events.h:100
namespace f4m_1405a04c0 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace REFREventCallbacks
{
class IEventCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IEventCallback();
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

class IEventCallbackFactory
{
public:
    virtual ~IEventCallbackFactory();
    virtual void Create(BSTSmartPointer<IEventCallback>& apNewObj) const = 0;
};

template <class T>
class ConcreteEventCallbackFactory : public IEventCallbackFactory
{
public:
    virtual void Create(BSTSmartPointer<IEventCallback>& apNewObj) const;
};

template <class T>
void ConcreteEventCallbackFactory<T>::Create(BSTSmartPointer<IEventCallback>& apNewObj) const
{
    apNewObj = new T();
}
}

namespace
{
class ScenePhaseResultsCallBack : public REFREventCallbacks::IEventCallback
{
public:
    ScenePhaseResultsCallBack() : uiUnk10(0), uiUnk14(0) {}
    virtual ~ScenePhaseResultsCallBack();
    unsigned int uiUnk10;
    unsigned int uiUnk14;
};
}

// src: PC_PDB_2019 0x1405a04c0
template class REFREventCallbacks::ConcreteEventCallbackFactory<ScenePhaseResultsCallBack>;
}   // namespace f4m_1405a04c0

// @f4 0x1405a0550
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405a0560 {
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
}   // namespace f4m_1405a0560

// @f4 0x1405a05b0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAlloca   bstscattertable.h:301
namespace f4m_1405a05c0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1405a05c0

// @f4 0x1405a0610
// BSTScatterTableBase<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAllocato   bstscattertable.h:1133
namespace f4m_1405a0620 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_1405a0620

// @f4 0x1405a06b0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>::GetCallbackType   tesobjectrefr_events.h:104
namespace f4m_1405a06c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405a06c0

// @f4 0x1405a06c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAlloca   bstscattertable.h:236
namespace f4m_1405a06d0 {
struct ScatterSlot {
    void* key;
    void* value;
    void* link;
};

struct ScatterState {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t count;
    uint32_t hint;
};

// src: reasoned name; masked probe of scatter-table slots beside BSTScatterTable::Grow at 0x1405a0900.
ScatterSlot* FindFreeScatterSlot(ScatterState* state, ScatterSlot* slots) {
    ScatterSlot* result = nullptr;
    if (state->count == 0) {
        return result;
    }
    uint32_t mask = state->capacity - 1;
    size_t hint = state->hint;
    do {
        uint32_t index = uint32_t(hint - 1) & mask;
        hint = index;
        ScatterSlot* slot = &slots[index];
        state->hint = uint32_t(hint);
        if (slot->link == nullptr) {
            result = slot;
        }
    } while (result == nullptr);
    --state->count;
    return result;
}
}   // namespace f4m_1405a06d0

// @f4 0x1405a0720
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>::GetNext   tesobjectrefr_events.h:108
namespace f4m_1405a0730 {
struct ObjectWithPointer58 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  void *unk48;
  void *unk50;
  void *pointer58;
};

void *REFREventCallbacks_ConcreteEventCallbackFactory_GetNext(ObjectWithPointer58 *object) { return object->pointer58; }
}   // namespace f4m_1405a0730

// @f4 0x1405a0730
// `anonymous namespace'::ScenePhaseResultsCallBack::GetType   bgsscenephase.cpp:63
namespace f4m_1405a0740 {
extern void* DAT_1459daae0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459daae0.
void* ScenePhaseResultsCallBack_GetType()
{
    return &DAT_1459daae0;
}
}   // namespace f4m_1405a0740

// @f4 0x1405a0740
// BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>::Hash   bstscattertable.h:1634
namespace f4m_1405a0750 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1405a0750

// @f4 0x1405a07d0
// `anonymous namespace'::ScenePhaseResultsCallBack::Load   bgsscenephase.cpp:66
namespace f4m_1405a07e0 {
// Storage interface used by the save/load stream. The Read method occupies
// virtual slot 4 of its vtable. // src: reasoned
struct BSStorage
{
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void Slot3() {}
    virtual int Read(unsigned int aSize, unsigned char* aBuffer) { return 0; }
};

// Compact three-byte numeric form ID as stored in the save file. // src: PDB 1.10.155
struct BGSNumericIDIndex
{
    unsigned char cData1;
    unsigned char cData2;
    unsigned char cData3;
};

// Scene-phase result callback state. // src: PDB 1.10.155
struct ScenePhaseResultsCallBack
{
    char pad0[0x10];
    unsigned int uiSceneFormID;
    unsigned int uiPhaseID;
};

extern "C" {
    char REFREventCallbacks_IEventCallback_Load(ScenePhaseResultsCallBack* apThis, BSStorage* apStorage);
    unsigned int BGSNumericIDIndex_GetNumericID(BGSNumericIDIndex* apIndex);
}

// `anonymous namespace'::ScenePhaseResultsCallBack::Load  // src: PDB 1.10.155
char ScenePhaseResultsCallBack_Load(ScenePhaseResultsCallBack* apThis, BSStorage* apStorage)
{
    char loaded = REFREventCallbacks_IEventCallback_Load(apThis, apStorage);

    BGSNumericIDIndex formIDIndex;
    formIDIndex.cData1 = 0;
    formIDIndex.cData2 = 0;
    formIDIndex.cData3 = 0;

    bool ok = loaded != 0 && apStorage->Read(3, (unsigned char*)&formIDIndex) == 0;
    apThis->uiSceneFormID = BGSNumericIDIndex_GetNumericID(&formIDIndex);
    unsigned int phaseID;
    if (!ok || apStorage->Read(4, (unsigned char*)&phaseID) != 0)
        return 0;
    apThis->uiPhaseID = phaseID;

    return 1;
}
}   // namespace f4m_1405a07e0

// @f4 0x1405a0870
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAlloca   bstscattertable.h:148
namespace f4m_1405a0880 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1405a0880

// @f4 0x1405a0880
// BGSScenePhase::QCompletionConditions   bgsscenephase.h:109
namespace f4m_1405a0890 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BGSScenePhase_QCompletionConditions(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405a0890

// @f4 0x1405a0890
// BSTScatterTableDefaultKVStorage<BGSScenePhase const *,SCENE_QUESTSTAGEDATA>::QKey   bstscattertable.h:1615
namespace f4m_1405a08a0 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_1405a08a0

// @f4 0x1405a08a0
// BSTScatterTableEntry<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1405a08b0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_1405a08b0

// @f4 0x1405a08b0
// BGSScenePhase::QStartConditions   bgsscenephase.h:108
namespace f4m_1405a08c0 {
// Returns the object itself.
void* BGSScenePhase_QStartConditions(void* self) { return self; }
}   // namespace f4m_1405a08c0

// @f4 0x1405a08c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAlloca   bstscattertable.h:163
namespace f4m_1405a08d0 {
extern void* DAT_143714c38;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143714c38.
void* BSTScatterTableKernel_QTerminatorAddr()
{
    return &DAT_143714c38;
}
}   // namespace f4m_1405a08d0

// @f4 0x1405a08d0
// BSTScatterTableDefaultKVStorage<BGSScenePhase const *,SCENE_QUESTSTAGEDATA>::QValue   bstscattertable.h:1616
namespace f4m_1405a08e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405a08e0

// @f4 0x1405a08e0
// BSTScatterTableEntry<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1405a08f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1405a08f0

// @f4 0x1405a08f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAllocato   bstscattertable.h:916
namespace f4m_1405a0900 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// src: reasoned
struct ActorCombatTargetMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorCombatTargetMapTag> ActorCombatTargetScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    ActorCombatTargetScatterTable* table,
    ActorCombatTargetScatterTable::Entry* entries,
    uint32_t hash,
    ActorCombatTargetScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorCombatTargetMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorCombatTargetMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1405a0900

// @f4 0x1405a0a00
// BSTHashMapBase<BSTHashMapTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTDefaultScatterTable<BGSScenePhase const *,SCENE_QUESTSTAGEDATA> > >::Remove   bsthashmap.h:238
namespace f4m_1405a0a10 {
struct UnkTable_1405a0a10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1405a0a10
{
    uint64_t unk00;
    UnkTable_1405a0a10 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1405a0a10* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_1405a0a10* owner, uint64_t* key)
{
    UnkTable_1405a0a10* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1405a0a10

// @f4 0x1405a0a50
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAlloca   bstscattertable.h:691
namespace f4m_1405a0a60 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1405a0a60

// @f4 0x1405a0a70
// BSTScatterTableBase<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAllocato   bstscattertable.h:1159
namespace f4m_1405a0a80 {
struct HashMap_1405a0a80
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_1405a0a80* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_1405a0a80* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1405a0a80

// @f4 0x1405a0ac0
// `anonymous namespace'::ScenePhaseResultsCallBack::Save   bgsscenephase.cpp:48
namespace f4m_1405a0ad0 {
// ScenePhaseResultsCallBack_Save: saves the object: its base part, then the 3-byte index of the form ID at +0x10, then the 32-bit
// value at +0x14. Returns false on the first failed write.
// src: reasoned (name unknown; the shape of a save into a storage stream)

// A form ID as a 3-byte index into the save's form-ID table.
struct FormIndex_1405a0ad0 {
    FormIndex_1405a0ad0() { bytes[0] = 0; bytes[1] = 0; bytes[2] = 0; }

    uint8_t bytes[3];  // 00

    void BGSNumericIDIndex_SetNumericID(uint32_t a_formID);  // sets it from a form ID
};

struct StorageBuffer_1405a0ad0 {
    uint64_t unk00;   // 00
    uint64_t unk08;   // 08
    uint8_t* cursor;  // 10
};

class Storage_1405a0ad0 {
public:
    virtual void    Unk00();
    virtual void    Unk01();
    virtual void    Unk02();
    virtual void    Unk03();
    virtual void    Unk04();
    virtual int32_t Write(uint32_t a_size, const void* a_data);  // 28

    int32_t BSStorage_PrepareStreamBuffer(uint32_t a_size);  // makes room for a_size bytes in the buffer

    template <class T>
    int32_t WriteValue(const T& a_value)
    {
        if (direct && buffer) {
            int32_t result = BSStorage_PrepareStreamBuffer(sizeof(T));
            if (result != 0) {
                return result;
            }
            StorageBuffer_1405a0ad0* buf = buffer;
            *reinterpret_cast<T*>(buf->cursor) = a_value;
            buf->cursor += sizeof(T);
            return 0;
        }
        return Write(sizeof(T), &a_value);
    }

    uint64_t                 unk08;   // 08
    StorageBuffer_1405a0ad0* buffer;  // 10
    bool                     direct;  // 18
};

class Base_1405a0ad0 {
public:
    bool REFREventCallbacks_IEventCallback_Save(Storage_1405a0ad0* a_storage);  // saves the base part
};

class Object_1405a0ad0 : public Base_1405a0ad0 {
public:
    bool ScenePhaseResultsCallBack_Save(Storage_1405a0ad0* a_storage);

    uint64_t unk00;   // 00
    uint64_t unk08;   // 08
    uint32_t formID;  // 10
    uint32_t value;   // 14
};

bool Object_1405a0ad0::ScenePhaseResultsCallBack_Save(Storage_1405a0ad0* a_storage)
{
    bool saved = REFREventCallbacks_IEventCallback_Save(a_storage);
    FormIndex_1405a0ad0 index;
    index.BGSNumericIDIndex_SetNumericID(formID);
    if (saved && a_storage->Write(3, &index) == 0) {
        uint32_t v = value;
        if (a_storage->WriteValue(v) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1405a0ad0

// @f4 0x1405a0bd0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAlloca   bstscattertable.h:370
namespace f4m_1405a0be0 {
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
}   // namespace f4m_1405a0be0

// @f4 0x1405a0d20
// BSTScatterTableBase<BSTScatterTableTraits<BGSScenePhase const *,SCENE_QUESTSTAGEDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScenePhase const *>,BSTScatterTableHeapAllocato   bstscattertable.h:1077
namespace f4m_1405a0d30 {
struct HashMap_1405a0d30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1405a0d30* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1405a0d30* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1405a0d30* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1405a0d30

// @f4 0x1405a0dd0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::ScenePhaseResultsCallBack>::SetNext   tesobjectrefr_events.h:115
namespace f4m_1405a0de0 {
// Replaces the handler stored at +0x58, handing the previous one to the new handler first.

struct Handler58_1405a0de0
{
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void TakeOver(Handler58_1405a0de0* a_previous);
};

struct Owner58_1405a0de0
{
	void*      field00;
	void*      field08;
	void*      field10;
	void*      field18;
	void*      field20;
	void*      field28;
	void*      field30;
	void*      field38;
	void*      field40;
	void*      field48;
	void*      field50;
	Handler58_1405a0de0* current;
};

void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext(Owner58_1405a0de0* a_this, Handler58_1405a0de0* a_new)
{
	if (a_this->current) {
		a_new->TakeOver(a_this->current);
	}
	a_this->current = a_new;
}
}   // namespace f4m_1405a0de0

// @f4 0x1429d5420
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d5430 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429d5430

// @f4 0x1429d5450
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d5460 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d5460

// @f4 0x1429d5460
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d5470 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d5470

// @f4 0x1429d5470
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d5480 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d5480

// @f4 0x1429d5480
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d5490 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d5490

// @f4 0x1429d5490
// `dynamic initializer for '`anonymous namespace'::ScenePhaseResultsCallBack::sCallbackTypeC''   bgsscenephase.cpp:85
namespace f4m_1429d54a0 {
class BSFixedString;

extern BSFixedString DAT_1459daae0;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_sCallbackTypeC();
extern int atexit_f(void (*cleanup)());

void init_sCallbackTypeC()
{
    BSFixedString_ctor(&DAT_1459daae0, "ScenePhaseResults");
    atexit_f(destroy_sCallbackTypeC);
}
}   // namespace f4m_1429d54a0

// @f4 0x1429d54c0
// ScenePhaseInternal::`dynamic initializer for 'AllQuestStageDataMap''   bgsscenephase.cpp:92
namespace f4m_1429d54d0 {
extern uint8_t ScenePhaseInternal_destroy_AllQuestStageDataMap;
void* atexit_f(void*);

void* ScenePhaseInternal_init_AllQuestStageDataMap(void) {
    return atexit_f(&ScenePhaseInternal_destroy_AllQuestStageDataMap);
}
}   // namespace f4m_1429d54d0

// @f4 0x1429d54d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d54e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d54e0

// @f4 0x1429d54f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d5500 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d5500

// @f4 0x1429d5510
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d5520 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d5520

// @f4 0x1429d5520
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d5530 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d5530

// @f4 0x1429d5540
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d5550 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d5550

// @f4 0x1429d5560
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d5570 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d5570

// @f4 0x1429d5580
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d5590 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d5590

// @f4 0x1429d55a0
// `anonymous namespace'::`dynamic initializer for 'sScenPhaseResultsCallbackFactory''   bgsscenephase.cpp:86
namespace f4m_1429d55b0 {
const char* BSFixedString_QString(void* name);
void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* factory);
int atexit_f(void (*handler)());
void destroy_sScenPhaseResultsCallbackFactory();

extern char DAT_1459daae0;
extern void* sScenPhaseResultsCallbackFactory_f;
extern char DAT_1459daaf8[0x50];
extern void* DAT_1459dab48;
extern void* DAT_142cb7de0[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void init_sScenPhaseResultsCallbackFactory()
{
    const char* name = BSFixedString_QString(&DAT_1459daae0);
    sScenPhaseResultsCallbackFactory_f = DAT_142cb7de0;
    DAT_1459dab48 = 0;
    strncpy_s(DAT_1459daaf8, 0x50, name, 0x4f);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(&sScenPhaseResultsCallbackFactory_f);
    atexit_f(destroy_sScenPhaseResultsCallbackFactory);
}
}   // namespace f4m_1429d55b0

// @f4 0x1429d5600
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d5610 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459dab64;
extern float DAT_1459dab68;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459dab64 = fBS2HkScaleSC_f;
	DAT_1459dab68 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d5610

// @f4 0x1429d5630
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d5640 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459dab54;
extern float DAT_1459dab58;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459dab54 = fHk2BSScaleSC;
	DAT_1459dab58 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d5640

// @f4 0x142b6e010
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6e020 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b6e020() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b6e020

// @f4 0x142b6e070
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6e080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b6e080

// @f4 0x142b6e080
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6e090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b6e090

// @f4 0x142b6e090
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6e0a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b6e0a0

// @f4 0x142b6e0a0
// `dynamic atexit destructor for '`anonymous namespace'::ScenePhaseResultsCallBack::sCallbackTypeC''
namespace f4m_142b6e0b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daae0;
void BSFixedString_dtor(void *object);

void destroy_sCallbackTypeC() { BSFixedString_dtor(&DAT_1459daae0); }
}   // namespace f4m_142b6e0b0

// @f4 0x142b6e0b0
// ScenePhaseInternal::`dynamic atexit destructor for 'AllQuestStageDataMap''
namespace f4m_142b6e0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714c10;
void BSTScatterTableBase_dtor(void *object);

void ScenePhaseInternal_destroy_AllQuestStageDataMap_2() { BSTScatterTableBase_dtor(&DAT_143714c10); }
}   // namespace f4m_142b6e0c0

// @f4 0x142b6e0c0
// `anonymous namespace'::`dynamic atexit destructor for 'sScenPhaseResultsCallbackFactory''
namespace f4m_142b6e0d0 {
extern unsigned char DAT_142cb7de0[];
extern void* sScenPhaseResultsCallbackFactory_f;

void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);

void destroy_sScenPhaseResultsCallbackFactory()
{
    sScenPhaseResultsCallbackFactory_f = DAT_142cb7de0;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(&sScenPhaseResultsCallbackFactory_f);
    REFREventCallbacks_IEventCallbackFactory_dtor(&sScenPhaseResultsCallbackFactory_f);
}
}   // namespace f4m_142b6e0d0
