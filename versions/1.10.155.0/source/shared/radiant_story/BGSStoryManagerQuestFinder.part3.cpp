#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1407f2430
// BGSStoryManagerQuestFinder::VisitBranchNode   bgsstorymanagerquestfinder.cpp:36
namespace f4m_1407f2440 {
class TESObjectREFR;
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    void *SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

class BGSStoryEvent;
class BGSStoryManagerBranchNode;
class BGSStoryManagerQuestNode;
class TESQuest;
class PeriodicUpdateTimer;
class BGSStoryManagerNodeBase;
class BGSStoryManagerTreeForm;

struct ConditionCheckParams {
    TESObjectREFR *actionRef;
    TESObjectREFR *targetRef;
    const void *scopeQuest;
    const BGSStoryEvent *scopeEvent;
    void *rest[10];
    ConditionCheckParams(TESObjectREFR *a, TESObjectREFR *b, const TESForm *c);
};

class TESCondition {
public:
    bool IsTrue(ConditionCheckParams &aParamData) const;
    void *pHead;
};

template <class T> class BSTArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    T &operator[](unsigned i) { return ((T *)allocator.data)[i]; }
};

class BGSStoryManagerTreeVisitor {
public:
    enum VisitControl { kStop = 0, kSkip = 1, kContinue = 2 };
    virtual ~BGSStoryManagerTreeVisitor();
    virtual VisitControl VisitBranchNode(BGSStoryManagerBranchNode &aNode) = 0;
    virtual VisitControl VisitQuestNode(BGSStoryManagerQuestNode &aNode, bool abCanReset) = 0;
    virtual VisitControl VisitQuest(TESQuest &aQuest) = 0;
    virtual void Revert() = 0;
    PeriodicUpdateTimer *timer;
    int currentCursorDepth;
    BGSStoryManagerQuestNode *lastQuestParent;
    BSTArray<BGSStoryManagerTreeForm *> cursorAncestry;
    unsigned queryID;
};

class BGSStoryManagerTreeForm : public TESForm {
public:
    virtual unsigned QChildCount() const;
    virtual BGSStoryManagerTreeForm *GetChild(unsigned aIndex) const;
    virtual TESCondition *QConditions() = 0;
    virtual BGSStoryManagerTreeVisitor::VisitControl AcceptVisitor(BGSStoryManagerTreeVisitor &aVisitor) = 0;
    unsigned lastVisitorID;
};

class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    virtual unsigned GetQuestsStarted() const = 0;
    BGSStoryManagerBranchNode *parent;
    BGSStoryManagerNodeBase *prevSibling;
    unsigned maxQuests;
    unsigned flags;
    TESCondition conditions;
};

class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase {
public:
    BSTArray<BGSStoryManagerNodeBase *> children;
};

class BGSStoryManager {
public:
    enum LOG_ENTRY_TYPE { kEntry3 = 3, kEntry4 = 4 };
    void AddLogEntry(LOG_ENTRY_TYPE aeType, const BGSStoryEvent *apEvent, BGSStoryManagerTreeForm *apForm, BGSStoryManagerNodeBase *apParentForm, bool abConsumedEvent, float afTimePassed, float afTimeUntilReset);
};

namespace BSRandom {
int Int(int aMin, int aMax);
}

extern TESObjectREFR *pPlayer;
extern BGSStoryManager *DAT_1458d32f8;

class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    VisitControl VisitBranchNode(BGSStoryManagerBranchNode &aNode);
    unsigned uiEventID;
    const BGSStoryEvent *pEvent;
};

