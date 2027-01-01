#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <string.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x1407ee500
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407ee510 {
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
}   // namespace f4m_1407ee510

// @f4 0x1407ee550
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407ee560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407ee560

// @f4 0x1407ee6a0
// BGSStoryManager::~BGSStoryManager   bgsstorymanager.cpp:60
namespace f4m_1407ee6b0 {
struct Object;
class Type1_48;

struct Member20_Object
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20_Object k20;
	Type1_48* p48;
	char pad50[0x8];
	unsigned __int64 u58;
};

class Type1_48
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1458d32f8;
extern void* DAT_142d03840[];
void BSLog_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor(void*);

void BGSStoryManager_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u58;
	apThis->pVtable = DAT_142d03840;
	if (v0)
	{
	BSLog_dtor(v0);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	Type1_48* v1 = apThis->p48;
	if (v1)
	{
	v1->V0(1);
	}
	BSTScatterTableBase_dtor(&apThis->k20);
	DAT_1458d32f8 = 0;
}
}   // namespace f4m_1407ee6b0

// @f4 0x1407ee730
// BGSStoryManager::GetQuestsForEvent   bgsstorymanager.cpp:96
namespace f4m_1407ee740 {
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
  virtual const char *GetFormEditorID() const;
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

class Actor;
class BGSPackageDataList;
namespace BGSMod {
namespace Template {
class Item;
}
} // namespace BGSMod
struct ConditionCheckParams {
  TESObjectREFR *pActionRef;
  TESObjectREFR *pTargetRef;
  const TESQuest *pScopeQuest;
  const BGSStoryEvent *pScopeEvent;
  Actor *pScopeActor;
  const BGSPackageDataList *pRunningPackageData;
  BGSMod::Template::Item *pObjectTemplateItem;
  const TESForm *pExtraForms[5];
  unsigned uiExtraFormCount;
  bool bOutDispFailure;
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
  enum VisitControl { kStop = 0, kTimedOut = 1, kContinue = 2 };
  virtual ~BGSStoryManagerTreeVisitor();
  virtual VisitControl VisitBranchNode(BGSStoryManagerBranchNode &aNode) = 0;
  virtual VisitControl VisitQuestNode(BGSStoryManagerQuestNode &aNode,
                                      bool abCanReset) = 0;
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
  virtual BGSStoryManagerTreeVisitor::VisitControl
  AcceptVisitor(BGSStoryManagerTreeVisitor &aVisitor) = 0;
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

class BGSStoryManagerEventNode : public BGSStoryManagerBranchNode {};
template <class T> class BSScrapArray;
class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
  unsigned uiEventID;
  const BGSStoryEvent *pEvent;
  BSScrapArray<TESQuest *> *pFoundQuestA;
  bool bSharedEvent, bStillLooking;
};
class BGSStoryEvent {
public:
  unsigned uiID, uiIndex;
};
class BGSRegisteredStoryEvent {
public:
  const char *QName() const;
};
class BGSStoryEventManager {
public:
  const BGSRegisteredStoryEvent *GetEventData(unsigned) const;
  void BuildDisplayStringForEvent(char *, unsigned, const BGSStoryEvent &);
};
extern BGSStoryEventManager &BSTSingletonImplicit_QInstance();
extern TESObjectREFR *pPlayer;
extern bool DAT_14374abd0;
extern unsigned DAT_14374abe8;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
extern int FormatTextBuffer(char *, size_t, const char *, ...);
class BSLog {
public:
  BSLog(const char *, const char *, bool, unsigned, unsigned) throw();
  bool WriteEntry(const char *, bool);
  void *sLogName, *sLogPath;
  bool bAddTimestamps;
  unsigned uiLogsToKeep;
  BSSpinLock kBufferLock;
  char *pBuffer;
  const unsigned uiBufferSizeC;
  char *pWritePos, *pReadPos;
  bool bFolderExists, bFileOpen;
  unsigned char kLog[16];
  static __forceinline void *operator new(size_t n) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, n, 0, false);
  }
};
class BGSStoryManager {
public:
  void *managerBase[2];
  BGSStoryManagerBranchNode *pRoot;
  unsigned char EventBranchMap[48];
  BGSStoryManagerQuestFinder *pVisitor;
  unsigned iNextQueryID;
  BSLog *pLog;
  BGSStoryManagerEventNode *
  GetNodeForEvent(const BGSRegisteredStoryEvent *) const;
  void GetQuestsForEvent(const BGSStoryEvent *, PeriodicUpdateTimer *, bool &,
                         bool &, bool &, BSScrapArray<TESQuest *> &);
  enum LOG_ENTRY_TYPE {
    Started,
    TimedOut,
    Finished,
    NodePassed,
    NodeFailed,
    NodeLimit,
    QuestRunning,
    WaitingForReset,
    QuestRunOnce,
    WaitingForSiblings,
    NodeReset,
    QuestPassed,
    ConditionsFailed,
    AliasesFailed,
    AliasesTimedOut
  };
  __forceinline void AddLogEntry(LOG_ENTRY_TYPE entry,
                                 const BGSStoryEvent *event,
                                 BGSStoryManagerTreeForm *form = 0,
                                 BGSStoryManagerNodeBase *parent = 0,
                                 bool consumed = false, float timePassed = 0.0f,
                                 float untilReset = 0.0f) {
    if (!DAT_14374abd0 || !event ||
        (DAT_14374abe8 != ~0u && DAT_14374abe8 != event->uiIndex))
      return;
    char cbuf[1024], cparentDashes[260], peventbuf[1024];
    cbuf[0] = 0;
    unsigned depth = 0;
    for (const BGSStoryManagerNodeBase *ancestor = parent; ancestor;
         ancestor = ancestor->parent)
      ++depth;
    memset(cparentDashes, '-', depth);
    cparentDashes[depth] = 0;
    switch (entry) {
    case NodePassed:
      FormatTextBuffer(cbuf, sizeof(cbuf), "%sNode '%s' passed\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case NodeFailed:
      FormatTextBuffer(cbuf, sizeof(cbuf), "%sNode '%s' failed conditions\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case NodeLimit:
      FormatTextBuffer(
          cbuf, sizeof(cbuf),
          "%sNode '%s' has reached its maximum number of running quests\r\n",
          cparentDashes, form->GetFormEditorID());
      break;
    case QuestRunning:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' under Node '%s' is already running\r\n",
                       cparentDashes, form->GetFormEditorID(),
                       parent->GetFormEditorID());
      break;
    case WaitingForReset:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' under Node '%s' waiting for reset "
                       "(%4.2f/%4.2f hours)\r\n",
                       cparentDashes, form->GetFormEditorID(),
                       parent->GetFormEditorID(), timePassed * 24.0f,
                       untilReset * 24.0f);
      break;
    case QuestRunOnce:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' under Node '%s' has already been run and "
                       "cannot be run again.\r\n",
                       cparentDashes, form->GetFormEditorID(),
                       parent->GetFormEditorID());
      break;
    case WaitingForSiblings:
      FormatTextBuffer(
          cbuf, sizeof(cbuf),
          "%sQuest '%s' under Node '%s' has already been run and cannot be run "
          "again because it is under a do all before repeating node.\r\n",
          cparentDashes, form->GetFormEditorID(), parent->GetFormEditorID());
      break;
    case NodeReset:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sNode '%s' is flagged as do all before repeating and "
                       "is resetting after failing to pick a quest.\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case QuestPassed:
      FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' passed %s\r\n",
                       cparentDashes, form->GetFormEditorID(),
                       consumed ? "(ate event)" : "(shared event)");
      break;
    case ConditionsFailed:
      FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' failed conditions\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case AliasesFailed:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' failed to fill aliases\r\n", cparentDashes,
                       form->GetFormEditorID());
      break;
    case AliasesTimedOut:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' timed out filling aliases\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case Started: {
      const unsigned eventIndex = event->uiIndex;
      const BGSRegisteredStoryEvent *record =
          BSTSingletonImplicit_QInstance().GetEventData(eventIndex);
      BSTSingletonImplicit_QInstance().BuildDisplayStringForEvent(peventbuf, sizeof(peventbuf),
                                                 *event);
      const unsigned eventID = event->uiID;
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "Started processing event %08X: %s - %s\r\n", eventID,
                       record->QName(), peventbuf);
      break;
    }
    case TimedOut:
      BSTSingletonImplicit_QInstance().BuildDisplayStringForEvent(peventbuf, sizeof(peventbuf),
                                                 *event);
      FormatTextBuffer(cbuf, sizeof(cbuf), "Timed out processing event\r\n");
      break;
    case Finished:
      BSTSingletonImplicit_QInstance().BuildDisplayStringForEvent(peventbuf, sizeof(peventbuf),
                                                 *event);
      FormatTextBuffer(cbuf, sizeof(cbuf), "Finished process event.\r\n");
      break;
    }
    if (strlen(cbuf)) {
      if (!pLog)
        pLog = new BSLog("StoryManager", "Logs/StoryManager", true, 4, 2048);
      pLog->WriteEntry(cbuf, false);
    }
  }
};
// src: PC_PDB_2019 0x1407ee740
void BGSStoryManager::GetQuestsForEvent(const BGSStoryEvent *apEvent,
                                        PeriodicUpdateTimer *apTimer,
                                        bool &arbTimedOut, bool &arbSharedEvent,
                                        bool &arbStillLooking,
                                        BSScrapArray<TESQuest *> &aOutArray) {
  arbTimedOut = false;
  ConditionCheckParams paramdata(pPlayer, pPlayer, 0);
  paramdata.pScopeEvent = apEvent;
  if (apEvent && pRoot->QConditions()->IsTrue(paramdata)) {
    const unsigned eventIndex = apEvent->uiIndex;
    BGSStoryManagerEventNode *node =
        GetNodeForEvent(BSTSingletonImplicit_QInstance().GetEventData(eventIndex));
    if (node) {
      if (pVisitor->pEvent && apEvent->uiID == pVisitor->uiEventID) {
        if (pVisitor->pEvent != apEvent)
          pVisitor->pEvent = apEvent;
      } else {
        pVisitor->Revert();
        pVisitor->pEvent = apEvent;
        pVisitor->uiEventID = apEvent->uiID;
        pVisitor->queryID = iNextQueryID;
        ++iNextQueryID;
        AddLogEntry(Started, apEvent);
      }
      pVisitor->bSharedEvent = false;
      pVisitor->bStillLooking = false;
      pVisitor->pFoundQuestA = &aOutArray;
      pVisitor->timer = apTimer;
      if (node->AcceptVisitor(*pVisitor) ==
          BGSStoryManagerTreeVisitor::kTimedOut) {
        arbTimedOut = true;
        AddLogEntry(TimedOut, apEvent);
      } else {
        pVisitor->pEvent = 0;
        AddLogEntry(Finished, apEvent);
      }
      arbSharedEvent = pVisitor->bSharedEvent;
      arbStillLooking = pVisitor->bStillLooking;
      pVisitor->pFoundQuestA = 0;
    }
  }
}
}   // namespace f4m_1407ee740

