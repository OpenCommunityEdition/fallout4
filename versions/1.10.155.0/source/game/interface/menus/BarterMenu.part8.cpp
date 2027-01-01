#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include <stdint.h>
#include <stdlib.h>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSExtraData.h"
#include <new>
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x140afa6d0
// BarterMenu::CompleteInvestment   bartermenu.cpp:987
namespace f4m_140afa6e0 {
class TESObjectREFR;
class Actor;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
template <int Bits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle(unsigned n) : handle(n) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned n) : H(n) {}
  BSPointerHandle(const BSPointerHandle &other) : H(other.handle) {}
  template <class U>
  BSPointerHandle(const BSPointerHandle<U, H> &other) : H(other.id()) {}
  unsigned id() const { return this->handle; }
};
typedef BSPointerHandle<TESObjectREFR> ObjectHandle;
class ExtraDataList {
public:
  void AddExtraInvestedGold(unsigned) throw();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList *extraList;
  ObjectHandle GetHandle() throw();
  void PayGoldToContainer(TESObjectREFR *, int) throw();
};

class Actor : public TESObjectREFR {};

class PlayerCharacter : public Actor {};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *obj) {
    T *old = ptr;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      ptr = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer() : ptr(0) {}
  ~NiPointer() { Release(); }
  T *operator->() const { return ptr; }
  void reset() {
    if (ptr) {
      NiPointer<T> previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Release() {
    if (ptr)
      ptr->DecRefCount();
  }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  volatile long refCount;
  void DecRef() {
    if (_InterlockedDecrement(&refCount) == 0)
      delete this;
  }
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject,
                    TBO_InstanceData *apInstanceData) throw();
  static void Release(TBO_InstanceData *apData) {
    if (apData)
      apData->DecRef();
  }
  ~BGSObjectInstance() {
    TBO_InstanceData *p = pInstanceData;
    if (p)
      p->DecRef();
  }
};

class TESDataHandler {
public:
  ObjectHandle CreateBarterContainer(TESObjectREFR *) throw();
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.handle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      aHandle.handle = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.handle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
extern char const *DAT_143730da8;
extern PlayerCharacter *pPlayer;
extern TESDataHandler *DAT_1458cf080;
struct GFxValue;
extern bool Value_ObjectInterface_Invoke(void *, void *, GFxValue *, const char *,
                          const GFxValue *, size_t, bool) throw();
extern bool Value_ObjectInterface_SetMember(void *, void *, const char *, const GFxValue &,
                          bool) throw();
extern void Value_ObjectInterface_ObjectRelease(void *, GFxValue *, void *) throw();
struct GFxValue {
  void *objectInterface;
  unsigned type;
  union {
    void *ptr;
    bool boolean;
  } value;
  void *auxiliary;
  GFxValue(bool b) : objectInterface(0), type(2) { value.boolean = b; }
  bool IsDisplayObject() const { return (type & 0x8f) == 10; }
  bool IsManaged(unsigned bit) const { return ((type >> bit) & 1) != 0; }
  ~GFxValue() {
    if (IsManaged(6)) {
      Value_ObjectInterface_ObjectRelease(objectInterface, this, value.ptr);
    }
  }
};
class ContainerMenuBase {
protected:
  struct Methods {
    void *inherited[30];
    void (*UpdateEncumbranceAndCaps)(ContainerMenuBase *, bool, bool) throw();
    void *listMethods[1];
    void (*UpdateTentativeList)(ContainerMenuBase *, bool) throw();
  } *methods;
  char menuBase[0x18];
  GFxValue menuObj;
  char inventory[0x428 - 0x40];
  ObjectHandle hContainerRef;
  void SetContainerRef(ObjectHandle) throw();
};
class BarterMenu : public ContainerMenuBase {
  char BarteredItems[0x30];
  void *pCapsTransferInfo_mc;
  void *pCapsTransferBackground_mc;
  ObjectHandle hVendorChestRef;
  BSPointerHandle<Actor> hVendorActor;
  __forceinline ObjectHandle GetVendorContainer() const throw() {
    NiPointer<TESObjectREFR> spchest;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(hVendorChestRef,
                                                       spchest);
    return spchest.ptr ? spchest.ptr->GetHandle() : ObjectHandle(hVendorActor);
  }

public:
private:
  unsigned GetInvestableCaps() const throw();
public:
  void CompleteInvestment(unsigned) throw();
};

namespace InvestmentMade {
void NotifyOfInvestmentMade() throw();
}
namespace SendHUDMessage {
void ShowHUDMessage(const char *, const char *, bool, bool) throw();
}

// src: PC_PDB_2019 0x140afa6e0
void BarterMenu::CompleteInvestment(unsigned aNumCaps) throw() {
  NiPointer<Actor> spvendorActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      hVendorActor, spvendorActor);
  if (spvendorActor.ptr) {
    BGSObjectInstance playerInstance(pPlayer, 0);
    BGSObjectInstance vendorInstance(spvendorActor.ptr, 0);
    const ObjectHandle vendorHandle = GetVendorContainer();
    NiPointer<TESObjectREFR> spvendorContainer;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(vendorHandle,
                                                       spvendorContainer);
    SendHUDMessage::ShowHUDMessage(DAT_143730da8, 0, true, true);
    pPlayer->PayGoldToContainer(spvendorContainer.ptr, aNumCaps);
    spvendorContainer->extraList->AddExtraInvestedGold(aNumCaps);
    spvendorContainer->AddChange(0x80000000);
    InvestmentMade::NotifyOfInvestmentMade();
    ObjectHandle hbarterContainer =
        DAT_1458cf080->CreateBarterContainer(spvendorActor.ptr);
    SetContainerRef(hbarterContainer);
    methods->UpdateTentativeList(this, true);
    Value_ObjectInterface_Invoke(menuObj.objectInterface, menuObj.value.ptr, 0,
                  "InvalidateLists", 0, 0, menuObj.IsDisplayObject());
    methods->UpdateEncumbranceAndCaps(this, false, false);
    methods->UpdateEncumbranceAndCaps(this, true, false);
    GFxValue canInvest(GetInvestableCaps() != 0);
    Value_ObjectInterface_SetMember(menuObj.objectInterface, menuObj.value.ptr, "canInvest",
                  canInvest, menuObj.IsDisplayObject());
  }
}
}   // namespace f4m_140afa6e0

