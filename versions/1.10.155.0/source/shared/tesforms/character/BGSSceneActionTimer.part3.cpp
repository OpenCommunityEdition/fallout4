#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <type_traits>
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <memory>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14059cc50
// BGSSceneActionTimer::BGSSceneActionTimer   bgssceneactiontimer.cpp:94
namespace f4m_14059cc60 {
__declspec(thread) extern volatile uint32_t etMemContextS;

class BGSSceneAction
{
public:
    BGSSceneAction()
        : iActorID(-1)
        , iStartPhase(0)
        , iEndPhase(0)
        , unk10(0)
        , bBit0(false)
        , bBit1(false)
        , iFlags(0)
    {
    }

    virtual ~BGSSceneAction() {}

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
    uint32_t unk10;
    uint8_t bBit0 : 1;
    uint8_t bBit1 : 1;
    uint32_t iFlags : 30;
};

class BGSSceneActionTimer : public BGSSceneAction
{
public:
    BGSSceneActionTimer();

    float fSeconds;
    float fMinSeconds;
    float fTimer;
    bool bScriptEndRun;
    bool bRunEnd;
    float fCurrentSeconds;
};

// src: PC_PDB_2019 0x14059cc60
BGSSceneActionTimer::BGSSceneActionTimer()
    : fSeconds(0.0f)
    , fMinSeconds(0.0f)
{
    uint32_t saved = etMemContextS;
    bScriptEndRun = false;
    bRunEnd = false;
    fTimer = 0.0f;
    fCurrentSeconds = 0.0f;
    etMemContextS = saved;
}
}   // namespace f4m_14059cc60

// @f4 0x14059cce0
// BGSSceneActionTimer::Load   bgssceneactiontimer.cpp:114
namespace f4m_14059ccf0 {
// src: PC_PDB_2019 0x14059ccf0

enum CHUNK_ID {
    CHUNK_ANAM = 0x4d414e41,
    CHUNK_SNAM = 0x4d414e53,
    CHUNK_TNAM = 0x4d414e54,
    CHUNK_SCQS = 0x53514353,
    CHUNK_INTV = 0x56544e49
};

class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, unsigned int auiMaxSize);
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, uint64_t aulValue, unsigned int auiStart);
}

inline unsigned int HashTimerPtr(const void* apKey) {
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(apKey), 0);
    return hash;
}

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* apFile);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class BGSSceneActionTimer : public BGSSceneAction {
public:
    virtual bool Load(TESFile* apFile);
    void SetQuestStage(unsigned short ausStage);
    inline void SetStageID(unsigned short ausStageID);

    float fSeconds;
    float fMinSeconds;
    float fTimer;
    bool bScriptEndRun;
    bool bRunEnd;
    float fCurrentSeconds;
};

struct TimerStageEntry {
    const BGSSceneActionTimer* key;
    unsigned short value;
    TimerStageEntry* next;
};

struct NoOpPreviousValueFunctor {
};

extern bool BSTScatterTableKernel_SetAt(
    void* apTable,
    TimerStageEntry* apEntries,
    unsigned int auiHash,
    const BGSSceneActionTimer* const& arKey,
    const unsigned short& arValue,
    NoOpPreviousValueFunctor& arPrev);
extern void BSTScatterTableBase_Rehash(void* apTable);

struct TimerStageMap {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TimerStageEntry* sentinel;
    uint64_t allocatorPad;
    TimerStageEntry* entries;
};

extern unsigned short TESQuestStage_usInvalidStageIndexC;
extern TimerStageMap DAT_143714aa8;

