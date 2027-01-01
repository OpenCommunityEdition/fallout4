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

// @f4 0x140af96e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140af96f0 {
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
}   // namespace f4m_140af96f0

// @f4 0x140af9730
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140af9740 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140af9740 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140af9740 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140af9740* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140af9740* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140af9740** item)
{
    EntryManager140af9740* manager = DAT_1458cd0a0;
    Entry140af9740* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140af9740

// @f4 0x140af9780
// OpenBarterMenuMessage::OpenBarterMenuMessage   bartermenu.cpp:43
namespace f4m_140af9790 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
};

extern void* DAT_142d1a770[];
void UIMessage_ctor();
void Actor_GetActorHandle(unsigned __int64, void*);

Object* OpenBarterMenuMessage_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	UIMessage_ctor();
	apThis->pVtable = DAT_142d1a770;
	Actor_GetActorHandle(auiArg1, &apThis->k18);
	return apThis;
}
}   // namespace f4m_140af9790

// @f4 0x140af97e0
// OpenBarterMenuMessage::GetBarterRef   bartermenu.cpp:53
namespace f4m_140af97f0 {
// src: reasoned name. What virtual slot 2 returns: the value read at +0x18.
struct ReportedRecord {
    char unk00[0x18];
    uint32_t value;  // 18
};

// src: reasoned name. An object whose virtual slot 2 returns its record.
class RecordSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual ReportedRecord* GetRecord();  // 02 (reasoned name)
};

// src: reasoned name. A 32-bit value handed back.
struct ReportedValue {
    uint32_t value;  // 00
};

// src: reasoned name (a getter returning a small struct). The value of the source's record.
ReportedValue* OpenBarterMenuMessage_GetBarterRef(ReportedValue* result, RecordSource* source)
{
    result->value = source->GetRecord()->value;
    return result;
}
}   // namespace f4m_140af97f0

// @f4 0x140af9fb0
// BarterMenu::ClearTradingData   bartermenu.cpp:720
namespace f4m_140af9fc0 {
extern unsigned char g_142d1a928[]; // Message vtable
extern unsigned char g_1438cc980[]; // memory manager
extern unsigned char g_1438cce00[]; // int memory manager init state (2 = ready)
extern unsigned char g_1438cce04[]; // int default message type
extern unsigned char g_1458d0ac8[]; // __int64 message queue
extern unsigned char g_145aa4390[]; // int first message type
extern unsigned char g_145adc590[]; // bool flag cleared on reset

struct Item {
    __int64 f00;
    char body[0x08];    // +0x08
};
struct Slot {
    __int64 f00;        // +0x00
    Item* item;         // +0x08
    __int64 used;       // +0x10
};
struct MessageVtbl {
    void (*Destroy)(__int64 self, int flags); // +0x00
};
struct Message {
    MessageVtbl* vtbl;  // +0x00
    char pad08[0x10];
    int type;           // +0x18
    int pad1C;
    __int64 data;       // +0x20
};
struct Manager {
    char pad000[0x1A0];
    char listA[0x80];       // +0x1A0
    char listB[0x208];      // +0x220
    int secondType;         // +0x428
    char pad42C[0x10];
    unsigned int slotCount; // +0x43C
    unsigned int countA;    // +0x440
    unsigned int countB;    // +0x444
    char pad448[0x10];
    Slot* slots;            // +0x458
    char pad460[0x18];
    char mapA[0x80];        // +0x478
    char mapB[0x08];        // +0x4F8
};

void InventoryInterface_Handle_dtor(Slot* slot);
void InventoryUserUIInterface_ClearEntries(void* map);
void InventoryUserUIInterface_QueueListUpdate(void* list);
void UIMessageQueue_AddMessage(__int64 queue, __int64 sender, int kind, Message** message);
void BSTScatterTableBase_dtor(void* body);
void* MemoryManager_Allocate(void* heap, int size, int align, int flags);
void MemoryManager_Deallocate(void* heap, void* p, int flags);
void MemoryManager_UpdateInitState(void* heap, void* state);
__int64 InterfaceStrings_QBarterMenu();
void UIMessage_ctor(Message* message);

inline void EnsureHeap()
{
    if (*(int*)g_1438cce00 != 2)
        MemoryManager_UpdateInitState(g_1438cc980, g_1438cce00);
}

__forceinline Message* NewMessage() // Q14: cl will not inline it twice on its own
{
    EnsureHeap();
    void* mem = MemoryManager_Allocate(g_1438cc980, 40, 0, 0);
    Message* m;
    if (mem) {
        m = (Message*)mem;
        UIMessage_ctor(m);
        m->vtbl = (MessageVtbl*)g_142d1a928;
        m->type = *(int*)g_1438cce04;
        m->data = 0;
    } else {
        m = 0;
    }
    return m;
}

void BarterMenu_ClearTradingData(Manager* selfArg)
{
    Manager* self = selfArg; // Q14: copying the parameter frees its home slot for the message locals

    Slot* slot = self->slots;
    if (slot) {
        unsigned int n = self->slotCount;
        while (n != 0) {
            --n;
            if (slot->used) {
                Item* item = slot->item;
                if (item) {
                    BSTScatterTableBase_dtor(item->body);
                    EnsureHeap();
                    MemoryManager_Deallocate(g_1438cc980, item, 0);
                }
                slot->used = 0;
                InventoryInterface_Handle_dtor(slot);
            }
            ++slot;
        }
    } else {
        self->slotCount = 0;
    }

    unsigned int count = self->slotCount;
    self->countA = count;
    self->countB = count;
    InventoryUserUIInterface_ClearEntries(self->mapB);
    InventoryUserUIInterface_ClearEntries(self->mapA);
    InventoryUserUIInterface_QueueListUpdate(self->listA);
    InventoryUserUIInterface_QueueListUpdate(self->listB);
    *(unsigned char*)g_145adc590 = 0;

    Message* first = NewMessage();
    int firstType = *(int*)g_145aa4390;
    Message* toDestroy;
    {   // Q14: address-taken locals live in a block that ends before the final call
        Message* secondRef;
        Message* firstRef;
        firstRef = first;
        first->type = firstType;
        __int64 queue = *(__int64*)g_1458d0ac8;
        UIMessageQueue_AddMessage(queue, InterfaceStrings_QBarterMenu(), 7, &firstRef);

        Message* second = NewMessage();
        int secondType = self->secondType;
        secondRef = second;
        second->type = secondType;
        queue = *(__int64*)g_1458d0ac8;
        UIMessageQueue_AddMessage(queue, InterfaceStrings_QBarterMenu(), 7, &secondRef);
        if (secondRef)
            secondRef->vtbl->Destroy((__int64)secondRef, 1);
        toDestroy = firstRef;
    }
    if (toDestroy)
        toDestroy->vtbl->Destroy((__int64)toDestroy, 1); // Q14: tail call through a vtable function pointer with an integer argument
}
}   // namespace f4m_140af9fc0

// @f4 0x140afa210
// BarterMenu::CompleteTrade   bartermenu.cpp:739
namespace f4m_140afa220 {
class TESForm;
class TESContainer;
class Actor;
class TESObjectREFR;
class BarterMenu;
class BSReadWriteLock;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *) throw();
class BSReadWriteLock {
public:
  void Lock() { BSReadWriteLock_LockForRead(this); }
  void Unlock() { BSReadWriteLock_UnlockRead(this); }
  unsigned thread, count;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void IncRef() { _InterlockedIncrement(&refCount); }
  void DecRef() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};
template <int Bits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle(unsigned n) : handle(n) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : protected H {
public:
  BSPointerHandle(unsigned n) : H(n) {}
  BSPointerHandle(const BSPointerHandle &other) : H(other.handle) {}
  template <class U>
  BSPointerHandle(const BSPointerHandle<U, H> &other) : H(other.id()) {}
  unsigned id() const { return this->handle; }
};
typedef BSPointerHandle<TESObjectREFR> ObjectHandle;
class BGSInventoryItem {
public:
  TESForm *object;
  void *stackData;
};
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}
struct StackVisitor {
  int &capsOwedByPlayer;
  unsigned &stackID;
};
extern BSContainer::ForEachResult BGSInventoryItem_ForEachStack(BGSInventoryItem *,
                                                const StackVisitor &) throw();

template <class Visitor> struct BaseInventoryVisitor {
  BGSInventoryItem &scratch;
  Visitor &visit;
};
extern BSContainer::ForEachResult TESContainer_ForEachContainerObject(TESContainer *,
                                                const void *) throw();
extern BGSInventoryItem &BGSInventoryItem_GetScratchItem() throw();
extern TESContainer *TESObjectREFR_HasContainer(const TESObjectREFR *) throw();
struct BGSInventoryItemIterator {
  BGSInventoryItem *current;
  BGSInventoryItemIterator(BGSInventoryItem *item) : current(item) {}
  BGSInventoryItem &operator*() const { return *current; }
  BGSInventoryItemIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BGSInventoryItemIterator &other) const {
    return current != other.current;
  }
};
struct BGSInventoryList {
  char events[0x58];
  struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    BGSInventoryItem *begin() const {
      BGSInventoryItem *first = 0;
      if (size)
        first = static_cast<BGSInventoryItem *>(data);
      return first;
    }
    BGSInventoryItem *end() const {
      BGSInventoryItem *last = 0;
      if (size)
        last = static_cast<BGSInventoryItem *>(data) + size;
      return last;
    }
  } data;
  unsigned owner, flags;
  BSReadWriteLock lock;
  template <class Visitor> __forceinline void ForEach(Visitor &visit) {
    BSAutoLock<BSReadWriteLock> guard(lock);
    BGSInventoryItemIterator first = data.begin();
    BGSInventoryItemIterator last = data.end();
    for (; first != last; ++first) {
      if (visit(*first) != BSContainer::kContinue)
        break;
    }
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0xf8 - 0x30];
  BGSInventoryList *inventoryList;
  ObjectHandle GetHandle() throw();
  void SetItemOriginalReference(ObjectHandle, bool, TESForm *) throw();
  template <class Visitor>
  __forceinline void ForEachInventoryItem(const Visitor &visit,
                                          bool useBase = true) const throw() {
    BGSInventoryList *list = inventoryList;
    if (list) {
      list->ForEach(visit);
    } else if (useBase) {
      TESContainer *container = TESObjectREFR_HasContainer(this);
      if (container) {
        BaseInventoryVisitor<const Visitor> visitor = {BGSInventoryItem_GetScratchItem(), visit};
        TESContainer_ForEachContainerObject(container, &visitor);
      }
    }
  }
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRef();
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRef();
  }
};
class PlayerCharacter : public Actor {
public:
  class ScopedInventoryChangeMessageContext {
    bool suppressMessages, suppressAudio;

  public:
    ScopedInventoryChangeMessageContext(bool, bool) throw();
    ~ScopedInventoryChangeMessageContext() throw();
  };
};
class TESDataHandler {
public:
  ObjectHandle CreateBarterContainer(TESObjectREFR *) throw();
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer(const ObjectHandle &, TESObjectREFR *&) throw();
extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(BSPointerHandle<Actor> &, NiPointer<Actor> &) throw();
extern int BarterMenu_GetCapsOwedByPlayer(const BarterMenu *) throw();
extern TESForm *TESForm_GetFormByNumericID(unsigned) throw();
extern void TESObjectREFR_PayGoldToContainer(TESObjectREFR *, TESObjectREFR *, int) throw();
extern void BarterMenu_ClearTradingData(BarterMenu *) throw();
extern unsigned BarterMenu_GetInvestableCaps(const BarterMenu *) throw();
extern void UIUtils_PlayMenuSound(const char *) throw();
extern PlayerCharacter *pPlayer;
extern TESObjectREFR *TESDataHandler_spBarterContainer;
extern bool InventoryUpdateData_bSuppressInventoryUpdateMessages;
extern unsigned BSUntypedPointerHandle_hNull;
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
      objectInterface = 0;
    }
    type = 0;
  }
};
class ContainerMenuBase {
protected:
  struct Methods {
    void *inherited[32];
    void (*UpdateTentativeList)(ContainerMenuBase *, bool) throw();
  } *methods;
  char menuBase[0x18];
  GFxValue menuObj;
  char inventory[0x428 - 0x40];
  ObjectHandle hContainerRef;
  void SetContainerRef(ObjectHandle) throw();
};
struct ItemBarterData;
struct BarterEntry {
  unsigned key;
  ItemBarterData *value;
  BarterEntry *next;
};
struct TradeVisitor {
  NiPointer<Actor> &vendor;
  NiPointer<TESObjectREFR> &barterContainer;
  NiPointer<TESObjectREFR> &vendorContainer;
};
extern BSContainer::ForEachResult
lambda_87787bd6_op_call(const TradeVisitor *, const unsigned &, ItemBarterData *) throw();
struct BarterIterator {
  enum Position { First, End };
  BarterIterator(BarterEntry *entries, unsigned capacity, Position position);
  BarterEntry *entry;
  BarterEntry *limit;
  bool atOccupiedOrEnd() const { return entry >= limit || entry->next != 0; }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  BarterIterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  BarterEntry *operator->() const { return entry; }
  bool operator!=(const BarterIterator &other) const {
    return entry != other.entry;
  }
};
inline BarterIterator::BarterIterator(BarterEntry *table, unsigned cap,
                                      Position position)
    : entry(0), limit(0) {
  if (position == First) {
    if (table) {
      limit = table + cap;
      entry = table;
      skip();
    }
  } else {
    entry = table ? table + cap : 0;
    limit = entry;
  }
}

struct BarterMap {
  void *mapState;
  unsigned flags, capacity, freeCount, freeIndex;
  void *sentinel;
  void *allocator;
  BarterEntry *entries;
  __forceinline void ForEach(const TradeVisitor &visit) const {
    BarterIterator entry(entries, capacity, BarterIterator::First);
    BarterIterator end(entries, capacity, BarterIterator::End);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != end && result == BSContainer::kContinue) {
      result = lambda_87787bd6_op_call(&visit, entry->key, entry->value);
      ++entry;
    }
  }
};
class BarterMenu : public ContainerMenuBase {
  BarterMap BarteredItems;
  void *pCapsTransferInfo_mc;
  void *pCapsTransferBackground_mc;
  ObjectHandle hVendorChestRef;
  BSPointerHandle<Actor> hVendorActor;
  __forceinline ObjectHandle GetVendorContainer() const throw() {
    TESObjectREFR *resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(hVendorChestRef, resolved);
    NiPointer<TESObjectREFR> spchest;
    spchest.ptr = resolved;
    return spchest.ptr ? spchest.ptr->GetHandle() : ObjectHandle(hVendorActor);
  }

public:
  void CompleteTrade() throw();
};

// src: PC_PDB_2019 0x140afa220
void BarterMenu::CompleteTrade() throw() {
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(
      true, false);
  ObjectHandle vendorHandle = GetVendorContainer();
  NiPointer<TESObjectREFR> spvendorContainer;
  BSPointerHandleManagerInterface_GetSmartPointer(vendorHandle, spvendorContainer.ptr);
  NiPointer<TESObjectREFR> spbarterContainer;
  BSPointerHandleManagerInterface_GetSmartPointer(hContainerRef, spbarterContainer.ptr);
  NiPointer<Actor> spvendor;
  BSPointerHandleManagerInterface_GetSmartPointer_2(hVendorActor, spvendor);
  InventoryUpdateData_bSuppressInventoryUpdateMessages = true;
  TradeVisitor transfer = {spvendor, spbarterContainer, spvendorContainer};
  BarteredItems.ForEach(transfer);
  int capsOwedByPlayer = BarterMenu_GetCapsOwedByPlayer(this);
  TESForm *pgoldForm = TESForm_GetFormByNumericID(15);
  if (capsOwedByPlayer > 0) {
    TESObjectREFR_PayGoldToContainer(pPlayer, spvendorContainer.ptr, capsOwedByPlayer);
  } else {
    NiPointer<TESObjectREFR> container(TESDataHandler_spBarterContainer);
    container.ptr->ForEachInventoryItem(
        [&](BGSInventoryItem &item) -> BSContainer::ForEachResult {
          if (item.object == pgoldForm) {
            unsigned stackID = 0;
            StackVisitor stacks = {capsOwedByPlayer, stackID};
            BGSInventoryItem_ForEachStack(&item, stacks);
          }
          return BSContainer::kContinue;
        });
    TESObjectREFR_PayGoldToContainer(spvendorContainer.ptr, pPlayer, -capsOwedByPlayer);
  }
  pPlayer->SetItemOriginalReference(ObjectHandle(BSUntypedPointerHandle_hNull), true,
                                          pgoldForm);
  BarterMenu_ClearTradingData(this);
  ObjectHandle hbarterContainer =
      DAT_1458cf080->CreateBarterContainer(spvendor.ptr);
  SetContainerRef(hbarterContainer);
  methods->UpdateTentativeList(this, true);
  Value_ObjectInterface_Invoke(menuObj.objectInterface, menuObj.value.ptr, 0,
                "InvalidateLists", 0, 0, menuObj.IsDisplayObject());
  {
    GFxValue canInvest(BarterMenu_GetInvestableCaps(this) != 0);
    Value_ObjectInterface_SetMember(menuObj.objectInterface, menuObj.value.ptr, "canInvest",
                  canInvest, menuObj.IsDisplayObject());
  }
  UIUtils_PlayMenuSound("ITMBarter");
}
}   // namespace f4m_140afa220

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

// @f4 0x140afbb70
// BarterMenu::GetDisplayBarterValues   bartermenu.cpp:1041
namespace f4m_140afbb80 {
class BarterMenu;

bool BarterMenu_GetDisplayBarterValues(const BarterMenu*)
{
    return true;
}
}   // namespace f4m_140afbb80

