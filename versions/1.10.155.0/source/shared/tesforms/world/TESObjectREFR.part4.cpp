#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"

// @f4 0x1403ff2c0
// TESObjectREFR::GetBestArmor   tesobjectrefr.cpp:20221
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403ff2d0 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};
template <class T> class InventoryIterator : public BSTArrayIteratorBase {
  T *current;

public:
  InventoryIterator(T *p) : current(p) {}
  InventoryIterator(const InventoryIterator &other) : current(other.current) {}
  T &operator*() const { return *current; }
  InventoryIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const InventoryIterator &other) const {
    return current != other.current;
  }
};

template <class T> class ListIterator {
  T *current;

public:
  ListIterator(T *p) : current(p) {}
  ListIterator(const ListIterator &other) : current(other.current) {}
  T &operator*() const { return *current; }
  ListIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const ListIterator &other) const {
    return current != other.current;
  }
};

class TESObjectREFR;
class TESObjectARMO : public TESForm {};
enum BIPED_OBJECT : int;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  BGSObjectInstance(const BGSObjectInstance &);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = spInstanceData;
    if (data) {
      long n = _InterlockedDecrement(&data->refCount);
      if (n == 0)
        delete data;
    }
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &instance)
      : BGSObjectInstance(instance) {}
};
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const;
};
class BGSInventoryItem {
public:
  TESForm *pObject;
  struct Stack {
    char flagsAndCount[16];
    Stack *spNextStack;
    ExtraDataList *spExtra;
  };
  Stack *spStackData;
  template <class F> BSContainer::ForEachResult ForEachStack(const F &) const;
  static BGSInventoryItem &GetScratchItem();
};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
};
class InventoryReadGuard {
  BSReadWriteLock *lock;

public:
  InventoryReadGuard(BSReadWriteLock &rw) : lock(&rw) { rw.LockForRead(); }
  ~InventoryReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class InventoryScoringFunctor {
public:
  virtual int ScoreItem(const BGSInventoryItem &, const BGSObjectInstance &);
  const TESObjectREFR *pUser;
  BGSObjectInstance BestCandidate;
  unsigned uiBestCandidateCount;
  float fBestScore;
  InventoryScoringFunctor(const TESObjectREFR *user)
      : pUser(user), BestCandidate(0, 0), uiBestCandidateCount(0),
        fBestScore(-FLT_MAX) {}
  BGSObjectInstance GetBestCandidate() const { return BestCandidate; }
};
class GetBestArmorFunctor : public InventoryScoringFunctor {
public:
  virtual int ScoreItem(const BGSInventoryItem &, const BGSObjectInstance &);
  BIPED_OBJECT eBipedObject;
  bool bUseCannotWear;
  GetBestArmorFunctor(const TESObjectREFR *user, BIPED_OBJECT part,
                      bool cannotWear)
      : InventoryScoringFunctor(user), eBipedObject(part),
        bUseCannotWear(cannotWear) {}
};
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31, uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[8];
  } Buffer;
  void *buffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
  void Deallocate();
};
template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore alloc;
    unsigned char bytes[N + 8];
  } ExtendedBuffer;
  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.alloc.uiAllocSize = 0;
    ExtendedBuffer.alloc.uiUsingInternalBuffer = 1;
  }
  __forceinline TBO_InstanceData **buffer() {
    return static_cast<TBO_InstanceData **>(ExtendedBuffer.alloc.buffer());
  }
  void Deallocate() { ExtendedBuffer.alloc.Deallocate(); }
};
class InstanceArray : public BSTSmallArrayHeapAllocator<512>,
                      public BSTArrayBase {
public:
  InventoryIterator<TBO_InstanceData *> begin() { return !size ? 0 : buffer(); }
  InventoryIterator<TBO_InstanceData *> end() {
    return !size ? 0 : buffer() + size;
  }

  ~InstanceArray() {
    if (buffer()) {
      Deallocate();
      size = 0;
    }
  }
};
struct InstanceDataGatherer {
  InstanceArray &array;
  BSContainer::ForEachResult
  operator()(const BGSInventoryItem::Stack *stack) const {
    TBO_InstanceData *candidate = stack->spExtra->GetInstanceData();
    InstanceArray &targets = array;
    unsigned found = ~0u, count = targets.size;
    for (unsigned i = 0; i < count && found == ~0u; ++i) {
      if (targets.buffer()[i] == candidate)
        found = i;
    }
    if (found == ~0u) {
      unsigned i = targets.AddUninitialized(
          BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>(&targets),
          targets.ExtendedBuffer.alloc.uiAllocSize, sizeof(candidate));
      if (i != ~0u)
        new (targets.buffer() + i) TBO_InstanceData *(candidate);
    }
    return BSContainer::Continue;
  }
  explicit InstanceDataGatherer(InstanceArray &a) : array(a) {}
};
// @f4-second-body 0x140421390
template <class F>
BSContainer::ForEachResult
BGSInventoryItem::ForEachStack(const F &visitor) const {
  auto result = BSContainer::Continue;
  Stack *stack = spStackData;
  do {
    if (!stack)
      break;
    result = visitor(stack);
    stack = stack->spNextStack;
  } while (result == BSContainer::Continue);
  return result;
}

