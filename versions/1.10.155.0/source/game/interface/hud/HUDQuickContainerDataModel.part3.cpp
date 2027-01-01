#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <new>

// @f4 0x140a90050
// HUDQuickContainerDataModel::~HUDQuickContainerDataModel   hudquickcontainerdatamodel.cpp:397
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140a90060 {
#define BSTARRAY_SPECIAL_MEMBERS

class MenuOpenCloseEvent;
class MenuModeChangeEvent;
struct OpenContainerMenuEventData;
struct HUDModeEvent;
struct TESContainerChangedEvent;
struct ClearQuickContainerEvent;
class ViewCasterUpdateEvent;
class IsPipboyActiveEvent;
class RolloverSuppressedEvent;
class QuickContainerStateEvent;
class BlockPipboyOpeningEvent;
struct InvInterfaceStateChangeEvent;
class InventoryUserUIInterfaceEntry;

template <typename Event> class BSTEventSource;
template <typename Event> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual int ProcessEvent(const Event &, BSTEventSource<Event> *) = 0;
};
template <typename Event> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<Event> *);
  ~BSTEventSource();
  char registry[0x58];
};
template <class Event> struct GlobalEventSource {
  char singletonData[0x10];
  BSTEventSource<Event> source;
};
struct UI {
  char singletonData[24];
  BSTEventSource<MenuOpenCloseEvent> menuOpenClose;
  BSTEventSource<MenuModeChangeEvent> menuMode;
};
extern UI *DAT_1458d0898;
extern GlobalEventSource<HUDModeEvent> *DAT_145a60e70;
extern GlobalEventSource<OpenContainerMenuEventData> *DAT_145a65b08;
extern GlobalEventSource<ClearQuickContainerEvent> *DAT_1458e3c50;
extern GlobalEventSource<IsPipboyActiveEvent> *DAT_145a65b28;
extern GlobalEventSource<ViewCasterUpdateEvent> *DAT_145a5f758;
extern void TESObjectREFR_Events_UnregisterForContainerChanged(BSTEventSink<TESContainerChangedEvent> *);

template <class T> struct BSTOptional {
  typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
  bool engaged;
  ~BSTOptional() {
    if (engaged) {
      reinterpret_cast<T *>(&storage)->~T();
      engaged = false;
    }
  }
};
template <class Event> class BSTValueEventSink;
template <>
class BSTValueEventSink<IsPipboyActiveEvent> : public BSTEventSink<IsPipboyActiveEvent> {
public:
  BSTOptional<bool> active;
  bool changed;
  BSSpinLock lock;
  virtual int ProcessEvent(const IsPipboyActiveEvent &, BSTEventSource<IsPipboyActiveEvent> *);
  virtual ~BSTValueEventSink() {
    if (DAT_145a65b28)
      DAT_145a65b28->source.UnregisterSink(this);
  }
};
struct ViewCasterData {
  char castData[0x30];
};
struct __declspec(align(8)) ViewCasterResult {
  BSTOptional<ViewCasterData> value;
};
template <>
class BSTValueEventSink<ViewCasterUpdateEvent> : public BSTEventSink<ViewCasterUpdateEvent> {
public:
  BSTOptional<ViewCasterResult> result;
  bool changed;
  BSSpinLock lock;
  virtual int ProcessEvent(const ViewCasterUpdateEvent &, BSTEventSource<ViewCasterUpdateEvent> *);
  virtual ~BSTValueEventSink() {
    if (DAT_145a5f758)
      DAT_145a5f758->source.UnregisterSink(this);
  }
};
class BSFixedStringCS {
public:
  unsigned QLength() const;
  void *pData;
};
template <class Event> class BSTValueEventSource {
public:
  virtual ~BSTValueEventSource();
  char valueState[16];
};
template <> class BSTValueEventSource<QuickContainerStateEvent> {
public:
  virtual ~BSTValueEventSource();
  bool QHasValue() const;
  char stateData[0xa0];
  BSFixedStringCS ButtonName;
  char eventData[0x20];
};
extern void BSFixedString_dtor(BSFixedString *);
extern void BSTArray_Clear(void *, bool);
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  ~BSTArray();
};
template <> inline BSTArray<BSFixedString, BSTArrayHeapAllocator>::~BSTArray() {
  BSFixedString *strings = static_cast<BSFixedString *>(data);
  if (strings) {
    unsigned count = size;
    if (count) {
      size_t remaining = count;
      do {
        BSFixedString_dtor(strings++);
      } while (--remaining);
    }
    Deallocate();
    size = 0;
  }
}
template <> inline BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::~BSTArray() {
  BSTArray_Clear(this, true);
}
class InventoryUserUIInterface {
public:
  BSTEventSource<InvInterfaceStateChangeEvent> eventSource;
  char inventoryState[8];
  BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> Entries;
  char inventoryOwner[8];
};
struct HUDModes {
  BSTArray<BSFixedString, BSTArrayHeapAllocator> Modes;
  unsigned modeFlags;
};
class BSInputEventUser {
public:
  virtual ~BSInputEventUser() {}
  bool inputEnabled;
};
class ControlMap;
extern ControlMap *DAT_1459da210;
extern bool ControlMap_PopInputContext(ControlMap *, int);
class HUDQuickContainerDataModel : public BSInputEventUser,
                                   public BSTEventSink<MenuOpenCloseEvent>,
                                   public BSTEventSink<HUDModeEvent>,
                                   public BSTEventSink<OpenContainerMenuEventData>,
                                   public BSTEventSink<TESContainerChangedEvent>,
                                   public BSTEventSink<ClearQuickContainerEvent>,
                                   public BSTEventSink<MenuModeChangeEvent> {
public:
  virtual ~HUDQuickContainerDataModel();
  virtual int ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
  virtual int ProcessEvent(const HUDModeEvent &, BSTEventSource<HUDModeEvent> *);
  virtual int ProcessEvent(const OpenContainerMenuEventData &,
                           BSTEventSource<OpenContainerMenuEventData> *);
  virtual int ProcessEvent(const TESContainerChangedEvent &,
                           BSTEventSource<TESContainerChangedEvent> *);
  virtual int ProcessEvent(const ClearQuickContainerEvent &,
                           BSTEventSource<ClearQuickContainerEvent> *);
  virtual int ProcessEvent(const MenuModeChangeEvent &, BSTEventSource<MenuModeChangeEvent> *);
  BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;
  BSTValueEventSource<RolloverSuppressedEvent> RolloverSuppressed;
  BSTValueEventSource<BlockPipboyOpeningEvent> BlockPipboyOpening;
  BSTValueEventSink<ViewCasterUpdateEvent> ViewCasterEvent;
  BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;
  InventoryUserUIInterface InvInterface;
  HUDModes ValidHUDModes;
  BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;
  BSTOptional<float> LastRepeatTime;
  int TopItemIndex, SelectedItemIndex, TotalItemCount, ExcludingMenusOpenCounter;
  bool RefreshContainerSize, ReceivedActivatePress, NextContainerActivated;
};
// src: PC_PDB_2019 0x140a90060
HUDQuickContainerDataModel::~HUDQuickContainerDataModel() {
  if (DAT_1459da210 && QuickContainerState.QHasValue()) {
    ControlMap_PopInputContext(DAT_1459da210, 25);
    if (QuickContainerState.ButtonName.QLength())
      ControlMap_PopInputContext(DAT_1459da210, 28);
  }
  DAT_1458d0898->menuMode.UnregisterSink(this);
  if (DAT_1458e3c50)
    DAT_1458e3c50->source.UnregisterSink(this);
  TESObjectREFR_Events_UnregisterForContainerChanged(this);
  if (DAT_145a65b08)
    DAT_145a65b08->source.UnregisterSink(this);
  if (DAT_145a60e70)
    DAT_145a60e70->source.UnregisterSink(this);
  DAT_1458d0898->menuOpenClose.UnregisterSink(this);
}
}   // namespace f4m_140a90060
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140a98880
// BGSInventoryItem::ForEachStack<<lambda_1fa819fcc9eb9abcac755f1c13283ec0> >   bgsinventoryitem.h:265
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140a98890 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESObject
{
};

