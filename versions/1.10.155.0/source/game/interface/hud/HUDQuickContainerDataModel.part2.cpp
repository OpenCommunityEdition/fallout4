#include "f4_common.h"
#include "BSSpinLock.h"
#include <memory>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <type_traits>
#include <cstdint>
#include "Setting.h"

// @f4 0x140a91620
// HUDQuickContainerDataModel::ProcessEvent   hudquickcontainerdatamodel.cpp:874
namespace f4m_140a91630 {
class TESObjectREFR;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    unsigned int handle;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum ContainerMenuMode {};
struct OpenContainerMenuEventData {
    ObjectRefHandle hContainerRef;
    ContainerMenuMode eMode;
    bool ContainerAnimatingOpen;
};

enum BSEventNotifyControl { kContinue };
template <class Event> class BSTEventSource;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();

private:
    bool inputEventHandlingEnabled;
};

struct MenuOpenCloseEvent;
struct HUDModeEvent;
struct TESContainerChangedEvent;
struct ClearQuickContainerEvent;
struct MenuModeChangeEvent;

class HUDQuickContainerDataModel : public BSInputEventUser,
                                   public BSTEventSink<MenuOpenCloseEvent>,
                                   public BSTEventSink<HUDModeEvent>,
                                   public BSTEventSink<OpenContainerMenuEventData>,
                                   public BSTEventSink<TESContainerChangedEvent>,
                                   public BSTEventSink<ClearQuickContainerEvent>,
                                   public BSTEventSink<MenuModeChangeEvent> {
    virtual BSEventNotifyControl ProcessEvent(const OpenContainerMenuEventData& arEvent,
                                              BSTEventSource<OpenContainerMenuEventData>*);
    bool GetContainerMenuSuppressed(ObjectRefHandle container) const;
    bool GetPipboyActive() const;
};

enum UI_MESSAGE_TYPE { kShow = 1 };
enum MEM_CONTEXT { kUIContext = 0x42 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

class MemoryManager {
    friend class HUDQuickContainerDataModel;

protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

class UIMessage {
public:
    virtual ~UIMessage();

private:
    BSFixedString menu;
    UI_MESSAGE_TYPE type;
};

class IUIMessageData : public UIMessage {
public:
    static void operator delete(void* storage);
};

class OpenContainerMenuMessage : public IUIMessageData {
public:
    explicit OpenContainerMenuMessage(const OpenContainerMenuEventData& event);
    virtual ~OpenContainerMenuMessage();

private:
    OpenContainerMenuEventData event;
};

namespace InterfaceStrings {
const BSFixedString& QContainerMenu();
}

class UIMessageQueue {
public:
    bool HasMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type) const;

    template <class T>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& data);
};

extern "C" UIMessageQueue* DAT_1458d0ac8;

// src: PC_PDB_2019 0x140a91630
BSEventNotifyControl HUDQuickContainerDataModel::ProcessEvent(
    const OpenContainerMenuEventData& arEvent, BSTEventSource<OpenContainerMenuEventData>*)
{
    if (GetPipboyActive() || GetContainerMenuSuppressed(arEvent.hContainerRef))
        return kContinue;

    UIMessageQueue* queue = DAT_1458d0ac8;
    const BSFixedString& menu = InterfaceStrings::QContainerMenu();
    if (!queue->HasMessage(menu, kShow)) {
        AutoMemContext memoryContext(kUIContext);
        if (DAT_1458d0ac8) {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager& memory = *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
            void* storage = memory.Allocate(sizeof(OpenContainerMenuMessage), 0, false);
            std::unique_ptr<OpenContainerMenuMessage> pdata(
                storage ? ::new (storage) OpenContainerMenuMessage(arEvent) : nullptr);
            UIMessageQueue* queue = DAT_1458d0ac8;
            const BSFixedString& menu = InterfaceStrings::QContainerMenu();
            queue->AddMessage(menu, kShow, pdata);
        }
    }
    return kContinue;
}
}   // namespace f4m_140a91630