inline void BGSSceneActionTimer::SetStageID(unsigned short ausStageID) {
    if (ausStageID != TESQuestStage_usInvalidStageIndexC) {
        const BGSSceneActionTimer* key = this;
        const unsigned int hash = HashTimerPtr(key);
        NoOpPreviousValueFunctor prev;
        while (!BSTScatterTableKernel_SetAt(&DAT_143714aa8, DAT_143714aa8.entries, hash, key, ausStageID, prev)) {
            BSTScatterTableBase_Rehash(&DAT_143714aa8);
        }
    } else {
        const unsigned int hash = HashTimerPtr(this);
        TimerStageEntry* table = DAT_143714aa8.entries;
        if (table) {
            TimerStageEntry* entry = &table[hash & (DAT_143714aa8.capacity - 1)];
            if (entry->next != 0) {
                TimerStageEntry* end = DAT_143714aa8.sentinel;
                TimerStageEntry* prev = 0;
                do {
                    if (entry->key == this) {
                        TimerStageEntry* next = entry->next;
                        if (next == end) {
                            if (prev) {
                                prev->next = end;
                            }
                            entry->next = 0;
                            ++DAT_143714aa8.freeCount;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(TimerStageEntry), next, sizeof(TimerStageEntry));
                            next->next = 0;
                            ++DAT_143714aa8.freeCount;
                        }
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != end);
            }
        }
    }
}

bool BGSSceneActionTimer::Load(TESFile* apFile) {
    bool loaded = BGSSceneAction::Load(apFile);
    bool done = false;
    while (!done && loaded) {
        apFile->NextChunk();
        switch (apFile->GetTESChunk()) {
        case CHUNK_ANAM:
            done = true;
            break;
        case CHUNK_SNAM:
            apFile->GetChunkData(&fSeconds, sizeof(fSeconds));
            fMinSeconds = fSeconds;
            break;
        case CHUNK_TNAM:
            apFile->GetChunkData(&fMinSeconds, sizeof(fMinSeconds));
            break;
        case CHUNK_SCQS: {
            unsigned short usquestStage;
            apFile->GetChunkData(&usquestStage, sizeof(usquestStage));
            SetQuestStage(usquestStage);
            break;
        }
        case CHUNK_INTV: {
            unsigned short usstageID = TESQuestStage_usInvalidStageIndexC;
            apFile->GetChunkData(&usstageID, sizeof(usstageID));
            SetStageID(usstageID);
            break;
        }
        default:
            break;
        }
    }
    return loaded;
}
}   // namespace f4m_14059ccf0

// @f4 0x14059cf50
// BGSSceneActionTimer::ClearData   bgssceneactiontimer.cpp:159
namespace f4m_14059cf60 {
extern uint16_t TESQuestStage_usInvalidStageIndexC;

void BGSSceneAction_ClearData(void*);
void BGSSceneActionTimer_SetQuestStage(void*, uint32_t);

void BGSSceneActionTimer_ClearData(void* object)
{
    BGSSceneAction_ClearData(object);
    BGSSceneActionTimer_SetQuestStage(object, TESQuestStage_usInvalidStageIndexC);
}
}   // namespace f4m_14059cf60