// @f4 0x1407eeba0
// BGSStoryManager::Revert   bgsstorymanager.cpp:158
namespace f4m_1407eebb0 {
class DispatchInterface1407eebb0_10 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BGSStoryManager_Revert(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1407eebb0_10*>(value1)->Invoke();
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x50) + 1);
    return callResult1;
}
}   // namespace f4m_1407eebb0

// @f4 0x1407ef060
// BGSStoryManager::AddEventNode   bgsstorymanager.cpp:68
namespace f4m_1407ef070 {
class BGSRegisteredStoryEvent;
class BGSStoryManagerBranchNode;
class BGSStoryManagerQuestFinder;
class BSLog;
struct TESConditionItem;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiData, unsigned int auiSize);
}

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Op>
struct BSTSingletonSDM
{
    Op Storage;
};

class BGSStoryManagerTreeForm : public TESForm
{
    unsigned int uiLastVisitorID;
};

class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm
{
    BGSStoryManagerBranchNode* pParent;
    BGSStoryManagerNodeBase* pPrevSibling;
    TESConditionItem* pConditions;
    unsigned short usFlags;
    unsigned short usMaxQuests;
    unsigned int uiNumQuests;
};

class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase
{
public:
    void AddChild(BGSStoryManagerNodeBase* apChild, int aiIndex, bool abInitialized);

private:
    BSTArray<BGSStoryManagerNodeBase*, BSTArrayHeapAllocator> Children;
};