class BGSInventoryList {
public:
  char eventSource[0x58];
  struct DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    ListIterator<BGSInventoryItem> begin() {
      return !size ? 0 : static_cast<BGSInventoryItem *>(data);
    }
    ListIterator<BGSInventoryItem> end() {
      return !size ? 0 : static_cast<BGSInventoryItem *>(data) + size;
    }
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
struct ContainerVisitor {
  BGSInventoryItem &scratch;
  InventoryScoringFunctor &scorer;
};
extern BaseFormComponent *TESForm_GetFormComponent(TESForm *, unsigned);
extern int TESContainer_ForEachContainerObject(BaseFormComponent *, const ContainerVisitor &);
class TESObjectREFR : public TESForm {
public:
  char refData[0xe0 - sizeof(TESForm)];
  TESForm *pBaseObject;
  char loadedState[0x10];
  BGSInventoryList *pInventoryList;
  BGSObjectInstanceT<TESObjectARMO> GetBestArmor(BIPED_OBJECT aeBodyPart,
                                                 bool abUseCanNotWear) const;
};
// src: PC_PDB_2019 0x1403ff2d0
BGSObjectInstanceT<TESObjectARMO>
TESObjectREFR::GetBestArmor(BIPED_OBJECT aeBodyPart,
                            bool abUseCanNotWear) const {
  GetBestArmorFunctor determineBestArmor(this, aeBodyPart, abUseCanNotWear);
  if (pInventoryList) {
    BGSInventoryList &list = *pInventoryList;
    InventoryScoringFunctor &f = determineBestArmor;
    InventoryReadGuard guard(list.RWLock);
    for (BGSInventoryItem &item : list.DataA) {
      int result;
      {
        InstanceArray instances;
        item.ForEachStack(InstanceDataGatherer(instances));
        result = 1;
        for (TBO_InstanceData *data : instances) {
          result = f.ScoreItem(item, BGSObjectInstance(item.pObject, data));
          if (result != 1)
            break;
        }
      }
      if (result != 1)
        break;
    }
  } else if (pBaseObject) {
    BaseFormComponent *container = TESForm_GetFormComponent(pBaseObject, 'TNCC');
    if (container) {
      ContainerVisitor visitor = {BGSInventoryItem::GetScratchItem(),
                                  determineBestArmor};
      TESContainer_ForEachContainerObject(container, visitor);
    }
  }
  return determineBestArmor.GetBestCandidate();
}
}   // namespace f4m_1403ff2d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403ff5b0
// TESObjectREFR::GetBestAmmo   tesobjectrefr.cpp:20212
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403ff5c0 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;
class TESBoundObject;
class TESAmmo;
class TESContainer;

namespace BSContainer {
enum ForEachResult { Stop = 0, Continue = 1 };
}

// Instance data shared by object instances; intrusively reference counted (count at 0x08).
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;   // 0x08
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData; // 0x08
};

class TESForm
{
public:
    void* TESForm_GetFormComponent(unsigned int auiType);   // TESForm::GetFormComponent (PC_PDB_2019 callee name)
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x00
    unsigned int uiLock;           // 0x04
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        T* operator->() const { return pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() const { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() const { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;   // 0x00
    unsigned int bLocal : 1;
};

template <unsigned int BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal |= 1;   // Q14: a compound assignment (bLocal = 1 lets VS2012 fold both bitfield writes into one constant
                       // store; the game keeps the load / and / bts / store)
    }

    void* QBuffer() const { return bLocal ? const_cast<char*>(cLocalBuffer) : pHeapBuffer; }

    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[BUFFER_SIZE];
    };                               // 0x08
};

class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T, unsigned int COUNT>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * COUNT>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    class iterator : public BSTIteratorBase
    {
    public:
        explicit iterator(T* apElement) : pElement(apElement) {}
        T& operator*() const { return *pElement; }
        iterator& operator++() { ++pElement; return *this; }
        bool operator!=(const iterator& arOther) const { return pElement != arOther.pElement; }

        T* pElement;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;   // PC_PDB_2019 (named in the map)
};

struct lambda_78f18ee269838c4f0065e78b9e64b46e;

class BGSInventoryItem
{
public:
    // shared/misc/bgsinventoryitem.h: one stack of the item (PDB layout: next stack at 0x10, its extra data at 0x18)
    class Stack
    {
    public:
        void* pVTable;   // 0x00 (BSIntrusiveRefCounted vtable and count, not used here)
        unsigned int uiRefCount;   // 0x08
        Stack* pNextStack;   // 0x10
        ExtraDataList* pExtra;   // 0x18
    };