// src: PC_PDB_2019 0x1407f2440
BGSStoryManagerTreeVisitor::VisitControl BGSStoryManagerQuestFinder::VisitBranchNode(BGSStoryManagerBranchNode &aNode) {
    VisitControl result = kContinue;
    if (currentCursorDepth >= 0) {
        BGSStoryManagerTreeForm *cursor = cursorAncestry[currentCursorDepth--];
        result = cursor->AcceptVisitor(*this);
    }
    if (result == kContinue) {
        ConditionCheckParams paramdata(pPlayer, pPlayer, 0);
        paramdata.scopeEvent = pEvent;
        unsigned maxQuests;
        if (aNode.QConditions()->IsTrue(paramdata) &&
            ((maxQuests = aNode.maxQuests) == 0 || aNode.GetQuestsStarted() < maxQuests)) {
            DAT_1458d32f8->AddLogEntry(BGSStoryManager::kEntry3, pEvent, &aNode, aNode.parent, false, 0.0f, 0.0f);
            unsigned count = aNode.children.count.size;
            if (aNode.flags & 1) {
                unsigned remaining = count;
                for (unsigned i = 0; i < count; ++i) {
                    BGSStoryManagerNodeBase *child = aNode.children[i];
                    if (child->lastVisitorID == queryID || child->IsDeleted())
                        --remaining;
                }

                while (result == kContinue && remaining) {
                    int pick = BSRandom::Int(0, remaining);
                    for (unsigned i = 0; i < count; ++i) {
                        BGSStoryManagerNodeBase *child = aNode.children[i];
                        if (child->lastVisitorID != queryID && !child->IsDeleted()) {
                            if (pick == 0) {
                                result = child->AcceptVisitor(*this);
                                --remaining;
                                break;
                            }
                            --pick;
                        }
                    }
                }
            } else {
                unsigned i = 0;
                do {
                    if (i >= count)
                        break;
                    BGSStoryManagerNodeBase *child = aNode.children[i];
                    if (child->lastVisitorID != queryID && !child->IsDeleted())
                        result = child->AcceptVisitor(*this);
                    ++i;
                } while (result == kContinue);
            }
        } else {
            DAT_1458d32f8->AddLogEntry(BGSStoryManager::kEntry4, pEvent, &aNode, aNode.parent, false, 0.0f, 0.0f);
        }
    }
    if (result != kSkip)
        aNode.lastVisitorID = queryID;
    return result;
}
}   // namespace f4m_1407f2440

// @f4 0x1407f3260
// BGSStoryManagerQuestFinder::VisitQuest   bgsstorymanagerquestfinder.cpp:402
namespace f4m_1407f3270 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class TESObjectREFR;
class TESForm;
class TESQuest;
class Actor;
class BGSStoryEvent;
class PeriodicUpdateTimer;
class BGSPackageDataList;
class BGSStoryManagerBranchNode;

namespace BGSMod {
namespace Template {
class Item;
}  // namespace Template
}  // namespace BGSMod

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1407f3270ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407f3270HeapFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSScrapArray<TESQuest*>.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown1407f3270QuestArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    TESQuest** Data() const { return static_cast<TESQuest**>(pBuffer); }

    void Add(TESQuest* const& item)
    {
        Unknown1407f3270ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(TESQuest*));
        functor.vtable = DAT_142c496c8;
        TESQuest** slot = Data() + index;
        if (slot) {
            *slot = item;
        }
    }
};

class BGSStoryManagerTreeForm;

// A BSTArray<BGSStoryManagerTreeForm*> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1407f3270TreeFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BGSStoryManagerTreeForm*>::Add<TESQuest*>.  src: f4decomp_symbols.json
    uint32_t BSTArray_Add(TESQuest* item);

    BGSStoryManagerTreeForm** Data() const { return static_cast<BGSStoryManagerTreeForm**>(data); }

    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

// The parameters of a condition check.  src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apScopeForm);

    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    BGSMod::Template::Item* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// A list of conditions.  src: PC_PDB_2019 TESCondition
class TESCondition {
public:
    bool IsTrue(ConditionCheckParams& arParams) const;

    void* pHead;
};

// The base of every form.  src: PC_PDB_2019 TESForm
class TESForm {
public:
    virtual ~TESForm();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// A form in the story manager tree.  src: PC_PDB_2019 BGSStoryManagerTreeForm
class BGSStoryManagerTreeForm : public TESForm {
public:
    uint32_t iLastVisitorID;
};

// A node of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerNodeBase
class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    BGSStoryManagerBranchNode* pParent;
    BGSStoryManagerNodeBase* pPrevSibling;
    uint32_t iMaxQuests;
    uint32_t iFlags;
    TESCondition Conditions;
};

// A branch node of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerBranchNode
class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase {
};

// A quest node of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerQuestNode
class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase {
};

// A quest.  src: PC_PDB_2019 TESQuest
class TESQuest : public BGSStoryManagerTreeForm {
public:
    bool FillAliases(const BGSStoryEvent* apEvent, PeriodicUpdateTimer* apTimer, bool* apbTimedOut);

    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    TESCondition Conditions;
};

// The story manager.  src: PC_PDB_2019 BGSStoryManager
class BGSStoryManager {
public:
    enum LOG_ENTRY_TYPE {
    };

    void AddLogEntry(LOG_ENTRY_TYPE aeType, const BGSStoryEvent* apEvent, BGSStoryManagerTreeForm* apForm, BGSStoryManagerNodeBase* apNode, bool abFlag, float afValue1, float afValue2);
};