// @f4 0x140afbb80
// BarterMenu::GetInventoryItemByListIndex   bartermenu.cpp:949
namespace f4m_140afbb90 {
struct BarterMenu
{
    uint8_t pad0[0x200];
    void* m200;
    uint8_t pad208[0x8];
    unsigned int m210;
    uint8_t pad214[0x4];
    unsigned char m218;
    uint8_t pad219[0x67];
    void* m280;
    uint8_t pad288[0x8];
    unsigned int m290;
    uint8_t pad294[0x4];
    unsigned char m298;
    uint8_t pad299[0x23f];
    void* m4d8;
    uint8_t pad4e0[0x8];
    unsigned int m4e8;
    uint8_t pad4ec[0x4];
    unsigned char m4f0;
    uint8_t pad4f1[0x67];
    void* m558;
    uint8_t pad560[0x8];
    unsigned int m568;
    uint8_t pad56c[0x4];
    unsigned char m570;
};

extern uint8_t InventoryUserUIInterface_INVALID_ENTRY;

void* BarterMenu_GetInventoryItemByListIndex(BarterMenu* apThis, unsigned char aInContainer, int aIndex)
{
    int value;
    if (aInContainer != 0)
    {
        value = apThis->m568;
    }
    else
    {
        value = apThis->m4e8;
    }
    if ((unsigned int)aIndex < (unsigned int)value)
    {
        if (aInContainer != 0)
        {
            if (apThis->m570 == 0)
            {
                if (aIndex >= 0)
                {
                    if ((unsigned int)aIndex < apThis->m568)
                    {
                        return (uint8_t*)apThis->m558 + (((unsigned __int64)(unsigned int)aIndex) << 5);
                    }
                }
            }
        }
        else
        {
            if (apThis->m4f0 == 0)
            {
                if (aIndex >= 0)
                {
                    if ((unsigned int)aIndex < apThis->m4e8)
                    {
                        return (uint8_t*)apThis->m4d8 + (((unsigned __int64)(unsigned int)aIndex) << 5);
                    }
                }
            }
        }
    }
    else
    {
        aIndex -= value;
        if (aInContainer != 0)
        {
            if (apThis->m298 == 0)
            {
                if (aIndex >= 0)
                {
                    if ((unsigned int)aIndex < apThis->m290)
                    {
                        return (uint8_t*)apThis->m280 + (((unsigned __int64)(unsigned int)aIndex) << 5);
                    }
                }
            }
        }
        else
        {
            if (apThis->m218 == 0)
            {
                if (aIndex >= 0)
                {
                    if ((unsigned int)aIndex < apThis->m210)
                    {
                        return (uint8_t*)apThis->m200 + (((unsigned __int64)(unsigned int)aIndex) << 5);
                    }
                }
            }
        }
    }
    return &InventoryUserUIInterface_INVALID_ENTRY;
}
}   // namespace f4m_140afbb90

// @f4 0x140afbc60
// BarterMenu::GetItemValue   bartermenu.cpp:1222
namespace f4m_140afbc70 {
struct InventoryHandle;

struct InventoryQueryInterface
{
    void (*unused[27])();
    const InventoryHandle* (*getItemByListIndex)(void* self, bool fromContainer, unsigned int itemId);
};

struct InventoryHandle
{
    void* owner;
    unsigned int flags;
    union
    {
        unsigned short inlineIndex;
        unsigned short* externalIndex;
    };

    const unsigned short* GetIndexPtr() const
    {
        if ((flags & 0x80000000u) != 0)
            return &inlineIndex;
        return externalIndex;
    }
};

struct InventoryQuery
{
    InventoryQueryInterface* dispatch;

    unsigned int BarterMenu_GetItemValue(unsigned int itemId, bool fromContainer);
};

extern "C" {
extern unsigned __int64 DAT_1458d4980;
void* BGSInventoryInterface_RequestInventoryItem(unsigned __int64 singleton, const InventoryHandle& handle);
bool ContainerMenuBase_GetPlayerOwnsItem(void* item);
void GamePlayFormulas_SetBarterSelling(bool owns);
unsigned int BGSInventoryItem_GetInventoryValue(void* item, unsigned int index, bool includeCount);
}

unsigned int InventoryQuery::BarterMenu_GetItemValue(unsigned int itemId, bool fromContainer)
{
    // BarterMenu::GetItemValue  // src: PDB 1.10.155
    const InventoryHandle* handle = dispatch->getItemByListIndex(this, fromContainer, itemId);
    if (handle != nullptr)
    {
        void* item = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, *handle);
        if (item != nullptr)
        {
            GamePlayFormulas_SetBarterSelling(ContainerMenuBase_GetPlayerOwnsItem(item));
            return BGSInventoryItem_GetInventoryValue(item, *handle->GetIndexPtr(), false);
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140afbc70

// @f4 0x140afbe80
// BarterMenu::SetMenuSuppressed   bartermenu.cpp:1251
namespace f4m_140afbe90 {
struct BarterMenuMovie;
struct BarterMenuView {
    char base[0x468];
    BarterMenuMovie* movie;
};

extern void ContainerMenuBase_SetMenuSuppressed(BarterMenuView*, bool);
extern void BSGFxShaderFXTarget_SetBackgroundEnabled(BarterMenuMovie*, bool);

void BarterMenu_SetMenuSuppressed(BarterMenuView* menu, bool suppressInput)
{
    ContainerMenuBase_SetMenuSuppressed(menu, suppressInput);
    BSGFxShaderFXTarget_SetBackgroundEnabled(menu->movie, !suppressInput);
}
}   // namespace f4m_140afbe90

// @f4 0x140afc040
// BarterMenu::UpdateList   bartermenu.cpp:1072
namespace f4m_140afc050 {
class TESBoundObject;
class HandleManager;

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct HandleEntry {
    uint32_t uiFlags;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOut) throw();
};

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T>& arOut) throw() {
    uint32_t handle = arHandle.iBits;
    if (handle != 0) {
        uint32_t index = handle & 0x1FFFFF;
        uint32_t age = handle & 0x3E00000;
        HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        T* obj = entry.pObject ? static_cast<T*>(static_cast<TESObjectREFR*>(entry.pObject)) : 0;
        arOut = obj;
        if ((entry.uiFlags & (1u << 26)) && (entry.uiFlags & 0x3E00000) == age &&
            (arOut.m_pObject->m_uiRefCount >> 11) == index) {
            return arOut.m_pObject != 0;
        }
        arHandle.iBits = 0;
        arOut = 0;
    } else {
        arOut = 0;
    }
    return arOut.m_pObject != 0;
}

namespace GamePlayFormulas {
    void SetBarterSelling(bool abSelling) throw();
}

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const throw();
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj) throw();
        void ObjectRelease(Value* pval, void* pdata) throw();
    };

    enum ValueTypeControl {
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_DisplayObject = 0x0A
    };

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}

    ~Value() throw() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    bool GetMember(const char* name, Value* pval) const throw() {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs) throw() {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        void* pData;
        uint64_t raw;
    } mValue;
    uint64_t DataAux;
};

}
}

namespace InventoryInterface {
    class Handle {
    public:
        uint32_t uiID;
    };
}

struct InventoryUserUIInterfaceEntry {
    uint64_t fields[4];
};

class InventoryUserUIInterface {
public:
    uint64_t baseFields[12];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;
    uint8_t tailFlags[7];
};

struct BarterMenuTentativeInventoryUIInterface : public InventoryUserUIInterface {
    const InventoryUserUIInterfaceEntry* begin() const {
        const InventoryUserUIInterfaceEntry* p = 0;
        if (StackedEntriesA.size) {
            p = static_cast<const InventoryUserUIInterfaceEntry*>(StackedEntriesA.data);
        }
        return p;
    }

    const InventoryUserUIInterfaceEntry* end() const {
        return !StackedEntriesA.size ? 0 : static_cast<const InventoryUserUIInterfaceEntry*>(StackedEntriesA.data) + StackedEntriesA.size;
    }

    struct Iterator {
        Iterator() : pCur(0) {}
        explicit Iterator(const InventoryUserUIInterfaceEntry* apCur) : pCur(apCur) {}
        Iterator& operator=(const Iterator& arOther)
        {
            if (this != &arOther)
                pCur = arOther.pCur;
            return *this;
        }
        Iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const Iterator& arOther) const { return pCur != arOther.pCur; }
        const InventoryUserUIInterfaceEntry& operator*() const { return *pCur; }
        const InventoryUserUIInterfaceEntry* pCur;
    };
    Iterator Begin() const { return Iterator(begin()); }
    Iterator End() const { return Iterator(end()); }
    template <class Func>
    void ForEachEntry(Func& aFunc) const {
        Iterator it;
        it = Begin();
        Iterator last;
        last = End();
        for (; it != last; ++it) {
            if (bEntriesInvalid) {
                break;
            }
            if (!aFunc(*it)) {
                break;
            }
        }
    }
};

struct BGSInventoryItem;

class ContainerMenuBase {
public:
    class IValidFunc {
    public:
        IValidFunc(
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwnerRef,
            ContainerMenuBase& arMenu)
            : hOwnerRef(ahOwnerRef), pMenu(&arMenu) {}

        virtual bool operator()(const BGSInventoryItem& arItem, uint32_t auiStackIndex) const = 0;

        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwnerRef;
        ContainerMenuBase* pMenu;
    };

    virtual ~ContainerMenuBase();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void UpdateEncumbranceAndCaps(bool abInContainer, int aiCapsDelta) throw();
    virtual void Slot31();
    virtual void UpdateList(bool abInContainer);

protected:
    void UpdateList_Helper(
        InventoryUserUIInterface& arInv,
        BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arBoundObjs,
        Scaleform::GFx::Value& arListArray,
        IValidFunc& arValidFunc,
        bool abInContainer) throw();

    uint64_t menuHeader[3];
    Scaleform::GFx::Value MenuObj;
    uint64_t menuState[44];
    InventoryUserUIInterface PlayerInv;
    InventoryUserUIInterface ContainerInv;
    uint64_t containerState[40];
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> PlayerInvBoundObjs;
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> ContainerInvBoundObjs;
    uint64_t refState[3];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainerRef;
    uint32_t containerTail;
};

template <class Key, class Value>
class BarterItemMap {
public:
    struct Entry {
        Key first;
        Value second;
        Entry* pNext;
    };

    struct Iterator {
        Entry* pCur;
        Entry* pEnd;

        static bool IsEmptySlot(const Entry* apCur, const Entry* apEnd) { return apCur < apEnd && apCur->pNext == 0; }

        void Seek() {
            do {
                ++pCur;
            } while (pCur < pEnd && pCur->pNext == 0);
        }

        Iterator& operator++() {
            Seek();
            return *this;
        }

        bool operator!=(const Iterator& rhs) const { return pCur != rhs.pCur; }
        Entry* operator->() const { return pCur; }
    };

    Iterator Begin() {
        Entry* pFirst = 0;
        Entry* pLast = 0;
        if (pEntries) {
            pFirst = pEntries;
            pLast = pEntries + uiSize;
            while (Iterator::IsEmptySlot(pFirst, pLast))
                ++pFirst;
        }
        Iterator it;
        it.pCur = pFirst;
        it.pEnd = pLast;
        return it;
    }

    Iterator End() {
        Iterator it;
        it.pCur = pEntries ? pEntries + uiSize : 0;
        it.pEnd = it.pCur;
        return it;
    }

    uint32_t mapHeader[3];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    const Entry* pSentinel;
    uint64_t allocatorState;
    Entry* pEntries;
};

class BarterMenu : public ContainerMenuBase {
public:
    struct ItemBarterData;

private:
    void UpdateBarterPropertiesOnList(const InventoryInterface::Handle& arHandle, const ItemBarterData* apData) throw();
    virtual void UpdateList(bool abInContainer) throw();

    BarterItemMap<const InventoryInterface::Handle, ItemBarterData*> BarteredItems;
    void* pCapsTransferInfo_mc;
    void* pCapsTransferBackground_mc;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hVendorChestRef;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hVendorActor;
    BarterMenuTentativeInventoryUIInterface PlayerTentativeInv;
    BarterMenuTentativeInventoryUIInterface ContainerTentativeInv;
    bool ConfirmingTrade;
};

namespace nsBarterMenu {

class ValidFunc : public ContainerMenuBase::IValidFunc {
public:
    ValidFunc(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwnerRef,
        BarterMenu& arMenu,
        Actor* apVendorActor)
        : IValidFunc(ahOwnerRef, arMenu), pVendorActor(apVendorActor) {}

    virtual bool operator()(const BGSInventoryItem& arItem, uint32_t auiStackIndex) const;

    Actor* pVendorActor;
};

}

extern TESObjectREFR* pPlayer;
extern "C" BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* TESObjectREFR_GetHandle(
    TESObjectREFR* apThis,
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apOut) throw();
extern "C" int lambda_b0379038_op_call(const void* apClosure, const InventoryUserUIInterfaceEntry* apEntry) throw();
extern "C" int lambda_e3a3b7fb_op_call(const void* apClosure, const InventoryUserUIInterfaceEntry* apEntry) throw();

struct ContainerTentativeVisitor {
    BarterMenu* pMenu;
    uint32_t* pIndex;
    Scaleform::GFx::Value* pListArray;

    int operator()(const InventoryUserUIInterfaceEntry& arEntry) const throw() {
        return lambda_b0379038_op_call(this, &arEntry);
    }
};

struct PlayerTentativeVisitor {
    BarterMenu* pMenu;
    uint32_t* pIndex;
    Scaleform::GFx::Value* pListArray;

    int operator()(const InventoryUserUIInterfaceEntry& arEntry) const throw() {
        return lambda_e3a3b7fb_op_call(this, &arEntry);
    }
};

// src: PC_PDB_2019 0x140afc050
void BarterMenu::UpdateList(bool abInContainer) throw() {
    Scaleform::GFx::Value listArray;
    NiPointer<Actor> spvendorActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hVendorActor, spvendorActor);

    if (abInContainer) {
        nsBarterMenu::ValidFunc containerValidFunc(hContainerRef, *this, spvendorActor);
        GamePlayFormulas::SetBarterSelling(false);
        MenuObj.GetMember("containerListArray", &listArray);
        UpdateList_Helper(ContainerInv, ContainerInvBoundObjs, listArray, containerValidFunc, true);

        uint32_t i = 0;
        ContainerTentativeVisitor visitor = { this, &i, &listArray };
        ContainerTentativeInv.ForEachEntry(visitor);
    } else {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hplayerRef;
        TESObjectREFR_GetHandle(pPlayer, &hplayerRef);
        nsBarterMenu::ValidFunc playerValidFunc(hplayerRef, *this, spvendorActor);
        GamePlayFormulas::SetBarterSelling(true);
        MenuObj.GetMember("playerListArray", &listArray);
        UpdateList_Helper(PlayerInv, PlayerInvBoundObjs, listArray, playerValidFunc, false);

        uint32_t i = 0;
        PlayerTentativeVisitor visitor = { this, &i, &listArray };
        PlayerTentativeInv.ForEachEntry(visitor);
    }

    BarterItemMap<const InventoryInterface::Handle, ItemBarterData*>::Iterator it = BarteredItems.Begin();
    BarterItemMap<const InventoryInterface::Handle, ItemBarterData*>::Iterator end = BarteredItems.End();
    for (; it != end; ++it) {
        UpdateBarterPropertiesOnList(it->first, it->second);
    }

    MenuObj.Invoke("InvalidateLists", 0, 0, 0);
    UpdateEncumbranceAndCaps(abInContainer, 0);
}
}   // namespace f4m_140afc050

