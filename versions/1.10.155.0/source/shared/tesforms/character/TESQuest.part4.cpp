#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <stdlib.h>
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"

// @f4 0x1405d76d0
// TESQuest::ResetQuest   tesquest.cpp:5665
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1405d76e0 {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apCur) { pCur[0] = apCur; }
        T& operator*() const { return *pCur[0]; }
        iterator& operator++() { ++pCur[0]; return *this; }
        bool operator!=(const iterator& arOther) const { return pCur[0] != arOther.pCur[0]; }
        T* pCur[1];
    };
    iterator begin() { T* p = 0; if (size) p = static_cast<T*>(this->data); return iterator(p); }
    iterator end() { T* p; if (!size) p = 0; else { T* d = static_cast<T*>(this->data); p = d + size; } return iterator(p); }
};

template <class K, class V>
class BSTHashMapStub {
public:
    struct Entry {
        K first;        // 00
        V second;       // 08
        Entry* pNext;   // 10
    };
    class iterator {
    public:
        iterator(Entry* apCur, Entry* apEnd) : pCur(apCur), pEnd(apEnd) {}
        Entry& operator*() const { return *pCur; }
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        Entry* pCur;
        Entry* pEnd;
    };
    iterator begin() { Entry* p = 0; Entry* e = 0; if (pEntries) { p = pEntries; e = pEntries + uiCapacity; for (bool b = true; b; ) { if (p < e && !p->pNext) ++p; else b = false; } } return iterator(p, e); }
    iterator end() { Entry* p; if (pEntries) p = pEntries + uiCapacity; else p = 0; return iterator(p, p); }

    unsigned int unk00;       // 00
    unsigned int unk04;       // 04
    unsigned int unk08;       // 08
    unsigned int uiCapacity;  // 0c
    unsigned int uiFree;      // 10
    unsigned int uiGood;      // 14
    Entry* pSentinel;         // 18
    void* pAllocator;         // 20
    Entry* pEntries;          // 28
};

class TESTopic {
public:
    void ClearSaidOnceInfos();
};

class TESQuest;

struct TESQuestStage {
    char unk00[0x1a];
    unsigned char cFlags;   // 1a
};

struct BGSQuestObjective {
    char unk00[0x1f];
    bool bDisplayed;        // 1f
};

namespace TESQuestEvent {
struct Event {
    unsigned int eType;     // 00
    TESQuest* pQuest;       // 08
};
}

template <class Event>
class BSTEventSink;

struct BSSpinLockInit : BSSpinLock {
    BSSpinLockInit() { owningThread = 0; lockCount = 0; }
};

template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : bNotifying(false) {}
    ~BSTEventSource();
    void Notify(const Event& arEvent);

    BSSpinLockInit kLock;                                     // 00
    BSTArray<BSTEventSink<Event>*> SinksA;                  // 08
    BSTArray<BSTEventSink<Event>*> PendingRegisterA;        // 20
    BSTArray<BSTEventSink<Event>*> PendingUnregisterA;      // 38
    bool bNotifying;                                        // 50
};

struct QUEST_DATA {
    float fQuestDelayTime;          // 00
    unsigned short usFlags;         // 04
    char cPriority;                 // 06
    char cQuestType;                // 07
};

class TESQuest : public TESForm {
public:
    void ResetQuest();

    char unk20[0xf0 - 0x20];
    QUEST_DATA data;                                                    // f0
    unsigned int uiEventID;                                             // f8
    BSTArray<TESQuestStage*> m_listStages;                              // 100
    BSTArray<BGSQuestObjective*> m_listObjectives;                      // 118
    char unk130[0x1a0 - 0x130];
    BSTHashMapStub<void*, BSTArray<TESTopic*>*> BranchedDialogueA[2];   // 1a0
    BSTArray<TESTopic*> TopicsA[6];                                     // 200
    char unk290[0x2b4 - 0x290];
    unsigned short usCurrentStage;                                      // 2b4
    bool bAlreadyRun;                                                   // 2b6
    char unk2b7[0x2e8 - 0x2b7];
};

// Q14: the function-local static event source, its guard and its atexit destructor have no names in the symbol map
extern BSTEventSource<TESQuestEvent::Event> evtSource;
extern unsigned int DAT_1459db158;
void QEventSource_2_destroy_evtSource();

static __forceinline void ClearSaidOnce(BSTArray<TESTopic*>* apTopicsA)
{
    if (apTopicsA) {
        for (TESTopic* pTopic : *apTopicsA)
            pTopic->ClearSaidOnceInfos();
    }
}