class BGSStoryManagerEventNode : public BGSStoryManagerBranchNode
{
public:
    const BGSRegisteredStoryEvent* pEvent;
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiAllocatorHeader;
    Entry* pEntries;

    Entry* Allocate(uint32_t auiCount);
    void Deallocate(Entry* apEntries);
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableTraits Traits;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    static const unsigned int kMinSize = MinSize;
};

template <class Traits>
struct BSTScatterTableKernel
{
    struct NoOpPreviousValueFunctor
    {
        void operator()(const typename Traits::mapped_type&) const {}
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::entry_type entry_type;

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    entry_type* GetFreeEntry(entry_type* apEntries);

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;

        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0)
        {
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }

        for (entry_type* pCur = pBucket; pCur != pSentinel; pCur = pCur->pNext)
        {
            if (pCur->key == arKey)
            {
                arFunctor(pCur->value);
                pCur->value = arValue;
                return true;
            }
        }

        entry_type* pFree = GetFreeEntry(apEntries);
        if (!pFree)
            return false;

        unsigned int uiExistingHash = hash_policy()(pBucket->key);
        entry_type* pHome = &apEntries[uiExistingHash & (uiSize - 1)];
        if (pHome == pBucket)
        {
            pFree->key = arKey;
            pFree->value = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pHome->pNext != pBucket)
                pHome = pHome->pNext;

            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pHome->pNext = pFree;
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
        }

        return true;
    }
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    void SetAt(const key_type& arKey, const mapped_type& arValue)
    {
        unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
        {
            Rehash();
        }
    }

private:
    void Rehash()
    {
        uint32_t uiOldSize = this->uiSize;
        entry_type* pOldEntries = kAllocator.pEntries;
        uint32_t uiNewSize = uiOldSize ? (uiOldSize * 2) : Traits::kMinSize;
        entry_type* pNewEntries = kAllocator.Allocate(uiNewSize);
        if (!pNewEntries)
            return;

        for (uint32_t i = 0; i < uiNewSize; ++i)
            pNewEntries[i].pNext = 0;

        this->uiSize = uiNewSize;
        this->uiFreeCount = uiNewSize;
        this->uiLastFree = uiNewSize;
        kAllocator.pEntries = pNewEntries;

        if (pOldEntries)
        {
            NoOpPreviousValueFunctor kNoOp;
            for (uint32_t i = 0; i < uiOldSize; ++i)
            {
                if (pOldEntries[i].pNext != 0)
                {
                    unsigned int uiHash = hash_policy()(pOldEntries[i].key);
                    BSTScatterTableKernel<Traits>::SetAt(pNewEntries, uiHash, pOldEntries[i].key, pOldEntries[i].value, kNoOp);
                }
            }
            kAllocator.Deallocate(pOldEntries);
        }
    }
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableTraits<
    Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> {};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
    void SetAt(const Key& arKey, const Value& arValue)
    {
        TableImpl.SetAt(arKey, arValue);
    }

private:
    BSTScatterTableDefaultHashPolicy<Key> HashPolicy;
    BSTScatterTableBase<typename Table<Key, Value>::Traits> TableImpl;
};

class BGSStoryManager : public BSTSingletonSDM<BGSStoryManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BGSStoryManager();
    void AddEventNode(const BGSRegisteredStoryEvent* apEvent, BGSStoryManagerEventNode* apNode);

private:
    BGSStoryManagerBranchNode* pRoot;
    BSTHashMap<const BGSRegisteredStoryEvent*, BGSStoryManagerEventNode*, BSTDefaultScatterTable> EventBranchMap;
    BGSStoryManagerQuestFinder* pVisitor;
    unsigned int iNextQueryID;
    BSLog* pLog;
};

// src: PC_PDB_2019 0x1407ef070
void BGSStoryManager::AddEventNode(const BGSRegisteredStoryEvent* apEvent, BGSStoryManagerEventNode* apNode)
{
    apNode->pEvent = apEvent;
    EventBranchMap.SetAt(apEvent, apNode);
    pRoot->AddChild(apNode, -1, (apNode->iFormFlags & (1u << 3)) != 0);
}
}   // namespace f4m_1407ef070

// @f4 0x1407ef120
// BGSStoryManager::RemoveEventNode   bgsstorymanager.cpp:76
namespace f4m_1407ef130 {
class BGSRegisteredStoryEvent;
class BGSStoryManagerNodeBase;
class BGSStoryManagerEventNode;
class BGSStoryManagerBranchNode {
public:
  bool RemoveChild(BGSStoryManagerNodeBase *apChild, bool abUpdatePointers);
};
class BGSStoryManagerNodeBase {};
class BGSStoryManagerEventNode : public BGSStoryManagerNodeBase {};

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}

