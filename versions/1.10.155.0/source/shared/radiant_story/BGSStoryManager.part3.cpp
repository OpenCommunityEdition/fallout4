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