// @f4 0x140a92800
// HUDQuickContainerDataModel::TakeSelectedItem   hudquickcontainerdatamodel.cpp:1061
namespace f4m_140a92810 {
class TESObjectREFR;
class TESForm;
class TESBoundObject;
class BGSInventoryItem;
class BGSInventoryInterface {
public:
  TESBoundObject *GetObjectA(const unsigned &) const throw();
  const BGSInventoryItem *RequestInventoryItem(const unsigned &) const throw();
  unsigned GetStealValue(const unsigned &, unsigned, TESObjectREFR *, int, bool) const throw();
};
class PlayerCharacter;
class Actor;
class BGSObjectInstance;
struct NiPoint3;
template <unsigned I, unsigned A>
class BSUntypedPointerHandle {
public:
  unsigned bits;
};
template <class T, class B>
class BSPointerHandle : public B {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &rhs) { this->bits = rhs.bits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;

struct RemoveItemData;
class TESForm {
public:
  struct Methods {
    void *formMethods[98];
    void (*HandleRemoveItemFromContainer)(TESBoundObject *, TESObjectREFR *);
    void *objectMethods[10];
    Handle *(*RemoveItem)(TESObjectREFR *, Handle *, RemoveItemData &);
    void *referenceMethods[88];
    void (*PlayPickUpSound)(PlayerCharacter *, TESBoundObject *, bool, bool);
    void *actorMethods[37];
    void (*PickUpObject)(PlayerCharacter *, TESObjectREFR *, int, bool);
  } *methods;
  char formData[0x1a - 8];
  unsigned char formType;
};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm {
public:
  BSHandleRefObject handleRefObject;
  char referenceData[0xe0 - 0x30];
  TESBoundObject *objectReference;
  TESBoundObject *GetObjectReference() const { return objectReference; }
  TESForm *GetOwner() const throw();
  Handle GetHandle() throw();
};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
  struct ScopedInventoryChangeMessageContext {
    bool state[2];
    ScopedInventoryChangeMessageContext(bool, bool) throw();
    ~ScopedInventoryChangeMessageContext() throw();
  };
};
template <class T>
class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  __forceinline ~NiPointer() throw() {
    if (ptr)
      ptr->handleRefObject.DecRefCount();
  }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer(const Handle &, NiPointer<TESObjectREFR> &) throw();
extern PlayerCharacter *pPlayer;
extern BGSInventoryInterface *DAT_1458d4980;
extern bool PlayerCharacter_ActivateReference(PlayerCharacter *, NiPointer<TESObjectREFR> &) throw();

template <class T, unsigned N>
class StackIndexStorage {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T *heap;
    T buffer[N];
  };
  const T *GetData() const { return local ? buffer : heap; }
};
class InventoryUserUIInterfaceEntry {
public:
  bool GetIsFeaturedItem() const throw();
  unsigned GetEntryCount() const throw();
  unsigned hInvHandle;
  StackIndexStorage<unsigned short, 4> usStackIndexA;
  BSTArrayBase indexCount;
  unsigned FirstStack() const { return usStackIndexA.GetData()[0]; }
};
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;
extern bool InventoryUserUIUtils_FindDroppedItemReference(TESObjectREFR &, const InventoryUserUIInterfaceEntry &, NiPointer<TESObjectREFR> &) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(StackIndexStorage<unsigned, 4> *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
struct SmallStackArray : StackIndexStorage<unsigned, 4>, BSTArrayBase {
  SmallStackArray() throw() {
    capacity = 0;
    local = 1;
    BSTArrayBase_ctor(this);
  }
  ~SmallStackArray() throw() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct RemoveItemData {
  SmallStackArray StackDataA;
  TESBoundObject *pObject;
  int iNumber;
  unsigned eReason;
  TESObjectREFR *pOtherContainer;
  const NiPoint3 *pDropLoc;
  const NiPoint3 *pRotate;
  RemoveItemData(TESBoundObject *obj, int n, unsigned reason, TESObjectREFR *dst) throw() : pObject(obj), iNumber(n), eReason(reason), pOtherContainer(dst), pDropLoc(0), pRotate(0) {}
};
struct DroppedStackVisitor {
  unsigned &count;
  RemoveItemData &data;
};
struct ContainerStackVisitor {
  RemoveItemData &data;
};
template <class Visitor>
struct SelectedStacks {
  const InventoryUserUIInterfaceEntry &entry;
  unsigned &itemStackID;
  unsigned &ourStackID;
  const Visitor &visitor;
};
extern void BGSInventoryItem_ForEachStack(const BGSInventoryItem *, const SelectedStacks<DroppedStackVisitor> &) throw();
extern void BGSInventoryItem_ForEachStack_2(const BGSInventoryItem *, const SelectedStacks<ContainerStackVisitor> &) throw();
inline void VisitSelectedStacks(const BGSInventoryItem *item, const SelectedStacks<DroppedStackVisitor> &stacks) { BGSInventoryItem_ForEachStack(item, stacks); }
inline void VisitSelectedStacks(const BGSInventoryItem *item, const SelectedStacks<ContainerStackVisitor> &stacks) { BGSInventoryItem_ForEachStack_2(item, stacks); }

template <class Visitor>
inline void ForEachEntryStack(const InventoryUserUIInterfaceEntry &entry, const Visitor &visitor) {
  const BGSInventoryItem *item = DAT_1458d4980->RequestInventoryItem(entry.hInvHandle);
  if (item) {
    unsigned itemStackID = 0, ourStackID = 0;
    SelectedStacks<Visitor> selected = {entry, itemStackID, ourStackID, visitor};
    VisitSelectedStacks(item, selected);
  }
}
extern void PlayerCharacter_AddPlayerAddItemEvent(PlayerCharacter *, TESObject *, TESForm *, TESObjectREFR *, int) throw();
namespace ChestLooted {
void NotifyOfChestLooted(Handle) throw();
}
namespace ItemSteal {
void NotifyOfItemSteal(unsigned) throw();
}
extern void Actor_StealAlarm(Actor *, TESObjectREFR *, BGSObjectInstance *, int, int, TESForm *, bool) throw();
extern void CloseContainer(TESObjectREFR &) throw();

struct QuickContainerStateData {
  char itemData[136];
  Handle hContainerRef;
  char names[32];
  int eMode;
  bool PerkButtonEnabled, IsNewContainer, AddedDroppedItems, IsLocked, ButtonAEnabled, ButtonXEnabled, RefreshContainerSize, ContainerActivated;
};
class InventoryUserUIInterface {
public:
  char state[96];
  BSTArrayHeapAllocator StackedEntriesA;
  BSTArrayBase count;
  unsigned arrayTail;
  bool bEntriesInvalid;
  const InventoryUserUIInterfaceEntry &GetEntry(int index) const {
    if (!bEntriesInvalid && index >= 0 && static_cast<unsigned>(index) < count.size)
      return static_cast<const InventoryUserUIInterfaceEntry *>(StackedEntriesA.data)[static_cast<unsigned>(index)];
    return InventoryUserUIInterface_INVALID_ENTRY;
  }
};
class HUDQuickContainerDataModel {
  char eventState[0x48];
  QuickContainerStateData QuickContainerState;
  char eventSinks[0x1b0 - 0x100];
  InventoryUserUIInterface InvInterface;
  char modes[0x274 - 0x230];
  int SelectedItemIndex;
  int TotalItemCount;
  int ExcludingMenusOpenCounter;
  bool RefreshContainerSize, ReceivedActivatePress, NextContainerActivated;
  void TakeSelectedItem();
};
// src: PC_PDB_2019 0x140a92810
void HUDQuickContainerDataModel::TakeSelectedItem() {
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
  NiPointer<TESObjectREFR> spcontainer;
  BSPointerHandleManagerInterface_GetSmartPointer(QuickContainerState.hContainerRef, spcontainer);
  if (spcontainer.ptr && InvInterface.count.size > 0 && SelectedItemIndex >= 0) {
    bool stealing = QuickContainerState.eMode == 6 || QuickContainerState.eMode == 7;
    Actor *actor = spcontainer.ptr->formType == 0x41 ? static_cast<Actor *>(spcontainer.ptr) : 0;
    TESForm *owner = actor ? spcontainer.ptr->GetObjectReference() : spcontainer.ptr->GetOwner();
    const InventoryUserUIInterfaceEntry &entry = InvInterface.GetEntry(SelectedItemIndex);
    TESBoundObject *object = DAT_1458d4980->GetObjectA(entry.hInvHandle);
    if (!QuickContainerState.ContainerActivated && !NextContainerActivated) {
      PlayerCharacter_ActivateReference(pPlayer, spcontainer);
      NextContainerActivated = true;
    }
    if (object) {
      entry.GetIsFeaturedItem();
      unsigned stealValue = 0;
      NiPointer<TESObjectREFR> spdroppedRef;
      if (QuickContainerState.AddedDroppedItems && InventoryUserUIUtils_FindDroppedItemReference(*spcontainer.ptr, entry, spdroppedRef)) {
        RemoveItemData data(object, 1, 0, 0);
        unsigned uicount = 0;
        DroppedStackVisitor visitor = {uicount, data};
        ForEachEntryStack(entry, visitor);
        if (uicount) {
          pPlayer->methods->PickUpObject(pPlayer, spdroppedRef.ptr, uicount, true);
          data.iNumber = uicount;
          Handle removed;
          spcontainer.ptr->methods->RemoveItem(spcontainer.ptr, &removed, data);
        }
      } else {
        int reason = 5;
        if (stealing)
          reason = 1;
        else if (actor)
          reason = 6;
        PlayerCharacter_AddPlayerAddItemEvent(pPlayer, object, owner, spcontainer.ptr, reason);
        ChestLooted::NotifyOfChestLooted(spcontainer.ptr->GetHandle());
        RemoveItemData data(object, entry.GetEntryCount(), 4, pPlayer);
        ContainerStackVisitor visitor = {data};
        ForEachEntryStack(entry, visitor);
        if (stealing) {
          unsigned value = DAT_1458d4980->GetStealValue(entry.hInvHandle, entry.FirstStack(), spcontainer.ptr, data.iNumber, actor != 0);
          stealValue = value > 1 ? value : 1;
          ItemSteal::NotifyOfItemSteal(data.iNumber);
        }
        Handle removed;
        spcontainer.ptr->methods->RemoveItem(spcontainer.ptr, &removed, data);
        object->methods->HandleRemoveItemFromContainer(object, spcontainer.ptr);
        pPlayer->methods->PlayPickUpSound(pPlayer, object, true, false);
      }
      if (stealing && stealValue) {
        TESObjectREFR *container = spcontainer.ptr;
        PlayerCharacter *player = pPlayer;
        Actor_StealAlarm(player, container, 0, 0, stealValue, container->GetOwner(), true);
      }
    }
    if (InvInterface.count.size <= 1)
      CloseContainer(*spcontainer.ptr);
  }
}
}   // namespace f4m_140a92810

// @f4 0x140aa17b0
// BSTValueEventSink<ViewCasterUpdateEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140aa17c0 {
template <class T>
class BSTOptional {
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue) {
            new (static_cast<void*>(acStorage)) T(arOther.Get());
            bHasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }

    const T& Get() const { return *reinterpret_cast<const T*>(acStorage); }
    T& Get() { return *reinterpret_cast<T*>(acStorage); }
    void Reset()
    {
        if (bHasValue) {
            Get().~T();
            bHasValue = false;
        }
    }

    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type acStorage[1];
    bool bHasValue;
};