    static BGSInventoryItem& GetScratchItem();

    // BGSInventoryItem::ForEachStack<lambda_78f18ee269838c4f0065e78b9e64b46e> (PC_PDB_2019 0x140421390; the map names it
    // only by the lambda's hash, so it is declared under its address name). Q14: its body is carried here because the
    // caller's code depends on the compiler seeing that it keeps no pointer to the functor (the capture store is hoisted
    // out of the item loop); it follows the game's function but is not checked byte for byte.
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack(const lambda_78f18ee269838c4f0065e78b9e64b46e& arFunctor) const;

    TESBoundObject* pObject;   // 0x00
    void* pStackData;          // 0x08
};

// the lambda that gathers the distinct instance data of an item's stacks
struct lambda_78f18ee269838c4f0065e78b9e64b46e
{
    explicit lambda_78f18ee269838c4f0065e78b9e64b46e(BSTSmallArray<TBO_InstanceData*, 64>& arInstances) : rInstances(arInstances) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        TBO_InstanceData* pData = arStack.pExtra->GetInstanceData();
        int iFound = -1;
        TBO_InstanceData** pItems = static_cast<TBO_InstanceData**>(rInstances.QBuffer());
        for (unsigned int i = 0; i < rInstances.size && iFound == -1; ++i) {
            if (pItems[i] == pData) {
                iFound = i;
            }
        }
        if (iFound == -1) {
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > kFunctor(&rInstances);
            unsigned int uiIndex = rInstances.AddUninitialized(kFunctor, rInstances.uiCapacity, sizeof(TBO_InstanceData*));
            if (uiIndex != (unsigned int)-1) {
                TBO_InstanceData** pSlot = static_cast<TBO_InstanceData**>(rInstances.QBuffer()) + uiIndex;
                if (pSlot) {
                    *pSlot = pData;
                }
            }
        }
        return BSContainer::Continue;
    }

    BSTSmallArray<TBO_InstanceData*, 64>& rInstances;
};

inline BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack(const lambda_78f18ee269838c4f0065e78b9e64b46e& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (Stack* pStack = static_cast<Stack*>(pStackData); pStack && eResult == BSContainer::Continue; pStack = pStack->pNextStack) {
        eResult = arFunctor(*pStack);
    }
    return eResult;
}

class BGSInventoryList
{
public:
    char cData000[0x58];   // 0x0 .. 0x58: not used here
    BSTArray<BGSInventoryItem> Data;   // 0x58
    void* unk070;                      // 0x70
    BSReadWriteLock Lock;              // 0x78
};

class TESObjectREFR;

class InventoryScoringFunctor   // PC_PDB_2019 (vtable ??_7InventoryScoringFunctor@@6B@)
{
public:
    // src: reasoned (the count and the best score belong to the base: the kept GetBestAmmoFunctor(void*) 0x140425af0 and
    // GetBestLight's functor both set them after BestInstance, before the derived vtable)
    explicit InventoryScoringFunctor(void* apUserData) : pUserData(apUserData), BestInstance(0, 0), uiCount(0), fBestScore(-FLT_MAX) {}

    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem, const BGSObjectInstance& arInstance);

    void* pUserData;                    // 0x08
    BGSObjectInstance BestInstance;     // 0x10
    unsigned int uiCount;   // 0x20
    float fBestScore;       // 0x24
};

class GetBestAmmoFunctor : public InventoryScoringFunctor   // PC_PDB_2019 (constructor GetBestAmmoFunctor(void*) kept at 0x140425af0)
{
public:
    explicit GetBestAmmoFunctor(void* apUserData) : InventoryScoringFunctor(apUserData) {}

    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem, const BGSObjectInstance& arInstance);
};

// the captures of the lambda handed to TESContainer::ForEachContainerObject for the base container (the scratch item, then
// the functor)
struct lambda_9301049b60fa8d0bb68536eea856e04e
{
    BGSInventoryItem* pScratchItem;
    GetBestAmmoFunctor* pFunctor;
};

// TESContainer::ForEachContainerObject<lambda_9301049b60fa8d0bb68536eea856e04e> (named in the map; called by its address name)
void TESContainer_ForEachContainerObject_2(TESContainer* apContainer, const lambda_9301049b60fa8d0bb68536eea856e04e& arClosure);

class TESObjectREFR
{
public:
    TESAmmo* GetBestAmmo(unsigned int* apuiCount) const;

    char cData000[0xe0];   // 0x0 .. 0xe0: not used here
    TESBoundObject* pObjectReference;   // 0xe0 (data.objectReference)
    void* unk0E8;                       // 0xe8
    void* pLoadedData;                  // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
};

