#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1401ab450
// BGSInventoryList::AddItem   bgsinventorylist.cpp:221
namespace f4m_1401ab460 {
class TESBoundObject;

// The process heap.
class MemoryManager {
public:
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment,
                 bool abAlignmentRequired) throw();
};
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer,
                          unsigned int *apuiInitFence) throw();
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline void *AllocateFromHeap(unsigned __int64 aSize) throw() {
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  }
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980)
      ->Allocate(aSize, 0, false);
}

// A reference count for objects held by BSTSmartPointer.
struct BSIntrusiveRefCounted {
  volatile long uiRefCount;
};

template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : pPointer(0) {}

  BSTSmartPointer &operator=(T *apPointer) throw() {
    T *pOld = pPointer;
    if (apPointer != pOld) {
      if (apPointer) {
        _InterlockedIncrement(&apPointer->uiRefCount);
      }
      pPointer = apPointer;
      if (pOld) {
        if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
          pOld->Destroy();
        }
      }
    }
    return *this;
  }

  T *get() const { return pPointer; }
  operator T *() const { return pPointer; }
  T *operator->() const { return pPointer; }

  T *pPointer;
};

struct InventoryExtraData;
class ExtraDataList {
public:
  bool CompareListForUI(const ExtraDataList &arCompare) const throw();
  char GetQuickkeyIndex() const throw();
  void SetFavorite(char acQuickkeyIndex) throw();
};

// A handle to a reference.
struct ObjectRefHandle {
  ObjectRefHandle() : uiHandle(0) {}
  ObjectRefHandle(const ObjectRefHandle &aRhs) : uiHandle(aRhs.uiHandle) {}

  bool operator==(const ObjectRefHandle &aRhs) const {
    return uiHandle == aRhs.uiHandle;
  }

  unsigned int uiHandle;
};

class BGSInventoryItem {
public:
  // A count of identical objects that share one extra data list.
  class Stack : public BSIntrusiveRefCounted {
  public:
    Stack(InventoryExtraData *, unsigned, unsigned short) throw();
    Stack(const Stack &arOther) throw();
    virtual ~Stack();

    void *operator new(size_t aSize) throw() { return AllocateFromHeap(aSize); }
    void operator delete(void *) throw();
    void Destroy() throw() { delete this; }

    BSTSmartPointer<Stack> spNextStack;
    BSTSmartPointer<ExtraDataList> spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
  };

  class StackDataWriteFunctor {
  public:
    StackDataWriteFunctor()
        : bShouldSplitStacks(false), bTransferEquippedToSplitStack(false) {}
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack) = 0;
    void WriteData(TESBoundObject &arBaseObj, Stack &arStack) throw();

    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
  };

  class ModCountFunctor : public StackDataWriteFunctor {
  public:
    ModCountFunctor(int aiCountDelta) : iCountDelta(aiCountDelta) {}
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack);

    int iCountDelta;
  };

  unsigned int SumStackCounts() const throw();

  TESBoundObject *pObject;
  BSTSmartPointer<Stack> spStackData;
};

extern bool BGSInventoryItem_Stack_op_equals(const BGSInventoryItem::Stack *self,
                          const BGSInventoryItem::Stack &arCompStack) throw();

namespace BGSInventoryListEvent {
struct Event {
  Event(unsigned short ausChangeType, ObjectRefHandle ahOwner,
        TESBoundObject *apObjAffected, unsigned int auiCount,
        unsigned int auiStackID)
      : usChangeType(ausChangeType), hOwner(ahOwner),
        pObjAffected(apObjAffected), uiCount(auiCount), uiStackID(auiStackID) {}

  unsigned short usChangeType;
  ObjectRefHandle hOwner;
  TESBoundObject *pObjAffected;
  unsigned int uiCount;
  unsigned int uiStackID;
};
} // namespace BGSInventoryListEvent

template <class E> class BSTEventSource {
public:
  void Notify(const E &arEvent) throw();

  char eventSourceState[0x58];
};

class BSReadWriteLock {
public:
  bool IsWritingThread() throw();
  void LockForWrite() throw();
  void UnlockWrite() throw();

  unsigned int uiWriterThread;
  volatile unsigned int uiLock;
};

class BSAutoWriteLock {
public:
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : pLock(&arLock) {
    pLock->LockForWrite();
  }
  ~BSAutoWriteLock() throw() {
    if (pLock) {
      pLock->UnlockWrite();
    }
  }

  BSReadWriteLock *pLock;
};

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CRITICAL_SECTION *) throw();
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CRITICAL_SECTION *) throw();
extern CRITICAL_SECTION BGSInventoryItem_InventoryCS;

class BSCriticalSectionLock {
public:
  explicit BSCriticalSectionLock(CRITICAL_SECTION &arSection) throw()
      : pSection(&arSection) {
    EnterCriticalSection(pSection);
  }
  ~BSCriticalSectionLock() throw() { LeaveCriticalSection(pSection); }