// @f4 0x14059cfd0
// BGSSceneActionTimer::GetQuestStage   bgssceneactiontimer.cpp:167
namespace f4m_14059cfe0 {
// src: RTTI (class key)
class BGSSceneActionTimer;


// The value returned when the table has no entry.  src: reasoned (a constant the game keeps in its data)
extern const uint16_t TESQuestStage_usInvalidStageIndexC;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the quest-stage hash table.  src: reasoned (key, value, next: 24 bytes)
struct QuestStageEntry {
    const BGSSceneActionTimer* key;
    uint16_t value;
    QuestStageEntry* next;
};

// A hash table from scene action timer to quest stage.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct QuestStageMap {
    QuestStageEntry* Find(const BGSSceneActionTimer* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        QuestStageEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    QuestStageEntry* sentinel;
    uint64_t pad20;
    QuestStageEntry* entries;
};

// The quest stage of each scene action timer.  src: reasoned (read by GetQuestStage)
extern QuestStageMap AllQuestStageDataMap_f;

// src: RTTI
class BGSSceneActionTimer {
public:
    uint16_t GetQuestStage() const;
};

// The quest stage this timer action sets, or the no-stage value.  src: modding community (Buffout 4 PDB)
uint16_t BGSSceneActionTimer::GetQuestStage() const
{
    uint16_t result = TESQuestStage_usInvalidStageIndexC;
    QuestStageEntry* entry = AllQuestStageDataMap_f.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_14059cfe0

// @f4 0x14059d070
// BGSSceneActionTimer::SetQuestStage   bgssceneactiontimer.cpp:180
namespace f4m_14059d080 {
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
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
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

class BGSSceneActionTimer;

typedef BSTScatterTableTraits<const BGSSceneActionTimer*, uint16_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BGSSceneActionTimer*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSSceneActionTimer*, uint16_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> DAT_143714aa8;        // BGSSceneActionTimer -> quest stage

// src: PC_PDB_2019
class BGSSceneActionTimer
{
public:
    void SetQuestStage(uint16_t ausQuestStage);
};

extern const uint16_t TESQuestStage_usInvalidStageIndexC;    // the "no quest stage" value (0xffff)

// src: PC_PDB_2019 0x14059d080
void BGSSceneActionTimer::SetQuestStage(uint16_t ausQuestStage)
{
    if (ausQuestStage != TESQuestStage_usInvalidStageIndexC)
        DAT_143714aa8.SetAt(this, ausQuestStage);
    else
        DAT_143714aa8.Remove(this);
}
}   // namespace f4m_14059d080

// @f4 0x14059d230
// BGSSceneActionTimer::EndAction   bgssceneactiontimer.cpp:208
namespace f4m_14059d240 {
// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

namespace REFREventCallbacks
{
    // src: PC_PDB_2019 (REFREventCallbacks::IEventCallback: told the results of a reference event)
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback() {}

        void* operator new(size_t auiSize) throw() { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };
}

namespace TESObjectREFR_Events
{
    void SendSceneAction(unsigned int auiSceneID, unsigned int auiActionID, unsigned int auiQuestID, unsigned int auiActorID,
                         unsigned short ausStage, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& arspCallback) throw();
}

class TESQuest;

// src: PC_PDB_2019 (BGSScene: its parent quest at 0xa8)
class BGSScene : public TESForm
{
public:
    char cSceneData[0xa8 - 0x20];
    TESQuest* pParentQuest;   // 0xa8
};

namespace
{
    // Takes the results of a scene action event back to the scene action.
    class SceneActionResultsCallBack : public REFREventCallbacks::IEventCallback
    {
    public:
        SceneActionResultsCallBack(unsigned int auiSceneID, unsigned int auiActionID) : uiSceneID(auiSceneID), uiActionID(auiActionID) {}

        unsigned int uiSceneID;    // 0x10
        unsigned int uiActionID;   // 0x14
    };
}

// src: PC_PDB_2019 (BGSSceneAction: the actor alias at 0x8, flags at 0x14, the action index at 0x18 (30 bits), the
// started and ending flags at 0x2c)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual bool IsDone() throw();   // slot 6 (name assumed)

    unsigned int uiActorID;      // 0x08
    char cData0c[0x14 - 0xc];
    unsigned char ucFlags;       // 0x14
    char cPad15[3];
    unsigned int uiIndex : 30;   // 0x18
    unsigned int uiIndexFlags : 2;
    char cData1c[0x2c - 0x1c];
    bool bStarted;               // 0x2c
    bool bEnding;                // 0x2d
};

// src: PC_PDB_2019 (BGSSceneActionTimer)
class BGSSceneActionTimer : public BGSSceneAction
{
public:
    virtual void EndAction(BGSScene* apParentScene);

    unsigned short GetQuestStage() const throw();
};

// Ends the timer: while it is ending only its state is reset; otherwise, the first time, the scene action event is sent.
// src: PC_PDB_2019 0x14059d240
void BGSSceneActionTimer::EndAction(BGSScene* apParentScene)
{
    if (bEnding)
    {
        ucFlags &= ~1;
        if (!IsDone())
            ucFlags |= 2;
        bStarted = false;
        bEnding = false;
    }
    else if (!bStarted)
    {
        BSTSmartPointer<REFREventCallbacks::IEventCallback> spCallback(new SceneActionResultsCallBack(apParentScene->iFormID, uiIndex));
        const unsigned int uiActor = uiActorID;
        const unsigned int uiQuestID = reinterpret_cast<TESForm*>(apParentScene->pParentQuest)->iFormID;
        const unsigned int uiActionID = uiIndex;
        const unsigned int uiSceneID = apParentScene->iFormID;
        TESObjectREFR_Events::SendSceneAction(uiSceneID, uiActionID, uiQuestID, uiActor, GetQuestStage(), spCallback);
        bStarted = true;
    }
}
}   // namespace f4m_14059d240

// @f4 0x14059d450
// BGSSceneActionTimer::SaveGame   bgssceneactiontimer.cpp:262
namespace f4m_14059d460 {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void BGSSceneAction_SaveGame(void* self, void* dst);

struct Src_14059d460 {
    uint8_t unk00[0x28];
    float f28;
    uint8_t unk2c;
    uint8_t unk2d;
    uint8_t unk2e[2];
    float f30;
};

struct Dst_14059d460 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void BGSSceneActionTimer_SaveGame(Src_14059d460* src, Dst_14059d460* dst)
{
    uint32_t idx = dst->size + 4;
    float f = src->f28;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    uint8_t b1 = src->unk2d;
    idx += 1;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b1;
    dst->size = idx;