// src: PC_PDB_2019 0x1403ff5c0
TESAmmo* TESObjectREFR::GetBestAmmo(unsigned int* apuiCount) const
{
    GetBestAmmoFunctor determineBestAmmo(const_cast<TESObjectREFR*>(this));

    InventoryScoringFunctor& rFunctor = determineBestAmmo;   // Q14: called through the base (as GetBestLight's twin loop does); a call on the object loads its vtable after the BGSObjectInstance constructor
    if (BGSInventoryList* list = pInventoryList)
    {
        BSAutoReadLock locker(&list->Lock);
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArray<BGSInventoryItem>::iterator item = list->Data.begin(), itemEnd = list->Data.end(); item != itemEnd; ++item)
        {
            {
                BSTSmallArray<TBO_InstanceData*, 64> instances;
                (*item).BGSInventoryItem_ForEachStack(lambda_78f18ee269838c4f0065e78b9e64b46e(instances));
                result = BSContainer::Continue;
                for (TBO_InstanceData* data : instances)
                {
                    result = rFunctor(*item, BGSObjectInstance(reinterpret_cast<TESForm*>((*item).pObject), data));
                    if (result != BSContainer::Continue)
                        break;
                }
            }
            if (result != BSContainer::Continue)
                break;
        }
    }
    else if (TESBoundObject* base = pObjectReference)
    {
        TESContainer* container = static_cast<TESContainer*>(reinterpret_cast<TESForm*>(base)->TESForm_GetFormComponent('TNCC'));
        if (container)
        {
            lambda_9301049b60fa8d0bb68536eea856e04e closure = { &BGSInventoryItem::GetScratchItem(), &determineBestAmmo };
            TESContainer_ForEachContainerObject_2(container, closure);
        }
    }

    if (apuiCount)
        *apuiCount = determineBestAmmo.uiCount;
    BGSObjectInstance best(determineBestAmmo.BestInstance);
    return reinterpret_cast<TESAmmo*>(best.pObject);
}
}   // namespace f4m_1403ff5c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403ff890
// TESObjectREFR::GetBestWeapon   tesobjectrefr.cpp:20203
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403ff8a0 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};
template <class T> class InventoryIterator : public BSTArrayIteratorBase {
  T *current;

public:
  InventoryIterator(T *p) : current(p) {}
  InventoryIterator(const InventoryIterator &other) : current(other.current) {}
  T &operator*() const { return *current; }
  InventoryIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const InventoryIterator &other) const {
    return current != other.current;
  }
};

template <class T> class ListIterator {
  T *current;

public:
  ListIterator(T *p) : current(p) {}
  ListIterator(const ListIterator &other) : current(other.current) {}
  T &operator*() const { return *current; }
  ListIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const ListIterator &other) const {
    return current != other.current;
  }
};