// @f4 0x140afc3b0
// BarterMenu::GetCapsOwedByPlayer   bartermenu.cpp:1239
namespace f4m_140afc3c0 {
struct InventoryHandle
{
    unsigned __int64 value;
};

struct ItemBarterData
{
    char pad0[0x30];
    unsigned int CapsOwedByPlayer;
};

struct BarterEntry
{
    InventoryHandle key;
    ItemBarterData* value;
    BarterEntry* pNext;
};

struct BarterMenu
{
    char pad0[0x43c];
    unsigned int uiSize;
    char pad1[0x18];
    BarterEntry* pTable;
};

static bool IsEmptyEntry(const BarterEntry* cur, const BarterEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

unsigned int BarterMenu_GetCapsOwedByPlayer(BarterMenu* self)
{
    unsigned int caps = 0;
    BarterEntry* entry = nullptr;
    BarterEntry* end = nullptr;

    if (self->pTable != nullptr)
    {
        end = &self->pTable[self->uiSize];
        entry = self->pTable;
        while (IsEmptyEntry(entry, end))
            ++entry;
    }

    BarterEntry* stop = (self->pTable != nullptr) ? &self->pTable[self->uiSize] : nullptr;

    while (entry != stop)
    {
        caps += entry->value->CapsOwedByPlayer;
        do
            ++entry;
        while (entry < end && entry->pNext == nullptr);
    }

    return caps;
}
}   // namespace f4m_140afc3c0

// @f4 0x140afce10
// <lambda_b5127cd9798e71dbb7800470c1e5e339>::operator()   aiprocess.h:1380
namespace f4m_140afce20 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_b5127cd9_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140afce20

// @f4 0x140afce40
// <lambda_3158688991375950bff0d6a1104de42c>::operator()   aiprocess.h:1395
namespace f4m_140afce50 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_31586889_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140afce50

// @f4 0x140afce80
// <lambda_d7954a8b260a92532806337dfe84045a>::operator()   bartermenu.cpp:77
namespace f4m_140afce90 {
// addr: 0x140afce90
// src: PC_PDB_2019 0x140afce90
// src: reasoned from disassembly
class TESForm;
struct ExtraDataListBase_140afce90 { char pad[8]; };
class ExtraDataList : public ExtraDataListBase_140afce90 { public: TESForm* GetOwner() const; };
struct Stack_140afce90 { char pad[0x10]; Stack_140afce90* next; ExtraDataList* extra; };
struct PlayerBase_140afce90 { char pad[8]; };
class PlayerCharacter : public PlayerBase_140afce90 { public: bool IsFriendAnOwner(TESForm* f, int v) const; };
struct InvBase_140afce90 { void* a; void* b; };
class BGSInventoryItem : public InvBase_140afce90 { public: int GetInventoryValue(unsigned int a, bool b) const; };
extern PlayerCharacter* pPlayer;
struct Functor_140afce90 { bool* result; BGSInventoryItem* item; unsigned int* count; };
int lambda_d7954a8b_op_call(Functor_140afce90* f, Stack_140afce90* s)
{
    TESForm* owner = s->extra->GetOwner();
    unsigned int n;
    PlayerCharacter* p;
    int v;
    *f->result = owner && (n = (*f->count)++, p = pPlayer, v = f->item->GetInventoryValue(n, false), !p->IsFriendAnOwner(owner, v));
    return *f->result == false;
}
}   // namespace f4m_140afce90

// @f4 0x140afcf30
// <lambda_43a0c523f7231f874fb6efc64b264a3c>::operator()   bartermenu.cpp:236
namespace f4m_140afcf40 {
uint64_t BGSInventoryInterface_RequestInventoryItem(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t InventoryUserUIInterfaceEntry_RemoveStackID(uint64_t, uint32_t);

extern uint64_t DAT_1458d4980;

uint32_t lambda_43a0c523_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = DAT_1458d4980;
    const uint64_t callResult1 = BGSInventoryInterface_RequestInventoryItem(value1, arg2, arg3, arg4);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    if (callResult1 != value3) {
        return 1;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4);
    InventoryUserUIInterfaceEntry_RemoveStackID(arg2, value5);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint8_t*>(arg3) = static_cast<uint8_t>(value7 == 0);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint8_t*>(value9) = 1;
    return 1;
}
}   // namespace f4m_140afcf40

// @f4 0x140afd0d0
// <lambda_867936912b6e98aa04c84fd8b3c9598b>::operator()   bartermenu.cpp:530
namespace f4m_140afd0e0 {
extern unsigned char DAT_1458d4980[];
__int64 BGSInventoryInterface_RequestInventoryItem(__int64, __int64, __int64);
void BGSInventoryItem_ForEachStack_2(__int64, __int64);

int lambda_86793691_op_call(__int64 a0, __int64 a1, __int64 a2)
{
    struct { __int64 q[7]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1011;
    __int64 v1020;
    unsigned int v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1030;
    __int64 v1039;
    __int64 v1040;
    int v_lh0;
    __int64 v1041;
    int v_lh1;
    __int64 v1042;
    __int64 v1043;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    unsigned int v1060;
    unsigned int v1061;
    __int64 v1062;
    __int64 v_l8;
    __int64 v_w_rsp;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)((__int64)(*(__int64*)DAT_1458d4980));
    v1006 = (__int64)((__int64)(a1));
    v1011 = (__int64)BGSInventoryInterface_RequestInventoryItem((__int64)(v1005), (__int64)((__int64)(a1)), (__int64)((__int64)(a2)));
    v1020 = (__int64)(*(__int64*)((char*)(v1004)));
    v1021 = (unsigned int)((unsigned int)0);
    if (v1011 == (__int64)*(__int64*)((char*)(v1020))) {
        v1022 = (__int64)(*(__int64*)((char*)(v1004) + 8));
        v1023 = (__int64)((__int64)(*(__int64*)DAT_1458d4980));
        v1024 = (__int64)(v1006);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1022);
        v1025 = (__int64)(*(__int64*)((char*)(v1004) + 16));
        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1006);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1025);
        v1030 = (__int64)BGSInventoryInterface_RequestInventoryItem((__int64)(v1023), (__int64)(v1024), (__int64)(v1020));
        if (v1030 != (__int64)0) {
            v1039 = (__int64)((__int64)&v_lh0);
            v1040 = (__int64)((__int64)&lframe + (__int64)24);
            v_lh0 = (int)(v1021);
            *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1039);
            v1041 = (__int64)((__int64)&v_lh1);
            v_lh1 = (int)(v1021);
            *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1041);
            v1042 = (__int64)((__int64)&lframe);
            *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1006);
            *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1042);
            v1043 = (__int64)(v1030);
            BGSInventoryItem_ForEachStack_2((__int64)(v1043), (__int64)(v1040));
        }
    }
    v1057 = (__int64)(*(__int64*)((char*)(v1004) + 16));
    v1058 = (__int64)((__int64)&v_l8);
    v1059 = (__int64)(*(__int64*)((char*)(v1058) + 40));
    v1060 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1057)) == (unsigned char)(v1021));
    v1061 = (unsigned int)(v1060);
    v1062 = (__int64)(*(__int64*)((char*)(v1058) + 32));
    v_w_rsp = (__int64)(v1058);
    return (int)((int)(v1061));
}
}   // namespace f4m_140afd0e0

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

// @f4 0x140afd640
// <lambda_4dffb70ba3d9795d4189499512bd5bd7>::operator()   bartermenu.cpp:677
namespace f4m_140afd650 {
class VisitedItem;

void BarterMenu_UpdateBarterPropertiesOnList(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_4dffb70b_op_call(VisitedItem* const& item)
{
    BarterMenu_UpdateBarterPropertiesOnList(item);
    return 1;
}
}   // namespace f4m_140afd650

// @f4 0x140afd680
// <lambda_14de808ac7286414d64d69972b5ccd23>::operator()   bartermenu.cpp:534
namespace f4m_140afd690 {
// <lambda_14de808ac7286414d64d69972b5ccd23>::operator() (src: PC_PDB_2019 0x140afd690), bound by address
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct EntryHandle_140afd690
{
    const unsigned short* GetData() const { return (uiCapacityAndFlag & 0x80000000) ? (const unsigned short*)&pHeap : pHeap; }
    unsigned int uiHandle;            // +0x00
    unsigned int pad04;
    unsigned int uiCapacityAndFlag;   // +0x08
    unsigned int pad0c;
    unsigned short* pHeap;            // +0x10 (or inline data)
    unsigned int uiSize;              // +0x18
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad00[0x10];
        Stack* pNextStack;            // +0x10
    };
    template <class F> BSContainer::ForEachResult ForEachStack(const F& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (Stack* pStack = pStackData; eResult == BSContainer::kContinue && pStack; pStack = pStack->pNextStack)
            eResult = arFunc(*pStack);
        return eResult;
    }
    void* pObject;
    Stack* pStackData;                // +0x08
};

class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandle) const;
};
extern BGSInventoryInterface* DAT_1458d4980; // BGSInventoryInterface::pinstance

struct StackLambda_140afd690
{
    const EntryHandle_140afd690* pEntry;
    const unsigned int* puiStackIndex;
    bool* pbFound;
    mutable unsigned int uiIndex;
    mutable unsigned int uiCount;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack&) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (pEntry->GetData()[uiIndex] == uiCount)
        {
            if (uiCount == *puiStackIndex)
                *pbFound = true;
            eResult = (BSContainer::ForEachResult)(*pbFound == false);
            ++uiIndex;
            if (eResult == BSContainer::kContinue && uiIndex == pEntry->uiSize)
                eResult = BSContainer::kStop;
        }
        ++uiCount;
        return eResult;
    }
};

struct Lambda_140afd690
{
    BSContainer::ForEachResult lambda_14de808a_op_call(void* apUnused, unsigned int auiStackIndex) const;
    const EntryHandle_140afd690** ppEntry;   // +0x00
    bool* pbFound;                           // +0x08
    const EntryHandle_140afd690* pNewEntry;  // +0x10
};

BSContainer::ForEachResult Lambda_140afd690::lambda_14de808a_op_call(void* apUnused, unsigned int auiStackIndex) const
{
    const EntryHandle_140afd690* pEntry = *ppEntry;
    bool* pbFoundLocal = pbFound;
    const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(pEntry->uiHandle);
    if (pItem)
    {
        StackLambda_140afd690 kStack = { pEntry, &auiStackIndex, pbFoundLocal, 0, 0 };
        pItem->ForEachStack(kStack);
    }
    if (*pbFound)
        *ppEntry = pNewEntry;
    return (BSContainer::ForEachResult)(*pbFound == false);
}
}   // namespace f4m_140afd690

// @f4 0x140afd7a0
// `anonymous namespace'::ContainerExcludeOriginalRefQualifier   bartermenu.cpp:703
namespace f4m_140afd7b0 {
// Filter for ExtraDataList::CompareList: false for the extra data types 0x20, 0x24 and 0x49, true for all others.
bool ContainerExcludeOriginalRefQualifier_f(const BSExtraData* extraData)
{
    switch (extraData->cEtype)
    {
    case 0x20:
    case 0x24:
    case 0x49:
        return false;
    }
    return true;
}
}   // namespace f4m_140afd7b0

// @f4 0x140afdb70
// <lambda_36ca881afbe60a2fe53670be2381a9e5>::operator()   bartermenu.cpp:888
namespace f4m_140afdb80 {
// What the callback receives.
struct Arguments_140afdb80
{
    void*    value;
    int32_t* result;
};

void BGSInventoryItem_ForEachStack(void* const* item, Arguments_140afdb80* arguments);

struct Visitor_140afdb80
{
    int lambda_36ca881a_op_call(void* const* item);

    void** target; // 0x00
    void*  value;  // 0x08
};

int Visitor_140afdb80::lambda_36ca881a_op_call(void* const* item)
{
    if (*item == *target)
    {
        int32_t result = 0;
        Arguments_140afdb80 arguments = { value, &result };
        BGSInventoryItem_ForEachStack(item, &arguments);
    }
    return 1;
}
}   // namespace f4m_140afdb80

// @f4 0x140afdbe0
// <lambda_a1604763c12b83b4a233c94c5f78f583>::operator()   bartermenu.cpp:763
namespace f4m_140afdbf0 {
struct Inner {
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    uint64_t f3;
    uint64_t x;
};

struct Outer {
    void* vtbl;
    Inner inner;
};

struct Holder {
    Outer* outer;
    uint32_t* p;
    uint32_t Run(uint32_t val, int unused);
};

void BSCRC32_GenerateCRC(uint32_t* dst, uint32_t val, uint32_t flag);
uint8_t BSTScatterTableKernel_SetAt_2(Inner* a, uint64_t x, uint32_t n, const uint32_t& k1, const uint32_t& k2, uint8_t* out);
void BSTScatterTableBase_Rehash_2(Inner* a);

uint32_t Holder::Run(uint32_t val, int unused)
{
    uint32_t orig = val;
    Inner* a = &outer->inner;
    uint8_t out;
    uint32_t v;
    BSCRC32_GenerateCRC(&v, val, 0);
    uint32_t n = v;
    while (!BSTScatterTableKernel_SetAt_2(a, a->x, n, val, val, &out))
    {
        BSTScatterTableBase_Rehash_2(a);
    }
    if (orig > *p)
    {
        *p = orig;
    }
    return 1;
}
}   // namespace f4m_140afdbf0

// @f4 0x140afe300
// <lambda_60dcea4406b32b549965d05b1aee3c95>::operator()   bartermenu.cpp:862
namespace f4m_140afe310 {
extern unsigned char DAT_142c52e70[];

struct FakeFunctor {
    void* vtable;
    void* allocator;
};

struct Container {
    uint32_t flags;
    uint32_t unused;
    void* data;
    uint8_t pad[0x8];
    BSTArrayBase array;
};

class Owner2 {
public:
    int Add(uint32_t value);
    Container* container;
};

int Owner2::Add(uint32_t value)
{
    Container* c = container;
    uint32_t cap = c->flags & 0x7fffffff;
    FakeFunctor functor;
    functor.vtable = DAT_142c52e70;
    functor.allocator = c;
    uint32_t index = c->array.AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), cap, 4);
    if (index != 0xffffffff)
    {
        uint32_t* items;
        if ((c->flags & 0x80000000) != 0)
            items = (uint32_t*)((uint8_t*)c + 8);
        else
            items = (uint32_t*)c->data;
        new (items + index) uint32_t(value);
    }
    return 1;
}
}   // namespace f4m_140afe310

// @f4 0x140afe3b0
// <lambda_7bb80f830995a191718a57c8c07a0914>::operator()   bartermenu.cpp:893
namespace f4m_140afe3c0 {
class TESObjectREFR;
struct TESObjectREFR_140afe3c0;

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->bits = 0; }
    void Get(struct SmartPtr_14000ac90& sp) const throw();
};

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOriginalReference() const throw();
};



struct HandleRefObject_140afe3c0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct TESObjectREFR_140afe3c0
{
    char pad00[0x20];
    HandleRefObject_140afe3c0 handleRefObject;   // 0x20
};

struct SmartPtr_14000ac90
{
    TESObjectREFR_140afe3c0* ptr;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
void TESObjectREFR_PayGoldToContainer(TESObjectREFR_140afe3c0* refr, void* global, int count);
extern void* pPlayer;

template <class T, class H>
inline void BSPointerHandle<T, H>::Get(SmartPtr_14000ac90& sp) const throw()
{
    sp.ptr = 0;
    ResolveHandle_14000ac90(&this->bits, sp);
}

struct Context_140afe3c0
{
    char pad00[0x18];
    ExtraDataList* list;              // 0x18
    int amount;                       // 0x20
};

struct Capture_140afe3c0
{
    int* remaining;                   // 0x00
    int* removedCount;                // 0x08

    int lambda_7bb80f83_op_call(Context_140afe3c0* ctx);
};

int Capture_140afe3c0::lambda_7bb80f83_op_call(Context_140afe3c0* ctx)
{
    SmartPtr_14000ac90 sp;
    ctx->list->GetOriginalReference().Get(sp);
    int count = -*remaining;
    if (ctx->amount < count)
        count = ctx->amount;
    TESObjectREFR_140afe3c0* refr = sp.ptr;
    TESObjectREFR_PayGoldToContainer(refr, pPlayer, count);
    *remaining += count;
    ++*removedCount;
    int result = *remaining != 0;
    if (refr)
    {
        HandleRefObject_140afe3c0* o = &refr->handleRefObject;
        if ((_InterlockedDecrement(&o->count) & 0x3ff) == 0)
            o->DeleteThis();
    }
    return result;
}
}   // namespace f4m_140afe3c0

// @f4 0x140afe480
// <lambda_6c362d60ef5a9cf6994205586ac50fea>::operator()   bartermenu.cpp:794
namespace f4m_140afe490 {
struct Item_140afe490
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    Item_140afe490* next;                 
    void* data;                           
    uint32_t unk20;                       
    uint16_t flags;                       
};

struct CountHolder_140afe490
{
    uint32_t flag;                        
    uint32_t unk04;                       
    union
    {
        uint32_t* external;               
        uint32_t inlineCounter[2];        
    };                                    
};

struct CompareObject_140afe490
{
    void** source;                        
    Item_140afe490** current;             
    bool* found;                          
    CountHolder_140afe490* counts;        
};

struct Subject_140afe490
{
    void* identity;                       
    Item_140afe490* items;                
};

extern uint8_t ContainerExcludeOriginalRefQualifier_2;

bool ExtraDataList_CompareList(void* first, void* second, void* options);

int lambda_6c362d60_op_call(CompareObject_140afe490* cmp, Subject_140afe490* subject)
{
    void** source = cmp->source;
    void* identity = subject->identity;
    if (*source == identity)
    {
        Item_140afe490* item = subject->items;
        uint16_t mask = 0xffe8;
        bool* found = cmp->found;
        CountHolder_140afe490* counts = cmp->counts;
        Item_140afe490** current = cmp->current;

        for (;;)
        {
            if (item == 0)
                break;

            Item_140afe490* target = *current;
            uint16_t difference = target->flags ^ item->flags;
            if ((mask & difference) != 0 ||
                ExtraDataList_CompareList(target->data, item->data, &ContainerExcludeOriginalRefQualifier_2))
            {
                uint32_t* counter = (counts->flag & 0x80000000)
                    ? &counts->inlineCounter[0]
                    : counts->external;
                ++*counter;
            }
            else
            {
                *found = true;
            }
            item = item->next;
            if (!*found)
                continue;
            break;
        }
        return 0;
    }
    return 1;
}
}   // namespace f4m_140afe490

// @f4 0x140afe560
// <lambda_e2ab53a6c91c8abfcc7663629de20651>::operator()   bartermenu.cpp:798
namespace f4m_140afe570 {
class BSExtraData;
class ExtraDataList {
public:
    bool CompareList(const ExtraDataList& other, bool (*filter)(const BSExtraData*)) const;
};

extern bool ContainerExcludeOriginalRefQualifier_2(const BSExtraData*);

struct StackItem {
    uint8_t pad00[0x18];
    ExtraDataList* extra;
    uint32_t pad20;
    uint16_t flags;
};

struct SmallCount {
    uint32_t flags;
    uint32_t pad04;
    union {
        uint32_t* heapPtr;
        uint32_t inlineVal;
    };
    uint32_t& GetRef() {
        return (flags & 0x80000000u) ? inlineVal : *heapPtr;
    }
};

struct CompareFunctor {
    StackItem** target;
    bool* matched;
    SmallCount* counter;
};

uint32_t lambda_e2ab53a6_op_call(CompareFunctor* self, const StackItem* item) {
    const StackItem* tgt = *self->target;
    if (((tgt->flags ^ item->flags) & 0xffe8) == 0 &&
        !tgt->extra->CompareList(*item->extra, ContainerExcludeOriginalRefQualifier_2)) {
        *self->matched = true;
    } else {
        ++self->counter->GetRef();
    }
    return (*self->matched == false) ? 1u : 0u;
}
}   // namespace f4m_140afe570