    uint8_t b2 = src->unk2c;
    idx += 1;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b2;
    dst->size = idx;

    BGSSceneAction_SaveGame(src, dst);

    idx = dst->size + 4;
    float f2 = src->f30;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f2;
    dst->size = idx;
}
}   // namespace f4m_14059d460

// @f4 0x14059d560
// BGSSceneActionTimer::ScriptCallback   bgssceneactiontimer.cpp:285
namespace f4m_14059d570 {
struct TypedEntry_59d570_14059d570
{
    uint8_t unk00[0x18];
    uint32_t typeId;
    uint8_t unk1C[0x2d - 0x1c];
    uint8_t marked;
};

struct TypedEntryOwner_59d570_14059d570
{
    uint8_t unk00[0x90];
    TypedEntry_59d570_14059d570** entries;
    uint8_t unk98[0xa0 - 0x98];
    uint32_t entryCount;
};

TypedEntryOwner_59d570_14059d570* TESForm_GetFormByNumericID(void* key);

void BGSSceneActionTimer_ScriptCallback(void* key, uint32_t typeId)
{
    TypedEntryOwner_59d570_14059d570* owner = TESForm_GetFormByNumericID(key);
    if (owner == 0)
        return;

    uint32_t count = owner->entryCount;
    uint32_t index = 0;
    if (count == 0)
        return;

    TypedEntry_59d570_14059d570** cursor = owner->entries;
    do
    {
        TypedEntry_59d570_14059d570* entry = *cursor;
        if ((entry->typeId & 0x3fffffff) == typeId)
        {
            TypedEntry_59d570_14059d570* match = owner->entries[index];
            if (match != 0)
                match->marked = 1;
            return;
        }
        ++index;
        ++cursor;
    } while (index < count);
}
}   // namespace f4m_14059d570

// @f4 0x14059e060
// `anonymous namespace'::SceneActionResultsCallBack::operator()   bgssceneactiontimer.cpp:42
namespace f4m_14059e070 {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

struct Cls_14059e070 {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint32_t unk14;
};

struct Cls_14059e070_holder {
    uint8_t unk00[0x90];
    void** unk90;
    uint8_t unk98[8];
    uint32_t unka0;
};

struct Cls_14059e070_entry {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" void SceneActionResultsCallBack_op_call(Cls_14059e070* self)
{
    uint32_t ebx = self->unk14;
    void* rax = TESForm_GetFormByNumericID(self->unk10);
    if (rax == nullptr) {
        return;
    }
    Cls_14059e070_holder* holder = static_cast<Cls_14059e070_holder*>(rax);
    uint32_t r9d = holder->unka0;
    uint32_t edx = 0;
    if (r9d == 0) {
        return;
    }
    void** r10 = holder->unk90;
    void** r8 = r10;
    do {
        Cls_14059e070_entry* entry = static_cast<Cls_14059e070_entry*>(*r8);
        uint32_t ecx = entry->unk18 & 0x3fffffff;
        if (ecx == ebx) {
            void* rcx = r10[edx];
            if (rcx != nullptr) {
                static_cast<uint8_t*>(rcx)[0x2d] = 1;
            }
            return;
        }
        ++edx;
        r8 += 1;
    } while (edx < r9d);
}
}   // namespace f4m_14059e070

// @f4 0x14059e120
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::SceneActionResultsCallBack>::`scalar deleting destructor'
namespace f4m_14059e130 {
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
extern const void* const DAT_142cb7c48[];
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfSceneActionResultsCallBack; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfSceneActionResultsCallBack(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cb7c48;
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
}   // namespace f4m_14059e130

// @f4 0x14059e190
// BGSSceneActionTimer::`scalar deleting destructor'
namespace f4m_14059e1a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6b658;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSSceneActionTimer_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6b658;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14059e1a0

// @f4 0x14059e1e0
// `anonymous namespace'::SceneActionResultsCallBack::`scalar deleting destructor'
namespace f4m_14059e1f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void REFREventCallbacks_IEventCallback_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* SceneActionResultsCallBack_scalar_deleting_destructor(void* object, uint32_t flags)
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
}   // namespace f4m_14059e1f0

// @f4 0x14059e2c0
// REFREventCallbacks::ConcreteEventCallbackFactory<`anonymous namespace'::SceneActionResultsCallBack>::Create   tesobjectrefr_events.h:100
namespace f4m_14059e2d0 {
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
class SceneActionResultsCallBack : public REFREventCallbacks::IEventCallback
{
public:
    SceneActionResultsCallBack() : uiUnk10(0), uiUnk14(0) {}
    virtual ~SceneActionResultsCallBack();
    unsigned int uiUnk10;
    unsigned int uiUnk14;
};
}

// src: PC_PDB_2019 0x14059e2d0
template class REFREventCallbacks::ConcreteEventCallbackFactory<SceneActionResultsCallBack>;
}   // namespace f4m_14059e2d0