class __declspec(align(8)) ViewCasterUpdateState {
public:
    bool bData28;
    BSTOptional<uint32_t> optData2C;
};

class ViewCasterUpdateEvent {
public:
    uint32_t uiData00;
    uint32_t uiData04;
    uint32_t uiData08;
    uint32_t uiData0C;
    uint64_t uiData10;
    uint64_t uiData18;
    uint32_t uiData20;
    ViewCasterUpdateState kState;
};

enum CopyEventDataAction {
    kCopyEventData_ClearChanged = 1,
    kCopyEventData_ClearEvent = 2
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    class BSTEventValueData {
    public:
        BSTEventValueData(const BSTOptional<Event>& arEvent, bool abChanged) : optEvent(arEvent), bChanged(abChanged) {}

        BSTOptional<Event> optEvent;
        bool bChanged;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction aeAction);

    BSTEventValueData kEventData;  // +0x08
    BSSpinLock kLock;              // +0x50
};

// src: shared symbols (mangled name)
template <>
BSTValueEventSink<ViewCasterUpdateEvent>::BSTEventValueData BSTValueEventSink<ViewCasterUpdateEvent>::CopyEventData(CopyEventDataAction aeAction)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    BSTEventValueData kData(kEventData);
    if (0 != (aeAction & kCopyEventData_ClearChanged))
        kEventData.bChanged = false;
    if (0 != (aeAction & kCopyEventData_ClearEvent) && kEventData.optEvent.bHasValue)
        kEventData.optEvent.Reset();
    return kData;
}
}   // namespace f4m_140aa17c0