// @f4 0x140afd200
// <lambda_f3ce97426037ea9a8f185fc32aebff11>::operator()   bartermenu.cpp:580
namespace f4m_140afd210 {
class ExtraDataList;
class BSExtraData;
class TESBoundObject;
class TESObjectREFR;

template <class T, class U> class BSPointerHandle : public U {
public:
  BSPointerHandle() { this->iBits = 0; }
  BSPointerHandle(const BSPointerHandle &o) { this->iBits = o.iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectHandle;

class TESObjectREFR {
public:
  ObjectHandle GetHandle();
};
class ExtraDataList {
public:
  ObjectHandle GetItemDropper() const;
};

template <class T> class NiPointer {
public:
  T *ptr;
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    uint8_t pad[0x18];
    ExtraDataList *extra;
    uint32_t count;
  };
  const Stack *GetStackAt(unsigned auiIndex) const;
  int GetInventoryValue(unsigned auiStackID, bool abScale) const;
};

struct lambda_f3ce97426037ea9a8f185fc32aebff11;
int lambda_f3ce9742_op_call(const lambda_f3ce97426037ea9a8f185fc32aebff11 *self, uint16_t aStackID);
class ContainerMenuBase {
public:
  class ItemSorter {
  public:
    uint8_t pad[0x3c];
  };
protected:
  static bool GetPlayerOwnsItem(const BGSInventoryItem &arTestItem);
  friend int f4m_140afd210::lambda_f3ce9742_op_call(const lambda_f3ce97426037ea9a8f185fc32aebff11 *self, uint16_t aStackID);
};

class BarterMenuTentativeInventoryUIInterface {
public:
  void AddEntry(const BGSInventoryItem &arItem, ObjectHandle ahRealOwnerRef,
                TESBoundObject *apObj, unsigned aStackID,
                ContainerMenuBase::ItemSorter &arSorter);
  bool RemoveEntry(const BGSInventoryItem &arItem, unsigned aStackID);
};

extern TESObjectREFR *pPlayer;
extern void BSCRC32_GenerateCRC(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);
extern bool BSPointerHandleManagerInterface_GetSmartPointer(const ObjectHandle &aHandle, NiPointer<TESObjectREFR> &out);
extern BSExtraData *ExtraDataList_GetExtraAliasInstanceArray(const ExtraDataList *self);

// Q14: the game passes both owner handles through this inline forwarder (argument load order).
__forceinline void Add(BarterMenuTentativeInventoryUIInterface &arList, const BGSInventoryItem &arItem, const ObjectHandle &ahOwner, TESBoundObject *apObj, unsigned aStackID, ContainerMenuBase::ItemSorter &arSorter) {
  arList.AddEntry(arItem, ahOwner, apObj, aStackID, arSorter);
}
struct CountEntry {
  unsigned key;
  int value;
  CountEntry *next;
};
struct NoOpPreviousValueFunctor {};
struct CountKernel;
extern bool BSTScatterTableKernel_SetAt(CountKernel *self, CountEntry *apTable,
                          unsigned auiHashValue, unsigned const &aKey,
                          int const &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash(CountKernel *self);

struct CountKernel {
  unsigned flags;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIdx;
  CountEntry *sentinel;
  void *allocator;
  CountEntry *entries;
  __forceinline CountEntry *Find(unsigned key) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    CountEntry *match = 0;
    if (entries) {
      CountEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool Get(unsigned key, int &out) {
    CountEntry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      out = e->value;
    return hit;
  }
  static unsigned Hash(unsigned key) {
    unsigned h;
    BSCRC32_GenerateCRC(h, key, 0);
    return h;
  }
  __forceinline void Set(unsigned key, int value) {
    unsigned hashValue = Hash(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt(this, entries, hashValue, key, value, functor))
      BSTScatterTableBase_Rehash(this);
  }
};

// BSTHashMap<unsigned int, int>: 8 bytes before the kernel.
struct CountMap {
  uint64_t pad;
  CountKernel kernel;
  __forceinline void Set(unsigned key, int value) { kernel.Set(key, value); }
  __forceinline bool Get(unsigned key, int &out) { return kernel.Get(key, out); }
};
struct StackCounts {
  CountMap table;
  int total;
};

class BarterMenu {
public:
  uint8_t pad00[0xf0];
  ContainerMenuBase::ItemSorter sellerSorter;
  ContainerMenuBase::ItemSorter playerSorter;
  uint8_t pad168[0x2c0];
  ObjectHandle vendorHandle;
  uint8_t pad42c[0x4c];
  BarterMenuTentativeInventoryUIInterface buyList;
  uint8_t pad479[0x7f];
  BarterMenuTentativeInventoryUIInterface sellList;
};

struct lambda_f3ce97426037ea9a8f185fc32aebff11 {
  BGSInventoryItem *&item;
  StackCounts *&counts;
  bool &removeFromTransfer;
  int &totalWanted;
  int &counter;
  bool &positive;
  BarterMenu *menu;
  bool &usePlayerHandle;
  TESBoundObject *&baseObject;
  bool &buyListChanged;
  bool &sellListChanged;
  NiPointer<TESObjectREFR> &ref;
  BSExtraData *&aliasInstances;
};

// src: PC_PDB_2019 0x140afd210
int lambda_f3ce9742_op_call(const lambda_f3ce97426037ea9a8f185fc32aebff11 *self, uint16_t aStackID) {
  const BGSInventoryItem::Stack *stack = self->item->GetStackAt(aStackID);
  if (stack) {
    int existing = 0;
    self->counts->table.Get(aStackID, existing);
    if (existing != 0 || !self->removeFromTransfer) {
      int remaining = self->totalWanted - abs(self->counter);
      int have = self->removeFromTransfer ? 0 : abs(existing);
      int totalGottenFromStack = stack->count - have;
      if (self->removeFromTransfer) {
        int e = abs(existing);
        if (totalGottenFromStack > e)
          totalGottenFromStack = e;
      }
      if (remaining < totalGottenFromStack)
        totalGottenFromStack = remaining;
      if (!self->positive)
        totalGottenFromStack = -totalGottenFromStack;
      self->counter += totalGottenFromStack;
      int newCount = existing + totalGottenFromStack;
      self->counts->table.Set(aStackID, newCount);
      const BGSInventoryItem &rItem = *self->item;
      int value = rItem.GetInventoryValue(aStackID, false);
      self->counts->total += value * totalGottenFromStack;
      if (newCount > 0) {
        if (!ContainerMenuBase::GetPlayerOwnsItem(*self->item)) {
          ContainerMenuBase::ItemSorter &sorter = self->usePlayerHandle ? self->menu->playerSorter : self->menu->sellerSorter;
          Add(self->menu->buyList, *self->item, self->usePlayerHandle ? pPlayer->GetHandle() : self->menu->vendorHandle, self->baseObject, aStackID, sorter);
          self->buyListChanged = true;
        }
      } else if (self->menu->buyList.RemoveEntry(*self->item, aStackID)) {
        self->buyListChanged = true;
      }
      if (newCount < 0) {
        if (ContainerMenuBase::GetPlayerOwnsItem(*self->item)) {
          ContainerMenuBase::ItemSorter &sorter = self->usePlayerHandle ? self->menu->playerSorter : self->menu->sellerSorter;
          Add(self->menu->sellList, *self->item, self->usePlayerHandle ? pPlayer->GetHandle() : self->menu->vendorHandle, self->baseObject, aStackID, sorter);
          self->sellListChanged = true;
        }
      } else if (self->menu->sellList.RemoveEntry(*self->item, aStackID)) {
        self->sellListChanged = true;
      }
      if (!self->ref.ptr) {
        BSPointerHandleManagerInterface_GetSmartPointer(stack->extra->GetItemDropper(), self->ref);
      }
      if (!self->aliasInstances)
        self->aliasInstances = ExtraDataList_GetExtraAliasInstanceArray(stack->extra);
    }
  }
  return abs(self->counter) != self->totalWanted;
}
}   // namespace f4m_140afd210

// @f4 0x140aff780
// <lambda_398977dde4d210e6651f5186c9f9a1a0>::operator()   inventoryuseruiinterface.h:105
namespace f4m_140aff790 {
class VisitContext;

// src: reasoned name. A list of 16-bit indices kept inline when the flag bit of its capacity word is set.
struct SmallIndexList {
    char unk00[8];
    uint32_t capacityFlags;  // 08
    char unk0C[4];
    union {
        uint16_t local[4];   // 10
        uint16_t* heap;      // 10
    };
    uint32_t size;           // 18

    const uint16_t* data() const
    {
        return (capacityFlags & 0x80000000) ? local : heap;
    }
};

// src: reasoned name. A functor that visits the items whose position is named by the next index of the list.
struct IndexListVisitor {
    SmallIndexList* list;   // 00
    uint32_t* next;         // 08
    uint32_t* position;     // 10
    VisitContext* context;  // 18
};

uint32_t lambda_5ead4c7d_op_call(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t lambda_398977dd_op_call(IndexListVisitor* visitor, void* item)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = lambda_5ead4c7d_op_call(visitor->context, item, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace f4m_140aff790

// @f4 0x140b02540
// BarterMenuTentativeInventoryUIInterface::BarterMenuTentativeInventoryUIInterface
namespace f4m_140b02550 {
void InventoryUserUIInterface_ctor(void* apThis);

void* BarterMenuTentativeInventoryUIInterface_ctor(void* apThis)
{
	InventoryUserUIInterface_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140b02550

// @f4 0x140b029c0
// BarterMenuTentativeInventoryUIInterface::~BarterMenuTentativeInventoryUIInterface
namespace f4m_140b029d0 {
// The BSTArray base destructors are not declared in the shared header yet.
void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);
void BSTArray_Clear(BSTArrayHeapAllocator* heap, bool release);
void BSTEventSource_dtor(void* self);

struct Owner {
    char unknown[0x60];
    BSTArrayHeapAllocator heap; // data and capacity of the array block
    uint32_t count;             // number of elements in the array
};

void BarterMenuTentativeInventoryUIInterface_dtor(Owner* self)
{
    BSTArray_Clear(&self->heap, true);
    BSTArrayBase_dtor(&self->count);
    BSTArrayHeapAllocator_dtor(&self->heap);
    BSTEventSource_dtor(self);
}
}   // namespace f4m_140b029d0

// @f4 0x140b03070
// BarterMenu::`scalar deleting destructor'
namespace f4m_140b03080 {
extern "C" void BarterMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *BarterMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::BarterMenu_scalar_deleting_destructor(unsigned int flag)
{
    BarterMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140b03080

// @f4 0x140b03db0
// UserEvents::QCancel   usereventdefines.h:107
namespace f4m_140b03dc0 {
extern int DAT_145a66d78;
extern unsigned char DAT_145a66d70[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QCancel_2_destroy_CancelStr();

void* UserEvents_QCancel()
{
    if ((DAT_145a66d78 & 1) == 0)
    {
        DAT_145a66d78 = DAT_145a66d78 | 1;
        BSFixedString_ctor(DAT_145a66d70, "Cancel");
        atexit_f(QCancel_2_destroy_CancelStr);
    }
    return DAT_145a66d70;
}
}   // namespace f4m_140b03dc0

// @f4 0x140b03e70
// UserEvents::QL3   usereventdefines.h:133
namespace f4m_140b03e80 {
extern int DAT_145a66d88;
extern unsigned char DAT_145a66d80[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QL3_2_destroy_L3Str();

void* UserEvents_QL3()
{
    if ((DAT_145a66d88 & 1) == 0)
    {
        DAT_145a66d88 = DAT_145a66d88 | 1;
        BSFixedString_ctor(DAT_145a66d80, "L3");
        atexit_f(QL3_2_destroy_L3Str);
    }
    return DAT_145a66d80;
}
}   // namespace f4m_140b03e80

// @f4 0x140b03ee0
// UserEvents::QR3   usereventdefines.h:196
namespace f4m_140b03ef0 {
extern int DAT_145a66da8;
extern unsigned char DAT_145a66da0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QR3_2_destroy_R3Str();

void* UserEvents_QR3()
{
    if ((DAT_145a66da8 & 1) == 0)
    {
        DAT_145a66da8 = DAT_145a66da8 | 1;
        BSFixedString_ctor(DAT_145a66da0, "R3");
        atexit_f(QR3_2_destroy_R3Str);
    }
    return DAT_145a66da0;
}
}   // namespace f4m_140b03ef0

// @f4 0x140b03f40
// UserEvents::QRShoulder   usereventdefines.h:194
namespace f4m_140b03f50 {
extern int DAT_145a66d98;
extern unsigned char DAT_145a66d90[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QRShoulder_2_destroy_RShoulderStr();

void* UserEvents_QRShoulder()
{
    if ((DAT_145a66d98 & 1) == 0)
    {
        DAT_145a66d98 = DAT_145a66d98 | 1;
        BSFixedString_ctor(DAT_145a66d90, "RShoulder");
        atexit_f(QRShoulder_2_destroy_RShoulderStr);
    }
    return DAT_145a66d90;
}
}   // namespace f4m_140b03f50

// @f4 0x140b04070
// UserEvents::QXButton   usereventdefines.h:214
namespace f4m_140b04080 {
extern int DAT_145a66db8;
extern unsigned char DAT_145a66db0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QXButton_2_destroy_XButtonStr();

void* UserEvents_QXButton()
{
    if ((DAT_145a66db8 & 1) == 0)
    {
        DAT_145a66db8 = DAT_145a66db8 | 1;
        BSFixedString_ctor(DAT_145a66db0, "XButton");
        atexit_f(QXButton_2_destroy_XButtonStr);
    }
    return DAT_145a66db0;
}
}   // namespace f4m_140b04080

// @f4 0x140b040d0
// UserEvents::QYButton   usereventdefines.h:215
namespace f4m_140b040e0 {
extern int DAT_145a66dc8;
extern unsigned char DAT_145a66dc0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QYButton_2_destroy_YButtonStr();

void* UserEvents_QYButton()
{
    if ((DAT_145a66dc8 & 1) == 0)
    {
        DAT_145a66dc8 = DAT_145a66dc8 | 1;
        BSFixedString_ctor(DAT_145a66dc0, "YButton");
        atexit_f(QYButton_2_destroy_YButtonStr);
    }
    return DAT_145a66dc0;
}
}   // namespace f4m_140b040e0

// @f4 0x142a828f0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a82900 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a82900()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a82900

// @f4 0x142a82990
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a829a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a829a0

// @f4 0x142a82a90
// `dynamic initializer for 'g_BarterMenuFactory''   bartermenu.cpp:36
namespace f4m_142a82aa0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

struct MenuManager;
typedef void (*MenuCreator)();

void TMenuFactory_CreateMenu();
MenuManager* UI_ctor(unsigned char* storage);
void UI_RegisterMenu(MenuManager* manager, const char* name, MenuCreator creator, int flags);

extern MenuManager* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void init_g_BarterMenuFactory()
{
    MenuManager* manager = DAT_1458d0898;
    if (manager == NULL)
    {
        manager = UI_ctor(DAT_145a66dd0);
        DAT_1458d0898 = manager;
    }
    UI_RegisterMenu(manager, "BarterMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a82aa0

// @f4 0x142bcb9c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bcb9d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bcb9d0

// @f4 0x142bcb9d0
// `UserEvents::QCancel'::`2'::`dynamic atexit destructor for 'CancelStr''
namespace f4m_142bcb9e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66d70;
void BSFixedString_dtor(void *object);

void QCancel_2_destroy_CancelStr() { BSFixedString_dtor(&DAT_145a66d70); }
}   // namespace f4m_142bcb9e0

// @f4 0x142bcb9e0
// `UserEvents::QL3'::`2'::`dynamic atexit destructor for 'L3Str''
namespace f4m_142bcb9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66d80;
void BSFixedString_dtor(void *object);

void QL3_2_destroy_L3Str() { BSFixedString_dtor(&DAT_145a66d80); }
}   // namespace f4m_142bcb9f0

// @f4 0x142bcb9f0
// `UserEvents::QR3'::`2'::`dynamic atexit destructor for 'R3Str''
namespace f4m_142bcba00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66da0;
void BSFixedString_dtor(void *object);

void QR3_2_destroy_R3Str() { BSFixedString_dtor(&DAT_145a66da0); }
}   // namespace f4m_142bcba00

// @f4 0x142bcba00
// `UserEvents::QRShoulder'::`2'::`dynamic atexit destructor for 'RShoulderStr''
namespace f4m_142bcba10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66d90;
void BSFixedString_dtor(void *object);

void QRShoulder_2_destroy_RShoulderStr() { BSFixedString_dtor(&DAT_145a66d90); }
}   // namespace f4m_142bcba10

// @f4 0x142bcba10
// `UserEvents::QXButton'::`2'::`dynamic atexit destructor for 'XButtonStr''
namespace f4m_142bcba20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66db0;
void BSFixedString_dtor(void *object);

void QXButton_2_destroy_XButtonStr() { BSFixedString_dtor(&DAT_145a66db0); }
}   // namespace f4m_142bcba20

// @f4 0x142bcba20
// `UserEvents::QYButton'::`2'::`dynamic atexit destructor for 'YButtonStr''
namespace f4m_142bcba30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66dc0;
void BSFixedString_dtor(void *object);

void QYButton_2_destroy_YButtonStr() { BSFixedString_dtor(&DAT_145a66dc0); }
}   // namespace f4m_142bcba30