// src: PC_PDB_2019 0x1405d76e0
void TESQuest::ResetQuest()
{
    for (TESQuestStage* pStage : m_listStages)
        pStage->cFlags &= ~1;
    usCurrentStage = 0;
    for (BGSQuestObjective* pObjective : m_listObjectives)
        pObjective->bDisplayed = false;
    for (unsigned int i = 0; i < 2; ++i) {
        for (auto& entry : BranchedDialogueA[i])
            ClearSaidOnce(entry.second);
    }
    for (unsigned int i = 0; i < 6; ++i)
        ClearSaidOnce(&TopicsA[i]);
    if (data.usFlags & 2) {
        data.usFlags &= ~2;
        AddChange(2);
    }
    TESQuestEvent::Event evt;
    evt.eType = 1;
    evt.pQuest = this;
    if (!(DAT_1459db158 & 1)) {
        DAT_1459db158 |= 1;
        new (&evtSource) BSTEventSource<TESQuestEvent::Event>();
        atexit(QEventSource_2_destroy_evtSource);
    }
    evtSource.Notify(evt);
    if (data.usFlags & 0x40) {
        data.usFlags &= ~0x40;
        AddChange(2);
    }
    data.usFlags &= ~0x20;
}
}   // namespace f4m_1405d76e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405f71c0
// QueuedPromoteQuestTask::Run   tesquest.cpp:863
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1405f71d0 {
#define BSTARRAY_SPECIAL_MEMBERS


enum MEM_CONTEXT { MC_QUEST = 0x64 };
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT memContext) { iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS); etMemContextS = memContext; }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }
    MEM_CONTEXT iOldMemContext;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() {
        if (Allocator::data) {
            Allocator::Deallocate();
            BSTArrayBase::size = 0;
        }
    }
    uint32_t Add(const T& item) {
        uint32_t uiIndex = BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(Allocator::data)[uiIndex]) T(item);
        return uiIndex;
    }
    T& operator[](uint32_t i) { return static_cast<T*>(Allocator::data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(Allocator::data)[i]; }
    uint32_t QSize() const { return BSTArrayBase::size; }
};

struct UnloadedRefData {
    uint32_t uiRefID;
    uint32_t uiCellID;
    uint32_t uiFlags;
};

class BGSLocation {
public:
    bool LoadPersistentRefChunk(BSTArray<UnloadedRefData, BSTArrayHeapAllocator>& arArray);
};

struct BGSLocationReferenceIDArray {
    BGSLocation* pLocation;
    BSTArray<uint32_t, BSTArrayHeapAllocator> kRefIDs;
};

class TESQuest {
public:
    void LoadAllChildData();
    char cPad[0xf4];
    uint16_t usFlags;
    bool QB() const { return ((usFlags >> 14) & 1) != 0; }
};

class QueuedPromoteReferencesTask {
public:
    virtual ~QueuedPromoteReferencesTask();
    virtual void Run();
    char cPad[0x38];
    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> PromoteRefArray;
    char cPad2[0x78 - 0x58];
};

class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask {
public:
    virtual void Run();
    TESQuest* pQuest;
    BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator> LocationReferencesArray;
};

// src: PC_PDB_2019 0x1405f71d0
void QueuedPromoteQuestTask::Run()
{
    AutoMemContext kScope(MC_QUEST);
    for (uint32_t i = 0; i < LocationReferencesArray.QSize(); ++i) {
        BGSLocation* pLocation = LocationReferencesArray[i].pLocation;
        BSTArray<UnloadedRefData, BSTArrayHeapAllocator> unloadedDataArray;
        pLocation->LoadPersistentRefChunk(unloadedDataArray);
        uint32_t uiUnloaded = unloadedDataArray.QSize();
        uint32_t uiIDs = LocationReferencesArray[i].kRefIDs.QSize();
        for (uint32_t j = 0; j < uiIDs; ++j) {
            uint32_t uiID = LocationReferencesArray[i].kRefIDs[j];
            bool bFound = false;
            for (uint32_t k = 0; k < uiUnloaded && !bFound; ++k) {
                if (unloadedDataArray[k].uiRefID == uiID) {
                    UnloadedRefData* pD = (UnloadedRefData*)unloadedDataArray.data;
                    PromoteRefArray.Add(pD[k]);
                    bFound = true;
                }
            }
        }
    }
    QueuedPromoteReferencesTask::Run();
    if (!pQuest->QB()) pQuest->LoadAllChildData();
}
}   // namespace f4m_1405f71d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