// @f4 0x14059e540
// `anonymous namespace'::SceneActionResultsCallBack::GetType   bgssceneactiontimer.cpp:61
namespace f4m_14059e550 {
extern void* DAT_1459daa30;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459daa30.
void* SceneActionResultsCallBack_GetType()
{
    return &DAT_1459daa30;
}
}   // namespace f4m_14059e550

// @f4 0x14059e5e0
// `anonymous namespace'::SceneActionResultsCallBack::Load   bgssceneactiontimer.cpp:64
namespace f4m_14059e5f0 {
struct Object;
struct SceneActionResultsCallBack;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

struct SceneActionResultsCallBack
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    int m14; // +0x14
};

struct StackObj30
{
    uint8_t m0;
    uint8_t m0_hi; // +0x0
    unsigned char m2; // +0x2
};

unsigned char REFREventCallbacks_IEventCallback_Load(void*, void*);
int BGSNumericIDIndex_GetNumericID(void*);

bool SceneActionResultsCallBack_Load(SceneActionResultsCallBack* apThis, Object* akStorage)
{
    StackObj30 tmp;
    int tmp2;
    int value3;
    unsigned char result;
    int result2;
    int result3;
    int result4;
    result = REFREventCallbacks_IEventCallback_Load(apThis, akStorage);
    tmp.m0 = 0x0; tmp.m0_hi = 0x0;
    tmp.m2 = 0;
    unsigned char value5;
    if (result != 0)
    {
        result2 = akStorage->vf4(3, &tmp);
        if (result2 != 0)
        {
            value3 = result2;
            goto L_45;
        }
        value5 = 1;
    }
    else
    {
        value3 = result;
        L_45: ;
        value5 = 0;
    }
    result3 = BGSNumericIDIndex_GetNumericID(&tmp);
    apThis->m10 = result3;
    if (value5 != 0)
    {
        result4 = akStorage->vf4(4, &tmp2);
        if (result4 == 0)
        {
            apThis->m14 = tmp2;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14059e5f0

// @f4 0x14059e8c0
// `anonymous namespace'::SceneActionResultsCallBack::Save   bgssceneactiontimer.cpp:47
namespace f4m_14059e8d0 {
// src: PC_PDB_2019 0x14059e8d0

class BSIntrusiveRefCounted
{
public:
    int32_t iRefCount;  // 0x00
    int32_t iUnk04;     // 0x04
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kErrorNone = 0
    };

    class StreamBuffer
    {
    public:
        unsigned char* pBuffer;  // 0x00
        unsigned char* pEnd;     // 0x08
        unsigned char* pCursor;  // 0x10
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();                                                            // 0x00
    virtual void* GetStreamBufferPtr() const;                                        // 0x08
    virtual uint64_t GetStreamBufferSize() const;                                    // 0x10
    virtual BSStorageDefs::ErrorCode Seek(int64_t iOffset, int32_t eMode) const;     // 0x18
    virtual BSStorageDefs::ErrorCode Read(uint64_t uiSize, unsigned char* pData) const;  // 0x20
    virtual BSStorageDefs::ErrorCode Write(uint64_t uiSize, const unsigned char* pData); // 0x28

    template <typename T>
    BSStorageDefs::ErrorCode Write(const T& arg)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kErrorNone)
                return eResult;

            BSStorageDefs::StreamBuffer* pStreamBuffer = upStreamBuffer.get();
            *reinterpret_cast<T*>(pStreamBuffer->pCursor) = arg;
            pStreamBuffer->pCursor += sizeof(T);
            return BSStorageDefs::kErrorNone;
        }

        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&arg));
    }

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;  // 0x10
    bool UseStreamBuffer;                                          // 0x18

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t uiSize);
};