  CRITICAL_SECTION *pSection;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned int auiIndex) {
    return static_cast<T *>(data)[auiIndex];
  }
};

extern unsigned int BSTArray_Add(void *self, TESBoundObject *aP0,
                                  BGSInventoryItem::Stack aP1) throw();

extern ObjectRefHandle hPlayer;
extern float BGSInventoryList_fPreviousPlayerInventoryWeight;

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
  void AddItem(TESBoundObject *apObject, const BGSInventoryItem::Stack &arStack,
               unsigned int *apOldCount, unsigned int *apNewCount) throw();
  void AddItem_PostLock(TESBoundObject *apObject,
                        const BGSInventoryItem::Stack &arStack,
                        unsigned int *apOldCount,
                        unsigned int *apNewCount) throw();
  void SetCachedWeightDirty() throw();
  void AddItem(TESBoundObject *, unsigned, ExtraDataList *, unsigned short);

  BSTArray<BGSInventoryItem> DataA;
  float fCachedWeight;
  ObjectRefHandle hOwner;
  BSReadWriteLock RWLock;
};

__forceinline void BGSInventoryList::SetCachedWeightDirty() throw() {
  if (hOwner == hPlayer) {
    if (fCachedWeight != -1.0f) {
      BGSInventoryList_fPreviousPlayerInventoryWeight = fCachedWeight;
    }
  }
  fCachedWeight = -1.0f;
}

__forceinline void BGSInventoryList::AddItem_PostLock(
    TESBoundObject *apObject, const BGSInventoryItem::Stack &arStack,
    unsigned int *apOldCount, unsigned int *apNewCount) throw() {
  bool bDone = false;
  char cQuickkey = -2;
  if (apOldCount) {
    *apOldCount = 0;
  }
  if (apNewCount) {
    *apNewCount = 0;
  }
  for (unsigned int i = 0; !bDone && i < DataA.size; ++i) {
    if (apObject == DataA[i].pObject) {
      BGSInventoryItem::Stack *pStack = 0;
      unsigned int uiStackID = 0;
      do {
        pStack =
            pStack ? pStack->spNextStack.get() : DataA[i].spStackData.get();
        if (BGSInventoryItem_Stack_op_equals(pStack, arStack)) {
          if (apOldCount) {
            *apOldCount = pStack->uiCount;
          }
          BGSInventoryItem::ModCountFunctor functor(arStack.uiCount);
          functor.WriteData(*apObject, *pStack);
          if (apNewCount) {
            *apNewCount = pStack->uiCount;
          }
          bDone = true;
          Notify(BGSInventoryListEvent::Event(1, hOwner, apObject,
                                              pStack->uiCount, uiStackID));
        } else if (cQuickkey == -2 &&
                   !pStack->spExtra->CompareListForUI(*arStack.spExtra)) {
          cQuickkey = pStack->spExtra->GetQuickkeyIndex();
        }
        ++uiStackID;
      } while (!bDone && pStack->spNextStack);
      if (!bDone) {
        BSCriticalSectionLock lock(BGSInventoryItem_InventoryCS);
        pStack->spNextStack = new BGSInventoryItem::Stack(arStack);
        if (pStack->spNextStack && cQuickkey != -2) {
          pStack->spNextStack->spExtra->SetFavorite(cQuickkey);
        }
        if (apNewCount) {
          *apNewCount = arStack.uiCount;
        }
        bDone = true;
        Notify(BGSInventoryListEvent::Event(0, hOwner, apObject, 0, uiStackID));
      }
    }
  }
  if (!bDone) {
    BSCriticalSectionLock lock(BGSInventoryItem_InventoryCS);
    const unsigned int uiIndex = BSTArray_Add(&DataA, apObject, arStack);
    if (apNewCount && uiIndex < DataA.size) {
      *apNewCount = DataA[uiIndex].SumStackCounts();
    }
    Notify(BGSInventoryListEvent::Event(2, hOwner, apObject, 0, 0));
  }
  SetCachedWeightDirty();
}

__forceinline void BGSInventoryList::AddItem(
    TESBoundObject *apObject, const BGSInventoryItem::Stack &arStack,
    unsigned int *apOldCount, unsigned int *apNewCount) throw() {
  if (RWLock.IsWritingThread()) {
    AddItem_PostLock(apObject, arStack, apOldCount, apNewCount);
  } else {
    BSAutoWriteLock lock(RWLock);
    AddItem_PostLock(apObject, arStack, apOldCount, apNewCount);
  }
}

// src: PC_PDB_2019 0x1401ab460
void BGSInventoryList::AddItem(TESBoundObject *apObj, unsigned auiCount,
                               ExtraDataList *apExtra,
                               unsigned short ausFlags) {
  BGSInventoryItem::Stack newItemData(
      reinterpret_cast<InventoryExtraData *>(apExtra), auiCount, ausFlags);
  AddItem(apObj, newItemData, 0, 0);
}
}   // namespace f4m_1401ab460