// A visitor of the story manager tree.  src: PC_PDB_2019 BGSStoryManagerTreeVisitor
class BGSStoryManagerTreeVisitor {
public:
    enum VisitControl {
        VISIT_STOP = 0,
        VISIT_SKIP_CHILDREN = 1,
        VISIT_CONTINUE = 2
    };

    virtual ~BGSStoryManagerTreeVisitor();
    virtual VisitControl VisitQuest(TESQuest& aQuest) = 0;

    PeriodicUpdateTimer* pTimer;
    int iCurrentCursorDepth;
    BGSStoryManagerQuestNode* pLastQuestParent;
    Unknown1407f3270TreeFormArray CursorAncestry;
    uint32_t iQueryID;
};

// Finds the quests an event starts.  src: PC_PDB_2019 BGSStoryManagerQuestFinder
class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    virtual VisitControl VisitQuest(TESQuest& aQuest);

    uint32_t uiEventID;
    const BGSStoryEvent* pEvent;
    Unknown1407f3270QuestArray* pFoundQuestA;
    bool bSharedEvent;
    bool bStillLooking;
};

extern TESObjectREFR* pPlayer;
extern BGSStoryManager* DAT_1458d32f8;
extern TESQuest* TESQuest_pCurrPartialQuest;

// Tests a quest against the event and fills its aliases; records the quest when it can start.  src: PC_PDB_2019 0x1407f3270
BGSStoryManagerTreeVisitor::VisitControl BGSStoryManagerQuestFinder::VisitQuest(TESQuest& aQuest)
{
    VisitControl result = VISIT_CONTINUE;
    ConditionCheckParams paramdata(pPlayer, pPlayer, nullptr);
    paramdata.pScopeEvent = pEvent;
    if (iCurrentCursorDepth < 0 && !aQuest.Conditions.IsTrue(paramdata)) {
        DAT_1458d32f8->AddLogEntry(static_cast<BGSStoryManager::LOG_ENTRY_TYPE>(12), pEvent, &aQuest, pLastQuestParent, false, 0.0f, 0.0f);
    } else {
        bool btimedout = false;
        if (aQuest.FillAliases(pEvent, pTimer, &btimedout)) {
            pFoundQuestA->Add(&aQuest);
            DAT_1458d32f8->AddLogEntry(static_cast<BGSStoryManager::LOG_ENTRY_TYPE>(11), pEvent, &aQuest, pLastQuestParent, (pLastQuestParent->iFlags & 0x20000) == 0, 0.0f, 0.0f);
            result = VISIT_STOP;
        } else if (btimedout) {
            DAT_1458d32f8->AddLogEntry(static_cast<BGSStoryManager::LOG_ENTRY_TYPE>(14), pEvent, &aQuest, pLastQuestParent, false, 0.0f, 0.0f);
            Unknown1407f3270TreeFormArray& ancestry = CursorAncestry;
            ancestry.Clear();
            iCurrentCursorDepth = -1;
            if (&aQuest == TESQuest_pCurrPartialQuest) {
                iCurrentCursorDepth = 0;
                ancestry.BSTArray_Add(&aQuest);
            }
            for (BGSStoryManagerNodeBase* pNode = pLastQuestParent; pNode && pNode->cFormType != 0x76; pNode = pNode->pParent) {
                ++iCurrentCursorDepth;
                Unknown1407f3270HeapFunctor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &ancestry;
                uint32_t index = ancestry.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), ancestry.capacity, sizeof(BGSStoryManagerTreeForm*));
                functor.vtable = DAT_142c496c8;
                if (index != (uint32_t)-1) {
                    BGSStoryManagerTreeForm** slot = ancestry.Data() + index;
                    if (slot) {
                        *slot = pNode;
                    }
                }
            }
            result = VISIT_SKIP_CHILDREN;
        } else {
            DAT_1458d32f8->AddLogEntry(static_cast<BGSStoryManager::LOG_ENTRY_TYPE>(13), pEvent, &aQuest, pLastQuestParent, false, 0.0f, 0.0f);
        }
    }
    aQuest.iLastVisitorID = iQueryID;
    return result;
}
}   // namespace f4m_1407f3270

// @f4 0x1407f34e0
// BGSStoryManagerQuestFinder::Revert   bgsstorymanagerquestfinder.cpp:490
namespace f4m_1407f34f0 {
class BGSRegisteredStoryEvent;
class BGSStoryManagerEventNode;
class BGSStoryManagerQuestNode;
class BGSStoryManagerTreeForm;
class BGSStoryEvent;
class TESQuest;
template <class T> class BSScrapArray;

struct BSTScatterTableDefaultKVStorage;
struct BSTSetKeyValuePolicy;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int Minimum>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
};