class BGSNumericIDIndex
{
public:
    BGSNumericIDIndex() : ucHigh(0), ucMid(0), ucLow(0) {}

    void SetNumericID(unsigned int auiID);

private:
    uint8_t ucHigh;  // 0x00
    uint8_t ucMid;   // 0x01
    uint8_t ucLow;   // 0x02
};

namespace REFREventCallbacks
{
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback();                                // 0x00
        virtual bool IsValid() const;                             // 0x08
        virtual bool Save(BSStorage& arkStorage) const;           // 0x10
    };
}

namespace
{
    class SceneActionResultsCallBack : public REFREventCallbacks::IEventCallback
    {
    public:
        virtual bool Save(BSStorage& arkStorage) const;  // 0x10

        uint32_t uiFormID;  // 0x10
        uint32_t uiTimer;   // 0x14
    };

    bool SceneActionResultsCallBack::Save(BSStorage& arkStorage) const
    {
        bool bSaved = REFREventCallbacks::IEventCallback::Save(arkStorage);

        BGSNumericIDIndex formIDIndex;
        formIDIndex.SetNumericID(uiFormID);

        if (bSaved)
        {
            if (arkStorage.Write(3, reinterpret_cast<const unsigned char*>(&formIDIndex)) == 0)
            {
                uint32_t uiTimerValue = uiTimer;

                if (arkStorage.Write(uiTimerValue) == 0)
                    return true;
            }
        }

        return false;
    }
}
}   // namespace f4m_14059e8d0