class TESObjectREFR;
class TESObjectWEAP : public TESForm {};
enum BIPED_OBJECT : int;
enum COMBAT_WEAPON_TYPE : int;
enum WEAPON_TYPE : int;
extern const BIPED_OBJECT weaponToBipedObject[12];
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  BGSObjectInstance(const BGSObjectInstance &);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = spInstanceData;
    if (data) {
      long n = _InterlockedDecrement(&data->refCount);
      if (n == 0)
        delete data;
    }
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &instance)
      : BGSObjectInstance(instance) {}
};
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const;
};
class BGSInventoryItem {
public:
  TESForm *pObject;
  struct Stack {
    char flagsAndCount[16];
    Stack *spNextStack;
    ExtraDataList *spExtra;
  };
  Stack *spStackData;
  template <class F> BSContainer::ForEachResult ForEachStack(const F &) const;
  static BGSInventoryItem &GetScratchItem();
};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
};
class InventoryReadGuard {
  BSReadWriteLock *lock;

public:
  InventoryReadGuard(BSReadWriteLock &rw) : lock(&rw) { rw.LockForRead(); }
  ~InventoryReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class InventoryScoringFunctor {
public:
  virtual int ScoreItem(const BGSInventoryItem &, const BGSObjectInstance &);
  const TESObjectREFR *pUser;
  BGSObjectInstance BestCandidate;
  unsigned uiBestCandidateCount;
  float fBestScore;
  InventoryScoringFunctor(const TESObjectREFR *user)
      : pUser(user), BestCandidate(0, 0), uiBestCandidateCount(0),
        fBestScore(-FLT_MAX) {}
  BGSObjectInstance GetBestCandidate() const { return BestCandidate; }
};
class GetBestWeaponFunctor : public InventoryScoringFunctor {
public:
  virtual int ScoreItem(const BGSInventoryItem &, const BGSObjectInstance &);
  COMBAT_WEAPON_TYPE eCombatWeaponType;
  WEAPON_TYPE eWeaponType;
  BIPED_OBJECT eBipedObject;
  GetBestWeaponFunctor(const TESObjectREFR *user, COMBAT_WEAPON_TYPE combatType,
                       WEAPON_TYPE weaponType, bool useCannotWear)
      : InventoryScoringFunctor(user), eCombatWeaponType(combatType),
        eWeaponType(weaponType), eBipedObject(static_cast<BIPED_OBJECT>(-1)) {
    if (useCannotWear)
      eBipedObject = unsigned(weaponType) <= 11 ? weaponToBipedObject[weaponType] : static_cast<BIPED_OBJECT>(32);
  }
};
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31, uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[8];
  } Buffer;
  void *buffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
  void Deallocate();
};
template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore alloc;
    unsigned char bytes[N + 8];
  } ExtendedBuffer;
  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.alloc.uiAllocSize = 0;
    ExtendedBuffer.alloc.uiUsingInternalBuffer = 1;
  }
  __forceinline TBO_InstanceData **buffer() {
    return static_cast<TBO_InstanceData **>(ExtendedBuffer.alloc.buffer());
  }
  void Deallocate() { ExtendedBuffer.alloc.Deallocate(); }
};
class InstanceArray : public BSTSmallArrayHeapAllocator<512>,
                      public BSTArrayBase {
public:
  InventoryIterator<TBO_InstanceData *> begin() { return !size ? 0 : buffer(); }
  InventoryIterator<TBO_InstanceData *> end() {
    return !size ? 0 : buffer() + size;
  }

  ~InstanceArray() {
    if (buffer()) {
      Deallocate();
      size = 0;
    }
  }
};
struct InstanceDataGatherer {
  InstanceArray &array;
  BSContainer::ForEachResult
  operator()(const BGSInventoryItem::Stack *stack) const {
    TBO_InstanceData *candidate = stack->spExtra->GetInstanceData();
    InstanceArray &targets = array;
    unsigned found = ~0u, count = targets.size;
    for (unsigned i = 0; i < count && found == ~0u; ++i) {
      if (targets.buffer()[i] == candidate)
        found = i;
    }
    if (found == ~0u) {
      unsigned i = targets.AddUninitialized(
          BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>>(&targets),
          targets.ExtendedBuffer.alloc.uiAllocSize, sizeof(candidate));
      if (i != ~0u)
        new (targets.buffer() + i) TBO_InstanceData *(candidate);
    }
    return BSContainer::Continue;
  }
  explicit InstanceDataGatherer(InstanceArray &a) : array(a) {}
};
// @f4-second-body 0x140421390
template <class F>
BSContainer::ForEachResult
BGSInventoryItem::ForEachStack(const F &visitor) const {
  auto result = BSContainer::Continue;
  Stack *stack = spStackData;
  do {
    if (!stack)
      break;
    result = visitor(stack);
    stack = stack->spNextStack;
  } while (result == BSContainer::Continue);
  return result;
}

class BGSInventoryList {
public:
  char eventSource[0x58];
  struct DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    ListIterator<BGSInventoryItem> begin() {
      return !size ? 0 : static_cast<BGSInventoryItem *>(data);
    }
    ListIterator<BGSInventoryItem> end() {
      return !size ? 0 : static_cast<BGSInventoryItem *>(data) + size;
    }
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
struct ContainerVisitor {
  BGSInventoryItem &scratch;
  InventoryScoringFunctor &scorer;
};
extern BaseFormComponent *TESForm_GetFormComponent(TESForm *, unsigned);
extern int TESContainer_ForEachContainerObject_3(BaseFormComponent *, const ContainerVisitor &);
struct __declspec(align(16)) NiPoint3A : NiPoint3 {};
struct __declspec(align(16)) OBJ_REFR {
  NiPoint3A Angle, Location;
  TESForm *pObjectReference;
};
class TESObjectREFR : public TESForm {
public:
  char refData[0xc0 - sizeof(TESForm)];
  OBJ_REFR data;
  void *pLoadedData;
  BGSInventoryList *pInventoryList;
  BGSObjectInstanceT<TESObjectWEAP> GetBestWeapon(COMBAT_WEAPON_TYPE aeType, WEAPON_TYPE aeWeaponType,
                            bool abUseCanNotWear, float *apfScore) const;
};
// src: PC_PDB_2019 0x1403ff8a0
BGSObjectInstanceT<TESObjectWEAP>
TESObjectREFR::GetBestWeapon(COMBAT_WEAPON_TYPE aeType, WEAPON_TYPE aeWeaponType,
                            bool abUseCanNotWear, float *apfScore) const {
  GetBestWeaponFunctor determineBestWeapon(this, aeType, aeWeaponType, abUseCanNotWear);
  if (pInventoryList) {
    BGSInventoryList &list = *pInventoryList;
    InventoryScoringFunctor &f = determineBestWeapon;
    InventoryReadGuard guard(list.RWLock);
    for (BGSInventoryItem &item : list.DataA) {
      int result;
      {
        InstanceArray instances;
        item.ForEachStack(InstanceDataGatherer(instances));
        result = 1;
        for (TBO_InstanceData *data : instances) {
          result = f.ScoreItem(item, BGSObjectInstance(item.pObject, data));
          if (result != 1)
            break;
        }
      }
      if (result != 1)
        break;
    }
  } else if (data.pObjectReference) {
    BaseFormComponent *container = TESForm_GetFormComponent(data.pObjectReference, 'TNCC');
    if (container) {
      ContainerVisitor visitor = {BGSInventoryItem::GetScratchItem(),
                                  determineBestWeapon};
      TESContainer_ForEachContainerObject_3(container, visitor);
    }
  }
  if (apfScore)
    *apfScore = determineBestWeapon.fBestScore;
  return determineBestWeapon.GetBestCandidate();
}
}   // namespace f4m_1403ff8a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403ffbc0
// TESObjectREFR::GetBestLight   tesobjectrefr.cpp:20230
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403ffbd0 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;
class TESBoundObject;
class TESObjectLIGH;
class TESContainer;