struct EventBranchMapType {
  struct Entry {
    const BGSRegisteredStoryEvent *key;
    BGSStoryManagerEventNode *value;
    Entry *next;
  };
  void *pad00;
  unsigned pad08, capacity, freeCount, pad14;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(const BGSRegisteredStoryEvent *key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const BGSRegisteredStoryEvent *key, BGSStoryManagerEventNode *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

class BGSStoryManager {
public:
  void RemoveEventNode(const BGSRegisteredStoryEvent *apEvent);

  char pad00[0x10];
  BGSStoryManagerBranchNode *pRoot;
  EventBranchMapType EventBranchMap;
};

// src: PC_PDB_2019 0x1407ef130
void BGSStoryManager::RemoveEventNode(const BGSRegisteredStoryEvent *apEvent) {
  BGSStoryManagerEventNode *pNode;
  if (!EventBranchMap.Get(apEvent, pNode) || !pNode)
    return;
  unsigned hash = EventBranchMapType::Hash(apEvent);
  if (EventBranchMap.entries) {
    EventBranchMapType::Entry *cursor = EventBranchMap.entries + (hash & (EventBranchMap.capacity - 1));
    if (cursor->next) {
      EventBranchMapType::Entry *previous = 0;
      do {
        if (cursor->key == apEvent) {
          EventBranchMapType::Entry *next = cursor->next;
          if (next == EventBranchMap.sentinel) {
            if (previous)
              previous->next = EventBranchMap.sentinel;
            cursor->next = 0;
          } else {
            cursor->next = 0;
            memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
            next->next = 0;
          }
          ++EventBranchMap.freeCount;
          break;
        }
        previous = cursor;
        cursor = cursor->next;
      } while (cursor != EventBranchMap.sentinel);
    }
  }
  pRoot->RemoveChild(pNode, false);
}
}   // namespace f4m_1407ef130

// @f4 0x1407ef260
// BGSStoryManager::GetNodeForEvent   bgsstorymanager.cpp:87
namespace f4m_1407ef270 {
struct Object;

void BSCRC32_GenerateCRC(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 key;
	unsigned __int64 value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned __int64& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned __int64& arKey, unsigned __int64& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct Object
{
	char pad00[0x18];
	HashTable0 k18;
};
#pragma pack(pop)



unsigned __int64 BGSStoryManager_GetNodeForEvent(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 hv0;
	bool r0 = Get(apThis->k18, auiArg1, hv0);
	if (r0)
	{
	return hv0;
	}
	return 0;
}
}   // namespace f4m_1407ef270

// @f4 0x1407ef2f0
// BGSStoryManager::ClearData   bgsstorymanager.cpp:169
namespace f4m_1407ef300 {
struct SetEntry {
    void* key;       
    void* value;     
    SetEntry* next;  
};

struct SetContainer {
    uint8_t unk00[0x10];  
    void* unk10;          
    uint8_t unk18[0x0c];  
    uint32_t unk24;       
    uint32_t unk28;       
    uint32_t unk2c;       
    uint8_t unk30[0x10];  
    SetEntry* buckets;    
};

void BSTScatterTableKernel_NoOpFunctor(SetEntry* entry, void** value);

void BGSStoryManager_ClearData(SetContainer* container)
{
    SetEntry* entry = container->buckets;
    void* zero = 0;
    if (entry != 0) {
        uint32_t remaining = container->unk24;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
    } else {
        container->unk24 = 0;
    }
    container->unk28 = container->unk24;
    (&container->unk2c)[0] = container->unk24;
    container->unk10 = zero;
}
}   // namespace f4m_1407ef300

// @f4 0x1407ef370
// <lambda_91f50bad1fe7a54263c6b637252fe242>::operator()   bgsbasealias.h:166
namespace f4m_1407ef380 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_91f50bad_op_call: notify the optional object, then report success.
int lambda_91f50bad_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_1407ef380

// @f4 0x1407ef3a0
// <lambda_91f50bad1fe7a54263c6b637252fe242>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1407ef3b0 {
class FUN_1407ef3b0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();    virtual void Run(); // 0x30
};

// Reasoned: runs the object, if any; returns 1.
uint32_t lambda_91f50bad(FUN_1407ef3b0_Object* object)
{
    if (object)
        object->Run();
    return 1;
}
}   // namespace f4m_1407ef3b0

// @f4 0x1407ef3e0
// <lambda_9787774acb85d32b37a2cea201e44143>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407ef3f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_9787774a_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ef3f0

// @f4 0x1407ef460
// <lambda_196a008ed7060277632c1d3ebcc8489e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407ef470 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_196a008e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ef470

// @f4 0x1407ef4f0
// <lambda_00bb58af2336f642e9ad5188097cc557>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407ef500 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_00bb58af_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407ef500

// @f4 0x1407ef510
// <lambda_00bb58af2336f642e9ad5188097cc557>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407ef520 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_00bb58af(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407ef520

// @f4 0x1407ef560
// <lambda_ab6103e67a2c7cb848def3f188ee2fcd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407ef570 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ab6103e6_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407ef570

// @f4 0x1407ef5b0
// <lambda_ab6103e67a2c7cb848def3f188ee2fcd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407ef5c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ab6103e6(ManagedObject* const& object)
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
}   // namespace f4m_1407ef5c0

// @f4 0x1407ef610
// BSCRC32::CRC<BGSRegisteredStoryEvent const *>   bscrc32.h:107
namespace f4m_1407ef620 {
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
}   // namespace f4m_1407ef620

// @f4 0x1407ef630
// BSCRC32::CRC<BGSRegisteredStoryEvent const *>   bscrc32.h:96
namespace f4m_1407ef640 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_1407ef640