// @f4 0x1429d52f0
// `dynamic initializer for '`anonymous namespace'::SceneActionResultsCallBack::sCallbackTypeC''   bgssceneactiontimer.cpp:83
namespace f4m_1429d5300 {
class BSFixedString;

extern BSFixedString DAT_1459daa30;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_sCallbackTypeC();
extern int atexit_f(void (*cleanup)());

void init_sCallbackTypeC()
{
    BSFixedString_ctor(&DAT_1459daa30, "SceneActionResults");
    atexit_f(destroy_sCallbackTypeC);
}
}   // namespace f4m_1429d5300

// @f4 0x1429d5360
// `anonymous namespace'::`dynamic initializer for 'sSceneActionResultsCallbackFactory''   bgssceneactiontimer.cpp:84
namespace f4m_1429d5370 {
struct StringBox_1429d5370
{
    uint64_t unk00;              
};

struct CallbackFactory_1429d5370
{
    const void* vtable;          
    char name[0x50];             
    uint64_t unk58;              
};

typedef int (__cdecl *StrncpySFunc_1429d5370)(char*, size_t, const char*, size_t);

extern "C" {
    extern StringBox_1429d5370 DAT_1459daa30;
    extern CallbackFactory_1429d5370 sSceneActionResultsCallbackFactory_f;
    extern char DAT_142cb7c48;
    extern char destroy_sSceneActionResultsCallbackFactory;
    extern StrncpySFunc_1429d5370 imp_strncpy_s;

    const char* BSFixedString_QString(StringBox_1429d5370* box);
    void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(CallbackFactory_1429d5370* factory);
    void atexit_f(const void* callback);
}

void init_sSceneActionResultsCallbackFactory()
{
    const char* name = BSFixedString_QString(&DAT_1459daa30);
    sSceneActionResultsCallbackFactory_f.vtable = &DAT_142cb7c48;
    sSceneActionResultsCallbackFactory_f.unk58 = 0;
    imp_strncpy_s(&sSceneActionResultsCallbackFactory_f.name[0], 0x50, name, 0x4f);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(&sSceneActionResultsCallbackFactory_f);
    atexit_f(&destroy_sSceneActionResultsCallbackFactory);
}
}   // namespace f4m_1429d5370

// @f4 0x142b6dfc0
// `dynamic atexit destructor for '`anonymous namespace'::SceneActionResultsCallBack::sCallbackTypeC''
namespace f4m_142b6dfd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daa30;
void BSFixedString_dtor(void *object);

void destroy_sCallbackTypeC() { BSFixedString_dtor(&DAT_1459daa30); }
}   // namespace f4m_142b6dfd0

// @f4 0x142b6dfd0
// SceneActionTimerInternal::`dynamic atexit destructor for 'AllQuestStageDataMap''
namespace f4m_142b6dfe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714aa8;
void BSTScatterTableBase_dtor(void *object);

void SceneActionTimerInternal_destroy_AllQuestStageDataMap_2() { BSTScatterTableBase_dtor(&DAT_143714aa8); }
}   // namespace f4m_142b6dfe0

// @f4 0x142b6dfe0
// `anonymous namespace'::`dynamic atexit destructor for 'sSceneActionResultsCallbackFactory''
namespace f4m_142b6dff0 {
extern unsigned char DAT_142cb7c48[];
extern void* sSceneActionResultsCallbackFactory_f;

void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);

void destroy_sSceneActionResultsCallbackFactory_2()
{
    sSceneActionResultsCallbackFactory_f = DAT_142cb7c48;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(&sSceneActionResultsCallbackFactory_f);
    REFREventCallbacks_IEventCallbackFactory_dtor(&sSceneActionResultsCallbackFactory_f);
}
}   // namespace f4m_142b6dff0