template <class Traits> class BSTScatterTableKernel {
public:
    static void NoOpFunctor(const typename Traits::KeyType& key, const typename Traits::ValueType& value);
};

template <class Key, class Value, class Storage> struct StoryTableKernel {
    typedef BSTScatterTableKernel<
        BSTScatterTableTraits<Key, Value, Storage, BSTScatterTableDefaultHashPolicy<Key>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, Storage>>, 8>>
        Type;
};

template <class Entry> struct StoryTable {
    unsigned char allocatorState[12];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    const Entry* endOfChain;
    unsigned char allocatorPadding[8];
    Entry* entries;

    void ResetFreeEntries() {
        freeCount = capacity;
        nextFree = capacity;
    }
};

struct StartedQuestEntry {
    union {
        BGSStoryManagerQuestNode* node;
        const BGSRegisteredStoryEvent* noOpKey;
    };
    union {
        unsigned int startedCount;
        BGSStoryManagerEventNode* noOpValue;
    };
    StartedQuestEntry* next;

    void Discard() const {
        // The shared no-op only takes references; it does not read the entry payload.
        StoryTableKernel<const BGSRegisteredStoryEvent*, BGSStoryManagerEventNode*,
                         BSTScatterTableDefaultKVStorage>::Type::NoOpFunctor(noOpKey, noOpValue);
    }
};

struct FailedQuestEntry {
    TESQuest* quest;
    FailedQuestEntry* next;

    void Discard() const {
        StoryTableKernel<TESQuest*, TESQuest*, BSTSetKeyValuePolicy>::Type::NoOpFunctor(quest, quest);
    }
};

struct StoryTraversalStack : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class BGSStoryManagerTreeVisitor {
public:
    virtual void Revert();

protected:
    void ResetVisitCount() { visitCount = 0; }

    BGSStoryManagerTreeForm* root;
    int traversalIndex;
    BGSStoryManagerTreeForm* currentNode;
    StoryTraversalStack traversalStack;
    unsigned int visitCount;
};

class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    virtual void Revert();

private:
    unsigned int uiEventID;
    const BGSStoryEvent* pEvent;
    BSScrapArray<TESQuest*>* pFoundQuestA;
    bool bSharedEvent;
    bool bStillLooking;
    StoryTable<StartedQuestEntry> NumQuestsStarted;
    StoryTable<FailedQuestEntry> KnownFailures;
};

// src: PC_PDB_2019 0x1407f34f0
void BGSStoryManagerQuestFinder::Revert() {
    traversalIndex = -1;
    uiEventID = 0;
    pEvent = nullptr;
    pFoundQuestA = nullptr;
    bSharedEvent = false;
    bStillLooking = false;
    root = nullptr;
    currentNode = nullptr;
    traversalStack.Clear();
    StartedQuestEntry* started = NumQuestsStarted.entries;
    if (started) {
        for (unsigned int remaining = NumQuestsStarted.capacity; remaining; ++started) {
            --remaining;
            if (started->next) {
                started->Discard();
                started->next = nullptr;
            }
        }
    } else {
        NumQuestsStarted.capacity = 0;
    }
    NumQuestsStarted.ResetFreeEntries();

    FailedQuestEntry* failed = KnownFailures.entries;
    if (failed) {
        for (unsigned int remaining = KnownFailures.capacity; remaining; ++failed) {
            --remaining;
            if (failed->next) {
                failed->Discard();
                failed->next = nullptr;
            }
        }
    } else {
        KnownFailures.capacity = 0;
    }
    KnownFailures.ResetFreeEntries();
    ResetVisitCount();
}
}   // namespace f4m_1407f34f0

// @f4 0x142bc20b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc20c0 {
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct HandleEntry
{
    HandleReference* reference;
    uint64_t generation;
};

const int32_t HandleCapacity = 0x200000;
extern HandleEntry DAT_1438cd038[HandleCapacity];

void destroy_HandleEntries()
{
    int32_t index = HandleCapacity - 1;
    HandleEntry* entry = DAT_1438cd038 + HandleCapacity;
    for (; index >= 0; --index)
    {
        HandleReference* reference = (--entry)->reference;
        if (reference)
            reference->Release();
    }
}
}   // namespace f4m_142bc20c0