// @f4 0x1401abfa0
// BGSInventoryList::RemoveFromItem   bgsinventorylist.cpp:505
namespace f4m_1401abfb0 {
// src: PC_PDB_2019 0x1401abfb0
// Removes up to a count from one stack of every entry for the given object, keeps the
// player's cached inventory weight in step, and drops entries left with no stacks.

class TESBoundObject;
class TESObjectREFR;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern unsigned int hPlayer;
extern float BGSInventoryList_fPreviousPlayerInventoryWeight;
extern float DAT_142c4b1f0;

class BGSInventoryItem
{
public:
    struct Stack
    {
        uint8_t header[0x10];
        Stack* pNextStack;
        void* pExtra;
        int iCount;
    };

    unsigned int RemoveFromStack(unsigned int auiStackID, unsigned int auiNumberToRemove, bool abManualMerge,
                                 ObjectRefHandle ahOwner);

    bool IsEmpty() const { return !pStackData->pNextStack && !pStackData->iCount; }

    TESBoundObject* pObject;
    Stack* pStackData;
};

struct BGSInventoryItemArray
{
    BGSInventoryItem& operator[](unsigned int auiIndex)
    {
        BGSInventoryItem* items = data;
        return items[auiIndex];
    }

    BGSInventoryItem* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

class BGSInventoryList
{
public:
    unsigned int RemoveFromItem(TESBoundObject* apTargetObj, unsigned int auiStackID, unsigned int auiNumberToRemove,
                                bool abManualMerge);

protected:
    void RemoveItem(unsigned int auiIndex);

    void ResetWeight()
    {
        if (hOwner.uiHandle == hPlayer && fCachedWeight != DAT_142c4b1f0)
            BGSInventoryList_fPreviousPlayerInventoryWeight = fCachedWeight;
        fCachedWeight = -1.0f;
    }

    uint8_t eventSource[0x58];
    BGSInventoryItemArray DataA;
    float fCachedWeight;
    ObjectRefHandle hOwner;
};

unsigned int BGSInventoryList::RemoveFromItem(TESBoundObject* apTargetObj, unsigned int auiStackID,
                                              unsigned int auiNumberToRemove, bool abManualMerge)
{
    unsigned int uiRemoved = 0;
    for (unsigned int i = 0; i < DataA.size; ++i)
    {
        if (DataA[i].pObject == apTargetObj)
        {
            uiRemoved += DataA[i].RemoveFromStack(auiStackID, auiNumberToRemove, abManualMerge, hOwner);
            ResetWeight();
            if (DataA[i].IsEmpty())
                RemoveItem(i);
        }
    }
    return uiRemoved;
}
}   // namespace f4m_1401abfb0

// @f4 0x1401ac950
// BGSInventoryList::GetWeight   bgsinventorylist.cpp:876
namespace f4m_1401ac960 {
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lock;
};

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

extern const float DAT_142c4b1f0;

struct InventoryWeightFunctor {
    uint64_t vtable;
    float weight;
};

struct BGSInventoryList {
    uint8_t headerBytes[0x58];
    uint8_t DataA[0x18];
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

extern "C" void BSTArray_ForEach(const void* dataA, InventoryWeightFunctor* func);

// src: PC_PDB_2019 0x1401ac960
float fn_1401ac960(const BGSInventoryList* self, InventoryWeightFunctor& arFunc) {
    if (self->fCachedWeight == DAT_142c4b1f0) {
        {
            BSAutoReadLock guard(const_cast<BSReadWriteLock*>(&self->RWLock));
            BSTArray_ForEach(&self->DataA, &arFunc);
        }
        const_cast<BGSInventoryList*>(self)->fCachedWeight = arFunc.weight;
    }
    return self->fCachedWeight;
}
}   // namespace f4m_1401ac960

// @f4 0x1401ac9d0
// BGSInventoryList::SetCachedWeightDirty   bgsinventorylist.cpp:865
namespace f4m_1401ac9e0 {
extern uint32_t hPlayer;
extern float DAT_142c4b1f0;
extern float BGSInventoryList_fPreviousPlayerInventoryWeight;

uint32_t BGSInventoryList_SetCachedWeightDirty(uint64_t arg1)
{
    const uint32_t value1 = hPlayer;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x74);
    if (!(value61 != value1)) {
        const float value111 = *reinterpret_cast<const float*>(arg1 + 0x70);
        const float value161 = DAT_142c4b1f0;
        if (!(value111 == value161)) {
            BGSInventoryList_fPreviousPlayerInventoryWeight = value111;
        }
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = 0xbf800000u;
    return value1;
}
}   // namespace f4m_1401ac9e0