// @f4 0x1407ef650
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>   bstscattertable.h:606
namespace f4m_1407ef660 {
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
bool ScatterTable64_Remove_1407ef660(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1407ef660

// @f4 0x1407ef720
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>   bstscattertable.h:342
namespace f4m_1407ef730 {
struct HashEntry
{
    const void* key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const void* const& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt(HashEntry* buckets, uint32_t hash, const void* const& key, void*& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt(HashEntry* buckets, uint32_t hash, const void* const& key, void*& value) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1407ef730

// @f4 0x1407ef790
// BSTScatterTableBase<BSTScatterTableTraits<BGSStoryManagerQuestNode *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode *>,BSTScatterTableHeapAlloca   bstscattertable.h:962
namespace f4m_1407ef7a0 {
// Clears an open-addressed table: hands every occupied entry to a callback and marks it empty, optionally returns
// the entry block to the pool, then resets the free counters to the capacity.

struct TablePool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern TablePool DAT_1438cc980;
extern int32_t DAT_1438cce00;

static inline void TablePoolFree(void* a_memory)
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
	DAT_1438cc980.MemoryManager_Deallocate(a_memory, 0);
}

struct TableEntry
{
	void* key;         // 00
	void* value;       // 08
	TableEntry* next;  // 10
};

typedef void (*TableEntryCallback)(TableEntry* a_entry, void** a_value);

struct EntryTable
{
	void BSTScatterTableBase_KillTable(TableEntryCallback a_callback, bool a_freeEntries);

	uint32_t flags;        // 00
	uint32_t capacity;     // 04
	uint32_t freeCount;    // 08
	uint32_t goodCount;    // 0C
	uint64_t reserved;     // 10
	TableEntry* sentinel;  // 18
	TableEntry* entries;   // 20
};

void EntryTable::BSTScatterTableBase_KillTable(TableEntryCallback a_callback, bool a_freeEntries)
{
	TableEntry* entry = entries;
	if (entry) {
		uint32_t count = capacity;
		while (count--) {
			if (entry->next) {
				a_callback(entry, &entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (a_freeEntries) {
			TablePoolFree(entries);
			capacity = 0;
			entries = 0;
		}
	} else {
		capacity = 0;
	}
	freeCount = capacity;
	goodCount = capacity;
}
}   // namespace f4m_1407ef7a0

// @f4 0x1407ef850
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,TESQuest *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,TESQuest    bstscattertable.h:962
namespace f4m_1407ef860 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_2(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1407ef860

// @f4 0x1407ef910
// BSTScatterTableBase<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>,B   bstscattertable.h:962
namespace f4m_1407ef920 {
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

void BSTScatterTableBase_KillTable_3(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_1407ef920

// @f4 0x1407ef9d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>   bstscattertable.h:438
namespace f4m_1407ef9e0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1407ef9e0

// @f4 0x1407efb40
// BSTScatterTableBase<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>,B   bstscattertable.h:1058
namespace f4m_1407efb50 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1407efb50

// @f4 0x1407efbd0
// BSTArray<BGSStoryManagerTreeForm *,BSTArrayHeapAllocator>::BSTArray<BGSStoryManagerTreeForm *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1407efbe0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1407efbe0

// @f4 0x1407eff20
// BGSStoryManagerQuestFinder::BGSStoryManagerQuestFinder   bgsstorymanagerquestfinder.h:36
namespace f4m_1407eff30 {
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);

extern void* DAT_14374ac30;
extern void* DAT_14374ac28;

struct BSTArrayLike {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    BSTArrayLike() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

// src: RTTI
class BGSStoryManagerTreeVisitor {
public:
    BGSStoryManagerTreeVisitor()
        : unk08(0), unk10(0xffffffff), unk18(0), unk38(0), unk40(0), unk48(0), unk50(0), unk58(0) {}
    virtual void Unk_00() {}

    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    BSTArrayLike unk20;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    void* unk48;
    void* unk50;
    uint8_t unk58;
    uint8_t unk59[7];
};

struct QuestFinderSubObject {
    uint8_t unk00[0xc];
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;

    QuestFinderSubObject(void* data) : unk0c(0), unk10(0), unk14(0), unk18(data), unk28(0) {}
};

// src: RTTI
class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    BGSStoryManagerQuestFinder();
    virtual void Unk_00() {}

    QuestFinderSubObject sub60;
    QuestFinderSubObject sub90;
};

BGSStoryManagerQuestFinder::BGSStoryManagerQuestFinder()
    : sub60(&DAT_14374ac30), sub90(&DAT_14374ac28) {}
}   // namespace f4m_1407eff30

// @f4 0x1407effd0
// BGSStoryManagerTreeVisitor::BGSStoryManagerTreeVisitor   bgsstorymanagertreevisitor.h:41
namespace f4m_1407effe0 {
// The CursorAncestry array: a BSTArray of BGSStoryManagerTreeForm pointers with a heap allocator.
// src: PDB 1.10.155 (BSTArray<BGSStoryManagerTreeForm *,BSTArrayHeapAllocator>)
struct __declspec(align(8)) StoryManagerFormArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase are not declared in
// BSTArray.h yet; call them by placeholder as free functions taking the object pointer.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* base);                // src: PDB 1.10.155

// `vftable' of BGSStoryManagerTreeVisitor  // src: PDB 1.10.155
extern const unsigned char DAT_142d03810[];

// BGSStoryManagerTreeVisitor  // src: PDB 1.10.155
struct BGSStoryManagerTreeVisitor
{
    const void* __vftable;                // 0x00
    void* pTimer;                         // 0x08
    int iCurrentCursorDepth;              // 0x10
    void* pLastQuestParent;               // 0x18
    StoryManagerFormArray CursorAncestry; // 0x20
    unsigned int iQueryID;                // 0x38
};

// BGSStoryManagerTreeVisitor::BGSStoryManagerTreeVisitor  // src: PDB 1.10.155
BGSStoryManagerTreeVisitor* BGSStoryManagerTreeVisitor_ctor(BGSStoryManagerTreeVisitor* thisPtr)
{
    StoryManagerFormArray* cursor = &thisPtr->CursorAncestry;
    thisPtr->pTimer = nullptr;
    thisPtr->iCurrentCursorDepth = -1;
    thisPtr->pLastQuestParent = nullptr;
    thisPtr->__vftable = DAT_142d03810;
    BSTArrayHeapAllocator_ctor(&cursor->allocator);
    BSTArrayBase_ctor(&cursor->base);
    thisPtr->iQueryID = 0;
    return thisPtr;
}
}   // namespace f4m_1407effe0

// @f4 0x1407f0030
// BSTArray<BGSStoryManagerTreeForm *,BSTArrayHeapAllocator>::~BSTArray<BGSStoryManagerTreeForm *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1407f0040 {
struct BGSStoryManagerTreeForm;  // BGSStoryManagerTreeForm
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSStoryManagerTreeForm*, BSTArrayHeapAllocator>
struct BGSStoryManagerTreeFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSStoryManagerTreeFormPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1407f0040

// @f4 0x1407f0100
// BSTScatterTableBase<BSTScatterTableTraits<BGSStoryManagerQuestNode *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode *>,BSTScatterTableHeapAlloca   bstscattertable.h:1024
namespace f4m_1407f0110 {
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
void BSTScatterTableBase_dtor_2(Collection* object)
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
}   // namespace f4m_1407f0110

// @f4 0x1407f01c0
// BSTScatterTableBase<BSTScatterTableTraits<TESQuest *,TESQuest *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,TESQuest    bstscattertable.h:1024
namespace f4m_1407f01d0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_3(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_3(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1407f01d0

// @f4 0x1407f0280
// BSTScatterTableBase<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>,B   bstscattertable.h:1024
namespace f4m_1407f0290 {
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
}   // namespace f4m_1407f0290

// @f4 0x1407f0460
// BGSStoryManagerQuestFinder::~BGSStoryManagerQuestFinder
namespace f4m_1407f0470 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Array_1407f0470 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Array_1407f0470() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct Member68_FUN_1407f0110
{
    ~Member68_FUN_1407f0110() throw();
    char pad[0x30];
};

struct Member98_FUN_1407f01d0
{
    ~Member98_FUN_1407f01d0() throw();
    char pad[0x30];
};

// src: RTTI (vtable ??_7BGSStoryManagerTreeVisitor@@6B@)
class BGSStoryManagerTreeVisitor
{
public:
    virtual ~BGSStoryManagerTreeVisitor() throw() {}

    char pad08[0x20 - 0x8];
    Array_1407f0470 array;          // 0x20
    char pad38[0x68 - 0x38];
};

class StoryTreeVisitor_1407f0470 : public BGSStoryManagerTreeVisitor
{
public:
    void BGSStoryManagerQuestFinder_dtor();

    Member68_FUN_1407f0110 m68;     // 0x68
    Member98_FUN_1407f01d0 m98;     // 0x98
};


void StoryTreeVisitor_1407f0470::BGSStoryManagerQuestFinder_dtor()
{
    this->StoryTreeVisitor_1407f0470::~StoryTreeVisitor_1407f0470();
}
}   // namespace f4m_1407f0470

// @f4 0x1407f04c0
// BGSStoryManagerTreeVisitor::~BGSStoryManagerTreeVisitor   bgsstorymanagertreevisitor.h:42
namespace f4m_1407f04d0 {
extern void* DAT_142d03810;
void BSTArrayBase_dtor(void* functor);
void BSTArrayHeapAllocator_dtor(void* array);

struct VisitorArray_1407f04d0 {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

struct StoryVisitor_1407f04d0 {
    void* vtable;
    uint8_t unk08[0x18];
    VisitorArray_1407f04d0 array;
};

void BGSStoryManagerTreeVisitor_dtor(StoryVisitor_1407f04d0* visitor)
{
    visitor->vtable = &DAT_142d03810;
    VisitorArray_1407f04d0* array = &visitor->array;

    if (array->allocator.data != 0)
    {
        array->allocator.Deallocate();
        array->size = 0;
    }

    BSTArrayBase_dtor(&array->size);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_1407f04d0

// @f4 0x1407f0560
// BSTScatterTableEntry<BGSStoryManagerQuestNode *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1407f0570 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object1407f0570 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object1407f0570* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object1407f0570* Object1407f0570::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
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
}   // namespace f4m_1407f0570

// @f4 0x1407f05b0
// BSTScatterTableEntry<TESQuest *,TESQuest *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_1407f05c0 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1407f05c0

// @f4 0x1407f0600
// BSTScatterTableEntry<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1407f0610 {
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

void* BSTScatterTableEntry_scalar_deleting_destructor_3(OwnedObject* object, uint32_t flags)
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
}   // namespace f4m_1407f0610

// @f4 0x1407f0650
// BGSStoryManager::`scalar deleting destructor'
namespace f4m_1407f0660 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSStoryManager_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSStoryManager_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSStoryManager_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407f0660

// @f4 0x1407f06b0
// BGSStoryManagerQuestFinder::`scalar deleting destructor'
namespace f4m_1407f06c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x8];
    int m30; // +0x30
    uint8_t pad34[0x34];
    unsigned char m68; // +0x68
    uint8_t pad69[0x2f];
    unsigned char m98; // +0x98
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d03810[];
extern unsigned char DAT_1438cc980[];
void* BSTScatterTableBase_dtor_2(void*);
void* BSTScatterTableBase_dtor_3(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* BGSStoryManagerQuestFinder_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_3(&apArg1->m98, apArg2);
    BSTScatterTableBase_dtor_2(&apArg1->m68);
    apArg1->m0 = DAT_142d03810;
    if ((&apArg1->m20)[0] != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m20);
        apArg1->m30 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m30);
    BSTArrayHeapAllocator_dtor(&apArg1->m20);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1407f06c0

// @f4 0x1407f0760
// BGSStoryManagerTreeVisitor::`scalar deleting destructor'
namespace f4m_1407f0770 {
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

struct ItemArray_1407f0770 : BSTArrayHeapAllocator {
    BSTArrayBase items;              

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Visitor_1407f0770 {
    void* vtable;                    
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    ItemArray_1407f0770 items;       
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_142d03810;

void MemoryManager_UpdateInitState(uint64_t*, int*);

Visitor_1407f0770* BGSStoryManagerTreeVisitor_scalar_deleting_destructor(Visitor_1407f0770* visitor, int flags)
{
    visitor->vtable = reinterpret_cast<void**>(&DAT_142d03810);
    visitor->items.Destroy();

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(visitor, false);
    }

    return visitor;
}
}   // namespace f4m_1407f0770

// @f4 0x1407f07f0
// BSLog::`scalar deleting destructor'
namespace f4m_1407f0800 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSLog_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSLog_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSLog_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407f0800

// @f4 0x1407f0850
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1407f0860 {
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
}   // namespace f4m_1407f0860

// @f4 0x1407f08a0
// BSTArray<BGSStoryManagerTreeForm *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1407f08b0 {
struct BGSStoryManagerTreeForm;  // BGSStoryManagerTreeForm

// BSTArray<BGSStoryManagerTreeForm*, BSTArrayHeapAllocator>
struct BGSStoryManagerTreeFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSStoryManagerTreeFormPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407f08b0

// @f4 0x1407f0920
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSStoryManagerQuestNode *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1407f0930 {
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
}   // namespace f4m_1407f0930

// @f4 0x1407f0960
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,TESQuest *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_1407f0970 {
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
}   // namespace f4m_1407f0970

// @f4 0x1407f09a0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1407f09b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1407f09b0

// @f4 0x1407f0a30
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>   bstscattertable.h:301
namespace f4m_1407f0a40 {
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
}   // namespace f4m_1407f0a40

// @f4 0x1407f0a90
// BSTScatterTableBase<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>,B   bstscattertable.h:1133
namespace f4m_1407f0aa0 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1407f0aa0

// @f4 0x1407f0b30
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>   bstscattertable.h:236
namespace f4m_1407f0b40 {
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

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407f0b40

// @f4 0x1407f0b90
// BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>::Hash   bstscattertable.h:1634
namespace f4m_1407f0ba0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1407f0ba0

// @f4 0x1407f0c20
// BSTScatterTableKernel<BSTScatterTableTraits<BGSStoryManagerQuestNode *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode *>,BSTScatterTableHeapAllo   bstscattertable.h:148
namespace f4m_1407f0c30 {
// Empty stub: performs no work and returns to the caller.
void __stdcall BSTScatterTableKernel_NoOpFunctor_2() {}
}   // namespace f4m_1407f0c30

// @f4 0x1407f0c30
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,TESQuest *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,TESQues   bstscattertable.h:148
namespace f4m_1407f0c40 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_1407f0c40

// @f4 0x1407f0c40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>   bstscattertable.h:148
namespace f4m_1407f0c50 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1407f0c50

// @f4 0x1407f0c50
// BGSStoryEvent::QEventID   bgsstoryevent.h:64
namespace f4m_1407f0c60 {
// Reads the 32-bit value the pointer refers to.
int32_t BGSStoryEvent_QEventID(const int32_t* value)
{
    return *value;
}
}   // namespace f4m_1407f0c60

// @f4 0x1407f0c60
// BSTScatterTableDefaultKVStorage<BGSStoryManagerQuestNode *,unsigned int>::QKey   bstscattertable.h:1615
namespace f4m_1407f0c70 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1407f0c70

// @f4 0x1407f0c70
// BSTScatterTableDefaultKVStorage<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *>::QKey   bstscattertable.h:1615
namespace f4m_1407f0c80 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* object)
{
    return object;
}
}   // namespace f4m_1407f0c80

// @f4 0x1407f0c80
// BSTScatterTableEntry<BGSStoryManagerQuestNode *,unsigned int,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1407f0c90 {
// Returns the object pointer it is given.
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1407f0c90

// @f4 0x1407f0c90
// BSTScatterTableEntry<TESQuest *,TESQuest *,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_1407f0ca0 {
// Hands back the object pointer it was given.
// src: reasoned name from the returned pointer
void* BSTScatterTableEntry_QKey_2(void* object)
{
    return object;
}
}   // namespace f4m_1407f0ca0

// @f4 0x1407f0ca0
// BSTScatterTableEntry<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1407f0cb0 {
// Returns the object it was handed unchanged.
void* BSTScatterTableEntry_QKey_3(void* object)
{
    return object;
}
}   // namespace f4m_1407f0cb0

// @f4 0x1407f0cb0
// BSTSetKeyValuePolicy<TESQuest *,TESQuest *>::QKey   bstset.h:32
namespace f4m_1407f0cc0 {
// Returns the object pointer it is given.
void* BSTSetKeyValuePolicy_QKey(void* object)
{
    return object;
}
}   // namespace f4m_1407f0cc0

// @f4 0x1407f0cc0
// BGSStoryManagerNodeBase::QParent   bgsstorymanagernodebase.h:65
namespace f4m_1407f0cd0 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t BGSStoryManagerNodeBase_QParent(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_1407f0cd0

// @f4 0x1407f0cd0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSStoryManagerQuestNode *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSStoryManagerQuestNode *>,BSTScatterTableHeapAllo   bstscattertable.h:163
namespace f4m_1407f0ce0 {
// src: reasoned name

extern unsigned char DAT_14374ac30[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_14374ac30;
}
}   // namespace f4m_1407f0ce0

// @f4 0x1407f0ce0
// BSTScatterTableKernel<BSTScatterTableTraits<TESQuest *,TESQuest *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESQuest *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest *,TESQues   bstscattertable.h:163
namespace f4m_1407f0cf0 {
// src: reasoned name

extern unsigned char DAT_14374ac28[];

void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return DAT_14374ac28;
}
}   // namespace f4m_1407f0cf0

// @f4 0x1407f0cf0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>   bstscattertable.h:163
namespace f4m_1407f0d00 {
// src: reasoned name

extern unsigned char DAT_14374ac2c[];

void* BSTScatterTableKernel_QTerminatorAddr_3()
{
    return DAT_14374ac2c;
}
}   // namespace f4m_1407f0d00

// @f4 0x1407f0d00
// BSTScatterTableDefaultKVStorage<BGSStoryManagerQuestNode *,unsigned int>::QValue   bstscattertable.h:1616
namespace f4m_1407f0d10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f0d10

// @f4 0x1407f0d10
// BSTScatterTableDefaultKVStorage<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *>::QValue   bstscattertable.h:1616
namespace f4m_1407f0d20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f0d20

// @f4 0x1407f0d20
// BSTScatterTableEntry<BGSStoryManagerQuestNode *,unsigned int,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1407f0d30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f0d30

// @f4 0x1407f0d30
// BSTScatterTableEntry<TESQuest *,TESQuest *,BSTSetKeyValuePolicy>::QValue   bstscattertable.h:78
namespace f4m_1407f0d40 {
// Returns the object it is given unchanged.
void* BSTScatterTableEntry_QValue_2(void* self)
{
    return self;
}
}   // namespace f4m_1407f0d40

// @f4 0x1407f0d40
// BSTScatterTableEntry<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1407f0d50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f0d50

// @f4 0x1407f0d50
// BSTSetKeyValuePolicy<TESQuest *,TESQuest *>::QValue   bstset.h:33
namespace f4m_1407f0d60 {
// Returns the object it is given unchanged.
void* BSTSetKeyValuePolicy_QValue(void* self)
{
    return self;
}
}   // namespace f4m_1407f0d60

// @f4 0x1407f0d60
// BSTScatterTableBase<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>,B   bstscattertable.h:916
namespace f4m_1407f0d70 {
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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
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

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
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
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1407f0d70

// @f4 0x1407f0e70
// BSTHashMapBase<BSTHashMapTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTDefaultScatterTable<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *> > >::Remove   bsthashmap.h:238
namespace f4m_1407f0e80 {
struct UnkTable_1407f0e80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1407f0e80
{
    uint64_t unk00;
    UnkTable_1407f0e80 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1407f0e80* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_1407f0e80* owner, uint64_t* key)
{
    UnkTable_1407f0e80* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1407f0e80

// @f4 0x1407f0ec0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>   bstscattertable.h:691
namespace f4m_1407f0ed0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1407f0ed0

// @f4 0x1407f0ee0
// BSTScatterTableBase<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>,B   bstscattertable.h:1159
namespace f4m_1407f0ef0 {
struct HashMap_1407f0ef0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_1407f0ef0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_1407f0ef0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1407f0ef0

// @f4 0x1407f0f40
// BSTScatterTableKernel<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>   bstscattertable.h:370
namespace f4m_1407f0f50 {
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
}   // namespace f4m_1407f0f50

// @f4 0x1407f1090
// BSTScatterTableBase<BSTScatterTableTraits<BGSRegisteredStoryEvent const *,BGSStoryManagerEventNode *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSRegisteredStoryEvent const *>,B   bstscattertable.h:1077
namespace f4m_1407f10a0 {
struct HashMap_1407f10a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1407f10a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1407f10a0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1407f10a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1407f10a0

// @f4 0x142a6af80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a6af90 {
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
}   // namespace f4m_142a6af90

// @f4 0x142a6afb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a6afc0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a6afc0

// @f4 0x142a6afc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a6afd0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a6afd0

// @f4 0x142a6afd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6afe0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a6afe0

// @f4 0x142a6afe0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a6aff0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a6aff0

// @f4 0x142a6aff0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a6b000 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a6b000

// @f4 0x142a6b010
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a6b020 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a6b020

// @f4 0x142a6b030
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6b040 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6b040

// @f4 0x142a6b0a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a6b0b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a6b0b0

// @f4 0x142a6b0c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a6b0d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a6b0d0

// @f4 0x142a6b0e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a6b0f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a6b0f0

// @f4 0x142a6b100
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a6b110 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a6b110

// @f4 0x142a6b180
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a6b190 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a57f74;
extern float DAT_145a57f78;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a57f74 = fBS2HkScaleSC_f;
    DAT_145a57f78 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a6b190

// @f4 0x142a6b1b0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a6b1c0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a57f64;
extern float DAT_145a57f68;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a57f64 = fHk2BSScaleSC;
    DAT_145a57f68 = fHk2BSScaleSC;
}
}   // namespace f4m_142a6b1c0

// @f4 0x142bc1f30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc1f40 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc1f40

// @f4 0x142bc1f90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc1fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc1fa0

// @f4 0x142bc1fa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc1fb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc1fb0

// @f4 0x142bc1fb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc1fc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc1fc0