// @f4 0x140afec30
// <lambda_0fc6f4971e05f4be3433330158b03990>::operator()   bartermenu.cpp:1142
namespace f4m_140afec40 {
class VisitedItem;

void BarterMenu_UpdateBarterPropertiesOnList(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_0fc6f497_op_call(VisitedItem* const& item)
{
    BarterMenu_UpdateBarterPropertiesOnList(item);
    return 1;
}
}   // namespace f4m_140afec40

// @f4 0x140afec70
// <lambda_90691672a63dac778250ec5a9c876b35>::operator()   bartermenu.cpp:1093
namespace f4m_140afec80 {
struct Object;
struct Type1_0;
struct Type2_0;
struct Type3_8;

void BSCRC32_GenerateCRC(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	unsigned int value;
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

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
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

inline bool Get(HashTable0& aTable, const unsigned int& arKey, unsigned int& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	Type1_0* p0;
	Type3_8* p8;
};

struct Type1_0
{
	Type2_0* p0;
};

struct Type2_0
{
	HashTable0 k0;
};

struct Type3_8
{
	unsigned int u0;
};



unsigned int lambda_90691672_op_call(Object* apThis, void*, unsigned int auiArg2)
{
	Type2_0* v0 = (Type2_0*)apThis->p0->p0;
	unsigned int hv0;
	hv0 = 0;
	Get(apThis->p0->p0->k0, (unsigned int)auiArg2, hv0);
	apThis->p8->u0 = apThis->p8->u0 + hv0;
	return 1;
}
}   // namespace f4m_140afec80

// @f4 0x140afed30
// <lambda_5ead4c7d7d94bc5e911a9f8f813b84db>::operator()   bartermenu.cpp:1127
namespace f4m_140afed40 {
struct Object;
struct Type1_0;
struct Type2_0;
struct Type3_8;

void BSCRC32_GenerateCRC(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	unsigned int value;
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

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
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

inline bool Get(HashTable0& aTable, const unsigned int& arKey, unsigned int& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	Type1_0* p0;
	Type3_8* p8;
};

struct Type1_0
{
	Type2_0* p0;
};

struct Type2_0
{
	HashTable0 k0;
};

struct Type3_8
{
	unsigned int u0;
};



unsigned int lambda_5ead4c7d_op_call(Object* apThis, void*, unsigned int auiArg2)
{
	Type2_0* v0 = (Type2_0*)apThis->p0->p0;
	unsigned int hv0;
	hv0 = 0;
	Get(apThis->p0->p0->k0, (unsigned int)auiArg2, hv0);
	apThis->p8->u0 = apThis->p8->u0 + hv0;
	return 1;
}
}   // namespace f4m_140afed40

// @f4 0x140afee10
// <lambda_dfb6d433925fba99cc18eb91a95f9264>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140afee20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_dfb6d433_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140afee20

// @f4 0x140afee90
// <lambda_a29e8bdcca8b90e5f5400af082bb4bb6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140afeea0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a29e8bdc_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140afeea0

// @f4 0x140afef10
// <lambda_878d8d55ede906e150ec812938a77202>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140afef20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_878d8d55_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140afef20

// @f4 0x140afef90
// <lambda_4a8b385c0400e39b46e76876e9b6d1f0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140afefa0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_4a8b385c_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_4(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140afefa0

// @f4 0x140aff010
// <lambda_150f0d16b09df314078a0591c2f6b561>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140aff020 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_150f0d16_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_5(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140aff020

// @f4 0x140aff0a0
// <lambda_c6a3e0ec964bdb14fa5acb5d139c5748>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aff0b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c6a3e0ec_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140aff0b0

// @f4 0x140aff0c0
// <lambda_c6a3e0ec964bdb14fa5acb5d139c5748>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140aff0d0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_c6a3e0ec(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140aff0d0

// @f4 0x140aff110
// <lambda_aaee641b6a2a2eca480197f4b5876337>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aff120 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_aaee641b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140aff120

// @f4 0x140aff160
// <lambda_aaee641b6a2a2eca480197f4b5876337>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140aff170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_aaee641b(ManagedObject* const& object)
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
}   // namespace f4m_140aff170

// @f4 0x140aff1c0
// <lambda_405c0ee1a68d22ae60e7252b54db9974>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aff1d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_405c0ee1_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140aff1d0

// @f4 0x140aff210
// <lambda_405c0ee1a68d22ae60e7252b54db9974>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140aff220 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_405c0ee1(ManagedObject* const& object)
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
}   // namespace f4m_140aff220

// @f4 0x140aff270
// <lambda_c8c58512da93ec0db345ea3cd8b8e81d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aff280 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_c8c58512_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140aff280

// @f4 0x140aff290
// <lambda_c8c58512da93ec0db345ea3cd8b8e81d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140aff2a0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_c8c58512(void* object) {
    BSResource_EntryDB_Force_2(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_140aff2a0

// @f4 0x140aff2c0
// <lambda_d1f348175aecafa1f464efebb6f0136d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140aff2d0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_d1f34817_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140aff2d0

// @f4 0x140aff2e0
// <lambda_d1f348175aecafa1f464efebb6f0136d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140aff2f0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_d1f34817(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140aff2f0

// @f4 0x140aff350
// <lambda_020d40740db188aa60cfe2941207ceac>::operator()   aiprocess.h:1441
namespace f4m_140aff360 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_020d4074_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140aff360

// @f4 0x140aff390
// <lambda_8ba59a476b03a3b2480949150e91b480>::operator()   aiprocess.h:1453
namespace f4m_140aff3a0 {
void BSTArray_Add_2(void* apArg1);

int lambda_8ba59a47_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140aff3a0

// @f4 0x140aff3d0
// <lambda_3ca9dff32adc78148e2b1e6de2a3d79e>::operator()   inventoryuseruiinterface.h:105
namespace f4m_140aff3e0 {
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

uint32_t lambda_e5130195_op_call(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t lambda_3ca9dff3_op_call(IndexListVisitor* visitor, void* item)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = lambda_e5130195_op_call(visitor->context, item, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace f4m_140aff3e0

// @f4 0x140aff470
// <lambda_6847ba7c49ef24c386d17476dac7c73c>::operator()   inventoryuseruiinterface.h:105
namespace f4m_140aff480 {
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

uint32_t lambda_14de808a_op_call(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t lambda_6847ba7c_op_call(IndexListVisitor* visitor, void* item)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = lambda_14de808a_op_call(visitor->context, item, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace f4m_140aff480

// @f4 0x140aff5c0
// <lambda_a97532ab9ae53235810faa72e3a89dde>::operator()   tesobjectrefr.h:1042
namespace f4m_140aff5d0 {
struct Target_FUN_140aff5d0 {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    uint32_t value20;
};

struct Node_FUN_140aff5d0 {
    void* first;
    Target_FUN_140aff5d0* target;
};

struct Source_FUN_140aff5d0 {
    uint32_t count;
    uint32_t field04;
    void* first;
};

struct Args_FUN_140aff5d0 {
    void* key;
    uint32_t* out;
};

struct KeyBox_FUN_140aff5d0 {
    void* first;
    void* key;
};

struct Holder_FUN_140aff5d0 {
    Node_FUN_140aff5d0* node;
    KeyBox_FUN_140aff5d0* box;
};

void BGSInventoryItem_ForEachStack(Node_FUN_140aff5d0* node, Args_FUN_140aff5d0* args) throw();

uint32_t lambda_a97532ab_op_call(Holder_FUN_140aff5d0* self, Source_FUN_140aff5d0* src)
{
    if (src) {
        Node_FUN_140aff5d0* node = self->node;
        uint32_t count = src->count;
        node->first = src->first;
        Target_FUN_140aff5d0* target = node->target;
        if (target) {
            if (count < 1)
                count = 1;
            target->value20 = count;
        }
        Node_FUN_140aff5d0* cur = self->node;
        KeyBox_FUN_140aff5d0* box = self->box;
        if (*(void**)cur == **(void***)box) {
            uint32_t scratch = 0;
            Args_FUN_140aff5d0 args;
            args.key = box->key;
            args.out = &scratch;
            BGSInventoryItem_ForEachStack(cur, &args);
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140aff5d0

// @f4 0x140aff6e0
// <lambda_347f0a919009827ea90a2bb5e32289fe>::operator()   inventoryuseruiinterface.h:105
namespace f4m_140aff6f0 {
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

uint32_t lambda_90691672_op_call(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t lambda_347f0a91_op_call(IndexListVisitor* visitor, void* item)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = lambda_90691672_op_call(visitor->context, item, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace f4m_140aff6f0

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

// @f4 0x140aff820
// <lambda_7384b7c5dff5a28e2c12aee67f07872c>::operator()   aiprocess.h:1441
namespace f4m_140aff830 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_7384b7c5_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140aff830

// @f4 0x140affac0
// BSCRC32::CRC<InventoryInterface::Handle>   bscrc32.h:107
namespace f4m_140affad0 {
// Writes a CRC-derived hash of value and seed through out.
void BSCRC32_GenerateCRC(unsigned int* out, unsigned int value, unsigned int seed);

struct Key
{
    unsigned int field00;
};

// Hashes the key's base value with the caller's seed and returns the hash.
unsigned int BSCRC32_CRC(Key* key, unsigned int seed)
{
    unsigned int out;
    unsigned int* pOut = &out;
    if (pOut != 0)
    {
        BSCRC32_GenerateCRC(pOut, key->field00, seed);
    }
    return out;
}
}   // namespace f4m_140affad0

// @f4 0x140affae0
// BSCRC32::CRC<InventoryInterface::Handle>   bscrc32.h:88
namespace f4m_140affaf0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_2(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_140affaf0

// @f4 0x140affd10
// BSTScatterTableKernel<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle c   bstscattertable.h:606
namespace f4m_140affd20 {
// One slot of the table's entry array; free slots have a null next.
struct Entry_140affd20 {
    uint32_t key;
    uint32_t unk04;
    uint64_t value;
    Entry_140affd20* next;
};

// A hash table over an array of entries.
struct Table_140affd20 {
    uint32_t unk00;
    uint32_t slotCount;
    uint32_t count;
    uint32_t unk0c;
    Entry_140affd20* end;
};

void InventoryInterface_Handle_dtor(Entry_140affd20* entry);

// Removes the entry for the key from the slot array and reports its value.
bool BSTScatterTableKernel_ConditionalRemoveAt(Table_140affd20* table, Entry_140affd20* slots, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool found = false;
    if (slots)
    {
        uint64_t index = (table->slotCount - 1) & hash;
        Entry_140affd20* entry = &slots[index];
        if (entry->next)
        {
            uint32_t wanted = *key;
            Entry_140affd20* prev = 0;
            do
            {
                if (entry->key == wanted)
                {
                    found = true;
                    **value = entry->value;
                    Entry_140affd20* moved = entry->next;
                    if (moved == table->end)
                    {
                        if (prev)
                            prev->next = table->end;
                        entry->next = 0;
                        InventoryInterface_Handle_dtor(entry);
                    }
                    else
                    {
                        entry->next = 0;
                        InventoryInterface_Handle_dtor(entry);
                        memcpy_s(entry, sizeof(Entry_140affd20), moved, sizeof(Entry_140affd20));
                        moved->next = 0;
                    }
                    ++table->count;
                }
                else
                {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!found && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_140affd20

// @f4 0x140affe10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:1181
namespace f4m_140affe20 {
extern "C" {
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct IterEntry {
    uint32_t key;
    uint32_t val;
    IterEntry* next;
};

struct IterScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;

    // src: PC_PDB_2019 0x140affe20
    void BSTScatterTableBase_ConditionalRemoveImpl();
};

void IterScatterTable::BSTScatterTableBase_ConditionalRemoveImpl() {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        if (cur->val == 0) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                cur->key = next->key;
                cur->val = next->val;
                cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
            toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_140affe20

// @f4 0x140afff70
// FindFirstGreaterEqualSorted<TESBoundObject const *,ArrayQuickSortFunctor<TESBoundObject const *>,BSTArrayHeapAllocator,TESBoundObject const *>   bstarrayalg.inl:262
namespace f4m_140afff80 {
// src: modding community (Buffout 4 PDB)
class TESBoundObject;

template <class T, class Allocator>
class BSTArray;

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
template <>
class BSTArray<TESBoundObject*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<TESBoundObject*, ArrayQuickSortFunctor<TESBoundObject*>, BSTArrayHeapAllocator, TESBoundObject*>(BSTArray<TESBoundObject*, BSTArrayHeapAllocator>& array, TESBoundObject*& key, ArrayQuickSortFunctor<TESBoundObject*>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            TESBoundObject*& item = static_cast<TESBoundObject**>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_140afff80

// @f4 0x140affff0
// FindFirstGreaterEqualSorted<TESBoundObject const *,ArrayQuickSortFunctor<TESBoundObject const *>,BSTArrayHeapAllocator,TESBoundObject const *>   bstarrayalg.inl:210
namespace f4m_140b00000 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template<class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return right > left; }
};
// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140b00000
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class TESBoundObject;
typedef const TESBoundObject* SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace f4m_140b00000

// @f4 0x140b00090
// FindFirstGreaterEqualSorted<InventoryUserUIInterfaceEntry,ContainerMenuBase::ItemSorter,BSTArrayHeapAllocator,InventoryUserUIInterfaceEntry>   bstarrayalg.inl:262
namespace f4m_140b000a0 {

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

class InventoryUserUIInterfaceEntry {
public:
    unsigned int hInvHandle;
    unsigned short usStackIndexA[4];
    unsigned char remainder[20];
};
class ContainerMenuBase {
public:
    class ItemSorter {
    public:
        int operator()(const InventoryUserUIInterfaceEntry&, const InventoryUserUIInterfaceEntry&) const;
        unsigned char sortFields[56];
        unsigned int currentTab;
    };
};


// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) {
            return iFound;
        }
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}
template <class T, class F, class A, class V> unsigned int FindFirstGreaterEqualSorted(const BSTArray<T,A>&, const V&, const F&);

// src: PC_PDB_2019 0x140b000a0
template <>
unsigned int FindFirstGreaterEqualSorted<InventoryUserUIInterfaceEntry, ContainerMenuBase::ItemSorter, BSTArrayHeapAllocator, InventoryUserUIInterfaceEntry>(
    const BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>& arr,
    const InventoryUserUIInterfaceEntry& value,
    const ContainerMenuBase::ItemSorter& sorter)
{
    bool foundExact = false;
    return FindFirstGreaterEqualSortedImpl(arr, value, sorter, foundExact);
}
}   // namespace f4m_140b000a0

// @f4 0x140b00140
// FindFirstGreaterEqualSorted<InventoryUserUIInterfaceEntry,ContainerMenuBase::ItemSorter,BSTArrayHeapAllocator,InventoryUserUIInterfaceEntry>   bstarrayalg.inl:210
namespace f4m_140b00150 {
class InventoryUserUIInterfaceEntry {
public:
    uint64_t hInvHandle;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class ContainerMenuBase {
public:
    class ItemSorter {
    public:
        int operator()(const InventoryUserUIInterfaceEntry& arA, const InventoryUserUIInterfaceEntry& arB) const;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(data)[auiIndex];
    }
};

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted_140b00150(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor,
    bool& arbFoundExact) {
    arbFoundExact = false;
    int iFoundIndex = -1;
    unsigned int uiResult;
    if (arArray.size == 0) {
        uiResult = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFoundIndex == -1) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                iFoundIndex = iMid;
                arbFoundExact = true;
            }
        }
        if (iFoundIndex != -1) {
            uiResult = static_cast<unsigned int>(iFoundIndex);
        } else {
            uiResult = static_cast<unsigned int>(iLow);
        }
    }
    return uiResult;
}

template unsigned int FindFirstGreaterEqualSorted_140b00150<
    InventoryUserUIInterfaceEntry,
    ContainerMenuBase::ItemSorter,
    BSTArrayHeapAllocator,
    InventoryUserUIInterfaceEntry>(
    const BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>& arArray,
    const InventoryUserUIInterfaceEntry& arValue,
    const ContainerMenuBase::ItemSorter& arFunctor,
    bool& arbFoundExact);
}   // namespace f4m_140b00150

// @f4 0x140b00200
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_36ca881afbe60a2fe53670be2381a9e5> >   bstarray.h:712
namespace f4m_140b00210 {
struct Entry {
    uint64_t key;
    uint64_t value;
};

struct Key {
    uint64_t* id;
    uint64_t value;
};

struct CallArgs {
    uint64_t value;
    int* zero;
};

struct EntryArray {
    Entry* data;
    uint64_t capacity;
    uint32_t size;
    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

void BGSInventoryItem_ForEachStack(Entry* entry, CallArgs* args);

int BSTArray_ForEach(EntryArray* arr, Key* key)
{
    Entry* first = arr->begin();
    Entry* last = arr->end();
    for (Entry* e = first; e != last; ++e) {
        if (e->key == *key->id) {
            int zero = 0;
            CallArgs args;
            args.value = key->value;
            args.zero = &zero;
            BGSInventoryItem_ForEachStack(e, &args);
        }
    }
    return 1;
}
}   // namespace f4m_140b00210

// @f4 0x140b00290
// BGSInventoryList::ForEach<<lambda_36ca881afbe60a2fe53670be2381a9e5> >   bgsinventorylist.h:151
namespace f4m_140b002a0 {
struct BSReadWriteLock
{
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// BSReadWriteLock::LockRead / UnlockRead
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();

// Visits the array entries whose key matches the request.
bool BSTArray_ForEach(void* entries, void* request) throw();

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    BSReadWriteLock* lock;
};

// Owner class unknown: an array of 16-byte entries guarded by a read-write lock.
class EntryOwner
{
public:
    void BGSInventoryList_ForEach(void* request);

    uint8_t unk00[0x58];
    BSTArrayHeapAllocator entries;  // 58
    BSTArrayBase entryCount;        // 68
    void* unk70;                    // 70
    BSReadWriteLock entriesLock;    // 78
};

void EntryOwner::BGSInventoryList_ForEach(void* request)
{
    BSAutoReadLock guard(&entriesLock);
    BSTArray_ForEach(&entries, request);
}
}   // namespace f4m_140b002a0

// @f4 0x140b00310
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_6c362d60ef5a9cf6994205586ac50fea> >   bstarray.h:712
namespace f4m_140b00320 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_6c362d60_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_2(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_6c362d60_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b00320

// @f4 0x140b00380
// BGSInventoryList::ForEach<<lambda_6c362d60ef5a9cf6994205586ac50fea> >   bgsinventorylist.h:151
namespace f4m_140b00390 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b00390 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140b00390* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140b00390* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b00390 {
    explicit ReadLockGuard140b00390(ReadWriteLock140b00390* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140b00390() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140b00390* lock;
};

struct Collection140b00390 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b00390 lock;  // 78

    void BGSInventoryList_ForEach_2(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_2(void* items, void* argument) throw();

// Run BSTArray_ForEach_2 on the items under the read lock.
void Collection140b00390::BGSInventoryList_ForEach_2(void* argument)
{
    ReadLockGuard140b00390 guard(&lock);
    BSTArray_ForEach_2(items, argument);
}
}   // namespace f4m_140b00390

// @f4 0x140b00410
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::ForEach<<lambda_f3ce97426037ea9a8f185fc32aebff11> >   bstarray.h:712
namespace f4m_140b00420 {
struct Context;
uint32_t lambda_f3ce9742_op_call(Context* context, uint16_t value);

struct IdSmallArray {
    uint16_t* GetData() { return (flags & 0x80000000) ? reinterpret_cast<uint16_t*>(&heapData) : heapData; }
    uint16_t* begin() { return size == 0 ? 0 : GetData(); }
    uint16_t* end() { return size ? GetData() + size : 0; }

    uint32_t BSTArray_ForEach_3(Context* context);

    uint32_t flags;
    uint32_t unk04;
    uint16_t* heapData;
    uint32_t size;
};

// Visits each id until the callback stops (returns != 1).
uint32_t IdSmallArray::BSTArray_ForEach_3(Context* context) {
    uint32_t result = 1;
    for (uint16_t* it = begin(), *last = end(); it != last; ++it) {
        result = lambda_f3ce9742_op_call(context, *it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140b00420

// @f4 0x140b004a0
// TESContainer::ForEachContainerObject<<lambda_3f65c370a0a2546b77aad8c65c6a92eb> >   tescontainer.h:183
namespace f4m_140b004b0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_6c362d60_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_6c362d60_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_2(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b004b0

// @f4 0x140b00530
// TESContainer::ForEachContainerObject<<lambda_a97532ab9ae53235810faa72e3a89dde> >   tescontainer.h:183
namespace f4m_140b00540 {
// addr: 0x140b00540
// src: PC_PDB_2019 0x140b00540

struct TESForm_140b00540 {}; // src: reasoned

struct ContainerObject_140b00540 // src: PDB 1.10.155
{
    int i_count; // offset 0
    TESForm_140b00540* pObj; // offset 8
};

// src: PDB 1.10.155
struct __declspec(align(8)) BaseFormComponent_140b00540
{
    void* pVtbl; // offset 0
};

// src: PDB 1.10.155
struct __declspec(align(8)) TESContainer_140b00540 : BaseFormComponent_140b00540
{
    ContainerObject_140b00540** pContainerObjectsA; // offset 8
    unsigned int uiNumContainerObjects;   // offset 16
};

struct BGSInventoryItem_Stack_140b00540 // src: reasoned
{
    char pad0[0x20];
    int uiCount; // offset 0x20
};

struct BGSInventoryItem_spStackData_140b00540 // src: reasoned
{
    BGSInventoryItem_Stack_140b00540* pPtr; // offset 0
};

struct BGSInventoryItem_140b00540 // src: reasoned
{
    TESForm_140b00540* pObject; // offset 0
    BGSInventoryItem_spStackData_140b00540 spStackData; // offset 8
};

struct lambda_7bb80f830995a191718a57c8c07a0914 // src: reasoned
{
    int* capsOwedByPlayer;          // offset 0
    unsigned int* uichestStackIndex; // offset 8
};

struct lambda_36ca881afbe60a2fe53670be2381a9e5 // src: reasoned
{
    const TESForm_140b00540** pgoldForm; // offset 0
    int* capsOwedByPlayer;     // offset 8
};

struct lambda_a97532ab9ae53235810faa72e3a89dde // src: reasoned
{
    BGSInventoryItem_140b00540* ritem; // offset 0
    const lambda_36ca881afbe60a2fe53670be2381a9e5* arFunctor; // offset 8
};

void BGSInventoryItem_ForEachStack(BGSInventoryItem_140b00540* item, lambda_7bb80f830995a191718a57c8c07a0914* functor) throw(); // src: reasoned

// src: PC_PDB_2019 0x140b00540
int TESContainer_ForEachContainerObject(TESContainer_140b00540* thisPtr, const lambda_a97532ab9ae53235810faa72e3a89dde* arFunc)
{
    for (unsigned int i = 0; i < thisPtr->uiNumContainerObjects; ++i)
    {
        ContainerObject_140b00540* containerObj = thisPtr->pContainerObjectsA[i];
        if (containerObj != nullptr)
        {
            unsigned int i_count = (unsigned int)containerObj->i_count;
            BGSInventoryItem_140b00540* ritem = arFunc->ritem;
            ritem->pObject = containerObj->pObj;
            BGSInventoryItem_Stack_140b00540* pPtr = ritem->spStackData.pPtr;
            if (pPtr != nullptr)
            {
                if (i_count < 1u)
                    i_count = 1u;
                pPtr->uiCount = (int)i_count;
            }
            const lambda_36ca881afbe60a2fe53670be2381a9e5* arFunctor = arFunc->arFunctor;
            if (arFunc->ritem->pObject == *arFunctor->pgoldForm)
            {
                int stackIndex = 0;
                lambda_7bb80f830995a191718a57c8c07a0914 arFunctor_local;
                arFunctor_local.capsOwedByPlayer = arFunctor->capsOwedByPlayer;
                arFunctor_local.uichestStackIndex = (unsigned int*)&stackIndex;
                BGSInventoryItem_ForEachStack(arFunc->ritem, &arFunctor_local);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140b00540

// @f4 0x140b00690
// InventoryUserUIInterface::ForEachEntry<<lambda_867936912b6e98aa04c84fd8b3c9598b> >   inventoryuseruiinterface.h:199
namespace f4m_140b006a0 {
struct Entry32 {
    uint8_t data[0x20];
};

struct Container {
    uint8_t field_0[0x60];
    Entry32* entries;
    uint8_t field_68[0x8];
    uint32_t count;
    uint8_t pad_74[0x4];
    bool flag;
};

int lambda_86793691_op_call(void* context, Entry32* entry);

void InventoryUserUIInterface_ForEachEntry(Container* container, void* context)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (container->count != 0) {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (container->flag)
            break;
        if (lambda_86793691_op_call(context, it) == 0)
            break;
    }
}
}   // namespace f4m_140b006a0

// @f4 0x140b00700
// InventoryUserUIInterface::ForEachEntry<<lambda_b0379038355059498a6c3c9008eeed6b> >   inventoryuseruiinterface.h:199
namespace f4m_140b00710 {
struct Entry32 {
    uint8_t data[0x20];
};

struct Container {
    uint8_t field_0[0x60];
    Entry32* entries;
    uint8_t field_68[0x8];
    uint32_t count;
    uint8_t pad_74[0x4];
    bool flag;
};

int lambda_b0379038_op_call(void* context, Entry32* entry);

void InventoryUserUIInterface_ForEachEntry_2(Container* container, void* context)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (container->count != 0) {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (container->flag)
            break;
        if (lambda_b0379038_op_call(context, it) == 0)
            break;
    }
}
}   // namespace f4m_140b00710

// @f4 0x140b00770
// InventoryUserUIInterface::ForEachEntry<<lambda_e3a3b7fb450c0a4a5cb98936a8852882> >   inventoryuseruiinterface.h:199
namespace f4m_140b00780 {
struct Entry32 {
    uint8_t data[0x20];
};

struct Container {
    uint8_t field_0[0x60];
    Entry32* entries;
    uint8_t field_68[0x8];
    uint32_t count;
    uint8_t pad_74[0x4];
    bool flag;
};

int lambda_e3a3b7fb_op_call(void* context, Entry32* entry);

void InventoryUserUIInterface_ForEachEntry_3(Container* container, void* context)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (container->count != 0) {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (container->flag)
            break;
        if (lambda_e3a3b7fb_op_call(context, it) == 0)
            break;
    }
}
}   // namespace f4m_140b00780

// @f4 0x140b007e0
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_14de808ac7286414d64d69972b5ccd23> >   inventoryuseruiinterface.h:95
namespace f4m_140b007f0 {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* DAT_1458d4980;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_2(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        BGSInventoryItem_ForEachStack_2(handler, &pack);
    }
}
}   // namespace f4m_140b007f0

// @f4 0x140b00850
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_4514552476f1e51473b4e76d1c29be09> >   inventoryuseruiinterface.h:95
namespace f4m_140b00860 {
class BGSInventoryItem {
public:
    struct Stack {
        uint8_t pad00[0x10];
        Stack* next;
    };
    void* object;
    Stack* stack;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& handleID) const;
};

extern "C" BGSInventoryInterface* DAT_1458d4980;

struct SmallU16Arr {
    uint32_t capacity; // bit 31 = inline
    uint32_t pad04;
    union {
        uint16_t* ptr;
        uint16_t inlineData[4];
    };
    uint32_t size;

    const uint16_t* data() const {
        return (capacity & 0x80000000u) ? inlineData : ptr;
    }
};

struct ItemEntry {
    uint32_t handleID;
    uint32_t pad04;
    SmallU16Arr indices;
};

struct SearchFunctor {
    uint32_t* targetIdx;
    bool* found;
};

extern "C" void InventoryUserUIInterfaceEntry_ForEachEntryStack_2(const ItemEntry* entry, SearchFunctor* fn) {
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(entry->handleID);
    if (!item) {
        return;
    }
    BGSInventoryItem::Stack* stack = item->stack;
    uint32_t arrIdx = 0;
    uint32_t stackIdx = 0;
    uint32_t cont;
    do {
        if (!stack) {
            break;
        }
        cont = 1;
        if (entry->indices.data()[arrIdx] == stackIdx) {
            if (stackIdx == *fn->targetIdx) {
                *fn->found = true;
            }
            cont = (*fn->found == false) ? 1 : 0;
            ++arrIdx;
            if (cont == 1 && arrIdx == entry->indices.size) {
                cont = 0;
            }
        }
        stack = stack->next;
        ++stackIdx;
    } while (cont == 1);
}
}   // namespace f4m_140b00860

// @f4 0x140b008f0
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_5ead4c7d7d94bc5e911a9f8f813b84db> >   inventoryuseruiinterface.h:95
namespace f4m_140b00900 {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* DAT_1458d4980;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_3(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_3(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        BGSInventoryItem_ForEachStack_3(handler, &pack);
    }
}
}   // namespace f4m_140b00900

// @f4 0x140b00960
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_90691672a63dac778250ec5a9c876b35> >   inventoryuseruiinterface.h:95
namespace f4m_140b00970 {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* DAT_1458d4980;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_4(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_4(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        BGSInventoryItem_ForEachStack_4(handler, &pack);
    }
}
}   // namespace f4m_140b00970

// @f4 0x140b009d0
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_e51301958f37f30b54b17d491ba3c12d> >   inventoryuseruiinterface.h:95
namespace f4m_140b009e0 {
// src: reasoned name
struct Form {
    char unknown000[1];
};

// src: reasoned name
struct Handler {
    char unknown000[1];
};

// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* DAT_1458d4980;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_5(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_5(Form* form_, void* context)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t second = 0;
        VisitPack pack = { form, &first, &second, context };
        BGSInventoryItem_ForEachStack_5(handler, &pack);
    }
}
}   // namespace f4m_140b009e0

// @f4 0x140b00a40
// BSTScatterTableBase<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle con   bstscattertable.h:1505
namespace f4m_140b00a50 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace InventoryInterface {
// A handle to an inventory entry.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct Handle {
    uint32_t id;
};
}

// The barter menu.  src: RTTI
class BarterMenu {
public:
    // The barter data of one item.  src: modding community (Buffout 4 PDB, name)
    struct ItemBarterData;

    // BarterMenu::UpdateBarterPropertiesOnList  // src: modding community (Buffout 4 PDB)
    void BarterMenu_UpdateBarterPropertiesOnList(InventoryInterface::Handle& handle, ItemBarterData* data);
};

// A hash table: inventory handles to barter data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BarterTable {
public:
    struct Entry {
        InventoryInterface::Handle key;
        BarterMenu::ItemBarterData* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_0fc6f4971e05f4be3433330158b03990_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_0fc6f4971e05f4be3433330158b03990_: updates the barter properties of each item (its type has no name in C++).
struct UpdateItems0fc6f497 {
    BSContainer::ForEachResult operator()(InventoryInterface::Handle& handle, BarterMenu::ItemBarterData*& data)
    {
        menu->BarterMenu_UpdateBarterPropertiesOnList(handle, data);
        return BSContainer::kContinue;
    }

    BarterMenu* menu;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BarterTable::BSTScatterTableBase_ForEachImpl<UpdateItems0fc6f497>(UpdateItems0fc6f497& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140b00a50

// @f4 0x140b00ae0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:1505
namespace f4m_140b00af0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: ids to counts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class IntTable {
public:
    struct Entry {
        uint32_t key;
        int32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_4dacbd488d03addc31733c2f876cb7be_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_4dacbd488d03addc31733c2f876cb7be_: the work done on each entry (its type has no name in C++).
struct Work4dacbd48 {
    // _lambda_4dacbd488d03addc31733c2f876cb7be_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_4dacbd48_op_call(uint32_t key, int32_t value);

    BSContainer::ForEachResult operator()(uint32_t& key, int32_t& value) { return lambda_4dacbd48_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void IntTable::BSTScatterTableBase_ForEachImpl_2<Work4dacbd48>(Work4dacbd48& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140b00af0

// @f4 0x140b00b80
// BSTScatterTableBase<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle con   bstscattertable.h:1505
namespace f4m_140b00b90 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace InventoryInterface {
// A handle to an inventory entry.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct Handle {
    uint32_t id;
};
}

// The barter menu.  src: RTTI
class BarterMenu {
public:
    // The barter data of one item.  src: modding community (Buffout 4 PDB, name)
    struct ItemBarterData;

    // BarterMenu::UpdateBarterPropertiesOnList  // src: modding community (Buffout 4 PDB)
    void BarterMenu_UpdateBarterPropertiesOnList(InventoryInterface::Handle& handle, ItemBarterData* data);
};

// A hash table: inventory handles to barter data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BarterTable {
public:
    struct Entry {
        InventoryInterface::Handle key;
        BarterMenu::ItemBarterData* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_4dffb70ba3d9795d4189499512bd5bd7_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_3(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_4dffb70ba3d9795d4189499512bd5bd7_: updates the barter properties of each item (its type has no name in C++).
struct UpdateItems4dffb70b {
    BSContainer::ForEachResult operator()(InventoryInterface::Handle& handle, BarterMenu::ItemBarterData*& data)
    {
        menu->BarterMenu_UpdateBarterPropertiesOnList(handle, data);
        return BSContainer::kContinue;
    }

    BarterMenu* menu;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BarterTable::BSTScatterTableBase_ForEachImpl_3<UpdateItems4dffb70b>(UpdateItems4dffb70b& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140b00b90

// @f4 0x140b00c20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:1505
namespace f4m_140b00c30 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c52e70[];
extern const void* DAT_142c496c8[];

// The allocator of a BSTSmallArray with room for 16 bytes in place; bit 31 of the capacity says the items are local.
// src: RTTI (BSTSmallArrayHeapAllocator<16>)
struct Unknown140b00c30Allocator {
    uint32_t capacity;
    union {
        void* heap;
        uint32_t local[4];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown140b00c30Functor {
    const void* const* vtable;
    Unknown140b00c30Allocator* allocator;
};

// A BSTSmallArray<unsigned int, 4>.
struct Unknown140b00c30Array {
    uint32_t* Data()
    {
        if (allocator.capacity & 0x80000000) {
            return allocator.local;
        }
        return static_cast<uint32_t*>(allocator.heap);
    }

    void Add(uint32_t item)
    {
        Unknown140b00c30Functor functor;
        functor.vtable = DAT_142c52e70;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) uint32_t(item);
        }
    }

    Unknown140b00c30Allocator allocator;
    BSTArrayBase base;
};

// The lambda's capture: the array, by reference.
struct Unknown140b00c30Lambda {
    Unknown140b00c30Array* keys;
};

// One entry of a BSTHashMap<unsigned int, int>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown140b00c30Entry {
    uint32_t key;
    int32_t value;
    Unknown140b00c30Entry* next;
};

// A position in the map: the entry and the end of the table.
struct Unknown140b00c30Iterator {
    Unknown140b00c30Iterator(Unknown140b00c30Entry* entry, Unknown140b00c30Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->next; }

    Unknown140b00c30Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->next);
        return *this;
    }
    bool operator!=(Unknown140b00c30Entry* other) const { return entry != other; }

    Unknown140b00c30Entry* entry;
    Unknown140b00c30Entry* last;
};

// A BSTHashMap<unsigned int, int>.  src: PC_PDB_2019 (BSTScatterTableBase)
class Unknown140b00c30 {
public:
    Unknown140b00c30Iterator begin() const
    {
        Unknown140b00c30Iterator it(nullptr, nullptr);
        if (table) {
            it.entry = table;
            it.last = table + capacity;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown140b00c30Entry* end() const
    {
        Unknown140b00c30Entry* last;
        if (table) {
            last = table + capacity;
        } else {
            last = nullptr;
        }
        return last;
    }

    void BSTScatterTableBase_ForEachImpl_4(const Unknown140b00c30Lambda& aFunctor) const;

    uint32_t traits;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Unknown140b00c30Entry* sentinel;
    uint64_t allocator;
    Unknown140b00c30Entry* table;
};

// Calls the functor on every entry of the map: each key goes to the end of the array.  src: PC_PDB_2019 0x140b00c30
void Unknown140b00c30::BSTScatterTableBase_ForEachImpl_4(const Unknown140b00c30Lambda& aFunctor) const
{
    Unknown140b00c30Iterator it = begin();
    Unknown140b00c30Entry* last = end();
    for (; it != last; ++it) {
        aFunctor.keys->Add(it.entry->key);
    }
}
}   // namespace f4m_140b00c30

// @f4 0x140b00d30
// BSTScatterTableBase<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle con   bstscattertable.h:1505
namespace f4m_140b00d40 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int lambda_87787bd6_op_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_5(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = lambda_87787bd6_op_call(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_140b00d40

// @f4 0x140b00dd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:1505
namespace f4m_140b00de0 {
extern "C" uint32_t lambda_a1604763_op_call(void* visitor, uint32_t k0, uint32_t k1);
struct _140b00de0_Entry {
    uint32_t k0;
    uint32_t k1;
    _140b00de0_Entry* next;
};

struct _140b00de0_Iter {
    _140b00de0_Entry* cur;
    _140b00de0_Entry* end;

    _140b00de0_Iter(_140b00de0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140b00de0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140b00de0_Entry* entries;

    _140b00de0_Iter Begin() const {
        return _140b00de0_Iter(entries, cap);
    }

    _140b00de0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x140b00de0
void _140b00de0_TraverseEntries(_140b00de0_Table* table, void* visitor) {
    _140b00de0_Iter it = table->Begin();
    _140b00de0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_a1604763_op_call(visitor, it.cur->k0, it.cur->k1);
        it.Advance();
    }
}
}   // namespace f4m_140b00de0

// @f4 0x140b00e70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:1505
namespace f4m_140b00e80 {
// addr: 0x140b00e80
// src: PC_PDB_2019 0x140b00e80
// src: public symbol name, PC_PDB_2019 0x140b00e80

struct Entry_140b00e80
{   static bool IsSlotUnused(const Entry_140b00e80* apEntry, const Entry_140b00e80* apEnd) { return apEntry < apEnd && apEntry->next == 0; }
    uint32_t key;
    int32_t value;
    Entry_140b00e80* next;
};

struct Table_140b00e80
{
    uint8_t pad00[4];
    uint32_t count;
    uint8_t pad08[0x18];
    Entry_140b00e80* pTable;
};

struct Functor_140b00e80
{
    int32_t* total;
};

void BSTScatterTableBase_ForEachImpl_6(const Table_140b00e80* self, const Functor_140b00e80* f)
{
    Entry_140b00e80* cur = 0;
    Entry_140b00e80* last = 0;
    if (self->pTable) {
        cur = self->pTable;
        last = self->pTable + self->count;
        while (Entry_140b00e80::IsSlotUnused(cur, last)) {
            ++cur;
        }
    }
    Entry_140b00e80* end = 0;
    if (self->pTable) {
        end = self->pTable + self->count;
    }
    while (cur != end) {
        *f->total += cur->value;
        do {
            ++cur;
        } while (cur < last && !cur->next);
    }
}
}   // namespace f4m_140b00e80

// @f4 0x140b00ef0
// BSTScatterTableBase<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle con   bstscattertable.h:1505
namespace f4m_140b00f00 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: RTTI
namespace BarterMenu {
// The barter data of one item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (count at +0x30)
struct ItemBarterData {
    uint8_t pad00[0x30];
    int32_t count;
};
}

// A hash table of inventory handles to barter data.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned (capacity at +4, entries at +0x20; 24-byte entries, an empty entry has no next)
class BarterTable {
public:
    struct Entry {
        uint32_t key;
        BarterMenu::ItemBarterData* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_ec47b9773173ebbde4bc1f6bf21a6e64_>  // src: modding community
    // (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_7(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_ec47b9773173ebbde4bc1f6bf21a6e64_: adds up the counts (its type has no name in C++).
struct SumCounts {
    BSContainer::ForEachResult operator()(BarterTable::Entry& entry)
    {
        total += entry.value->count;
        return BSContainer::kContinue;
    }

    int32_t& total;
};

template <>
void BarterTable::BSTScatterTableBase_ForEachImpl_7<SumCounts>(SumCounts& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    while (entry != stop) {
        if (functor(*entry) != BSContainer::kContinue) {
            break;
        }
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140b00f00

// @f4 0x140b01090
// BGSInventoryItem::ForEachStack<<lambda_347f0a919009827ea90a2bb5e32289fe> >   bgsinventoryitem.h:265
namespace f4m_140b010a0 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 lambda_90691672_op_call(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 BGSInventoryItem_ForEachStack_4(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = lambda_90691672_op_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_140b010a0

// @f4 0x140b01140
// BGSInventoryItem::ForEachStack<<lambda_398977dde4d210e6651f5186c9f9a1a0> >   bgsinventoryitem.h:265
namespace f4m_140b01150 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 lambda_5ead4c7d_op_call(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 BGSInventoryItem_ForEachStack_3(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = lambda_5ead4c7d_op_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_140b01150

// @f4 0x140b011f0
// BGSInventoryItem::ForEachStack<<lambda_3ca9dff32adc78148e2b1e6de2a3d79e> >   bgsinventoryitem.h:265
namespace f4m_140b01200 {
// BGSInventoryItem::ForEachStack<lambda> from Game/Interface/Menus/BarterMenu.cpp, written as a plain member taking a
// named functor (the lambda type cannot be named). src: PC_PDB_2019 0x140b01200
// Walks the item's stacks, numbering them; for each stack whose number is the next one in the selected-index list it
// appends the number to a Scaleform array, and stops once every selected index was found.

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::Value, reduced)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_UInt = 4,
        VTC_ManagedBit = 0x40
    };

    // src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
    class ObjectInterface
    {
    public:
        bool SetElement(void* pdata, unsigned idx, const Value& value) throw();
        void ObjectRelease(Value* val, void* pobj) throw();
    };

    Value(unsigned v) : pObjectInterface(0), Type(VT_UInt) { mValue.UInt = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetElement(unsigned idx, const Value& value) { return pObjectInterface->SetElement(mValue.pData, idx, value); }

    ObjectInterface* pObjectInterface;   // 00
    unsigned Type;                       // 08
    union
    {
        unsigned UInt;
        void* pData;
    } mValue;                            // 10
};

}   // namespace GFx
}   // namespace Scaleform

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class TESBoundObject;
struct SelectedStackFunctor;

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        void* vtable;          // 00
        uint32_t uiRefCount;   // 08
        Stack* spNextStack;    // 10
    };

    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_5(const SelectedStackFunctor& arFunctor) const;

    TESBoundObject* pObject;   // 00
    Stack* spStackData;        // 08
};

// A small array of stack numbers (inline storage when the local bit is set).
struct StackIndexList
{
    const uint16_t* GetData() const { return bLocal ? aLocal : pHeap; }

    void* pAllocator;          // 00
    uint32_t uiCapacity : 31;  // 08
    uint32_t bLocal : 1;
    union
    {
        uint16_t* pHeap;       // 10
        uint16_t aLocal[4];
    };
    uint32_t uiSize;           // 18
};

// The inner lambda: appends a value to the captured array at the captured running index.
struct AppendStackIndex
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack, unsigned value) const
    {
        Scaleform::GFx::Value element(value);
        array->SetElement((*index)++, element);
        return BSContainer::kContinue;
    }

    Scaleform::GFx::Value* array;   // 00
    unsigned* index;                // 08
};

// The outer lambda's captures (all by reference).
struct SelectedStackFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (rIndices.GetData()[rNext] == rStackIndex)
        {
            rAppend(apStack, rStackIndex);
            ++rNext;
            result = BSContainer::kContinue;
            if (rNext == rIndices.uiSize)
                result = BSContainer::kStop;
        }
        ++rStackIndex;
        return result;
    }

    const StackIndexList& rIndices;   // 00
    uint32_t& rNext;                  // 08
    uint32_t& rStackIndex;            // 10
    const AppendStackIndex& rAppend;  // 18
};

BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_5(const SelectedStackFunctor& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Stack* pStack = spStackData; result == BSContainer::kContinue && pStack; pStack = pStack->spNextStack)
        result = arFunctor(pStack);
    return result;
}
}   // namespace f4m_140b01200

// @f4 0x140b012f0
// BGSInventoryItem::ForEachStack<<lambda_6847ba7c49ef24c386d17476dac7c73c> >   bgsinventoryitem.h:265
namespace f4m_140b01300 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 lambda_14de808a_op_call(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 BGSInventoryItem_ForEachStack_2(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = lambda_14de808a_op_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_140b01300

// @f4 0x140b01470
// BGSInventoryItem::ForEachStack<<lambda_d7954a8b260a92532806337dfe84045a> >   bgsinventoryitem.h:265
namespace f4m_140b01480 {
// addr: 0x140b01480
// src: PC_PDB_2019 0x140b01480
// src: reasoned from disassembly
class TESForm;
struct ExtraDataListBase_140b01480 { char pad[8]; };
class ExtraDataList : public ExtraDataListBase_140b01480 { public: TESForm* GetOwner() const; };
struct Stack_140b01480 { char pad[0x10]; Stack_140b01480* next; ExtraDataList* extra; };
struct InvBase_140b01480 { void* pObject; Stack_140b01480* stack; };
class BGSInventoryItem : public InvBase_140b01480 { public: int GetInventoryValue(unsigned int a, bool b) const; };
struct PlayerBase_140b01480 { char pad[8]; };
class PlayerCharacter : public PlayerBase_140b01480 { public: bool IsFriendAnOwner(TESForm* f, int v) const; };
extern PlayerCharacter* pPlayer;
struct Functor_140b01480 { bool* result; BGSInventoryItem* item; unsigned int* count; };
int BGSInventoryItem_ForEachStack_6(BGSInventoryItem* self, Functor_140b01480* f)
{
    Stack_140b01480* s = self->stack;
    int r = 1;
    do {
        if (!s) break;
        TESForm* owner = s->extra->GetOwner();
        unsigned int n;
        PlayerCharacter* p;
        int v;
        *f->result = owner && (n = (*f->count)++, p = pPlayer, v = f->item->GetInventoryValue(n, false), !p->IsFriendAnOwner(owner, v));
        s = s->next;
        r = (*f->result == false);
    } while (r == 1);
    return r;
}
}   // namespace f4m_140b01480

// @f4 0x140b01510
// BGSInventoryItem::ForEachStack<<lambda_dc0d178153be91d72a097a0ea73ba709> >   bgsinventoryitem.h:265
namespace f4m_140b01520 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union {
        void* pHeap;
        unsigned char local[N]; // Inline element storage when the capacity flag is set.
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        const void* data = (this->uiCapacity & 0x80000000u) ? this->local : this->pHeap;
        return static_cast<const T*>(data)[index];
    }
};

class TESBoundObject;
class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const;
};

class InventoryUserUIInterfaceEntry {
public:
    unsigned int itemHandle;
    BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> > stackIDs;
};

// Reasoned names: the game's functor is an unnamed BarterMenu lambda; its type name and all capture names below
// are inferred from their use.
struct FindStackID {
    const unsigned int& wanted;
    bool& found;

    BSContainer::ForEachResult operator()(unsigned int stackID) const {
        if (stackID == wanted)
            found = true;
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }
};

struct lambda_dc0d178153be91d72a097a0ea73ba709 {
    const InventoryUserUIInterfaceEntry& entry;
    unsigned int& index;
    unsigned int& stackID;
    const FindStackID& visitor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack&) const {
        using namespace BSContainer;
        ForEachResult result = kContinue;
        if (entry.stackIDs[index] == stackID) {
            result = visitor(stackID);
            ++index;
            if (result == kContinue && index == entry.stackIDs.size)
                result = kStop;
        }
        ++stackID;
        return result;
    }
};

// src: PC_PDB_2019 0x140b01520
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<lambda_dc0d178153be91d72a097a0ea73ba709>(const lambda_dc0d178153be91d72a097a0ea73ba709& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const Stack* stack = spStackData.ptr;
    while (result == BSContainer::kContinue && stack) {
        result = arFunctor(*stack);
        stack = stack->spNextStack.ptr;
    }
    return result;
}
}   // namespace f4m_140b01520

// @f4 0x140b015b0
// BGSInventoryItem::ForEachStack<<lambda_e2ab53a6c91c8abfcc7663629de20651> >   bgsinventoryitem.h:265
namespace f4m_140b015c0 {
struct Object_140b015c0
{
    uint64_t unk00;                    
    uint64_t unk08;                    
    Object_140b015c0* next;             
    void* data;                        
    uint32_t unk20;                    
    uint16_t flags;                    
    uint16_t unk26;                    
};

struct CounterHolder_140b015c0
{
    uint32_t flags;                    
    uint32_t unk04;                    
    union
    {
        uint32_t inlineCount;          
        uint32_t* indirectCount;       
    };
};

struct State_140b015c0
{
    Object_140b015c0** entry;           
    uint8_t* matchFlag;                
    CounterHolder_140b015c0* counter;  
};

struct Context_140b015c0
{
    uint64_t unk00;                    
    Object_140b015c0* head;             
};

extern "C" uint8_t ContainerExcludeOriginalRefQualifier_2;

extern "C" bool ExtraDataList_CompareList(void* first, void* second, const void* options);

int BGSInventoryItem_ForEachStack_7(Context_140b015c0* context, State_140b015c0* state)
{
    Object_140b015c0* node = context->head;
    int result = 1;
    uint16_t mask = 0xffe8;

    while (result == 1)
    {
        if (node == 0)
            break;

        Object_140b015c0* item = *state->entry;
        uint16_t flagsDiff = item->flags;
        flagsDiff ^= node->flags;

        if ((flagsDiff & mask) == 0 &&
            !ExtraDataList_CompareList(item->data, node->data, &ContainerExcludeOriginalRefQualifier_2))
        {
            *state->matchFlag = 1;
        }
        else
        {
            CounterHolder_140b015c0* holder = state->counter;
            uint32_t* count;
            if ((holder->flags & 0x80000000u) != 0)
                count = &holder->inlineCount;
            else
                count = holder->indirectCount;
            ++*count;
        }

        uint8_t* matchFlag = state->matchFlag;
        node = node->next;
        result = (*matchFlag == 0);
    }

    return result;
}
}   // namespace f4m_140b015c0

// @f4 0x140b016b0
// BSTScatterTableKernel<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle c   bstscattertable.h:342
namespace f4m_140b016c0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140b016c0

// @f4 0x140b01720
// IsInSortedArray<TESBoundObject const *,ArrayQuickSortFunctor<TESBoundObject const *>,BSTArrayHeapAllocator>   bstarrayalg.inl:389
namespace f4m_140b01730 {
// IsInSortedArray_f: 20 bytes.
// Nullary predicate: reports whether the callee returns a value other than -1.

int SortedFind_f();

bool IsInSortedArray_f()
{
    return SortedFind_f() != -1;
}
}   // namespace f4m_140b01730

// @f4 0x140b01740
// IsInSortedArray<TESBoundObject const *,BSTArrayHeapAllocator>   bstarrayalg.inl:394
namespace f4m_140b01750 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

// src: PC_PDB_2019 (ArrayQuickSortFunctor<T>: orders by operator< and operator>)
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& arLeft, const T& arRight) const
    {
        if (arLeft > arRight)
            return 1;
        if (arRight <= arLeft)
            return 0;
        return -1;
    }
};

// Binary search of a sorted array: the index of an element equal to the key (and found set), else where the key
// would go.
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arKey, const Functor& arCompare, bool& arbFound)
{
    uint32_t uiIndex = (uint32_t)-1;
    arbFound = false;
    if (arArray.GetSize() == 0)
        return 0;
    int iLow = 0;
    int iHigh = arArray.GetSize() - 1;
    while (iLow <= iHigh && uiIndex == (uint32_t)-1)
    {
        const int iMiddle = iLow + ((iHigh - iLow) >> 1);
        const int iOrder = arCompare(arKey, arArray[iMiddle]);
        if (iOrder > 0)
            iLow = iMiddle + 1;
        else if (iOrder < 0)
            iHigh = iMiddle - 1;
        else
        {
            uiIndex = iMiddle;
            arbFound = true;
        }
    }
    if (uiIndex != (uint32_t)-1)
        return uiIndex;
    return iLow;
}

// Whether the sorted array holds the item.
// src: PC_PDB_2019 0x140b01750
template <class T, class Allocator>
bool IsInSortedArray(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    bool bFound;
    const uint32_t uiInsertIndex = FindFirstGreaterEqualSorted(arArray, arValue, ArrayQuickSortFunctor<T>(), bFound);
    const uint32_t uiIndex = bFound ? uiInsertIndex : (uint32_t)-1;
    return uiIndex != (uint32_t)-1;
}

class TESBoundObject;

template bool IsInSortedArray<const TESBoundObject*, BSTArrayHeapAllocator>(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arArray, const TESBoundObject* const& arValue);
}   // namespace f4m_140b01750

// @f4 0x140b017e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:962
namespace f4m_140b017f0 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_140b017f0

// @f4 0x140b018a0
// BSTScatterTableBase<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle con   bstscattertable.h:962
namespace f4m_140b018b0 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void InventoryInterface_Handle_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_2(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    InventoryInterface_Handle_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_140b018b0

// @f4 0x140b01960
// BSTScatterTableBase<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle con   bstscattertable.h:962
namespace f4m_140b01970 {
struct SlotEntry_140b01970;
struct SlotObject_140b01970;

void BSTScatterTableBase_dtor(void*);
void InventoryInterface_Handle_dtor(SlotEntry_140b01970*);
void MemoryManager_Deallocate(void*, void*, bool);
void MemoryManager_UpdateInitState(void*, int*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct SlotTable_140b01970 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    SlotEntry_140b01970* entries;
};

struct SlotEntry_140b01970 {
    uint64_t unk00;
    SlotObject_140b01970* object;
    int64_t unk10;
};

struct SlotObject_140b01970 {
    uint64_t unk00;
    uint64_t unk08;
};

int BSTScatterTableBase_KillTable_3(SlotTable_140b01970* self, void* unused, bool freeAll)
{
    SlotEntry_140b01970* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                SlotObject_140b01970* object = entry->object;
                if (object != nullptr)
                {
                    BSTScatterTableBase_dtor(&object->unk08);
                    if (DAT_1438cce00 != 2)
                    {
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
                }
                entry->unk10 = 0;
                InventoryInterface_Handle_dtor(entry);
            }
            ++entry;
        }
        if (freeAll)
        {
            SlotEntry_140b01970* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_140b01970

// @f4 0x140b01a60
// BSTScatterTableKernel<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle c   bstscattertable.h:438
namespace f4m_140b01a70 {
struct KeyObj_140b01a70 { uint32_t pData; };
extern "C" void InventoryInterface_Handle_ctor(KeyObj_140b01a70* dst, const KeyObj_140b01a70* src);

struct ScatterEntry_140b01a70;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_140b01a70* dst, ScatterEntry_140b01a70* next, const KeyObj_140b01a70* key, const uint64_t* value);

struct ScatterEntry_140b01a70 {
    KeyObj_140b01a70 key;
    uint64_t value;
    ScatterEntry_140b01a70* next;
    __forceinline ScatterEntry_140b01a70(ScatterEntry_140b01a70* nextEntry, const KeyObj_140b01a70& newKey, const uint64_t& newValue) {
        InventoryInterface_Handle_ctor(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_140b01a70;
extern ScatterEntry_140b01a70* BSTScatterTableKernel_GetNewEntry(ScatterTable_140b01a70* table, ScatterEntry_140b01a70* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140b01a70 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140b01a70* sentinel;
    bool SetAt(ScatterEntry_140b01a70* entries, uint32_t hash, const KeyObj_140b01a70* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x140b01a70
bool ScatterTable_140b01a70::SetAt(ScatterEntry_140b01a70* entries, uint32_t hash, const KeyObj_140b01a70* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140b01a70* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140b01a70(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140b01a70* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140b01a70* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_140b01a70* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140b01a70), entry, sizeof(ScatterEntry_140b01a70));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140b01a70

// @f4 0x140b01bd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:438
namespace f4m_140b01be0 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140b01be0

// @f4 0x140b01d40
// BSTScatterTableBase<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle con   bstscattertable.h:1058
namespace f4m_140b01d50 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_140b01d50

// @f4 0x140b01dd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:1058
namespace f4m_140b01de0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140b01de0

// @f4 0x140b01e60
// SortedFind<TESBoundObject const *,ArrayQuickSortFunctor<TESBoundObject const *>,BSTArrayHeapAllocator,TESBoundObject const *>   bstarrayalg.inl:372
namespace f4m_140b01e70 {
// src: PC_PDB_2019 0x140b01e70
// SortedFind<TESBoundObject const*,ArrayQuickSortFunctor<TESBoundObject const*>,BSTArrayHeapAllocator,TESBoundObject const*>
// (Game/Interface/Menus/BarterMenu.cpp)

class TESBoundObject;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(Allocator::data)[aiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& arLeft, const T& arRight) const { return arLeft > arRight; }
};

template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiFound = 0xFFFFFFFF;
    int iHigh = arArray.size;
    if (iHigh == 0) {
        uiFound = iLow;
    } else {
        --iHigh;
        if (iHigh >= 0) {
            while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
                int iMid = iLow + ((iHigh - iLow) >> 1);
                if (!arFunctor(arValue, arArray[iMid])) {
                    if (arFunctor(arArray[iMid], arValue)) {
                        iHigh = iMid - 1;
                    } else {
                        uiFound = iMid;
                        arbFoundExact = true;
                    }
                } else {
                    iLow = iMid + 1;
                }
            }
        }
        if (uiFound == 0xFFFFFFFF)
            uiFound = iLow;
    }
    return uiFound;
}

template <class T, class Functor, class Allocator, class V>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor)
{
    unsigned int uiResult = 0xFFFFFFFF;
    bool bFound;
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFound);
    return bFound ? uiIndex : uiResult;
}

template unsigned int SortedFind<const TESBoundObject*, ArrayQuickSortFunctor<const TESBoundObject*>, BSTArrayHeapAllocator, const TESBoundObject*>(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>&, const TESBoundObject* const&, const ArrayQuickSortFunctor<const TESBoundObject*>&);
}   // namespace f4m_140b01e70

// @f4 0x140b01f00
// SortedInsert<TESBoundObject const *,ArrayQuickSortFunctor<TESBoundObject const *>,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_140b01f10 {
class SortedArray;

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, const uint64_t& entry);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const uint64_t& entry);

int32_t SortedInsert_f(SortedArray* entries, const uint64_t& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_140b01f10

// @f4 0x140b01f40
// SortedInsert<TESBoundObject const *,BSTArrayHeapAllocator>   bstarrayalg.inl:346
namespace f4m_140b01f50 {
class TESBoundObject;
typedef const TESBoundObject* BoundObjectPointer;

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140b01f50
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<BoundObjectPointer, BSTArrayHeapAllocator>&, const BoundObjectPointer&);
}   // namespace f4m_140b01f50

// @f4 0x140b01fe0
// SortedInsert<InventoryUserUIInterfaceEntry,ContainerMenuBase::ItemSorter,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_140b01ff0 {
class SortedArray;
struct ArrayEntry;
class EntryOrder;

extern int32_t FindFirstGreaterEqualSorted_2(const SortedArray* entries, const ArrayEntry& entry, const EntryOrder& compare);
extern void BSTArray_Insert_2(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_2(SortedArray* entries, const ArrayEntry& entry, const EntryOrder& compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_2(entries, entry, compare);
    if (index != -1)
        BSTArray_Insert_2(entries, index, entry);
    return index;
}
}   // namespace f4m_140b01ff0

// @f4 0x140b02060
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,BSGFxShaderFXTarget,char const [28]>   bsgfxobject.h:91
namespace f4m_140b02070 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* BSGFxShaderFXTarget_ctor(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = BSGFxShaderFXTarget_ctor(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140b02070

// @f4 0x140b02130
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,BSGFxShaderFXTarget,char const [42]>   bsgfxobject.h:91
namespace f4m_140b02140 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* BSGFxShaderFXTarget_ctor(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_2(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = BSGFxShaderFXTarget_ctor(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140b02140

// @f4 0x140b02370
// BSTScatterTableDefaultKVStorage<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *>::BSTScatterTableDefaultKVStorage<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *>   bstscattertable.h:1611
namespace f4m_140b02380 {
void InventoryInterface_Handle_ctor(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    InventoryInterface_Handle_ctor(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140b02380

// @f4 0x140b023b0
// BSTScatterTableEntry<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<InventoryInterface::Handle const ,BarterMenu::ItemBarterData    bstscattertable.h:70
namespace f4m_140b023c0 {
void InventoryInterface_Handle_ctor(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor(char* p0, char* p1, void* p2, char* p3)
{
    InventoryInterface_Handle_ctor(p0, p2);
    char* v2 = *reinterpret_cast<char**>(p3);
    *reinterpret_cast<char**>((p0 + 0x8)) = v2;
    *reinterpret_cast<char**>((p0 + 0x10)) = p1;
    return p0;
}
}   // namespace f4m_140b023c0

// @f4 0x140b02470
// TMenuFactory<BarterMenu,&g_pBarterMenuNameA>::TMenuFactory<BarterMenu,&g_pBarterMenuNameA>   tmenufactory.h:39
namespace f4m_140b02480 {
struct MenuManager;

extern MenuManager* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

MenuManager* UI_ctor(unsigned char* source);
void TMenuFactory_CreateMenu();
void UI_RegisterMenu(MenuManager* manager, const char* name, void (*create)(), void* context);

void* TMenuFactory_ctor(void* object, void* context)
{
    MenuManager* manager = DAT_1458d0898;
    if (manager == NULL)
    {
        manager = UI_ctor(DAT_145a66dd0);
        DAT_1458d0898 = manager;
    }
    UI_RegisterMenu(manager, "BarterMenu", TMenuFactory_CreateMenu, context);
    return object;
}
}   // namespace f4m_140b02480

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

// @f4 0x140b02640
// InventoryUpdateData::InventoryUpdateData   uimessagedata.h:293
namespace f4m_140b02650 {
extern "C" void UIMessage_ctor(void* self);
extern "C" int BSUntypedPointerHandle_hNull;

struct __declspec(novtable) UIMessage
{
    virtual void MessageVirtual();
    uint8_t m_auGap08[0x10];
    __forceinline UIMessage() { UIMessage_ctor(this); }
};

struct InventoryUpdateData : UIMessage
{
    uint32_t m_uField18;    // 0x18
    uint8_t  m_auGap1c[4];
    void*    m_pField20;    // 0x20

    InventoryUpdateData();
    virtual void UpdateVirtual();
};

InventoryUpdateData::InventoryUpdateData()
{
    m_uField18 = BSUntypedPointerHandle_hNull;
    void** slot = &m_pField20;
    *slot = NULL;
}
}   // namespace f4m_140b02650

// @f4 0x140b02770
// BSTScatterTableBase<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle con   bstscattertable.h:1024
namespace f4m_140b02780 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor(TableEntry* entry, void** value);
void InventoryInterface_Handle_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_2(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                entry->next = NULL;
                InventoryInterface_Handle_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_140b02780

// @f4 0x140b02840
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:1024
namespace f4m_140b02850 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSTScatterTableKernel_NoOpFunctor_2(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_dtor(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_2(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_140b02850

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

// @f4 0x140b02c30
// BSContainer::HashMapDeleter<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *>::operator()   bsthashmaputils.h:36
namespace f4m_140b02c40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSContainer_HashMapDeleter_op_call(char* arg0, char* arg1, char* arg2)
{
    if (arg2 != 0) {
        BSTScatterTableBase_dtor((arg2 + 0x8));
        int value2 = DAT_1438cce00;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg2, false);
    }
    return 1;
}
}   // namespace f4m_140b02c40

// @f4 0x140b02cd0
// nsBarterMenu::CancelTradeInProgressCallback::operator()   bartermenu.cpp:129
namespace f4m_140b02ce0 {
void BarterMenu_ClearTradingData(char*);
void ContainerMenuBase_SetMessageBoxMode(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void nsBarterMenu_CancelTradeInProgressCallback_op_call(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
        BarterMenu_ClearTradingData(value1);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
    ContainerMenuBase_SetMessageBoxMode(value3, 0);
}
}   // namespace f4m_140b02ce0

// @f4 0x140b02d00
// nsBarterMenu::ConfirmInvestmentCallback::operator()   bartermenu.cpp:195
namespace f4m_140b02d10 {
void BarterMenu_CompleteInvestment(char*, uint32_t);
void ContainerMenuBase_SetMessageBoxMode(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void nsBarterMenu_ConfirmInvestmentCallback_op_call(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x18));
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
        BarterMenu_CompleteInvestment(value2, value1);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0x10));
    ContainerMenuBase_SetMessageBoxMode(value4, 0);
}
}   // namespace f4m_140b02d10

// @f4 0x140b02d30
// nsBarterMenu::ConfirmTradeCallback::operator()   bartermenu.cpp:151
namespace f4m_140b02d40 {
void BarterMenu_CompleteTrade(char*);
void ContainerMenuBase_SetMessageBoxMode(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void nsBarterMenu_ConfirmTradeCallback_op_call(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
        BarterMenu_CompleteTrade(value1);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
    ContainerMenuBase_SetMessageBoxMode(value3, 0);
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x10));
    *reinterpret_cast<uint8_t*>((value5 + 0x578)) = 0;
}
}   // namespace f4m_140b02d40

// @f4 0x140b02d70
// nsBarterMenu::HideMenuCallback::operator()   bartermenu.cpp:174
namespace f4m_140b02d80 {
char* InterfaceStrings_QBarterMenu();
void UIMessageQueue_AddMessage_2(char*, char*, uint32_t);
void ContainerMenuBase_SetMessageBoxMode(char*, uint32_t);
extern char* DAT_1458d0ac8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void nsBarterMenu_HideMenuCallback_op_call(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        char* value1 = DAT_1458d0ac8;
        char* result2 = InterfaceStrings_QBarterMenu();
        UIMessageQueue_AddMessage_2(value1, result2, 3);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0x10));
    ContainerMenuBase_SetMessageBoxMode(value4, 0);
    char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
    *reinterpret_cast<uint8_t*>((value6 + 0x578)) = 0;
}
}   // namespace f4m_140b02d80

// @f4 0x140b02dc0
// nsBarterMenu::ValidFunc::operator()   bartermenu.cpp:67
namespace f4m_140b02dd0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  bool operator==(const BSPointerHandle &rhs) const { return this->value == rhs.value; }
};

class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[0x18];
};
class TESBoundObject;
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  ObjectRefHandle GetHandle() throw();
};
class Actor : public TESObjectREFR {
public:
  bool CalculateSellsBuysObject(TESBoundObject *apObject, bool abBuying, bool abStolen, bool abBypassStolenCheck,
                                bool abBypassKeywordCheck) throw();
};
class PlayerCharacter : public Actor {
public:
  bool IsFriendAnOwner(TESForm *apOwner, int aiValue) const throw();
};
extern PlayerCharacter *pPlayer;
static inline PlayerCharacter *GetPlayer() { return pPlayer; }

extern bool BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) throw();

class ExtraDataList {
public:
  TESForm *GetOwner() const throw();
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    virtual ~Stack() throw();
    char stackData[0x8];
    Stack *pNextStack;
    ExtraDataList *pExtra;
  };
  TESBoundObject *pObject;
  Stack *pStackData;

  bool IsQuestObject(unsigned int auiStackID) const throw();
  int GetInventoryValue(unsigned int auiStackID, bool abScale) const throw();
  template <class F> __forceinline void FindValidStack(const F &arFunctor) const {
    Stack *pstack = pStackData;
    bool bstop = false;
    while (!bstop && pstack) {
      bstop = arFunctor(pstack);
      pstack = pstack->pNextStack;
    }
  }
};

namespace InventoryUserUIUtils {
bool IsValidItem(const BGSInventoryItem &arItem, unsigned int auiStackID) throw();
}

struct StolenCheck {
  bool &bitemIsStolen;
  const BGSInventoryItem &arItem;
  unsigned int &stackID;
  __forceinline StolenCheck(bool &abItemIsStolen, const BGSInventoryItem &aItem, unsigned int &aStackID)
      : bitemIsStolen(abItemIsStolen), arItem(aItem), stackID(aStackID) {}
  __forceinline bool operator()(BGSInventoryItem::Stack *apStack) const {
    TESForm *powner = apStack->pExtra->GetOwner();
    bitemIsStolen = powner && !GetPlayer()->IsFriendAnOwner(powner, arItem.GetInventoryValue(stackID++, false));
    return bitemIsStolen;
  }
};

class InventoryFilterFunc {
public:
  virtual bool operator()(const BGSInventoryItem &arItem, unsigned int aStackID) const = 0;
  ObjectRefHandle hInventoryRef;
};

namespace nsBarterMenu {
class ValidFunc : public InventoryFilterFunc {
public:
  virtual bool operator()(const BGSInventoryItem &arItem, unsigned int aStackID) const;
  char pad[0x8];
  Actor *pVendor;
};

// src: PC_PDB_2019 0x140b02dd0
bool ValidFunc::operator()(const BGSInventoryItem &arItem, unsigned int aStackID) const {
  if (!InventoryUserUIUtils::IsValidItem(arItem, aStackID) ||
      (hInventoryRef == pPlayer->GetHandle() && arItem.IsQuestObject(0)))
    return false;
  bool bitemIsStolen = false;
  unsigned int stackID = 0;
  StolenCheck check(bitemIsStolen, arItem, stackID);
  arItem.FindValidStack(check);
  NiPointer<TESObjectREFR> spinventoryRef;
  BSPointerHandleManagerInterface_GetSmartPointer(hInventoryRef, spinventoryRef);
  return !pVendor || pVendor->CalculateSellsBuysObject(arItem.pObject, hInventoryRef == pPlayer->GetHandle(),
                                                       bitemIsStolen, false, false);
}
} // namespace nsBarterMenu
}   // namespace f4m_140b02dd0

// @f4 0x140b02f60
// nsBarterMenu::VendorCapsTooLowCallback::operator()   bartermenu.cpp:106
namespace f4m_140b02f70 {
void BarterMenu_CompleteTrade(char*);
void ContainerMenuBase_SetMessageBoxMode(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void nsBarterMenu_VendorCapsTooLowCallback_op_call(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
        BarterMenu_CompleteTrade(value1);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
    ContainerMenuBase_SetMessageBoxMode(value3, 0);
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x10));
    *reinterpret_cast<uint8_t*>((value5 + 0x578)) = 0;
}
}   // namespace f4m_140b02f70

// @f4 0x140b02fc0
// BSTScatterTableEntry<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140b02fd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void InventoryInterface_Handle_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    InventoryInterface_Handle_dtor(apArg1, apArg2);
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
}   // namespace f4m_140b02fd0

// @f4 0x140b03020
// BSTScatterTableEntry<unsigned int,int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140b03030 {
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
}   // namespace f4m_140b03030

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

// @f4 0x140b030b0
// nsBarterMenu::CancelTradeInProgressCallback::`scalar deleting destructor'
namespace f4m_140b030c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVCancelTradeInProgressCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class CancelTradeInProgressCallback : public IMessageBoxCallback {
    public:
        virtual ~CancelTradeInProgressCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::CancelTradeInProgressCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::CancelTradeInProgressCallback* object, unsigned int flags)
{
    object->nsBarterMenu::CancelTradeInProgressCallback::~CancelTradeInProgressCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b030c0

// @f4 0x140b03100
// nsBarterMenu::ConfirmInvestmentCallback::`scalar deleting destructor'
namespace f4m_140b03110 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVConfirmInvestmentCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class ConfirmInvestmentCallback : public IMessageBoxCallback {
    public:
        virtual ~ConfirmInvestmentCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::ConfirmInvestmentCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::ConfirmInvestmentCallback* object, unsigned int flags)
{
    object->nsBarterMenu::ConfirmInvestmentCallback::~ConfirmInvestmentCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b03110

// @f4 0x140b03150
// nsBarterMenu::ConfirmTradeCallback::`scalar deleting destructor'
namespace f4m_140b03160 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVConfirmTradeCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class ConfirmTradeCallback : public IMessageBoxCallback {
    public:
        virtual ~ConfirmTradeCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::ConfirmTradeCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::ConfirmTradeCallback* object, unsigned int flags)
{
    object->nsBarterMenu::ConfirmTradeCallback::~ConfirmTradeCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b03160

// @f4 0x140b031a0
// nsBarterMenu::HideMenuCallback::`scalar deleting destructor'
namespace f4m_140b031b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVHideMenuCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class HideMenuCallback : public IMessageBoxCallback {
    public:
        virtual ~HideMenuCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::HideMenuCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::HideMenuCallback* object, unsigned int flags)
{
    object->nsBarterMenu::HideMenuCallback::~HideMenuCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b031b0

// @f4 0x140b031f0
// InventoryUpdateData::`scalar deleting destructor'
namespace f4m_140b03200 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void UIMessage_dtor(void* object);

// src: RTTI (IUIMessageData, vtable slot 0 is its scalar deleting destructor)
class IUIMessageData
{
public:
	virtual ~IUIMessageData() { UIMessage_dtor(this); }

	void* InventoryUpdateData_scalar_deleting_destructor(unsigned int flags);
};

void* IUIMessageData::InventoryUpdateData_scalar_deleting_destructor(unsigned int flags)
{
	this->IUIMessageData::~IUIMessageData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140b03200

// @f4 0x140b03250
// BarterMenu::ItemBarterData::`scalar deleting destructor'
namespace f4m_140b03260 {
// The shared scrap heap and its one-time initialisation state.
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

// Releases a reference held by the sub-object at offset 8.
extern "C" void BSTScatterTableBase_dtor(void* subObject, uint32_t flags);
// Ensures the shared scrap heap is initialised.
extern "C" void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
// Frees a block back to the shared scrap heap.
extern "C" void MemoryManager_Deallocate(void* heap, void* block, uint32_t alignment);

struct SubObject {
    void* unk00;
};

struct Target {
    void* unk00;
    SubObject subObject;
};

// Releases references on self and, when requested, frees it from the scrap heap.
Target* BarterMenu_ItemBarterData_scalar_deleting_destructor(Target* self, uint32_t flags)
{
    BSTScatterTableBase_dtor(&self->subObject, flags);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140b03260

// @f4 0x140b032b0
// OpenBarterMenuMessage::`scalar deleting destructor'
namespace f4m_140b032c0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class IUIMessageData;
void UIMessage_dtor(IUIMessageData*) throw();

class IUIMessageData
{
public:
    virtual ~IUIMessageData() throw() { UIMessage_dtor(this); }
    IUIMessageData* OpenBarterMenuMessage_scalar_deleting_destructor(uint32_t flags);
};

IUIMessageData* IUIMessageData::OpenBarterMenuMessage_scalar_deleting_destructor(uint32_t flags)
{
    this->IUIMessageData::~IUIMessageData();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140b032c0

// @f4 0x140b03310
// nsBarterMenu::VendorCapsTooLowCallback::`scalar deleting destructor'
namespace f4m_140b03320 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVVendorCapsTooLowCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class VendorCapsTooLowCallback : public IMessageBoxCallback {
    public:
        virtual ~VendorCapsTooLowCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::VendorCapsTooLowCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::VendorCapsTooLowCallback* object, unsigned int flags)
{
    object->nsBarterMenu::VendorCapsTooLowCallback::~VendorCapsTooLowCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b03320

// @f4 0x140b03380
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140b03390 {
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
}   // namespace f4m_140b03390

// @f4 0x140b033d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140b033e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140b033e0

// @f4 0x140b034e0
// BSTScatterTableKernel<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle c   bstscattertable.h:209
namespace f4m_140b034f0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void InventoryInterface_Handle_ctor(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    InventoryInterface_Handle_ctor(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_140b034f0

// @f4 0x140b035e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140b035f0 {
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
}   // namespace f4m_140b035f0

// @f4 0x140b03620
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140b03630 {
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
}   // namespace f4m_140b03630

// @f4 0x140b03730
// BSTScatterTableKernel<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle c   bstscattertable.h:301
namespace f4m_140b03740 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140b03740

// @f4 0x140b037e0
// BSTScatterTableBase<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle con   bstscattertable.h:1133
namespace f4m_140b037f0 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140b037f0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140b037f0* next;
};

struct HashMap_140b037f0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140b037f0* sentinel;
    uint64_t unk18;
    HashMapEntry_140b037f0* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_140b037f0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140b037f0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140b037f0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140b037f0

// @f4 0x140b03870
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:1133
namespace f4m_140b03880 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_2(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_140b03880

// @f4 0x140b03910
// BarterMenu::ItemBarterData::GetBarterQuantity   bartermenu.h:89
namespace f4m_140b03920 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEntry = apData;
                pEnd = apData + auiCapacity;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

struct BSTDefaultScatterTable;

class BarterMenu
{
public:
    struct ItemBarterData
    {
        int GetBarterQuantity() const;

        BSTHashMap<unsigned int, int, BSTDefaultScatterTable> StackQuantityMap;
        unsigned int CapsOwedByPlayer;
    };
};

// src: PC_PDB_2019 0x140b03920
int BarterMenu::ItemBarterData::GetBarterQuantity() const
{
    int iQuantity = 0;
    for (BSTHashMap<unsigned int, int, BSTDefaultScatterTable>::const_iterator it = StackQuantityMap.begin(), itEnd = StackQuantityMap.end(); it != itEnd; ++it)
        iQuantity += it->kValue;
    return iQuantity;
}
}   // namespace f4m_140b03920

// @f4 0x140b03980
// Scaleform::GFx::Value::GetBool   gfx_player.h:924
namespace f4m_140b03990 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int GFx_Value_GetBool(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140b03990

// @f4 0x140b03990
// BGSInventoryItem::GetInventoryValue   bgsinventoryitem.h:234
namespace f4m_140b039a0 {
// BGSInventoryItem_GetInventoryValue: receives the forwarded first argument and the zero-extended second.
int BGSInventoryItem_GetInventoryValue(int a, unsigned int b);

// BGSInventoryItem_GetInventoryValue_2: forwards its first argument unchanged, truncates its second
// argument to an unsigned short, and tails into BGSInventoryItem_GetInventoryValue.
int BGSInventoryItem_GetInventoryValue_2(int a, int b) {
    return BGSInventoryItem_GetInventoryValue(a, (unsigned short)b);
}
}   // namespace f4m_140b039a0

// @f4 0x140b039a0
// BSTScatterTableKernel<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle c   bstscattertable.h:236
namespace f4m_140b039b0 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140b039b0

// @f4 0x140b03a00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:236
namespace f4m_140b03a10 {
struct HashEntry_140b03a10
{
    uint64_t value;     // 00
    HashEntry_140b03a10* next;    // 08
};

struct HashTable_140b03a10
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140b03a10* BSTScatterTableKernel_GetNewEntry_2(HashTable_140b03a10* table, HashEntry_140b03a10* entries)
{
    HashEntry_140b03a10* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140b03a10* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140b03a10

// @f4 0x140b03a50
// BSTScatterTableKernel<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle c   bstscattertable.h:171
namespace f4m_140b03a60 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140b03a60

// @f4 0x140b03a70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:171
namespace f4m_140b03a80 {
// 16-byte scatter-table entry: an entry is in use when its chain link is set.
struct ScatterEntry
{
    void* value;         // 00
    ScatterEntry* next;  // 08
};

// Returns the first entry in [entry, end) that is in use, or end.
ScatterEntry* BSTScatterTableKernel_GetOccupied_2(ScatterEntry* entry, ScatterEntry* end)
{
    bool found = false;
    while (!found && entry < end)
    {
        if (entry->next)
            found = true;
        else
            ++entry;
    }
    return entry;
}
}   // namespace f4m_140b03a80

// @f4 0x140b03a90
// BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle const >::Hash   bstscattertable.h:1634
namespace f4m_140b03aa0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_Hash(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_140b03aa0

// @f4 0x140b03b50
// BSTSingletonSDM<UI,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140b03b60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0898;
extern SingletonSource DAT_145a66dd0;
Singleton* UI_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
}
}   // namespace f4m_140b03b60

// @f4 0x140b03b80
// BSTSingletonSDMBase<BSTSDMTraits<UI,BSTSingletonSDMOpStaticBuffer<UI> > >::InitSDM   bstsingleton.h:101
namespace f4m_140b03b90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0898;
extern SingletonSource DAT_145a66dd0;
Singleton* UI_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
}
}   // namespace f4m_140b03b90

// @f4 0x140b03bf0
// BSTArray<TESBoundObject const *,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140b03c00 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_140b03c00

// @f4 0x140b03c60
// BSTArray<TESBoundObject const *,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140b03c70 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140b03c70

// @f4 0x140b03ca0
// Scaleform::GFx::Value::Invoke   gfx_player.h:1018
namespace f4m_140b03cb0 {
void Value_ObjectInterface_Invoke(char*, char*, char*, char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GFx_Value_Invoke(char* arg0, char* arg1, char* arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = value1 & 0x8f;
    bool value5 = value4 == 0xA;
    Value_ObjectInterface_Invoke(value3, value2, arg2, arg1, 0, 0, value5);
}
}   // namespace f4m_140b03cb0

// @f4 0x140b03ce0
// Scaleform::GFx::Value::Invoke   gfx_player.h:1011
namespace f4m_140b03cf0 {
// Runs the operation on the two objects.  src: reasoned name
extern "C" void Value_ObjectInterface_Invoke(void* a0, void* a1, void* a3, void* a2, void* a4, void* a5, bool aFlag);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;           // 0x00
    unsigned int m_u8;    // 0x08
    char pad00c[0x04];
    void* m_p10;          // 0x10
};

// Runs the operation with the state flag.
// src: reasoned name
void GFx_Value_Invoke_2(Self* self, void* a2, void* a3, void* a4, void* a5)
{
    bool flag = (self->m_u8 & 0x8f) == 0xa;
    Value_ObjectInterface_Invoke(self->m_p0, self->m_p10, a3, a2, a4, a5, flag);
}
}   // namespace f4m_140b03cf0

// @f4 0x140b03d30
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::MoveItems   bstarray.inl:1478
namespace f4m_140b03d40 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize2(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(items, dest, source, count, 0x2);
}
}   // namespace f4m_140b03d40

// @f4 0x140b03d70
// BSTScatterTableKernel<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle c   bstscattertable.h:148
namespace f4m_140b03d80 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140b03d80

// @f4 0x140b03d80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:148
namespace f4m_140b03d90 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140b03d90

// @f4 0x140b03d90
// IMenu::PostDisplay   imenu.h:78
namespace f4m_140b03da0 {
class BarterMenu;

// src: RTTI (slot 6 of BarterMenu's vtable, shared with 54 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void IMenu_PostDisplay(BarterMenu* object)
{
}
}   // namespace f4m_140b03da0

// @f4 0x140b03da0
// BSTSingletonSDMOpStaticBuffer<UI>::QBuffer   bstsingleton.h:212
namespace f4m_140b03db0 {
extern char DAT_145a66dd0;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_QBuffer() const
{
    return &DAT_145a66dd0;
}
}   // namespace f4m_140b03db0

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

// @f4 0x140b04130
// BSTScatterTableBase<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle con   bstscattertable.h:916
namespace f4m_140b04140 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140b04140
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_140b04140* next;
};

struct Table_FUN_140b04140
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140b04140* entries;
};

void BSTScatterTableKernel_SetAt_4(Table_FUN_140b04140* table, Entry_FUN_140b04140* entries, unsigned int hash, Entry_FUN_140b04140* source);

void BSTScatterTableBase_Rehash_3(Table_FUN_140b04140* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140b04140* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140b04140* entries = (Entry_FUN_140b04140*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140b04140), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140b04140* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140b04140

// @f4 0x140b04240
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:916
namespace f4m_140b04250 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140b04250
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140b04250* next;
};

struct Table_FUN_140b04250
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140b04250* entries;
};

void BSTScatterTableKernel_SetAt_5(Table_FUN_140b04250* table, Entry_FUN_140b04250* entries, unsigned int hash, Entry_FUN_140b04250* source);

void BSTScatterTableBase_Rehash(Table_FUN_140b04250* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140b04250* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140b04250* entries = (Entry_FUN_140b04250*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140b04250), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140b04250* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_5(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140b04250

// @f4 0x140b04350
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::Remove   bstarray.inl:1040
namespace f4m_140b04360 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize2(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x2);
    entries->size -= count;
}
}   // namespace f4m_140b04360

// @f4 0x140b043d0
// BSTHashMapBase<BSTHashMapTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTDefaultScatterTable<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140b043e0 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140b043e0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140b043e0
{
	void*           vtbl;   // 00
	Table_140b043e0 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_140b043e0::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_140b043e0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140b043e0

// @f4 0x140b04430
// BSTScatterTableKernel<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle c   bstscattertable.h:681
namespace f4m_140b04440 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140b04440

// @f4 0x140b04460
// BSTScatterTableBase<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle con   bstscattertable.h:1150
namespace f4m_140b04470 {
// BSTScatterTableBase_RemoveAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140b04470
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_140b04470::BSTScatterTableBase_RemoveAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_140b04470* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140b04470

// @f4 0x140b044c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:1442
namespace f4m_140b044d0 {
struct ScatterEntry {
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;
};

struct ScatterRange {
    ScatterEntry* current;
    ScatterEntry* end;
};

struct ScatterTable {
    uint32_t field_00;
    uint32_t hashSize;
    uint32_t count;
    uint32_t field_0c;
    ScatterEntry* sentinel;
    uint64_t field_18;
    ScatterEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

static bool IsEmptyEntry(const ScatterEntry* entry, const ScatterEntry* end) {
    return entry < end && entry->next == 0;
}

// Removes the current entry from its chain (or moves a later entry into its place), then advances the range
// past empty slots.
ScatterRange* BSTScatterTableBase_RemoveAtImpl_2(ScatterTable* table, ScatterRange* __restrict result, ScatterRange* __restrict in) {
    ScatterEntry* current = in->current;
    if (current != 0) {
        ScatterEntry* next = current->next;
        if (next != 0) {
            ScatterEntry* vacated;
            if (next == table->sentinel) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, current->key, 0);
                ScatterEntry* bucket = &table->entries[(table->hashSize - 1) & hash];
                if (bucket != current) {
                    ScatterEntry* previous = bucket;
                    while (previous->next != current) {
                        previous = previous->next;
                    }
                    previous->next = table->sentinel;
                }
                vacated = current;
                ++current;
            } else {
                current->key = next->key;
                current->value = next->value;
                current->next = next->next;
                if (next < current) {
                    ++current;
                }
                vacated = next;
            }
            vacated->next = 0;
            ++table->count;
        }
        while (IsEmptyEntry(current, in->end)) {
            ++current;
        }
    }
    result->current = current;
    result->end = in->end;
    return result;
}
}   // namespace f4m_140b044d0

// @f4 0x140b045b0
// InventoryUserUIInterfaceEntry::RemoveStackID   inventoryuseruiinterface.h:83
namespace f4m_140b045c0 {
// Small-buffer allocator holding a 31-bit allocation size, a 1-bit inline flag,
// and either a heap buffer pointer or an inline byte buffer.
// src: PC_PDB_2019 BSTSmallArrayHeapAllocator<N>
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const
    {
        return bLocal ? static_cast<const void*>(cLocalBuffer) : pHeapBuffer;
    }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

// Dynamic array combining an allocator base with the shared element count base.
// src: PC_PDB_2019 BSTArray<T, Allocator>
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const
    {
        return static_cast<const T*>(Allocator::QBuffer())[auiIndex];
    }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
};

// Default ascending ordering predicate used for sorted BSTArray searches.
// src: PC_PDB_2019 ArrayQuickSortFunctor<T>
template <class T>
struct ArrayQuickSortFunctor
{
    bool operator()(const T& arLeft, const T& arRight) const
    {
        return arRight > arLeft;
    }
};

// Binary-searches a sorted BSTArray for arValue, returning either the exact
// match index (setting arbFoundExact) or the insertion index of the first
// element greater than arValue.
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor,
    bool& arbFoundExact)
{
    int iFound = -1;
    arbFoundExact = false;
    if (arArray.size == 0)
    {
        iFound = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1)
        {
            const unsigned int iMid = ((iHigh - iLow) >> 1) + iLow;
            const T& arItem = arArray[iMid];
            if (!arFunctor(arItem, arValue))
            {
                if (arFunctor(arValue, arItem))
                {
                    iHigh = iMid - 1;
                }
                else
                {
                    iFound = iMid;
                    arbFoundExact = true;
                }
            }
            else
            {
                iLow = iMid + 1;
            }
        }
        if (iFound == -1)
        {
            iFound = iLow;
        }
    }
    return iFound;
}

// Finds arValue in a sorted BSTArray, returning its index or 0xFFFFFFFF if absent.
template <class T, class Functor, class Allocator, class Value>
unsigned int SortedFind(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor)
{
    bool bFoundExact = false;
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFoundExact);
    return bFoundExact ? uiIndex : 0xFFFFFFFFu;
}

template <class T, class Allocator>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    return SortedFind(arArray, arValue, ArrayQuickSortFunctor<T>());
}

// Inventory UI entry mapping an inventory handle to its sorted list of stack IDs.
// src: PC_PDB_2019 InventoryUserUIInterfaceEntry
class InventoryUserUIInterfaceEntry
{
public:
    void RemoveStackID(unsigned int aStackID);

    unsigned int hInvHandle;
    unsigned int uiPadding;
    BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> > usStackIndexA;
};

// Removes aStackID from the entry's sorted stack index array if present.
// src: PC_PDB_2019 0x140b045c0
void InventoryUserUIInterfaceEntry::RemoveStackID(unsigned int aStackID)
{
    unsigned short usStackID = static_cast<unsigned short>(aStackID);
    unsigned int uiIndex = SortedFind(usStackIndexA, usStackID);
    if (uiIndex < 0xFFFFFFFFu)
    {
        usStackIndexA.Remove(uiIndex, 1);
    }
}
}   // namespace f4m_140b045c0

// @f4 0x140b046a0
// BSTScatterTableKernel<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle c   bstscattertable.h:370
namespace f4m_140b046b0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140b046b0

// @f4 0x140b047f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:370
namespace f4m_140b04800 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_5(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140b04800

// @f4 0x140b04980
// BSTScatterTableBase<BSTScatterTableTraits<InventoryInterface::Handle const ,BarterMenu::ItemBarterData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle con   bstscattertable.h:1077
namespace f4m_140b04990 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140b04990
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_140b04990* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_140b04990* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_140b04990* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_140b04990

// @f4 0x140b04a10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:1077
namespace f4m_140b04a20 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140b04a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140b04a20* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140b04a20* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_140b04a20* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140b04a20

// @f4 0x142a828b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a828c0 {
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
}   // namespace f4m_142a828c0

// @f4 0x142a828e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a828f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a828f0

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

// @f4 0x142a82940
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a82950 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a82950

// @f4 0x142a82950
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a82960 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a82960

// @f4 0x142a82960
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a82970 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a82970

// @f4 0x142a82970
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a82980 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a82980

// @f4 0x142a82980
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a82990 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a82990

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

// @f4 0x142a829a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a829b0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a829b0

// @f4 0x142a829c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a829d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a829d0

// @f4 0x142a829e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a829f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a829f0

// @f4 0x142a829f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a82a00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a82a00

// @f4 0x142a82a10
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a82a20 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a82a20

// @f4 0x142a82a30
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a82a40 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a82a40

// @f4 0x142a82a50
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a82a60 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a82a60

// @f4 0x142a82a70
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a82a80 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a82a80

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

// @f4 0x142a82ad0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a82ae0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a66d64;
extern float DAT_145a66d68;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a66d64 = fBS2HkScaleSC_f;
    DAT_145a66d68 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a82ae0

// @f4 0x142a82b00
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a82b10 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a66d54;
extern float DAT_145a66d58;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a66d54 = fHk2BSScaleSC;
    DAT_145a66d58 = fHk2BSScaleSC;
}
}   // namespace f4m_142a82b10

// @f4 0x142bcb910
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcb920 {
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
void DestroyNiPtrArray_142bcb920() {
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
}   // namespace f4m_142bcb920

// @f4 0x142bcb970
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcb980 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcb980

// @f4 0x142bcb980
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcb990 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcb990

// @f4 0x142bcb990
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bcb9a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcb9a0

// @f4 0x142bcb9a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bcb9b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bcb9b0

// @f4 0x142bcb9b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcb9c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bcb9c0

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