namespace BSContainer {
enum ForEachResult { Stop = 0, Continue = 1 };
}

// Instance data shared by object instances; intrusively reference counted (count at 0x08).
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;   // 0x08
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData; // 0x08
};

class TESForm
{
public:
    void* TESForm_GetFormComponent(unsigned int auiType);   // TESForm::GetFormComponent (PC_PDB_2019 callee name)
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x00
    unsigned int uiLock;           // 0x04
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        T* operator->() const { return pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() const { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() const { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;   // 0x00
    unsigned int bLocal : 1;
};

template <unsigned int BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal |= 1;   // Q14: a compound assignment (bLocal = 1 lets VS2012 fold both bitfield writes into one constant
                       // store; the game keeps the load / and / bts / store)
    }

    void* QBuffer() const { return bLocal ? const_cast<char*>(cLocalBuffer) : pHeapBuffer; }

    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[BUFFER_SIZE];
    };                               // 0x08
};

class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T, unsigned int COUNT>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * COUNT>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    class iterator : public BSTIteratorBase
    {
    public:
        explicit iterator(T* apElement) : pElement(apElement) {}
        T& operator*() const { return *pElement; }
        iterator& operator++() { ++pElement; return *this; }
        bool operator!=(const iterator& arOther) const { return pElement != arOther.pElement; }

        T* pElement;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;   // PC_PDB_2019 (named in the map)
};

struct lambda_78f18ee269838c4f0065e78b9e64b46e;

class BGSInventoryItem
{
public:
    // shared/misc/bgsinventoryitem.h: one stack of the item (PDB layout: next stack at 0x10, its extra data at 0x18)
    class Stack
    {
    public:
        void* pVTable;   // 0x00 (BSIntrusiveRefCounted vtable and count, not used here)
        unsigned int uiRefCount;   // 0x08
        Stack* pNextStack;   // 0x10
        ExtraDataList* pExtra;   // 0x18
    };

    static BGSInventoryItem& GetScratchItem();

    // BGSInventoryItem::ForEachStack<lambda_78f18ee269838c4f0065e78b9e64b46e> (PC_PDB_2019 0x140421390; the map names it
    // only by the lambda's hash, so it is declared under its address name). Q14: its body is carried here because the
    // caller's code depends on the compiler seeing that it keeps no pointer to the functor (the capture store is hoisted
    // out of the item loop); it follows the game's function but is not checked byte for byte.
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack(const lambda_78f18ee269838c4f0065e78b9e64b46e& arFunctor) const;

    TESBoundObject* pObject;   // 0x00
    void* pStackData;          // 0x08
};

// the lambda that gathers the distinct instance data of an item's stacks
struct lambda_78f18ee269838c4f0065e78b9e64b46e
{
    explicit lambda_78f18ee269838c4f0065e78b9e64b46e(BSTSmallArray<TBO_InstanceData*, 64>& arInstances) : rInstances(arInstances) {}

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        TBO_InstanceData* pData = arStack.pExtra->GetInstanceData();
        int iFound = -1;
        TBO_InstanceData** pItems = static_cast<TBO_InstanceData**>(rInstances.QBuffer());
        for (unsigned int i = 0; i < rInstances.size && iFound == -1; ++i) {
            if (pItems[i] == pData) {
                iFound = i;
            }
        }
        if (iFound == -1) {
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > kFunctor(&rInstances);
            unsigned int uiIndex = rInstances.AddUninitialized(kFunctor, rInstances.uiCapacity, sizeof(TBO_InstanceData*));
            if (uiIndex != (unsigned int)-1) {
                TBO_InstanceData** pSlot = static_cast<TBO_InstanceData**>(rInstances.QBuffer()) + uiIndex;
                if (pSlot) {
                    *pSlot = pData;
                }
            }
        }
        return BSContainer::Continue;
    }

    BSTSmallArray<TBO_InstanceData*, 64>& rInstances;
};

inline BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack(const lambda_78f18ee269838c4f0065e78b9e64b46e& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (Stack* pStack = static_cast<Stack*>(pStackData); pStack && eResult == BSContainer::Continue; pStack = pStack->pNextStack) {
        eResult = arFunctor(*pStack);
    }
    return eResult;
}

