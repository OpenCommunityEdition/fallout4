#include "f4_common.h"
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <algorithm>

// @f4 0x1409e6e10
// BuildABot::SetEnable   buildabot.cpp:671
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409e6e20 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class A, class B> struct BSTTuple {
  BSTTuple(const A &a, const B &b) : first(a), second(b) {}
  BSTTuple(const BSTTuple &arOther) : first(arOther.first), second(arOther.second) {}
  bool operator==(const BSTTuple &arOther) const { return first == arOther.first && second == arOther.second; }
  A first;
  B second;
};

template <class T> class HeapArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
  class iterator {
  public:
    iterator(T *apItem) : pItem(apItem) {}
    ~iterator() {}
    T &operator*() const { return *pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
    bool operator!=(const iterator &arOther) const { return pItem != arOther.pItem; }
    T *pItem;
  };
  typedef const T *const_iterator;

  T *GetData() { return static_cast<T *>(this->data); }
  const T *GetData() const { return static_cast<const T *>(this->data); }
  iterator begin() { return iterator(!this->size ? 0 : GetData()); }
  iterator end() { return iterator(!this->size ? 0 : GetData() + this->size); }
  const_iterator begin() const { return !this->size ? 0 : GetData(); }
  const_iterator end() const { return !this->size ? 0 : GetData() + this->size; }
  bool empty() const { return this->size == 0; }
  uint32_t AddSlot() {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return this->AddUninitialized(functor, this->QAllocSize(), sizeof(T));
  }
  __forceinline void Add(const T &arItem) {
    uint32_t uiIndex = AddSlot();
    if (uiIndex != 0xffffffff)
      new (GetData() + uiIndex) T(arItem);
  }
  __forceinline void push_back(const T &arItem) {
    uint32_t uiIndex = AddSlot();
    new (GetData() + uiIndex) T(arItem);
  }
  template <class Functor> __forceinline void ForEach(Functor &arFunctor) {
    iterator it = begin();
    iterator kEnd = end();
    iterator *pIt = &it;
    for (; it != kEnd; ++*pIt)
      arFunctor(*it);
  }
  unsigned int Find(const T &arItem) const {
    unsigned int uiIndex = 0xffffffff;
    uint32_t uiCount = this->size;
    for (uint32_t i = 0; i < uiCount && uiIndex == 0xffffffff; ++i) {
      if (GetData()[i] == arItem)
        uiIndex = i;
    }
    return uiIndex;
  }
  void clear() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSListForm : public TESForm {
public:
  unsigned int QSizeOfArray() const;
  TESForm *GetItemAtIndex(unsigned int auiIndex);
  const TESForm *GetItemAtIndex(unsigned int auiIndex) const;
  HeapArray<TESForm *> ArrayOfForms;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

struct NoOpPreviousValueFunctor {
  void operator()(unsigned int &) {}
};
template <class K, class V> struct ScatterTable {
  struct Entry {
    K key;
    V value;
    Entry *pNext;
  };
  unsigned int uiPad;
  unsigned int uiSize;
  unsigned int uiFree;
  unsigned int uiLastFree;
  Entry *pEOL;
  void *pAllocatorPad;
  Entry *pTable;
  unsigned int size() const { return uiSize - uiFree; }
  bool empty() const { return size() == 0; }
};
extern void BSTScatterTableBase_Rehash(ScatterTable<unsigned int, unsigned int> *self);
extern bool BSTScatterTableKernel_SetAt(ScatterTable<unsigned int, unsigned char> *self, void *apTable, unsigned int auiHashValue,
                          const unsigned int &aKey, const unsigned char &aValue, NoOpPreviousValueFunctor &arPrev);
extern void BSTScatterTableBase_Rehash_2(ScatterTable<unsigned int, unsigned char> *self);

inline unsigned int HashOf(unsigned int aKey) {
  unsigned int uiCRC;
  BSCRC32::GenerateCRC(uiCRC, aKey, 0);
  return uiCRC;
}
typedef ScatterTable<unsigned int, unsigned int> UIntTable;
extern UIntTable::Entry *BSTScatterTableKernel_GetNewEntry(UIntTable *self, UIntTable::Entry *apTable);

// @f4-second-body 0x1400345a0
bool BSTScatterTableKernel_SetAt_2(UIntTable *self, UIntTable::Entry *apTable, unsigned int auiHashValue, const unsigned int &aKey,
                   const unsigned int &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler) {
  typedef UIntTable::Entry Entry;
  bool bResult = false;
  if (apTable) {
    Entry *home = apTable + (static_cast<size_t>(auiHashValue) & (self->uiSize - 1));
    if (!home->pNext) {
      Entry *next = self->pEOL;
      home->key = aKey;
      home->value = aValue;
      home->pNext = next;
      --self->uiFree;
      bResult = true;
    } else {
      Entry *p = home;
      do {
        if (p->key == aKey) {
          arPreviousValueHandler(p->value);
          p->value = aValue;
          bResult = true;
          // A key hit exits the search and skips the free-entry lookup.
          goto done;
        }
        p = p->pNext;
      } while (p != self->pEOL);
      Entry *slot = BSTScatterTableKernel_GetNewEntry(self, apTable);
      if (slot) {
        unsigned int hash = HashOf(home->key);
        Entry *prev = apTable + (static_cast<size_t>(hash) & (self->uiSize - 1));
        if (home == prev) {
          Entry *next = home->pNext;
          slot->key = aKey;
          slot->value = aValue;
          slot->pNext = next;
          home->pNext = slot;
        } else {
          while (prev->pNext != home)
            prev = prev->pNext;
          memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
          prev->pNext = slot;
          Entry *next = self->pEOL;
          home->key = aKey;
          home->value = aValue;
          home->pNext = next;
        }
        bResult = true;
      } else {
        bResult = false;
      }
    }
  }
done:
  return bResult;
}

__forceinline void SetAt(ScatterTable<unsigned int, unsigned int> &arTable, const unsigned int &aKey,
                         const unsigned int &aValue) {
  unsigned int uiHash = HashOf(aKey);
  NoOpPreviousValueFunctor kPrev;
  while (!BSTScatterTableKernel_SetAt_2(&arTable, arTable.pTable, uiHash, aKey, aValue, kPrev))
    BSTScatterTableBase_Rehash(&arTable);
}
__forceinline void SetAt(ScatterTable<unsigned int, unsigned char> &arTable, const unsigned int &aKey,
                         const unsigned char &aValue) {
  unsigned int uiHash = HashOf(aKey);
  NoOpPreviousValueFunctor kPrev;
  while (!BSTScatterTableKernel_SetAt(&arTable, arTable.pTable, uiHash, aKey, aValue, kPrev))
    BSTScatterTableBase_Rehash_2(&arTable);
}

struct GeometrySet {
  struct Entry {
    void *pKey;
    Entry *pNext;
  };
  unsigned int uiPad;
  unsigned int uiSize;
  unsigned int uiFree;
  unsigned int uiLastFree;
  Entry *pEOL;
  void *pAllocatorPad;
  Entry *pTable;
  void Clear();
};
extern void BSTScatterTableKernel_NoOpFunctor(GeometrySet::Entry *apKey, GeometrySet::Entry *apValue);
inline void GeometrySet::Clear() {
  if (pTable) {
    Entry *pEntry = pTable;
    for (unsigned int ui = uiSize; ui; ++pEntry) {
      --ui;
      if (pEntry->pNext) {
        BSTScatterTableKernel_NoOpFunctor(pEntry, pEntry);
        pEntry->pNext = 0;
      }
    }
  } else {
    uiSize = 0;
  }
  uiFree = uiSize;
  uiLastFree = uiSize;
}

class BSInputEventReceiver;
class BSInputEventQueue {
public:
  void RestartTimeCount(BSInputEventReceiver &arReceiver);
};
class BSInputEnableLayer {
public:
  unsigned int DecRef();
  static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
  unsigned int uiLayerID;
};
template <> class BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount> {
public:
  void reset() {
    BSInputEnableLayer *pOld = pPtr;
    if (pOld) {
      pPtr = 0;
      if (!pOld->DecRef())
        delete pOld;
    }
  }
  BSInputEnableLayer *operator->() const { return pPtr; }
  BSInputEnableLayer *pPtr;
};
typedef BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount> InputLayerPtr;
namespace UserEvents {
enum SENDER_ID { kSenderNone, kSenderGameplay, kSenderMenu, kSenderScript };
}
namespace BuildABot {
void SetEnable(bool abEnabled);
}
class BSInputEnableManager {
public:
  bool AllocateNewLayer(InputLayerPtr &arpNewLayer, const char *asDebugName);

private:
  friend void BuildABot::SetEnable(bool);
  void EnableUserEvent(unsigned int auiLayer, unsigned int auiUserEventFlags, bool abEnable,
                       UserEvents::SENDER_ID aeSenderID);
};

namespace UIUtils {
void PlayMenuSound(const char *apSoundNameA);
}

extern bool IAnimationGraphManagerHolder_HasAnimationGraphManager(const IAnimationGraphManagerHolder *self);
extern void ImageSpaceEffectVatsTarget_ClearOverrideColor();

namespace BuildABot {
struct ModTreeNode {
  ~ModTreeNode();
  static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
};
struct PreviewObject {
  virtual ~PreviewObject();
};
namespace VATSHighlightUtils {
void ClearHighlightedMod();
}
void InitializeAnimation(Actor &arRobot);
void FillModSwapData(BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> &arReplacementA,
                     const BGSListForm &arOriginalModList, const BGSListForm &arReplacementModList);
} // namespace BuildABot

struct ModPairVisitor {
  TESForm **ppRemoval;
};
extern void BGSListForm_ForEachInList(TESForm *apList, ModPairVisitor &arVisitor);
extern void BGSListForm_ForEachInList_2(TESForm *apList, ModPairVisitor &arVisitor);
struct RaceVisitor {};
extern BSContainer::ForEachResult lambda_c21c5f34_op_call(RaceVisitor *self, TESForm *apForm);

extern bool BuildABot_bEnabled;
extern ObjectRefHandle BuildABot_hBuildRobot;
extern BuildABot::ModTreeNode *BuildABot_pModRootNode;
extern void *BuildABot_pCurrentModNode;
extern void *BuildABot_pPreviousMod;
extern bool BuildABot_PreviousModSet;
extern BuildABot::PreviewObject *BuildABot_pOriginalObjectInstanceExtra;
extern bool BuildABot_QueueRevertMod;
extern unsigned int BuildABot_OriginalCarryWeight;
extern unsigned int BuildABot_OriginalHealth;
extern void *BuildABot_pQueuedPreviewMod;
extern bool BuildABot_QueuedPreviewMod;
extern bool BuildABot_InitializedAnimation;
extern GeometrySet DAT_143759ac8;
extern GeometrySet DAT_143759a98;
extern HeapArray<void *> BuildABot_ModAndIdxRemovedFromCurrentNodeA;
extern InputLayerPtr BuildABot_spInputLayer;
extern BSInputEventQueue *DAT_145a5fa60;
extern BSInputEventReceiver BuildABot_inputHandler;
extern BSInputEnableManager *DAT_1458d0780;
extern ScatterTable<unsigned int, unsigned int> DAT_143759a38;
extern BGSListForm *DAT_1459de040;
extern BGSListForm *DAT_1459de078;
extern HeapArray<BSTTuple<unsigned int, unsigned int> > BuildABot_CodsworthReplacementA;
extern BGSListForm *DAT_1459ddf28;
extern BGSListForm *DAT_1459ddf60;
extern HeapArray<BSTTuple<unsigned int, unsigned int> > BuildABot_CurieReplacementA;
extern BGSListForm *DAT_1459ddfd0;
extern BGSListForm *DAT_1459de008;
extern HeapArray<BSTTuple<unsigned int, unsigned int> > BuildABot_ModExclusionA;
extern BGSListForm *DAT_1459de0b0;
extern BGSListForm *DAT_1459de0e8;
extern HeapArray<BSTTuple<unsigned int, unsigned int> > BuildABot_DirectionalExclusionA;
extern ScatterTable<unsigned int, unsigned char> DAT_143759a68;
extern const BGSListForm *DAT_1459de2a8;
extern ScatterTable<unsigned int, unsigned int> DAT_143759af8;
extern const BGSListForm *DAT_1459de270;

inline Actor *AsActor(TESForm *apForm) {
  return apForm->cFormType == 0x41 ? static_cast<Actor *>(apForm) : 0;
}
inline bool IsModOrList(const TESForm *apForm) {
  if (!apForm) return false;
  if (apForm->cFormType == 0x90) return true;
  if (apForm->cFormType == 0x5e) return true;
  return false;
}

// src: PC_PDB_2019 0x1409e6e20
void BuildABot::SetEnable(bool abEnabled) {
  BuildABot_bEnabled = abEnabled;
  NiPointer<TESObjectREFR> sprobot;
  BSPointerHandleManagerInterface_GetSmartPointer(ObjectRefHandle(BuildABot_hBuildRobot), sprobot);
  if (sprobot && AsActor(sprobot) &&
      IAnimationGraphManagerHolder_HasAnimationGraphManager(static_cast<IAnimationGraphManagerHolder *>(sprobot.m_pObject)))
    InitializeAnimation(*AsActor(sprobot));

  if (!BuildABot_bEnabled) {
    VATSHighlightUtils::ClearHighlightedMod();
    delete BuildABot_pModRootNode;
    BuildABot_pModRootNode = 0;
    BuildABot_pCurrentModNode = 0;
    BuildABot_pPreviousMod = 0;
    BuildABot_PreviousModSet = false;
    delete BuildABot_pOriginalObjectInstanceExtra;
    BuildABot_pOriginalObjectInstanceExtra = 0;
    BuildABot_QueueRevertMod = false;
    BuildABot_OriginalCarryWeight = 0;
    BuildABot_OriginalHealth = 0;
    BuildABot_pQueuedPreviewMod = 0;
    BuildABot_QueuedPreviewMod = false;
    BuildABot_InitializedAnimation = false;
    DAT_143759ac8.Clear();
    DAT_143759a98.Clear();
    BuildABot_ModAndIdxRemovedFromCurrentNodeA.clear();
    ImageSpaceEffectVatsTarget_ClearOverrideColor();
    UIUtils::PlayMenuSound("DLC01UIWorkshopRobotBuilderExit");
    BuildABot_spInputLayer.reset();
  } else {
    UIUtils::PlayMenuSound("DLC01UIWorkshopRobotBuilderEnter");
    DAT_145a5fa60->RestartTimeCount(BuildABot_inputHandler);
    DAT_1458d0780->AllocateNewLayer(BuildABot_spInputLayer, "Build-A-Bot Input Layer");
    DAT_1458d0780->EnableUserEvent(BuildABot_spInputLayer->uiLayerID, 0xffffffff, false, UserEvents::kSenderMenu);
    DAT_1458d0780->EnableUserEvent(BuildABot_spInputLayer->uiLayerID, 8, true, UserEvents::kSenderMenu);
    DAT_1458d0780->EnableUserEvent(BuildABot_spInputLayer->uiLayerID, 0x10, true, UserEvents::kSenderMenu);
    DAT_1458d0780->EnableUserEvent(BuildABot_spInputLayer->uiLayerID, 0x100, false, UserEvents::kSenderMenu);
  }

  if (DAT_143759a38.empty()) {
    BGSListForm *pRaceList = DAT_1459de040;
    if (pRaceList) {
      BGSListForm *pModLists = DAT_1459de078;
      if (pModLists) {
        unsigned int uiCount = pRaceList->QSizeOfArray();
        for (unsigned int uiRace = 0; uiRace < uiCount; ++uiRace) {
          TESForm *pRace = pRaceList->GetItemAtIndex(uiRace);
          if (pRace) {
            TESForm *pMods = pModLists->GetItemAtIndex(uiRace);
            if (pMods && pMods->cFormType == 0x5e) {
              unsigned int raceFormID = pRace->iFormID;
              static_cast<BGSListForm *>(pMods)->ArrayOfForms.ForEach([&](TESForm *apMod) {
                if (apMod && apMod->cFormType == 0x90) {
                  unsigned int modFormID = apMod->iFormID;
                  SetAt(DAT_143759a38, modFormID, raceFormID);
                }
              });
            }
          }
        }
      }
    }
  }

  if (BuildABot_CodsworthReplacementA.empty()) {
    const BGSListForm *pOriginal = DAT_1459ddf28;
    if (pOriginal) {
      const BGSListForm *pReplacement = DAT_1459ddf60;
      if (pReplacement)
        FillModSwapData(BuildABot_CodsworthReplacementA, *pOriginal, *pReplacement);
    }
  }
  if (BuildABot_CurieReplacementA.empty()) {
    const BGSListForm *pOriginal = DAT_1459ddfd0;
    if (pOriginal) {
      const BGSListForm *pReplacement = DAT_1459de008;
      if (pReplacement)
        FillModSwapData(BuildABot_CurieReplacementA, *pOriginal, *pReplacement);
    }
  }

  if (BuildABot_ModExclusionA.empty()) {
    BGSListForm *pRemovalList = DAT_1459de0b0;
    if (pRemovalList) {
      BGSListForm *pExclusionList = DAT_1459de0e8;
      if (pExclusionList) {
        unsigned int uiCount = pRemovalList->QSizeOfArray();
        for (unsigned int uiItem = 0; uiItem < uiCount; ++uiItem) {
          TESForm *premovalListItem = pRemovalList->GetItemAtIndex(uiItem);
          TESForm *pexclusionListItem = pExclusionList->GetItemAtIndex(uiItem);
          if (IsModOrList(pexclusionListItem) && IsModOrList(premovalListItem)) {
            if (premovalListItem->cFormType == 0x5e) {
              static_cast<BGSListForm *>(premovalListItem)->ArrayOfForms.ForEach([&](TESForm *apRemoval) {
                if (apRemoval && apRemoval->cFormType == 0x90) {
                  if (pexclusionListItem->cFormType == 0x90) {
                    BuildABot_ModExclusionA.push_back(BSTTuple<unsigned int, unsigned int>(
                        apRemoval->iFormID, pexclusionListItem->iFormID));
                  } else {
                    ModPairVisitor kVisitor = {&apRemoval};
                    BGSListForm_ForEachInList(pexclusionListItem, kVisitor);
                  }
                }
              });
            } else if (pexclusionListItem->cFormType == 0x90) {
              BuildABot_ModExclusionA.push_back(BSTTuple<unsigned int, unsigned int>(
                  premovalListItem->iFormID, pexclusionListItem->iFormID));
            } else {
              ModPairVisitor kVisitor = {&premovalListItem};
              BGSListForm_ForEachInList_2(pexclusionListItem, kVisitor);
            }
          }
        }
      }
    }
  }

  if (BuildABot_DirectionalExclusionA.empty()) {
    BuildABot_ModExclusionA.ForEach([&](BSTTuple<unsigned int, unsigned int> aPair) {
      if (BuildABot_ModExclusionA.Find(BSTTuple<unsigned int, unsigned int>(aPair.second, aPair.first)) == -1)
        BuildABot_DirectionalExclusionA.Add(aPair);
    });
  }

  if (DAT_143759a68.empty()) {
    const BGSListForm *pList = DAT_1459de2a8;
    if (pList) {
      for (unsigned int ui = 0; ui < pList->QSizeOfArray(); ++ui) {
        const TESForm *pItem = pList->GetItemAtIndex(ui);
        if (IsModOrList(pItem)) {
          auto kInsert = [&](const TESForm *apMod) {
            unsigned int modFormID = apMod->iFormID;
            SetAt(DAT_143759a68, modFormID, static_cast<unsigned char>(ui));
          };
          if (pItem->cFormType == 0x90) {
            kInsert(pItem);
          } else {
            const HeapArray<TESForm *> &rForms = static_cast<const BGSListForm *>(pItem)->ArrayOfForms;
            for (HeapArray<TESForm *>::const_iterator it = rForms.begin(), kEnd = rForms.end(); it != kEnd; ++it) {
              const TESForm *pMod = *it;
              if (pMod && pMod->cFormType == 0x90)
                kInsert(pMod);
            }
          }
        }
      }
    }
  }

  if (DAT_143759af8.empty()) {
    const BGSListForm *pList = DAT_1459de270;
    if (pList) {
      RaceVisitor kVisitor;
      for (HeapArray<TESForm *>::const_iterator it = pList->ArrayOfForms.begin(), kEnd = pList->ArrayOfForms.end();
           it != kEnd; ++it) {
        if (lambda_c21c5f34_op_call(&kVisitor, *it) == BSContainer::kStop)
          break;
      }
    }
  }
}
}   // namespace f4m_1409e6e20
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