class TESBoundObject : public TESObject
{
};

class ExtraDataList
{
public:
    bool CompareListForUI(const ExtraDataList& arOther) const;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t T_LOCAL_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal = 1;
    }

    void* QBuffer()
    {
        return bLocal ? static_cast<void*>(aLocal) : pHeap;
    }

    uint32_t QAllocSize() const
    {
        return uiCapacity;
    }

    bool HasAllocated() const
    {
        return bLocal != 0 || pHeap != 0;
    }

    union
    {
        uint8_t aLocal[T_LOCAL_SIZE];
        void* pHeap;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(const BSTArray& arOther);
    ~BSTArray()
    {
        if (this->HasAllocated())
        {
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    T* begin()
    {
        T* p = 0;
        if (this->size)
        {
            p = static_cast<T*>(this->QBuffer());
        }
        return p;
    }

    T* end()
    {
        if (!this->size)
        {
            return 0;
        }
        return static_cast<T*>(this->QBuffer()) + this->size;
    }

    uint32_t push_back(const T& arValue)
    {
        uint32_t uiIndex = this->AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this),
            this->QAllocSize(),
            sizeof(T));
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pSlot = static_cast<T*>(this->QBuffer()) + uiIndex;
            if (pSlot)
            {
                ::new (pSlot) T(arValue);
            }
        }
        return uiIndex;
    }
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t aStackHeader[0x10];
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        ExtraDataList* pExtra;
    };

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(const Functor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& arItem, uint32_t auiStackIndex);
}

class TESContainer
{
public:
    static bool IsGold(const TESObject* apObject);
};

struct QuickContainerGroupedStack
{
    const BGSInventoryItem::Stack* pStack;
    BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> > aStackIDs;
};

struct QuickContainerStackGrouper
{
    BSTArray<QuickContainerGroupedStack, BSScrapArrayAllocator>& rGroupedStacks;
    uint16_t& rStackIndex;
    void* pUnusedCapture;
    const BGSInventoryItem& rItem;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        bool bFound = false;
        for (QuickContainerGroupedStack& rEntry : rGroupedStacks)
        {
            const ExtraDataList* pOther = rEntry.pStack->pExtra;
            if (!arStack.pExtra->CompareListForUI(*pOther))
            {
                rEntry.aStackIDs.push_back(rStackIndex);
                bFound = true;
            }
        }

        if (!bFound)
        {
            const BGSInventoryItem* pItem = &rItem;
            if (InventoryUserUIUtils::IsValidItem(*pItem, rStackIndex) ||
                TESContainer::IsGold(pItem->pObject))
            {
                QuickContainerGroupedStack kEntry;
                kEntry.pStack = &arStack;
                kEntry.aStackIDs.push_back(rStackIndex);
                rGroupedStacks.push_back(kEntry);
            }
        }

        ++rStackIndex;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140a98890
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<QuickContainerStackGrouper>(
    const QuickContainerStackGrouper& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const Stack* pStack = spStackData.pObject;
    while (eResult == BSContainer::kContinue)
    {
        if (!pStack)
        {
            break;
        }
        eResult = arFunctor(*pStack);
        pStack = pStack->spNextStack.pObject;
    }
    return eResult;
}
}   // namespace f4m_140a98890
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