class BGSInventoryList
{
public:
    char cData000[0x58];   // 0x0 .. 0x58: not used here
    BSTArray<BGSInventoryItem> Data;   // 0x58
    void* unk070;                      // 0x70
    BSReadWriteLock Lock;              // 0x78
};

class TESObjectREFR;

class InventoryScoringFunctor   // PC_PDB_2019 (vtable ??_7InventoryScoringFunctor@@6B@)
{
public:
    // src: reasoned (the count and the best score belong to the base: the kept GetBestAmmoFunctor(void*) 0x140425af0 and
    // GetBestLight's functor both set them after BestInstance, before the derived vtable)
    explicit InventoryScoringFunctor(void* apUserData) : pUserData(apUserData), BestInstance(0, 0), uiCount(0), fBestScore(-FLT_MAX) {}

    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem, const BGSObjectInstance& arInstance);

    void* pUserData;                    // 0x08
    BGSObjectInstance BestInstance;     // 0x10
    unsigned int uiCount;   // 0x20
    float fBestScore;       // 0x24
};

class GetBestLightFunctor : public InventoryScoringFunctor   // PC_PDB_2019 (vtable ??_7GetBestLightFunctor@@6B@)
{
public:
    explicit GetBestLightFunctor(void* apUserData) : InventoryScoringFunctor(apUserData) {}

    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem, const BGSObjectInstance& arInstance);
};

// the captures of the lambda handed to TESContainer::ForEachContainerObject for the base container (the scratch item, then
// the functor)
struct lambda_fe945bdb76f616b9bd259706bc389797
{
    BGSInventoryItem* pScratchItem;
    GetBestLightFunctor* pFunctor;
};

// TESContainer::ForEachContainerObject<lambda_fe945bdb76f616b9bd259706bc389797> (named in the map; called by its address name)
void TESContainer_ForEachContainerObject_4(TESContainer* apContainer, const lambda_fe945bdb76f616b9bd259706bc389797& arClosure);

class TESObjectREFR
{
public:
    TESObjectLIGH* GetBestLight() const;

    char cData000[0xe0];   // 0x0 .. 0xe0: not used here
    TESBoundObject* pObjectReference;   // 0xe0 (data.objectReference)
    void* unk0E8;                       // 0xe8
    void* pLoadedData;                  // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
};

// src: PC_PDB_2019 0x1403ffbd0
TESObjectLIGH* TESObjectREFR::GetBestLight() const
{
    GetBestLightFunctor getBestLight(const_cast<TESObjectREFR*>(this));

    InventoryScoringFunctor& rFunctor = getBestLight;   // Q14: called through the base (as GetBestAmmo's twin loop does); a call on the object loads its vtable after the BGSObjectInstance constructor
    if (BGSInventoryList* list = pInventoryList)
    {
        BSAutoReadLock locker(&list->Lock);
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArray<BGSInventoryItem>::iterator item = list->Data.begin(), itemEnd = list->Data.end(); item != itemEnd; ++item)
        {
            {
                BSTSmallArray<TBO_InstanceData*, 64> instances;
                (*item).BGSInventoryItem_ForEachStack(lambda_78f18ee269838c4f0065e78b9e64b46e(instances));
                result = BSContainer::Continue;
                for (TBO_InstanceData* data : instances)
                {
                    result = rFunctor(*item, BGSObjectInstance(reinterpret_cast<TESForm*>((*item).pObject), data));
                    if (result != BSContainer::Continue)
                        break;
                }
            }
            if (result != BSContainer::Continue)
                break;
        }
    }
    else if (TESBoundObject* base = pObjectReference)
    {
        TESContainer* container = static_cast<TESContainer*>(reinterpret_cast<TESForm*>(base)->TESForm_GetFormComponent('TNCC'));
        if (container)
        {
            lambda_fe945bdb76f616b9bd259706bc389797 closure = { &BGSInventoryItem::GetScratchItem(), &getBestLight };
            TESContainer_ForEachContainerObject_4(container, closure);
        }
    }

    BGSObjectInstance best(getBestLight.BestInstance);
    return reinterpret_cast<TESObjectLIGH*>(best.pObject);
}
}   // namespace f4m_1403ffbd0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1404214f0
// BGSInventoryItem::ForEachStack<<lambda_aac15f3f0eb51315cf55832b00da3185> >   bgsinventoryitem.h:265
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140421500 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one RemoveMostValuableItem passes to this ForEachStack instance.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

class TBO_InstanceData;
class BGSKeyword;
class ExtraDataList;

// src: PDB 1.10.155 (GetInstanceData, HasQuestObjectAlias, CompareListForUI); a private stand-in until include/ has it
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    bool HasQuestObjectAlias() const;
    bool CompareListForUI(const ExtraDataList& arOther) const;
};

