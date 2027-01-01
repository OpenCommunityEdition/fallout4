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