// src: PDB 1.10.155 (member, GetPtr and the dereference); a private stand-in until include/ has it
template <class T>
class BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T& operator*() const { return *pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (the array over the shared BSTArray base types: QAllocSize, QBuffer, Add, AddUninitialized and
// ConstructItems with their parameters, and Clear with its parameter); Add and AddUninitialized after the game's
// own copy 0x14004e010, Clear after the game's own copies of the other array instantiations
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }
    void* QBuffer() { return BlockAllocator::QBuffer(); }
    const void* QBuffer() const { return BlockAllocator::QBuffer(); }

    void Clear(bool abDeallocate)
    {
        if (QBuffer())
        {
            if (abDeallocate)
                this->Deallocate();
            size = 0;
        }
    }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<const T&>(index, 1, aValue);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }
};

// src: PDB 1.10.155 (the scrap array over its allocator, as the game's own copies show it)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (GetPlayable in slot 29); the other slots by their offset, a private stand-in until include/ has it
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual bool GetPlayable(const TBO_InstanceData* apInstanceData) const;
};

// src: PDB 1.10.155 (a keyword form's keyword-access subobject at offset 8, its slot 1 test); a private stand-in
// for the parts this function touches, its layout beyond that is unproven
class BGSKeywordFormPrimaryComponent
{
public:
    virtual ~BGSKeywordFormPrimaryComponent();
};

class BGSKeywordFormKeywordAccess
{
public:
    virtual ~BGSKeywordFormKeywordAccess();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class BGSKeywordForm : public BGSKeywordFormPrimaryComponent, public BGSKeywordFormKeywordAccess
{
};

namespace BGSInventoryItemUtils
{
int GetInventoryValue(TESBoundObject* apObject, const ExtraDataList& arExtra);
}

// src: PDB 1.10.155 (members, the nested stack with its virtual destructor, members, QExtra and QNext, ForEachStack
// and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        const ExtraDataList& QExtra() const { return *spExtra; }
        const Stack* QNext() const { return spNextStack.GetPtr(); }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint8_t unknown020[0x8];
    };

    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(const StackFunctor& arFunctor) const;

    TESBoundObject* QObject() const { return pObject; }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PDB 1.10.155 (the nested closure's members, in order); the closure's name is ours
struct BestStackFinder
{
    const BGSInventoryItem* apItem;
    bool* pbNoMatchingStack;
    const BGSInventoryItem::Stack* apStack;
};

// BSTArray<unsigned int,BSScrapArrayAllocator>::ForEach<<lambda_ba60dd45fae09928755640c7d2f56c60> > (src: PDB 1.10.155 0x14041c120)
BSContainer::ForEachResult BSTArray_ForEach(BSScrapArray<unsigned int>* apArray, const BestStackFinder& arFinder);

// src: PDB 1.10.155 (the closure's members and call operator; the closure's name is ours):
// RemoveMostValuableItem's lambda, which keeps the most valuable stack of an item and every stack tied with it
struct MostValuableStackFinder
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        TBO_InstanceData* instanceData = arStack.QExtra().GetInstanceData(); // Q14: the stack's instance data, kept for the bytes (the PDB lists no such local); 475 B with it, 494 B without
        if (arItem.QObject()->GetPlayable(instanceData) && !arStack.QExtra().HasQuestObjectAlias())
        {
            if (!apIgnoreKeyword || !pkeywordForm || !pkeywordForm->HasKeyword(apIgnoreKeyword, instanceData))
            {
                int value = BGSInventoryItemUtils::GetInventoryValue(arItem.QObject(), arStack.QExtra());
                if (!pbestItem || value > ibestVal)
                {
                    bestStackIDA.Clear(true);
                    pbestItem = &arItem;
                    bestStackIDA.Add(ithisStackID);
                    ibestVal = value;
                }
                else if (pbestItem == &arItem && value == ibestVal)
                {
                    bool bNoMatchingStack = true; // Q14: whether no existing best stack matches, kept for the bytes (the PDB lists no such local); 475 B with the separate local, 473 B with the flag kept inside the finder
                    BestStackFinder finder = { &arItem, &bNoMatchingStack, &arStack };
                    BSTArray_ForEach(&bestStackIDA, finder);
                    if (bNoMatchingStack)
                        bestStackIDA.Add(ithisStackID);
                }
            }
        }
        ++ithisStackID;
        return BSContainer::Continue;
    }

    const BGSInventoryItem& arItem;
    BGSKeyword*& apIgnoreKeyword;
    BGSKeywordForm*& pkeywordForm;
    const BGSInventoryItem*& pbestItem;
    int& ibestVal;
    BSScrapArray<unsigned int>& bestStackIDA;
    unsigned int& ithisStackID;
};

// The instance is written as its explicit specialization; the body is the template's. Each stack of the item is
// passed to the functor while it answers Continue, and its last answer is returned.
// src: PDB 1.10.155 0x140421500
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<MostValuableStackFinder>(
    const MostValuableStackFinder& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
        result = arFunctor(*stack);
    return result;
}
}   // namespace f4m_140421500
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
