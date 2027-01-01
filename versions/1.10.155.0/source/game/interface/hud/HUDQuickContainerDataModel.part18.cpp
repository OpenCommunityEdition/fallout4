#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <type_traits>
#include <xmmintrin.h>
#include "NiRefObject.h"
#include "BSExtraData.h"
#include <atomic>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <cstdint>

// @f4 0x140a8f8c0
// QuickContainerStateData::QuickContainerStateData   hudquickcontainerdatamodel.cpp:101
namespace f4m_140a8f8d0 {
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

class BSFixedString
{
public:
    const char* data;
    BSFixedString();
};

class BSFixedStringCS
{
public:
    const char* data;
    BSFixedStringCS();
};

struct BSPointerHandle
{
    uint32_t handle;
    BSPointerHandle() : handle(BSUntypedPointerHandle_hNull) {}
};

struct InventoryItemDisplayData
{
    uint64_t data[3];
};

struct BSTSmallArrayInventoryItemDisplayData5
{
    uint32_t capacity;
    uint32_t pad04;
    InventoryItemDisplayData inlineData[5];
    BSTArrayBase base;

    BSTSmallArrayInventoryItemDisplayData5()
        : capacity(0x80000000u)
    {
        BSTArrayBase_ctor(&base);
    }
};

enum QuickContainerMode
{
    QuickContainerMode_None = 0
};

struct QuickContainerStateData
{
    BSTSmallArrayInventoryItemDisplayData5 ItemDataA;
    BSPointerHandle hContainerRef;
    BSPointerHandle hInventoryRef;
    BSFixedStringCS AButtonText;
    BSFixedString ContainerName;
    BSFixedStringCS PerkButtonText;
    int32_t SelectedClipIndex;
    QuickContainerMode eMode;
    bool PerkButtonEnabled;
    bool IsNewContainer;
    bool AddedDroppedItems;
    bool IsLocked;
    bool ButtonAEnabled;
    bool ButtonXEnabled;
    bool RefreshContainerSize;
    bool ContainerActivated;

    QuickContainerStateData();
};

// src: PC_PDB_2019 0x140a8f8d0
QuickContainerStateData::QuickContainerStateData()
    : SelectedClipIndex(-1)
    , eMode(QuickContainerMode_None)
    , PerkButtonEnabled(false)
    , IsNewContainer(false)
    , AddedDroppedItems(false)
    , IsLocked(false)
    , ButtonAEnabled(false)
    , ButtonXEnabled(false)
    , RefreshContainerSize(false)
    , ContainerActivated(false)
{
}
}   // namespace f4m_140a8f8d0

// @f4 0x140a8f950
// QuickContainerStateData::QuickContainerStateData   hudquickcontainerdatamodel.cpp:122
namespace f4m_140a8f960 {
// src: FNV PathingLocation base/member copy reference; target construction layout and helper bindings independently reconstructed.
struct Base_FUN_140a9a300{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;Base_FUN_140a9a300(const Base_FUN_140a9a300&);};
struct Member_FUN_141b42770{void* value;Member_FUN_141b42770(const Member_FUN_141b42770&);};struct Member_FUN_141b41d70{void* value;Member_FUN_141b41d70(const Member_FUN_141b41d70&);};
struct CopyObject:Base_FUN_140a9a300{unsigned field88,field8c;Member_FUN_141b42770 member90;Member_FUN_141b41d70 member98;Member_FUN_141b42770 membera0;unsigned fielda8,fieldac;unsigned char flagb0,flagb1,flagb2,flagb3,flagb4,flagb5,flagb6,flagb7;CopyObject(const CopyObject&);};
CopyObject::CopyObject(const CopyObject& source):Base_FUN_140a9a300(source),field88(source.field88),field8c(source.field8c),member90(source.member90),member98(source.member98),membera0(source.membera0),fielda8(source.fielda8),fieldac(source.fieldac),flagb0(source.flagb0),flagb1(source.flagb1),flagb2(source.flagb2),flagb3(source.flagb3),flagb4(source.flagb4),flagb5(source.flagb5),flagb6(source.flagb6),flagb7(source.flagb7){}
}   // namespace f4m_140a8f960

// @f4 0x140a8fa50
// QuickContainerStateData::operator=   hudquickcontainerdatamodel.cpp:127
namespace f4m_140a8fa60 {
struct PartA{void* value;void BSFixedStringCS_op_assign(const PartA*);};struct PartB{void* value;void BSFixedString_op_assign(const PartB*);};struct Object{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;unsigned field88,field8c;PartA first;PartB second;PartA third;unsigned fielda8,fieldac;unsigned char b0,b1,b2,b3,b4,b5,b6,b7;void BSTArray_CopyTo(Object*)const;Object& QuickContainerStateData_op_assign(const Object&);};Object& Object::QuickContainerStateData_op_assign(const Object& src){if(this!=&src){src.BSTArray_CopyTo(this);field88=src.field88;field8c=src.field8c;first.BSFixedStringCS_op_assign(&src.first);second.BSFixedString_op_assign(&src.second);third.BSFixedStringCS_op_assign(&src.third);fielda8=src.fielda8;fieldac=src.fieldac;b0=src.b0;b1=src.b1;b2=src.b2;b3=src.b3;b4=src.b4;b5=src.b5;b6=src.b6;b7=src.b7;}return *this;}
}   // namespace f4m_140a8fa60

// @f4 0x140a8fb60
// QuickContainerStateData::operator==   hudquickcontainerdatamodel.cpp:151
namespace f4m_140a8fb70 {
uint64_t UIUtils_ArraysEqual();

uint8_t QuickContainerStateData_op_equals(int64_t argument1,int64_t argument2)

{
  char value1;
  
  if (((((*(int *)(argument1 + 0x88) == *(int *)(argument2 + 0x88)) &&
        (*(int *)(argument1 + 0x8c) == *(int *)(argument2 + 0x8c))) &&
       (*(int64_t *)(argument1 + 0x90) == *(int64_t *)(argument2 + 0x90))) &&
      (((*(int64_t *)(argument1 + 0x98) == *(int64_t *)(argument2 + 0x98) &&
        (*(int64_t *)(argument1 + 0xa0) == *(int64_t *)(argument2 + 0xa0))) &&
       ((*(int *)(argument1 + 0xa8) == *(int *)(argument2 + 0xa8) &&
        ((*(int *)(argument1 + 0xac) == *(int *)(argument2 + 0xac) &&
         (*(char *)(argument1 + 0xb0) == *(char *)(argument2 + 0xb0))))))))) &&
     ((*(char *)(argument1 + 0xb1) == *(char *)(argument2 + 0xb1) &&
      (((((*(char *)(argument1 + 0xb2) == *(char *)(argument2 + 0xb2) &&
          (*(char *)(argument1 + 0xb3) == *(char *)(argument2 + 0xb3))) &&
         (*(char *)(argument1 + 0xb4) == *(char *)(argument2 + 0xb4))) &&
        ((*(char *)(argument1 + 0xb5) == *(char *)(argument2 + 0xb5) &&
         (*(char *)(argument1 + 0xb6) == *(char *)(argument2 + 0xb6))))) &&
       (*(char *)(argument1 + 0xb7) == *(char *)(argument2 + 0xb7))))))) {
    value1 = (char)(UIUtils_ArraysEqual());
    if (value1 != '\0') {
      return static_cast<uint8_t>(1);
    }
  }
  return static_cast<uint8_t>(0);
}
}   // namespace f4m_140a8fb70

// @f4 0x140a8fca0
// QuickContainerStateData::IsStealingMode   hudquickcontainerdatamodel.cpp:177
namespace f4m_140a8fcb0 {
// src: reasoned name. An object with a 32-bit kind at +0xac.
struct KindAtac {
    char unk00[0xac];
    uint32_t kind;  // ac
};

// src: reasoned name (one instance of a test template). Whether the kind is 6 or 7.
bool QuickContainerStateData_IsStealingMode(const KindAtac* object)
{
    return object->kind - 6 <= 1;
}
}   // namespace f4m_140a8fcb0

// @f4 0x140a8fcc0
// QuickContainerStateData::CanNavigateList   hudquickcontainerdatamodel.cpp:182
namespace f4m_140a8fcd0 {
// QuickContainerStateData_CanNavigateList: whether the 32-bit value at +0x80 is not zero.
// src: reasoned (name unknown)
struct Object_140a8fcd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint32_t value;  // 80

    bool QuickContainerStateData_CanNavigateList();
};

bool Object_140a8fcd0::QuickContainerStateData_CanNavigateList()
{
    return value != 0;
}
}   // namespace f4m_140a8fcd0

// @f4 0x140a8fce0
// QuickContainerStateData::IsBasicContainer   hudquickcontainerdatamodel.cpp:187
namespace f4m_140a8fcf0 {
// src: reasoned name. The fields this function touches.
struct Record_140a8fcf0 {
    char unk0[0xac];
    uint32_t kind;  // ac
};

// src: reasoned name. Whether the kind is 6 or 0.
bool QuickContainerStateData_IsBasicContainer(const Record_140a8fcf0* record)
{
    uint32_t kind = record->kind;
    if (kind == 6 || kind == 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a8fcf0

// @f4 0x140a8fd00
// QuickContainerStateData::ShouldHideItemList   hudquickcontainerdatamodel.cpp:192
namespace f4m_140a8fd10 {
// src: reasoned name. An object with a 32-bit kind at +0xac.
struct KindAtac {
    char unk00[0xac];
    uint32_t kind;  // ac
};

// src: reasoned name (one instance of a test template). Whether the kind is 4 or 5.
bool QuickContainerStateData_ShouldHideItemList(const KindAtac* object)
{
    return object->kind - 4 <= 1;
}
}   // namespace f4m_140a8fd10

// @f4 0x140a8fd20
// HUDQuickContainerDataModel::HUDQuickContainerDataModel   hudquickcontainerdatamodel.cpp:378
namespace f4m_140a8fd30 {
// Engine types that are not in include/ yet. Layouts follow the offsets the constructor uses.

namespace nsUIDebug {
struct UIDebugLogger_NoOp {};
}

class MenuOpenCloseEvent;
struct HUDModeEvent;
struct OpenContainerMenuEventData;
struct TESContainerChangedEvent;
struct ClearQuickContainerEvent;
class MenuModeChangeEvent;
class QuickContainerStateEvent;
class RolloverSuppressedEvent;
class BlockPipboyOpeningEvent;
class ViewCasterUpdateEvent;
class IsPipboyActiveEvent;
struct HUDModeInitParams;
class BSFixedString;
template <class T> class BSTValueRequestEvent;

class BSInputEventUser {
public:
    BSInputEventUser() : enabled(true) {}
    virtual void ProcessInputEvent();
    bool enabled;
};

template <class T>
class BSTEventSink {
public:
    virtual void HandleEvent(const T& evt);
};

template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* sink);
};

class BSTGlobalEvent {
public:
    template <class T>
    class EventSource {
    public:
        EventSource(void* owner) throw();
    };
};

// Event source reached from a pointer to its BSTGlobalEvent::EventSource wrapper (base at +0x10).
template <class Event>
BSTEventSource<Event>* EventSourceOf(void* wrapper) {
    return reinterpret_cast<BSTEventSource<Event>*>(static_cast<char*>(wrapper) + 0x10);
}

extern "C" void* DAT_1458cec18;
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a65c30;
extern "C" char DAT_145a65ca0;
extern "C" char DAT_145a60e90;
extern "C" char DAT_145a65b50;
extern "C" char DAT_1458e3c60;
extern "C" void* DAT_145a65b18;
extern "C" void* DAT_145a65b20;
extern "C" void* DAT_145a60e70;
extern "C" void* DAT_145a65b08;
extern "C" void* DAT_1458e3c50;

// The global event source of an event type, built in its static buffer the first time it is needed.
template <class Event>
void* GlobalEventSource(void*& instance, char& buffer) {
    void* source = instance;
    if (source == nullptr) {
        source = instance = new (&buffer) BSTGlobalEvent::EventSource<Event>(static_cast<char*>(DAT_1458cec18) + 0x10);
    }
    return source;
}

// Event source stored inside the engine's UI object.
template <class Event>
BSTEventSource<Event>* UIEventSource(std::size_t offset) {
    return reinterpret_cast<BSTEventSource<Event>*>(static_cast<char*>(DAT_1458d0898) + offset);
}

// Optional value: the value, then whether it is set.
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    explicit BSTOptional(const T& initial) : value(initial), hasValue(true) {}
    T value;
    bool hasValue;
};

// Reader/writer lock: the writing thread's id and the lock value, both read and written as volatile.
struct BSReadWriteLock {
    volatile uint32_t writerThread;
    volatile uint32_t lockValue;
    BSReadWriteLock() : writerThread(0), lockValue(0) {}
};

template <class T>
class BSTValueEventSource;

template <>
class BSTValueEventSource<QuickContainerStateEvent> {
public:
    BSTValueEventSource() throw();
    unsigned char storage[0xd0];
};

template <>
class BSTValueEventSource<RolloverSuppressedEvent> : public BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > {
public:
    __forceinline BSTValueEventSource() : optionalValue(false), lock(BSReadWriteLock()) {
        EventSourceOf<BSTValueRequestEvent<RolloverSuppressedEvent> >(GlobalEventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >(DAT_145a65b18, DAT_145a65c30))->RegisterSink(this);
        BroadcastEvent();
    }
    void BroadcastEvent();
    BSTOptional<bool> optionalValue;
    BSReadWriteLock lock;
};

template <>
class BSTValueEventSource<BlockPipboyOpeningEvent> : public BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > {
public:
    __forceinline BSTValueEventSource() : optionalValue(false), lock(BSReadWriteLock()) {
        EventSourceOf<BSTValueRequestEvent<BlockPipboyOpeningEvent> >(GlobalEventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >(DAT_145a65b20, DAT_145a65ca0))->RegisterSink(this);
        BroadcastEvent();
    }
    void BroadcastEvent();
    BSTOptional<bool> optionalValue;
    BSReadWriteLock lock;
};

template <class T>
class BSTValueEventSink;

template <>
class BSTValueEventSink<ViewCasterUpdateEvent> {
public:
    BSTValueEventSink() throw();
    unsigned char storage[0x58];
};

template <>
class BSTValueEventSink<IsPipboyActiveEvent> {
public:
    BSTValueEventSink() throw();
    unsigned char storage[0x18];
};

class InventoryUserUIInterface {
public:
    InventoryUserUIInterface() throw();
    unsigned char storage[0x80];
};

class HUDModes {
public:
    explicit HUDModes(const HUDModeInitParams& params) throw();
    unsigned char storage[0x20];
};


namespace InterfaceStrings {
    const BSFixedString& QContainerMenu();
    const BSFixedString& QExamineMenu();
    const BSFixedString& QCraftingMenu();
    const BSFixedString& QPowerArmorModMenu();
    const BSFixedString& QCookingMenu();
    const BSFixedString& QFavoritesMenu();
    const BSFixedString& QPipboyMenu();
    const BSFixedString& QSleepWaitMenu();
};

extern "C" void BSTArrayHeapAllocator_ctor(void* self) throw();
extern "C" void BSTArrayBase_ctor(void* self) throw();

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&count);
    }
    uint32_t Add(const T& item);

    BSTArrayHeapAllocator heap;
    BSTArrayBase count;
};

extern "C" void TESObjectREFR_Events_RegisterForContainerChanged(void* self);
extern "C" void* nsHUDModes_QActivatePromptModesA();

class HUDQuickContainerDataModel : public BSInputEventUser,
                                   public BSTEventSink<MenuOpenCloseEvent>,
                                   public BSTEventSink<HUDModeEvent>,
                                   public BSTEventSink<OpenContainerMenuEventData>,
                                   public BSTEventSink<TESContainerChangedEvent>,
                                   public BSTEventSink<ClearQuickContainerEvent>,
                                   public BSTEventSink<MenuModeChangeEvent>,
                                   public nsUIDebug::UIDebugLogger_NoOp {
public:
    HUDQuickContainerDataModel();

    BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;
    BSTValueEventSource<RolloverSuppressedEvent> RolloverSuppressed;
    BSTValueEventSource<BlockPipboyOpeningEvent> BlockPipboyOpening;
    BSTValueEventSink<ViewCasterUpdateEvent> ViewCasterEvent;
    BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;
    InventoryUserUIInterface InvInterface;
    HUDModes ValidHUDModes;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;
    BSTOptional<float> LastRepeatTime;
    int TopItemIndex;
    int SelectedItemIndex;
    int TotalItemCount;
    int ExcludingMenusOpenCounter;
    bool RefreshContainerSize;
    bool ReceivedActivatePress;
    bool NextContainerActivated;
};

// src: PC_PDB_2019 0x140a8fd30
HUDQuickContainerDataModel::HUDQuickContainerDataModel()
    : ValidHUDModes(*static_cast<const HUDModeInitParams*>(nsHUDModes_QActivatePromptModesA()))
{
    TopItemIndex = 0;
    SelectedItemIndex = 0;
    TotalItemCount = 0;
    ExcludingMenusOpenCounter = 0;
    RefreshContainerSize = false;
    ReceivedActivatePress = false;
    NextContainerActivated = false;

    UIEventSource<MenuOpenCloseEvent>(0x18)->RegisterSink(static_cast<BSTEventSink<MenuOpenCloseEvent>*>(this));

    void* hudModeSource = DAT_145a60e70;
    if (hudModeSource == nullptr) {
        hudModeSource = DAT_145a60e70 = new (&DAT_145a60e90) BSTGlobalEvent::EventSource<HUDModeEvent>(static_cast<char*>(DAT_1458cec18) + 0x10);
    }
    EventSourceOf<HUDModeEvent>(hudModeSource)->RegisterSink(static_cast<BSTEventSink<HUDModeEvent>*>(this));

    void* openContainerSource = DAT_145a65b08;
    if (openContainerSource == nullptr) {
        openContainerSource = DAT_145a65b08 = new (&DAT_145a65b50) BSTGlobalEvent::EventSource<OpenContainerMenuEventData>(static_cast<char*>(DAT_1458cec18) + 0x10);
    }
    EventSourceOf<OpenContainerMenuEventData>(openContainerSource)->RegisterSink(static_cast<BSTEventSink<OpenContainerMenuEventData>*>(this));

    TESObjectREFR_Events_RegisterForContainerChanged(static_cast<BSTEventSink<TESContainerChangedEvent>*>(this));

    void* clearSource = DAT_1458e3c50;
    if (clearSource == nullptr) {
        clearSource = DAT_1458e3c50 = new (&DAT_1458e3c60) BSTGlobalEvent::EventSource<ClearQuickContainerEvent>(static_cast<char*>(DAT_1458cec18) + 0x10);
    }
    EventSourceOf<ClearQuickContainerEvent>(clearSource)->RegisterSink(static_cast<BSTEventSink<ClearQuickContainerEvent>*>(this));

    UIEventSource<MenuModeChangeEvent>(0x70)->RegisterSink(static_cast<BSTEventSink<MenuModeChangeEvent>*>(this));

    OverridingMenusA.Add(InterfaceStrings::QContainerMenu());
    OverridingMenusA.Add(InterfaceStrings::QExamineMenu());
    OverridingMenusA.Add(InterfaceStrings::QCraftingMenu());
    OverridingMenusA.Add(InterfaceStrings::QPowerArmorModMenu());
    OverridingMenusA.Add(InterfaceStrings::QCookingMenu());
    OverridingMenusA.Add(InterfaceStrings::QFavoritesMenu());
    OverridingMenusA.Add(InterfaceStrings::QPipboyMenu());
    OverridingMenusA.Add(InterfaceStrings::QSleepWaitMenu());
}
}   // namespace f4m_140a8fd30

// @f4 0x140a91070
// HUDQuickContainerDataModel::ShouldHandleEvent   hudquickcontainerdatamodel.cpp:1217
namespace f4m_140a91080 {
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }

private:
    const char* entry;
};

class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;
};

class BSInputEnableManager {
public:
    bool UserEventEnabled(unsigned int flags) const;
};

class UI {
public:
    bool IsMenuMode() const { return menuModeCount > 0; }

private:
    char beforeMenuModeCount[0x1e0];
    unsigned int menuModeCount;
};

namespace UserEvents {
enum { kActivate = 4 };
const BSFixedString& QQCTakeItem();
const BSFixedString& QQCOpenTransferMenu();
const BSFixedString& QQuickContainerUp();
const BSFixedString& QQuickContainerDown();
const BSFixedString& QQuickContainerPerk();
}

extern "C" BSInputEnableManager* DAT_1458d0780;
extern "C" UI* DAT_1458d0898;

template <size_t Bytes>
class BSTSmallArrayHeapAllocator {
    unsigned int capacity;
    union {
        void* heap;
        uint64_t local[Bytes / sizeof(uint64_t)];
    };
};

template <class T, class Allocator>
class BSTArray : private Allocator, public BSTArrayBase {};

class InventoryItemDisplayData;

struct QuickContainerStateData {
    BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>> items;
    char remainingData[0x30];
};

class QuickContainerStateEvent {
public:
    typedef QuickContainerStateData Value;
};

template <class Event>
class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();

    bool QHasValue() const
    {
        BSAutoLock<BSSpinLock> lock(valueLock);
        return hasValue;
    }

    typename Event::Value value;

private:
    bool hasValue;
    char valuePadding[7];
    mutable BSSpinLock valueLock;
};

class HUDQuickContainerDataModel {
    virtual bool ShouldHandleEvent(const InputEvent* event);
    bool GetPipboyActive() const;

    char beforeQuickContainerState[0x38];
    BSTValueEventSource<QuickContainerStateEvent> quickContainerState;
};

// src: PC_PDB_2019 0x140a91080
bool HUDQuickContainerDataModel::ShouldHandleEvent(const InputEvent* event)
{
    return quickContainerState.QHasValue() && !GetPipboyActive() &&
           DAT_1458d0780->UserEventEnabled(UserEvents::kActivate) &&
           !DAT_1458d0898->IsMenuMode() &&
           (event->QUserEvent() == UserEvents::QQCTakeItem() ||
            event->QUserEvent() == UserEvents::QQCOpenTransferMenu() ||
            (quickContainerState.value.items.size != 0 && event->QUserEvent() == UserEvents::QQuickContainerUp()) ||
            (quickContainerState.value.items.size != 0 && event->QUserEvent() == UserEvents::QQuickContainerDown()) ||
            event->QUserEvent() == UserEvents::QQuickContainerPerk());
}
}   // namespace f4m_140a91080

// @f4 0x140a91560
// HUDQuickContainerDataModel::ProcessEvent   hudquickcontainerdatamodel.cpp:838
namespace f4m_140a91570 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// A pooled string: equal strings share one entry.  src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const char* pData;
};

// Sent when a menu opens or closes.  src: PC_PDB_2019 (MenuOpenCloseEvent)
class MenuOpenCloseEvent {
public:
    BSFixedString MenuName;
    bool bOpening;
};

class HUDModeEvent;
class OpenContainerMenuEventData;
class TESContainerChangedEvent;
class ClearQuickContainerEvent;
class MenuModeChangeEvent;

// The input event user base.  src: PC_PDB_2019 (BSInputEventUser)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();

    bool bInputEventHandlingEnabled;
};

// A BSTArray<BSFixedString,BSTArrayHeapAllocator>.
class Unknown140a91570MenuArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // The index of a menu name in the array, or -1.
    int32_t GetItemIndex(const BSFixedString& arName) const
    {
        int32_t index = -1;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && index == -1; ++i) {
            if (static_cast<const BSFixedString*>(data)[i] == arName) {
                index = i;
            }
        }
        return index;
    }
};

// The HUD's quick container data.  src: PC_PDB_2019 (HUDQuickContainerDataModel); the members before
// OverridingMenusA are not modelled
class HUDQuickContainerDataModel : public BSInputEventUser,
                                   public BSTEventSink<MenuOpenCloseEvent>,
                                   public BSTEventSink<HUDModeEvent>,
                                   public BSTEventSink<OpenContainerMenuEventData>,
                                   public BSTEventSink<TESContainerChangedEvent>,
                                   public BSTEventSink<ClearQuickContainerEvent>,
                                   public BSTEventSink<MenuModeChangeEvent> {
private:
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>*);

    void UpdateRolloverSuppressed();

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
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    Unknown140a91570MenuArray OverridingMenusA;
    uint64_t LastRepeatTime;
    int32_t TopItemIndex;
    int32_t SelectedItemIndex;
    int32_t TotalItemCount;
    int32_t ExcludingMenusOpenCounter;
    bool RefreshContainerSize;
    bool ReceivedActivatePress;
    bool NextContainerActivated;
};

// Counts the open menus that hide the quick container; a closing one also asks for the container size again.
// src: PC_PDB_2019 0x140a91570
BSEventNotifyControl HUDQuickContainerDataModel::ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>*)
{
    if (OverridingMenusA.GetItemIndex(arEvent.MenuName) != -1) {
        if (!arEvent.bOpening) {
            --ExcludingMenusOpenCounter;
            RefreshContainerSize = true;
        } else {
            ++ExcludingMenusOpenCounter;
        }
        UpdateRolloverSuppressed();
    }
    return BSEventNotify_Continue;
}
}   // namespace f4m_140a91570

// @f4 0x140a915f0
// HUDQuickContainerDataModel::ProcessEvent   hudquickcontainerdatamodel.cpp:863
namespace f4m_140a91600 {
// src: reasoned name. The fields this function touches.
struct Record_140a91600 {
    char unk0[0x218];
    void* collection;  // 218
};

void HUDModes_OnHUDModesChanged(void* collection, void* item);  // adds the item
void HUDQuickContainerDataModel_UpdateRolloverSuppressed(void* owner);  // the follow-up on the containing object

// src: reasoned name. Adds the held item to the collection at +0x218, runs the follow-up on the containing object (-0x18) and returns 0.
uint32_t HUDQuickContainerDataModel_ProcessEvent(Record_140a91600* record, void* const* item)
{
    HUDModes_OnHUDModesChanged(&record->collection, *item);
    HUDQuickContainerDataModel_UpdateRolloverSuppressed(reinterpret_cast<char*>(record) - 0x18);
    return 0;
}
}   // namespace f4m_140a91600

// @f4 0x140a918e0
// HUDQuickContainerDataModel::ProcessEvent   hudquickcontainerdatamodel.cpp:935
namespace f4m_140a918f0 {
struct Source;

// src: reasoned name
struct Part {
    char unknown000[1];
};

// src: reasoned name
struct Manager {
    char unknown000[0x10];
    Part part;
};

// src: reasoned name
struct Heap {
    char unknown000[0x10];
    Part pool;
};

// src: reasoned name
struct Event {
    char unknown000[8];
    bool handled;
};

// src: reasoned name
struct Request {
    bool first;
    bool second;
};

extern Manager* DAT_145a65b10;
extern Heap* DAT_1458cec18;
extern char DAT_145a65bc0[];

Manager* BSTGlobalEvent_EventSource_ctor(char* storage, Part* pool);
void BSTEventSource_Notify(Part* part, Request* request);

// On an unhandled event, sends a request to the manager (created on first use); always continues.
int HUDQuickContainerDataModel_ProcessEvent_2(Source* source, Event* event)
{
    if (!event->handled) {
        Request request = { true, true };
        Manager* manager = DAT_145a65b10;
        if (!manager) {
            manager = BSTGlobalEvent_EventSource_ctor(DAT_145a65bc0, &DAT_1458cec18->pool);
            DAT_145a65b10 = manager;
        }
        BSTEventSource_Notify(&manager->part, &request);
    }
    return 0;
}
}   // namespace f4m_140a918f0

// @f4 0x140a91a30
// HUDQuickContainerDataModel::ShouldOpenQuickContainer   hudquickcontainerdatamodel.cpp:949
namespace f4m_140a91a40 {
// src: PC_PDB_2019 0x140a91a40 (reference handle types)
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle&);
};

template <class T>
class NiPointer {
public:
    ~NiPointer() {
        if (object) {
            object->DecRefCount();
        }
    }

private:
    T* object;
};

// src: reasoned from the deferred values passed to the visibility predicate
template <class Value>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional() { Reset(); }

    void Reset() {
        if (hasValue) {
            reinterpret_cast<Value*>(&storage)->~Value();
        }
        hasValue = false;
    }

    typename std::aligned_storage<sizeof(Value), __alignof(Value)>::type storage;
    bool hasValue;
};

template <class Value, class Capture>
struct DeferredValue {
    explicit DeferredValue(const Capture& capture) : compute(capture) {}

    BSTOptional<Value> result;
    Capture compute;
};

class HUDQuickContainerDataModel;

// src: reasoned from the query dependencies
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef NiPointer<TESObjectREFR> ObjectRefPtr;

struct ResolvePickedRef {
    const ObjectRefHandle* handle;
};

typedef DeferredValue<ObjectRefPtr, ResolvePickedRef> PickedRef;

struct PickedRefQuery {
    PickedRef* pickedRef;
};

struct DataModelQuery {
    HUDQuickContainerDataModel* model;
};

typedef DeferredValue<bool, PickedRefQuery> RefTest;
typedef DeferredValue<bool, DataModelQuery> ModelTest;

enum ENUM_FORM_ID : int;
typedef DeferredValue<ENUM_FORM_ID, PickedRefQuery> PickedFormType;

struct PowerArmorWorkbenchTest {
    RefTest* isFurniture;
    PickedRefQuery* getIsPowerArmorWorkBench;
};

typedef DeferredValue<bool, PowerArmorWorkbenchTest> PowerArmorWorkbench;

struct BusyPowerArmorTest {
    PickedRef* pickedRef;
    PowerArmorWorkbench* isPowerArmorWorkbench;
};

typedef DeferredValue<bool, BusyPowerArmorTest> BusyPowerArmor;

struct FormTypeTest {
    PickedFormType* etype;
    PickedRef* pickedRef;
};

struct PassesFormTypeTest {
    FormTypeTest* getPassesFormTypeTest;
};

typedef DeferredValue<bool, PassesFormTypeTest> FormTest;

struct SuppressQuickContainerTest {
    SuppressQuickContainerTest(BSTOptional<bool>& usePerkButton, BSTOptional<bool>& useCommandModeInstead,
                               RefTest& isDestroyed, RefTest& isActivateParentOnly, ModelTest& canBeVisible,
                               BusyPowerArmor& isBusyPowerArmor, RefTest& isActivationBlocked,
                               RefTest& passesContainerFilter, ModelTest& multiActivateMenuActive,
                               ModelTest& rolloverSuppressed)
        : usePerkButton(&usePerkButton), useCommandModeInstead(&useCommandModeInstead),
          isDestroyed(&isDestroyed), isActivateParentOnly(&isActivateParentOnly),
          canBeVisible(&canBeVisible), isBusyPowerArmor(&isBusyPowerArmor),
          isActivationBlocked(&isActivationBlocked), passesContainerFilter(&passesContainerFilter),
          multiActivateMenuActive(&multiActivateMenuActive), rolloverSuppressed(&rolloverSuppressed) {}

    BSTOptional<bool>* usePerkButton;
    BSTOptional<bool>* useCommandModeInstead;
    RefTest* isDestroyed;
    RefTest* isActivateParentOnly;
    ModelTest* canBeVisible;
    BusyPowerArmor* isBusyPowerArmor;
    RefTest* isActivationBlocked;
    RefTest* passesContainerFilter;
    ModelTest* multiActivateMenuActive;
    ModelTest* rolloverSuppressed;
};

struct SuppressionTest {
    explicit SuppressionTest(const SuppressQuickContainerTest& capture) : compute(capture) {}

    BSTOptional<bool> result;
    SuppressQuickContainerTest compute;
};

inline SuppressQuickContainerTest BindSuppressQuickContainerTest(BSTOptional<bool>& usePerkButton, BSTOptional<bool>& useCommandModeInstead, RefTest& isDestroyed, RefTest& isActivateParentOnly, ModelTest& canBeVisible, BusyPowerArmor& isBusyPowerArmor, RefTest& isActivationBlocked, RefTest& passesContainerFilter, ModelTest& multiActivateMenuActive, ModelTest& rolloverSuppressed) {
    return SuppressQuickContainerTest(usePerkButton, useCommandModeInstead, isDestroyed, isActivateParentOnly, canBeVisible, isBusyPowerArmor, isActivationBlocked, passesContainerFilter, multiActivateMenuActive, rolloverSuppressed);
}

struct ShowQuickContainerTest {
    ShowQuickContainerTest(PickedRef& pickedRef, ModelTest& excludingMenuGoingToShow, RefTest& hasContainer,
                           SuppressionTest& suppressQuickContainer, BSTOptional<bool>& playerIsGrabbing,
                           BSTOptional<bool>& inIronSights, FormTest& passesFormTypeTest)
        : pickedRef(&pickedRef), excludingMenuGoingToShow(&excludingMenuGoingToShow), hasContainer(&hasContainer),
          suppressQuickContainer(&suppressQuickContainer), playerIsGrabbing(&playerIsGrabbing),
          inIronSights(&inIronSights), passesFormTypeTest(&passesFormTypeTest) {}

    PickedRef* pickedRef;
    ModelTest* excludingMenuGoingToShow;
    RefTest* hasContainer;
    SuppressionTest* suppressQuickContainer;
    BSTOptional<bool>* playerIsGrabbing;
    BSTOptional<bool>* inIronSights;
    FormTest* passesFormTypeTest;
};

extern "C" bool lambda_1da150df_op_call(const ShowQuickContainerTest*);

struct ContainerVisibility {
    explicit ContainerVisibility(const ShowQuickContainerTest& capture) : compute(capture) {}

    bool Get() { return lambda_1da150df_op_call(&compute); }

    struct SingleEvaluation {
        SingleEvaluation() : hasValue(false) {}

        bool value;
        bool hasValue;
    } result;
    ShowQuickContainerTest compute;
};

inline ShowQuickContainerTest BindShowQuickContainerTest(PickedRef& pickedRef, ModelTest& excludingMenuGoingToShow, RefTest& hasContainer, SuppressionTest& suppressQuickContainer, BSTOptional<bool>& playerIsGrabbing, BSTOptional<bool>& inIronSights, FormTest& passesFormTypeTest) {
    return ShowQuickContainerTest(pickedRef, excludingMenuGoingToShow, hasContainer, suppressQuickContainer, playerIsGrabbing, inIronSights, passesFormTypeTest);
}

class HUDQuickContainerDataModel {
    bool ShouldOpenQuickContainer(ObjectRefHandle ahPickRef);
};

// src: PC_PDB_2019 0x140a91a40
bool HUDQuickContainerDataModel::ShouldOpenQuickContainer(ObjectRefHandle ahPickRef) {
    const ResolvePickedRef resolvePickedRef = {&ahPickRef};
    PickedRef sppickRef(resolvePickedRef);
    BSTOptional<bool> useCommandModeInstead;

    const DataModelQuery modelQuery = {this};
    ModelTest excludingMenuGoingToShow(modelQuery);
    const PickedRefQuery pickedRefQuery = {&sppickRef};
    RefTest hasContainer(pickedRefQuery);
    BSTOptional<bool> usePerkButton;
    RefTest isDestroyed(pickedRefQuery);
    RefTest isActivateParentOnly(pickedRefQuery);
    ModelTest canBeVisible(modelQuery);
    RefTest isFurniture(pickedRefQuery);
    PickedRefQuery getIsPowerArmorWorkBench = {&sppickRef};
    const PowerArmorWorkbenchTest workbenchTest = {&isFurniture, &getIsPowerArmorWorkBench};
    PowerArmorWorkbench isPowerArmorWorkbench(workbenchTest);
    const BusyPowerArmorTest busyTest = {&sppickRef, &isPowerArmorWorkbench};
    BusyPowerArmor isBusyPowerArmor(busyTest);
    RefTest isActivationBlocked(pickedRefQuery);
    RefTest passesContainerFilter(pickedRefQuery);
    ModelTest multiActivateMenuActive(modelQuery);
    ModelTest rolloverSuppressed(modelQuery);
    BSTOptional<bool> playerIsGrabbing;
    BSTOptional<bool> inIronSights;

    SuppressionTest suppressQuickContainer(BindSuppressQuickContainerTest(
        usePerkButton, useCommandModeInstead, isDestroyed, isActivateParentOnly,
        canBeVisible, isBusyPowerArmor, isActivationBlocked, passesContainerFilter,
        multiActivateMenuActive, rolloverSuppressed));
    PickedFormType etype(pickedRefQuery);
    FormTypeTest getPassesFormTypeTest = {&etype, &sppickRef};
    const PassesFormTypeTest formTypeTest = {&getPassesFormTypeTest};
    FormTest passesFormTypeTest(formTypeTest);

    ContainerVisibility showQuickContainer(BindShowQuickContainerTest(sppickRef, excludingMenuGoingToShow, hasContainer,
                                            suppressQuickContainer, playerIsGrabbing, inIronSights,
                                            passesFormTypeTest));
    return showQuickContainer.Get();
}
}   // namespace f4m_140a91a40

// @f4 0x140a91cc0
// HUDQuickContainerDataModel::CalculateMode   hudquickcontainerdatamodel.cpp:781
namespace f4m_140a91cd0 {
class Actor;
class BGSKeyword;
class TBO_InstanceData;
class ExtraDataList {
public:
    bool GetOwnedNoCrime() const;
};

class TESForm {
public:
    enum FormType : uint8_t { kActorReference = 0x41 };
    virtual ~TESForm();

    void* formData;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};
class TESBoundObject : public TESForm {};

struct OBJ_REFR {
    __m128 angle;
    __m128 location;
    TESBoundObject* objectReference;
};

class TESObjectREFR : public TESForm {
    unsigned char referenceState[0xc0 - sizeof(TESForm)];

public:
    bool IsFurniture() const;
    bool IsAnOwner(const Actor*, bool, bool) const;

    OBJ_REFR data;
    void* loadedData;
    void* inventoryList;
    ExtraDataList* extraList;
    unsigned short refScale;
    unsigned char modelState;
    bool predestroyed;
};

class Actor : public TESObjectREFR {
    unsigned char actorState[0x2d0 - sizeof(TESObjectREFR)];
    uint32_t actorFlags;

public:
    bool IsPlayerTeammate() const { return (actorFlags >> 26) & 1; }
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class TESObjectACTI : public TESBoundObject {
    unsigned char activatorState[0xd8 - sizeof(TESBoundObject)];
};

class TESFurniture : public TESObjectACTI, public IKeywordFormBase {

public:
    enum WorkbenchType : uint8_t { kPowerArmor = 8 };
    bool IsWorkbench(const TESObjectREFR*) const;

    unsigned char furnitureState[0x178 - 0xe0];
    WorkbenchType workbenchType;
};

extern "C" const Actor* GetAsActor(const TESForm*);
extern "C" const BGSKeyword* PowerArmor_GetFurnitureKeyword();
extern Actor* pPlayer;

namespace Workshop {
bool IsWorkshopActi(const TESObjectREFR&);
}

enum QuickContainerMode {
    kContainer = 0,
    kTeammate = 1,
    kOwnedFurnitureContainer = 2,
    kFurniture = 3,
    kWorkshop = 4,
    kWorkbench = 5,
    kSteal = 6,
    kStealFurniture = 7
};

class HUDQuickContainerDataModel {
    QuickContainerMode CalculateMode(const TESObjectREFR& reference) const;
};

// src: PC_PDB_2019 0x140a91cd0
QuickContainerMode HUDQuickContainerDataModel::CalculateMode(const TESObjectREFR& reference) const {
    QuickContainerMode mode = kContainer;
    const Actor* actor = GetAsActor(&reference);
    if (Workshop::IsWorkshopActi(reference)) {
        mode = kWorkshop;
    } else if (reference.IsFurniture()) {
        const TESFurniture* furniture = static_cast<const TESFurniture*>(reference.data.objectReference);
        if (furniture->HasKeyword(PowerArmor_GetFurnitureKeyword(), nullptr)) {
            const bool owns = reference.IsAnOwner(pPlayer, true, false);
            mode = !owns ? kStealFurniture : kOwnedFurnitureContainer;
        } else {
            mode = (furniture->IsWorkbench(nullptr) || furniture->workbenchType == TESFurniture::kPowerArmor)
                ? kWorkbench : kFurniture;
        }
    } else if (actor) {
        if (actor->IsPlayerTeammate())
            mode = kTeammate;
    } else if (!reference.IsAnOwner(pPlayer, true, false) && !reference.extraList->GetOwnedNoCrime()) {
        mode = kSteal;
    }
    return mode;
}
}   // namespace f4m_140a91cd0

// @f4 0x140a92040
// HUDQuickContainerDataModel::PopulateItemList   hudquickcontainerdatamodel.cpp:683
namespace f4m_140a92050 {
// src: PC_PDB_2019 0x140a92050

class TESObjectREFR;

struct BSHandleRefObjectStub {
	virtual void v00();
	virtual void DeleteThis();
	unsigned int uiRefCount;
};

struct SmartPtr_14000ac90 {
	TESObjectREFR* p;
	SmartPtr_14000ac90(TESObjectREFR* a) throw() : p(a) {}
	~SmartPtr_14000ac90() throw() {
		BSHandleRefObjectStub* r = (BSHandleRefObjectStub*)((char*)p + 0x20);
		if ((_InterlockedDecrement((long*)&r->uiRefCount) & 0x3ff) == 0)
			r->DeleteThis();
	}
	operator TESObjectREFR*() const { return p; }
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned int* apHandle, TESObjectREFR*& arPtr) throw();

struct REFR_LOCK {
	uint8_t pad00[0x10];
	uint8_t flags;
};
struct ExtraLock {
	uint8_t pad00[0x18];
	REFR_LOCK* pLock;
};
const ExtraLock* TESObjectREFR_GetExtraLock(const TESObjectREFR* apRef) throw();
REFR_LOCK* TESObjectREFR_GetLock(const TESObjectREFR* apRef) throw();

void BSTArrayBase_ctor(void* apBase) throw();
void BSTArrayBase_dtor(void* apBase) throw();
void BSScrapArrayAllocator_Deallocate(void* apAlloc) throw();

struct TableId;
void TableId_Lookup(TableId* apId) throw();

class BSFixedStringCS {
public:
	void* pData;
	~BSFixedStringCS() throw();
};

class BSTSmallArrayHeapAllocatorCore {
public:
	void Deallocate() throw();
};

struct ScrapAlloc {
	void* heap;
	void* data;
	uint32_t capacity;
	ScrapAlloc() throw() : heap(0), data(0), capacity(0) {}
};

struct ArrBasePod {
	uint32_t size;
};

struct ArrBase {
	uint32_t size;
	ArrBase() throw() { BSTArrayBase_ctor(this); }
	~ArrBase() throw() { BSTArrayBase_dtor(this); }
};

class InventoryUserUIInterfaceEntry;

struct EntryPtrArray {
	ScrapAlloc alloc;
	ArrBase base;
	~EntryPtrArray() throw() {
		if (alloc.data) {
			BSScrapArrayAllocator_Deallocate(&alloc);
			base.size = 0;
		}
	}
	const InventoryUserUIInterfaceEntry*& operator[](uint32_t i) { return ((const InventoryUserUIInterfaceEntry**)alloc.data)[i]; }
};

struct ShortSmallArray {
	uint32_t uiCapacity : 31;
	uint32_t bLocal : 1;
	union { void* heap; char buf[8]; };
	ArrBasePod base;
	void* QData() { return bLocal ? (void*)buf : heap; }
};

bool BSTArray_CopyTo_2(const ShortSmallArray* apSrc, ShortSmallArray& arDst) throw();

struct InventoryHandle {
	uint64_t id;
};
void InventoryInterface_Handle_ctor(InventoryHandle* apThis, const InventoryHandle* apOther) throw();

class InventoryUserUIInterfaceEntry {
public:
	InventoryHandle handle;
	ShortSmallArray stackA;
	InventoryUserUIInterfaceEntry(const InventoryUserUIInterfaceEntry& rhs) throw() {
		InventoryInterface_Handle_ctor(&handle, &rhs.handle);
		stackA.uiCapacity = 0;
		stackA.bLocal = 1;
		BSTArrayBase_ctor(&stackA.base);
		BSTArray_CopyTo_2(&rhs.stackA, stackA);
	}
	~InventoryUserUIInterfaceEntry() throw() {
		if (stackA.QData()) {
			((BSTSmallArrayHeapAllocatorCore*)&stackA)->Deallocate();
			stackA.base.size = 0;
		}
		BSTArrayBase_dtor(&stackA.base);
		TableId_Lookup((TableId*)&handle);
	}
};

template <int A, int B> class BSUntypedPointerHandle {};
template <class T, class H> class BSPointerHandle {
public:
	unsigned int h;
	BSPointerHandle(unsigned int a) throw() : h(a) {}
	BSPointerHandle(const BSPointerHandle& r) throw() : h(r.h) {}
};

class InventoryItemDisplayData {
public:
	BSFixedStringCS name;
	uint8_t pad08[0x10];
	InventoryItemDisplayData(const char* apText) throw();
	InventoryItemDisplayData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle, const InventoryUserUIInterfaceEntry& arEntry) throw();
};

template <int N> class BSTSmallArrayHeapAllocator {};
template <class T, class A> class BSTArray {
public:
	unsigned int Add(T&& arItem) throw();
};
template <class T, int N> class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

struct AddEntryFunctor {
	EntryPtrArray* pEntries;
};
void InventoryUserUIInterface_ForEachEntry(void* apInterface, AddEntryFunctor& arFunctor) throw();

extern const char DAT_142d18c4c[];

template <class T> inline void ClampIdx(T& arVal, T aMin, T aMax) {
	if (arVal > aMax)
		arVal = aMax;
	else if (arVal < aMin)
		arVal = aMin;
}

class HUDQuickContainerDataModel {
public:
	void PopulateItemList(BSTSmallArray<InventoryItemDisplayData, 5>& arDataA);

	uint8_t pad000[0x1b0];
	uint8_t InvInterface[0x58];
	unsigned int ContainerHandle;
	uint8_t pad20c[0x270 - 0x20c];
	int TopItemIndex;
	int SelectedItemIndex;
	int TotalItemCount;
};

void HUDQuickContainerDataModel::PopulateItemList(BSTSmallArray<InventoryItemDisplayData, 5>& arDataA)
{
	unsigned int uiHandle = ContainerHandle;
	TESObjectREFR* pRef = 0;
	BSPointerHandleManagerInterface_GetSmartPointer(&uiHandle, pRef);
	if (!pRef)
		return;
	SmartPtr_14000ac90 spcontainer(pRef);

	const REFR_LOCK* pLock = TESObjectREFR_GetExtraLock(spcontainer.p) ? TESObjectREFR_GetExtraLock(spcontainer.p)->pLock : TESObjectREFR_GetLock(spcontainer.p);
	if (pLock && (pLock->flags & 1)) {
		arDataA.Add(InventoryItemDisplayData("$LockedContainer"));
	} else {
		EntryPtrArray entriesA;
		AddEntryFunctor addEntryFunctor;
		addEntryFunctor.pEntries = &entriesA;
		InventoryUserUIInterface_ForEachEntry(InvInterface, addEntryFunctor);

		TotalItemCount = entriesA.base.size;
		if (TotalItemCount > 5) {
			ClampIdx(TopItemIndex, 0, TotalItemCount - 5);
		} else {
			TopItemIndex = 0;
		}

		int iCount = 4 + (TopItemIndex + 4 >= TotalItemCount - 1);
		if (TotalItemCount < iCount)
			iCount = TotalItemCount;
		ClampIdx(SelectedItemIndex, 0, TotalItemCount - 1);

		for (int i = 0; i < iCount; i++) {
			const InventoryUserUIInterfaceEntry* rentry = entriesA[TopItemIndex + i];
			InventoryUserUIInterfaceEntry entry(*rentry);
			arDataA.Add(InventoryItemDisplayData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(ContainerHandle), entry));
		}

		if (TopItemIndex + 4 < TotalItemCount - 1)
			arDataA.Add(InventoryItemDisplayData(DAT_142d18c4c));
	}
}
}   // namespace f4m_140a92050

// @f4 0x140a922f0
// HUDQuickContainerDataModel::AddTempDroppedItems   hudquickcontainerdatamodel.cpp:745
namespace f4m_140a92300 {
// src: reasoned name. An object with a list at +0x100.
struct ListOwner100 {
    char unk000[0x100];
    void* list;  // 100
};

// src: reasoned name. What the walk is given: the owner and where to record a find.
struct OwnerFindContext {
    ListOwner100* owner;  // 00
    bool* found;          // 08
};

void ExtraDataList_ForEachDroppedItem(void* list, OwnerFindContext* context);  // the walk

// src: reasoned name (the first parameter is unused). Whether the walk over the owner's list finds a match.
bool HUDQuickContainerDataModel_AddTempDroppedItems(void* unused, ListOwner100* owner)
{
    bool found = false;
    OwnerFindContext context = {owner, &found};
    ExtraDataList_ForEachDroppedItem(owner->list, &context);
    return found;
}
}   // namespace f4m_140a92300

// @f4 0x140a92500
// HUDQuickContainerDataModel::OnTransfer   hudquickcontainerdatamodel.cpp:1469
namespace f4m_140a92510 {
// src: PC_PDB_2019 0x140a92510 (HUDQuickContainerDataModel::OnTransfer, Game/Interface/HUD/HUDQuickContainerDataModel.cpp):
// opens the full container menu for the container the quick-container HUD shows, in the mode that fits its kind.

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(NiPointer&& arOther) : m_pObject(arOther.m_pObject) { arOther.m_pObject = 0; }
    NiPointer& operator=(NiPointer&& arOther) { T* p = arOther.m_pObject; arOther.m_pObject = 0; m_pObject = p; return *this; }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned int& arHandle, NiPointer<TESObjectREFR>& arSmartPointerOut) throw();

// Reasoned: keeps the reference behind a handle alive while it is used.
struct REFRLock
{
    REFRLock(const unsigned int& arHandle) throw()
    {
        NiPointer<TESObjectREFR> spLookup;
        BSPointerHandleManagerInterface_GetSmartPointer(arHandle, spLookup);
        spRef = static_cast<NiPointer<TESObjectREFR>&&>(spLookup);
    }

    NiPointer<TESObjectREFR> spRef;
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
public:
    bool ActivatePickRef();
};

extern PlayerCharacter* pPlayer;   // the player singleton

// src: PC_PDB_2019 (ContainerMenuMode)
enum ContainerMenuMode
{
    CMM_LOOT = 0,
    CMM_TEAMMATE = 1,
    CMM_POWER_ARMOR = 3,
    CMM_TURRET = 4,
    CMM_WORKSHOP = 6,
    CMM_CREATURE = 8
};

// src: PC_PDB_2019 (ContainerMenu)
class ContainerMenu
{
public:
    static void OpenContainerMenu(TESObjectREFR& arRef, ContainerMenuMode aeMode, bool abPickpocket);
};

// src: PC_PDB_2019 (HUDQuickContainerDataModel, reduced: the quick-container state's handle and kind)
class HUDQuickContainerDataModel
{
public:
    void OnTransfer() throw();

private:
    void BeforeOpeningAnotherMenu();

    char unk00[0xd4];
    unsigned int hInventoryRef;    // d4
    char unkd8[0xf4 - 0xd8];
    int iContainerType;            // f4
};

void HUDQuickContainerDataModel::OnTransfer() throw()
{
    REFRLock spinventoryRef(hInventoryRef);
    TESObjectREFR* pinventoryRef = spinventoryRef.spRef;
    if (pinventoryRef) {
        BeforeOpeningAnotherMenu();
        switch (iContainerType) {
        case 0:
            pPlayer->ActivatePickRef();
            break;
        case 1:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, CMM_POWER_ARMOR, false);
            break;
        case 3:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, CMM_LOOT, false);
            break;
        case 4:
        case 5:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, CMM_WORKSHOP, false);
            break;
        case 6:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, CMM_TEAMMATE, false);
            break;
        case 2:
        case 7:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, iContainerType == 7 ? CMM_CREATURE : CMM_TURRET, false);
            break;
        }
    }
}
}   // namespace f4m_140a92510

// @f4 0x140a92d50
// HUDQuickContainerDataModel::TransferBestPowerArmorBattery   hudquickcontainerdatamodel.cpp:1176
namespace f4m_140a92d60 {
class TESObject;
class TESBoundObject;
class TESObjectREFR;
class BSTSmallArrayHeapAllocatorCore;
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore*);

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
  public:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        unsigned *heap;
        unsigned buffer[Bytes / sizeof(unsigned)];
    };
    void Deallocate() { BSTSmallArrayHeapAllocatorCore_Deallocate(reinterpret_cast<BSTSmallArrayHeapAllocatorCore *>(this)); }
};
struct SmallArray {
    BSTSmallArrayHeapAllocator<16> alloc;
    BSTArrayBase base;
    SmallArray() {
        alloc.capacity = 0;
        alloc.local = 1;
        BSTArrayBase_ctor(&base);
    }
    void Clear() {
        if (alloc.local || alloc.heap) {
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
    void push(unsigned value) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&alloc);
        unsigned index = base.AddUninitialized(functor, alloc.capacity, 4);
        if (index != 0xFFFFFFFF) {
            unsigned *p = (alloc.local ? alloc.buffer : alloc.heap) + index;
            if (p)
                *p = value;
        }
    }
};
struct RemoveItemData {
    SmallArray stackData;
    TESBoundObject *object;
    int count;
    int reason;
    TESObjectREFR *otherContainer;
    void *dropLoc;
    void *rotate;
    RemoveItemData(TESBoundObject *apObject, int aiCount, int aeReason, TESObjectREFR *apOther)
        : object(apObject), count(aiCount), reason(aeReason), otherContainer(apOther), dropLoc(0), rotate(0) {}
};

enum REMOVE_TYPE {};
extern const char DAT_142d18c50[];
class ExtraDataList {
public:
  mutable long uiRefCount;
  ~ExtraDataList();
  float GetHealthPerc() const throw();
};
class TESObject {
public:
  struct VTable {
    void* precedingMethods[98];
    void (*HandleRemoveItemFromContainer)(TESBoundObject*, TESObjectREFR*);
  };
  VTable* methods;
};
class TESBoundObject : public TESObject {};
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
class BGSInventoryItem {
public:
  struct Stack {
    char stackData[0x10];
    Stack* spNextStack;
    ExtraDataList* spExtra;
  };
  static BGSInventoryItem& GetScratchItem();
  template<class Visitor> BSContainer::ForEachResult ForEachStack(Visitor& visit) const {
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (Stack* stack = spStackData; result == BSContainer::Continue && stack; stack = stack->spNextStack)
      result = visit(*stack);
    return result;
  }
  TESBoundObject* pObject;
  Stack* spStackData;
};
class BSReadWriteLock { public: void LockForRead(); void UnlockRead(); };
class ReadLock {
public:
  BSReadWriteLock* lock;
  ReadLock(BSReadWriteLock& l) : lock(&l) { lock->LockForRead(); }
  ~ReadLock() { if (lock) lock->UnlockRead(); }
};
class BGSInventoryList {
public:
  char eventSource[0x58];
  struct Items : BSTArrayHeapAllocator, BSTArrayBase {
    struct Iterator {
      BGSInventoryItem* p;
      Iterator(BGSInventoryItem* pos) : p(pos) {}
      BGSInventoryItem& operator*() const { return *p; }
      Iterator& operator++() { ++p; return *this; }
      bool operator!=(const Iterator& rhs) const { return p != rhs.p; }
    };
    bool empty() const { return size == 0; }
    Iterator begin() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
    Iterator end() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
class TESContainer;
class ObjectRefHandle {
public:
  unsigned value;
  ObjectRefHandle() {}
  ObjectRefHandle(const ObjectRefHandle& h) : value(h.value) {}
};
class TESObjectREFR {
public:
  TESContainer* GetContainer() const;
  template<class Visitor> void ForEachInventoryItem(Visitor&, bool) const;
  struct VTable {
    void* precedingMethods[109];
    ObjectRefHandle* (*RemoveItem)(TESObjectREFR*, ObjectRefHandle*, RemoveItemData&);
  };
  VTable* methods;
  char referenceState[0xf8 - 8];
  BGSInventoryList* pInventoryList;
  void DisableInputForPlayer(const char*, unsigned);
};
class PlayerCharacter : public TESObjectREFR {
public:
  class ScopedInventoryChangeMessageContext {
  public:
    bool state[2];
  };
  void AddPlayerRemoveItemEvent(TESObject*, TESObjectREFR*, TESObjectREFR*, REMOVE_TYPE);
};
extern void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(PlayerCharacter::ScopedInventoryChangeMessageContext*, bool, bool);
extern void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(PlayerCharacter::ScopedInventoryChangeMessageContext*);
extern PlayerCharacter* pPlayer;
extern float DAT_14372a848;
namespace PowerArmor { bool IsPowerArmorBattery(const TESBoundObject*) throw(); }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefPolicy> class BSTSmartPointer {
public:
  T* pObject;
  BSTSmartPointer() : pObject(0) {}
  BSTSmartPointer(const BSTSmartPointer& other) : pObject(other.pObject) {
    if (pObject) _InterlockedIncrement(&pObject->uiRefCount);
  }
  ~BSTSmartPointer() { if (pObject && !_InterlockedDecrement(&pObject->uiRefCount)) delete pObject; }
};
namespace PowerArmor {
  void HandleItemTransfer(TESObjectREFR&, TESBoundObject&, bool, BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount>) throw(); // Q14: the transfer consumes its temporary without unwind cleanup.
}
class HUDQuickContainerDataModel {
  void TransferBestPowerArmorBattery(TESObjectREFR& arContainer);
};
struct HealthiestBatteryCollector {
  TESBoundObject* battery;
  unsigned bestIndex;
  const BGSInventoryItem* current;
  float health;
  unsigned stackIndex;
  HealthiestBatteryCollector() : battery(0), bestIndex(0), current(0), health(0.0f), stackIndex(0) {}
  BSContainer::ForEachResult operator()(const BGSInventoryItem& item) {
    current = &item;
    stackIndex = 0;
    item.ForEachStack(*this);
    if (health >= DAT_14372a848) return BSContainer::Stop;
    return BSContainer::Continue;
  }
  BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) {
    TESBoundObject* object = current->pObject;
    if (PowerArmor::IsPowerArmorBattery(object)) {
      float charge = stack.spExtra->GetHealthPerc();
      if (!(charge >= 0.0f))
        charge = DAT_14372a848;
      if (charge > health) {
        battery = current->pObject;
        bestIndex = stackIndex;
        health = charge;
      }
    }
    ++stackIndex;
    if (DAT_14372a848 > health) return BSContainer::Continue;
    return BSContainer::Stop;
  }
};
template<class Visitor> __forceinline void VisitInventory(BGSInventoryList& inventory, Visitor& collectBatteries) {
    ReadLock guard(inventory.RWLock);
    for (auto first = inventory.DataA.begin(), end = inventory.DataA.end(); first != end; ++first) {
      if (collectBatteries(*first) != BSContainer::Continue) break;
    }
}
struct ContainerBatteryVisitor {
  BGSInventoryItem& scratch;
  HealthiestBatteryCollector& visitor;
};
class TESContainer {
public:
  template<class Visitor> BSContainer::ForEachResult ForEachContainerObject(Visitor&);
};
template<class Visitor> __forceinline void TESObjectREFR::ForEachInventoryItem(Visitor& visitor, bool skipOriginal) const {
  if (pInventoryList) {
    VisitInventory(*pInventoryList, visitor);
  } else if (!skipOriginal) {
    TESContainer* container = GetContainer();
    if (container) {
      ContainerBatteryVisitor apply = { BGSInventoryItem::GetScratchItem(), visitor };
      container->ForEachContainerObject(apply);
    }
  }
}
// src: PC_PDB_2019 0x140a92d60
void HUDQuickContainerDataModel::TransferBestPowerArmorBattery(TESObjectREFR& arContainer) {
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext;
  PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(&scopedMessageContext, true, false);
  HealthiestBatteryCollector collectBatteries;
  pPlayer->ForEachInventoryItem(collectBatteries, true);
  if (collectBatteries.battery) {
    PlayerCharacter* player = pPlayer;
    player->AddPlayerRemoveItemEvent(collectBatteries.battery, player, &arContainer, static_cast<REMOVE_TYPE>(6));
    unsigned index = collectBatteries.bestIndex;
    RemoveItemData data(collectBatteries.battery, 1, 4, &arContainer);
    if (index != ~0u) data.stackData.push(index);
    {
      ObjectRefHandle handle;
      player = pPlayer;
      player->methods->RemoveItem(player, &handle, data);
    }
    collectBatteries.battery->methods->HandleRemoveItemFromContainer(collectBatteries.battery, pPlayer);
    PowerArmor::HandleItemTransfer(arContainer, *collectBatteries.battery, false, BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount>());
    pPlayer->DisableInputForPlayer(DAT_142d18c50, 0x924);
    data.stackData.Clear();
  }
  PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&scopedMessageContext);
}
}   // namespace f4m_140a92d60

// @f4 0x140a931a0
// HUDQuickContainerDataModel::GetRolloverSuppressed   hudquickcontainerdatamodel.cpp:1353
namespace f4m_140a931b0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x118 guarded by the lock at +0x11c.
struct LockedFlagF118L11c {
    char unk00[0x118];
    bool flag;            // 118
    char pad[0x3];
    BSSpinLock lock;      // 11c
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool HUDQuickContainerDataModel_GetRolloverSuppressed(LockedFlagF118L11c* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_140a931b0

// @f4 0x140a932d0
// HUDQuickContainerDataModel::GetPipboyActive   hudquickcontainerdatamodel.cpp:1372
namespace f4m_140a932e0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);

struct LockedHolder_140a932e0 {
    uint8_t unk000[0x1a0];
    uint8_t state1a0;
    uint8_t flag1a1;
    uint8_t unk1a2[0x1a4 - 0x1a2];
    BSSpinLock lock;
};

bool HUDQuickContainerDataModel_GetPipboyActive(LockedHolder_140a932e0* holder)
{
    BSSpinLock* lock = &holder->lock;
    BSSpinLock_Lock(lock, 0);

    bool result = false;
    if (holder->flag1a1 != 0)
    {
        result = (holder->state1a0 == 1);
    }

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return result;
}
}   // namespace f4m_140a932e0

// @f4 0x140a93350
// `anonymous namespace'::IsContainerLocked   hudquickcontainerdatamodel.cpp:200
namespace f4m_140a93360 {
class TESObjectREFR; // src: PDB 1.10.155
class TESKey;        // src: PDB 1.10.155
struct REFR_LOCK;    // src: PDB 1.10.155

// src: PDB 1.10.155
struct ExtraLock : BSExtraData
{
	REFR_LOCK* pLock;
};

// src: PDB 1.10.155
struct REFR_LOCK
{
	uint8_t cBaseLevel;
	TESKey* pKey;
	char cFlags;
	uint32_t uiNumTries;
};

// TESObjectREFR::GetExtraLock // src: PDB 1.10.155
ExtraLock* TESObjectREFR_GetExtraLock(TESObjectREFR* arContainerRef);
// TESObjectREFR::GetLock // src: PDB 1.10.155
REFR_LOCK* TESObjectREFR_GetLock(TESObjectREFR* arContainerRef);

// `anonymous namespace'::IsContainerLocked // src: PDB 1.10.155
bool IsContainerLocked_f(TESObjectREFR* arContainerRef)
{
	REFR_LOCK* pLock;
	if (TESObjectREFR_GetExtraLock(arContainerRef) != nullptr)
		pLock = TESObjectREFR_GetExtraLock(arContainerRef)->pLock;
	else
		pLock = TESObjectREFR_GetLock(arContainerRef);

	if (pLock != nullptr && (pLock->cFlags & 1) != 0)
		return true;
	return false;
}
}   // namespace f4m_140a93360

// @f4 0x140a933a0
// `anonymous namespace'::GetAButtonText   hudquickcontainerdatamodel.cpp:213
namespace f4m_140a933b0 {
extern uint64_t take_SC_f;
extern uint64_t enter_SC_f;
extern uint64_t talk_SC_f;
extern uint64_t workshop_SC_f;
extern uint64_t craft_SC_f;
extern uint64_t steal_SC_f;

uint64_t* GetAButtonText_f(int index)
{
    uint64_t* result = 0;
    switch (index)
    {
    case 0:
        result = &take_SC_f;
        break;
    case 2:
    case 3:
        result = &enter_SC_f;
        break;
    case 1:
        result = &talk_SC_f;
        break;
    case 4:
        result = &workshop_SC_f;
        break;
    case 5:
        result = &craft_SC_f;
        break;
    case 6:
    case 7:
        result = &steal_SC_f;
        break;
    }
    return result;
}
}   // namespace f4m_140a933b0

// @f4 0x140a93430
// `anonymous namespace'::OpenContainer   hudquickcontainerdatamodel.cpp:249
namespace f4m_140a93440 {
struct Object;
struct Type1_e0;
struct Local8;

struct Object
{
	char pad00[0xe0];
	Type1_e0* pe0;
	char pade8[0x18];
	unsigned __int64 u100;
};

struct Type1_e0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Local8
{
	char pad00[0x8];
};

unsigned int BGSOpenCloseForm_GetOpenState();
unsigned __int64 TESObjectREFR_GetHandle(Object*, void*);
unsigned __int64 ExtraDataList_SetOpenCloseActivateRef(unsigned __int64, unsigned __int64);
unsigned __int64 BGSOpenCloseForm_SetOpenState(Object*, unsigned char, unsigned int);

unsigned __int64 OpenContainer_f(Object* apThis)
{
	Local8 kLocal8;
	unsigned __int64 v2;
	v2 = (unsigned __int64)apThis->pe0;
	if (apThis->pe0->u1a == 0x1f)
	{
	unsigned int r0 = BGSOpenCloseForm_GetOpenState();
	unsigned int v0 = (unsigned int)r0 - 3;
	if ((v0))
	{
	if ((v0 - 1))
	{
	return v0 - 1;
	}
	unsigned __int64 v1 = apThis->u100;
	unsigned __int64 r1 = TESObjectREFR_GetHandle(apThis, &kLocal8);
	unsigned __int64 r2 = ExtraDataList_SetOpenCloseActivateRef(v1, r1);
	return r2;
	}
	unsigned __int64 r3 = BGSOpenCloseForm_SetOpenState(apThis, 1, 0);
	v2 = r3;
	}
	return v2;
}
}   // namespace f4m_140a93440

// @f4 0x140a934a0
// `anonymous namespace'::CloseContainer   hudquickcontainerdatamodel.cpp:277
namespace f4m_140a934b0 {
struct ExtraDataList_140a934b0;
struct TESFurniture_140a934b0;

struct KeywordForm_140a934b0
{
    virtual void Unknown0();
    virtual bool HasKeyword(void* apKeyword, void* apArg);
};

struct TESFurniture_140a934b0
{
    char pad00[0x1a];
    unsigned char cFormType;                     // 0x1a
    char pad1b[0xd8 - 0x1b];
    KeywordForm_140a934b0 keywordForm;           // 0xd8
    char pade0[0x178 - 0xe0];
    unsigned char cType;                         // 0x178
};

struct TESObjectREFR_140a934b0
{
    char pad00[0xe0];
    TESFurniture_140a934b0* pObjectReference;    // 0xe0
    char pade8[0x100 - 0xe8];
    ExtraDataList_140a934b0* pExtraList;         // 0x100
};

extern "C" unsigned __int64 pPlayer;

extern "C" bool TESObjectREFR_IsFurniture(TESObjectREFR_140a934b0* apRef) throw();
extern "C" int BGSOpenCloseForm_GetOpenState(TESObjectREFR_140a934b0* apRef) throw();
extern "C" void BGSOpenCloseForm_SetOpenState(TESObjectREFR_140a934b0* apRef, bool aOpen, bool aForce) throw();
extern "C" unsigned __int64 TESObjectREFR_GetHandle(TESObjectREFR_140a934b0* apRef, unsigned int* apHandle) throw();
extern "C" void ExtraDataList_SetOpenCloseActivateRef(ExtraDataList_140a934b0* apList, unsigned __int64 aHandle) throw();
extern "C" void* PowerArmor_GetFurnitureKeyword() throw();
extern "C" bool TESFurniture_IsWorkbench(TESFurniture_140a934b0* apFurniture, void* apRef) throw();
extern "C" void TESObjectREFR_ReenableInputForPlayer(void* apPlayer) throw();

void CloseContainer(TESObjectREFR_140a934b0* arContainer) // src: PC_PDB_2019 0x140a934b0
{
    TESFurniture_140a934b0* pObjectReference =
        TESObjectREFR_IsFurniture(arContainer) ? arContainer->pObjectReference : nullptr;
    ExtraDataList_140a934b0* pPtr;
    unsigned int handle;

    if (arContainer->pObjectReference->cFormType == 31)
    {
        switch (BGSOpenCloseForm_GetOpenState(arContainer))
        {
        case 1:
            BGSOpenCloseForm_SetOpenState(arContainer, false, false);
            return;
        case 2:
            pPtr = arContainer->pExtraList;
            ExtraDataList_SetOpenCloseActivateRef(pPtr, TESObjectREFR_GetHandle(arContainer, &handle));
            return;
        }
    }
    else if (pObjectReference != nullptr)
    {
        if (pObjectReference->keywordForm.HasKeyword(PowerArmor_GetFurnitureKeyword(), nullptr)
            || (TESFurniture_IsWorkbench(pObjectReference, nullptr) && pObjectReference->cType == 8))
        {
            TESObjectREFR_ReenableInputForPlayer((void*)pPlayer);
        }
    }
}
}   // namespace f4m_140a934b0

// @f4 0x140a93720
// <lambda_fd9b4f0cb691fa1011a772ef8bd80d29>::operator()   hudquickcontainerdatamodel.cpp:443
namespace f4m_140a93730 {
class CopySource;
struct CopyResult;

void lambda_9da4e5f4_op_call(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* lambda_fd9b4f0c_op_call(const CopySourceHolder* holder, CopyResult* out)
{
    lambda_9da4e5f4_op_call(holder->source, out);
    return out;
}
}   // namespace f4m_140a93730

// @f4 0x140a93750
// <lambda_4b60d28801dfe8c75e0edc575a1db982>::operator()   hudquickcontainerdatamodel.cpp:454
namespace f4m_140a93760 {
inline long AtomicDecrementXadd(volatile long* v) { long count = _InterlockedExchangeAdd(v, -1) - 1; return count; }

struct BSPointerHandle_140a93760
{
    BSPointerHandle_140a93760(const BSPointerHandle_140a93760& aRhs) throw() : uiHandle(aRhs.uiHandle) {}
    BSPointerHandle_140a93760& operator=(const BSPointerHandle_140a93760& aRhs) throw() { uiHandle = aRhs.uiHandle; return *this; }

    uint32_t uiHandle;
};

template <class T>
class BSTOptional_140a93760
{
public:
    BSTOptional_140a93760& operator=(const T& aValue) throw()
    {
        if (bHasValue)
            Value = aValue;
        else
        {
            new (&Value) T(aValue);
            bHasValue = true;
        }
        return *this;
    }

    T Value;
    bool bHasValue;
};

struct RefBase_140a93760
{
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;
};

struct Info_140a93760
{
    char pad[0x1a];
    uint8_t kind;               // 0x1a
};

struct Reference_140a93760
{
    char pad00[0x20];
    RefBase_140a93760 ref;      // 0x20
    char pad30[0xe0 - 0x30];
    Info_140a93760* info;       // 0xe0
};

struct BSPointerHandle_140a93760;
struct Part_140a93760
{
    BSPointerHandle_140a93760 TESObjectREFR_GetHandle();
};

struct Lambda_140a93640
{
    BSPointerHandle_140a93760 lambda_9da4e5f4_op_call() const;
};

struct Cache_140a93760
{
    BSTOptional_140a93760<BSPointerHandle_140a93760> handle;  // 0x00
    Lambda_140a93640* getter;                                   // 0x08
};

void BSPointerHandleManagerInterface_GetSmartPointer_2(const BSPointerHandle_140a93760* handle, Reference_140a93760** reference);
Part_140a93760* Workshop_GetWorkshop(Reference_140a93760* reference);
bool TESObjectREFR_IsActivationBlocked(Part_140a93760* part);
bool TESFurniture_IsWorkbench(Info_140a93760* info, void* arg);

// src: PC_PDB_2019 0x140a93760 (HUDQuickContainerDataModel.cpp lambda operator())
struct Getter_140a93760
{
    Cache_140a93760* cache;

    BSPointerHandle_140a93760 lambda_4b60d288_op_call() const;
};

BSPointerHandle_140a93760 Getter_140a93760::lambda_4b60d288_op_call() const
{
    Cache_140a93760* c = cache;
    if (!c->handle.bHasValue)
    {
        BSPointerHandle_140a93760 handle = c->getter->lambda_9da4e5f4_op_call();
        c->handle = handle;
    }
    BSPointerHandle_140a93760 result(c->handle.Value);
    Reference_140a93760* spcontainer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&result, &spcontainer);
    Reference_140a93760* ref = spcontainer;
    if (ref->info->kind == 0x2a)
    {
        Part_140a93760* part = Workshop_GetWorkshop(ref);
        if (part && !TESObjectREFR_IsActivationBlocked(part) && ref->info && TESFurniture_IsWorkbench(ref->info, 0))
        {
            result = part->TESObjectREFR_GetHandle();
        }
    }
    RefBase_140a93760* r = &ref->ref;
    if ((AtomicDecrementXadd(&r->refCount) & 0x3ff) == 0)
        r->Destroy();
    return result;
}
}   // namespace f4m_140a93760

// @f4 0x140a93840
// <lambda_a98a829f5d2c1021ed143857cb00cca7>::operator()   hudquickcontainerdatamodel.cpp:473
namespace f4m_140a93850 {
class CopySource;
struct CopyResult;

void lambda_4b60d288_op_call(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* lambda_a98a829f_op_call(const CopySourceHolder* holder, CopyResult* out)
{
    lambda_4b60d288_op_call(holder->source, out);
    return out;
}
}   // namespace f4m_140a93850

// @f4 0x140a93870
// <lambda_170b21eabf05880ff4a60108ac67bcc6>::operator()   hudquickcontainerdatamodel.cpp:475
namespace f4m_140a93880 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    void* m0;
};

void BSPointerHandleManagerInterface_GetSmartPointer_2(void*, void*);
void lambda_9da4e5f4_op_call(void*, void*);

void* lambda_170b21ea_op_call(Object* apArg1, Object3* apArg2)
{
    int tmp;
    Object2* value = apArg1->m0;
    if (value->m4 == 0)
    {
        lambda_9da4e5f4_op_call(value->m8, &tmp);
        if (value->m4 == 0)
        {
            (&value->m0)[0] = tmp;
            value->m4 = 1;
        }
        else
        {
            (&value->m0)[0] = tmp;
        }
    }
    apArg2->m0 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(value, apArg2);
    return apArg2;
}
}   // namespace f4m_140a93880

// @f4 0x140a93920
// <lambda_7c8da3a72b17a623e1911844f0870ba3>::operator()   hudquickcontainerdatamodel.cpp:477
namespace f4m_140a93930 {
struct Object;
struct Object2;
struct Object3;
struct Object5;

struct Object
{
    void* m0;
    Object3* m8;
    void* m10;
    Object5* m18;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t m0;
    uint8_t m1;
    uint8_t pad2[0x6];
    void* m8;
};

struct Object5
{
    uint32_t m0;
    uint8_t m4;
    uint8_t pad5[0x3];
    void* m8;
};

bool HUDQuickContainerDataModel_ShouldOpenQuickContainer(void*, void*);
void lambda_9da4e5f4_op_call(void*, void*);
Object2* BSTCachedCalculation_op_call(void*);

bool lambda_7c8da3a7_op_call(Object* apArg1)
{
    int tmp;
    int tmp2;
    if (BSTCachedCalculation_op_call(apArg1->m0)->m0 != 0)
    {
        Object3* value4 = apArg1->m8;
        if (value4->m1 == 0)
        {
            (&value4->m0)[0] = *(uint8_t*)((uint8_t*)value4->m8 + 0x118);
            value4->m1 = 1;
        }
        if (value4->m0 == 0)
        {
            Object5* value6 = apArg1->m18;
            if (value6->m4 == 0)
            {
                Object5* value5 = value6;
                lambda_9da4e5f4_op_call(value5->m8, &tmp);
                int result = (&tmp)[0];
                if (value5->m4 == 0)
                {
                    (&value5->m0)[0] = result;
                    value5->m4 = 1;
                    value6 = value5;
                }
                else
                {
                    (&value5->m0)[0] = result;
                }
            }
            tmp2 = value6->m0;
            if (HUDQuickContainerDataModel_ShouldOpenQuickContainer(apArg1->m10, &tmp2))
            {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140a93930

// @f4 0x140a939d0
// <lambda_af2669b5e089136cc35272d88343fea2>::operator()   hudquickcontainerdatamodel.cpp:478
namespace f4m_140a939e0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag byte at +0x100 kept under its spin lock at +0x108.
struct LockedFlagOwner_108_100 {
    char unk000[0x100];
    bool flag;  // 100
    char unk101[0x7];
    BSSpinLock lock;  // 108
};

// src: reasoned name. A functor holding the object.
struct LockedFlagReader_108_100 {
    LockedFlagOwner_108_100* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Reads the owner's flag under its lock.
bool lambda_af2669b5_op_call(LockedFlagReader_108_100* reader)
{
    LockedFlagOwner_108_100* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    return owner->flag;
}
}   // namespace f4m_140a939e0

// @f4 0x140a93a50
// <lambda_b5a70c2fe226e064e7bcbb89b13326fb>::operator()   hudquickcontainerdatamodel.cpp:479
namespace f4m_140a93a60 {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x48.
struct ValueSource {
    char unk00[0x48];
    char value[1];  // 48
};

void QuickContainerStateData_ctor(CopiedValue* out, const void* value);  // builds the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder {
    ValueSource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Builds out from the held source's value and returns it.
CopiedValue* lambda_b5a70c2f_op_call(const ValueSourceHolder* holder, CopiedValue* out)
{
    QuickContainerStateData_ctor(out, holder->source->value);
    return out;
}
}   // namespace f4m_140a93a60

// @f4 0x140a93a90
// <lambda_d5b6c110d88948892be712b2b4fa3a5c>::operator()   hudquickcontainerdatamodel.cpp:480
namespace f4m_140a93aa0 {
extern "C" void* BSTCachedCalculation_op_call_2(void* self);

struct Cls_140a93aa0 {
    void* unk00;
};

struct Out_140a93aa0 {
    uint32_t value;
};

extern "C" Out_140a93aa0* lambda_d5b6c110_op_call(Cls_140a93aa0* self, Out_140a93aa0* out)
{
    void* p = BSTCachedCalculation_op_call_2(self->unk00);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x88);
    out->value = v;
    return out;
}
}   // namespace f4m_140a93aa0

// @f4 0x140a93ae0
// <lambda_f37007fb35cded416410319f8be137b6>::operator()   hudquickcontainerdatamodel.cpp:481
namespace f4m_140a93af0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0;
    Object2* m8;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object4
{
    uint8_t pad0[0x88];
    int m88;
};

void lambda_9da4e5f4_op_call(void*, void*);
Object4* BSTCachedCalculation_op_call_2(void*);

bool lambda_f37007fb_op_call(Object* apArg1)
{
    int tmp;
    Object2* value3 = apArg1->m8;
    if (apArg1->m8->m4 == 0)
    {
        Object2* value = apArg1->m8;
        lambda_9da4e5f4_op_call(apArg1->m8->m8, &tmp);
        int result = *(int*)((uint8_t*)&tmp + 0);
        if (value->m4 == 0)
        {
            (&value->m0)[0] = result;
            value->m4 = 1;
        }
        else
        {
            (&value->m0)[0] = result;
        }
        value3 = value;
    }
    Object3* value7 = apArg1->m0;
    if (apArg1->m0->m4 == 0)
    {
        Object3* value4 = apArg1->m0;
        Object4* result2 = BSTCachedCalculation_op_call_2(apArg1->m0->m8);
        if (value4->m4 == 0)
        {
            (&value4->m0)[0] = result2->m88;
            value4->m4 = 1;
        }
        else
        {
            (&value4->m0)[0] = result2->m88;
        }
        value7 = value4;
    }
    return (value7->m0 != value3->m0);
}
}   // namespace f4m_140a93af0

// @f4 0x140a93b70
// <lambda_148fcaf6d99a4a7489e252c128890fbf>::operator()   hudquickcontainerdatamodel.cpp:482
namespace f4m_140a93b80 {
extern "C" void* BSTCachedCalculation_op_call_2(void* self);

struct Cls_140a93b80 {
    void* unk00;
};

struct Field_140a93b80 {
    uint8_t unk00[0x8c];
    uint32_t value;
};

extern "C" uint32_t* lambda_148fcaf6_op_call(Cls_140a93b80* self, uint32_t* out)
{
    Field_140a93b80* p = static_cast<Field_140a93b80*>(BSTCachedCalculation_op_call_2(self->unk00));
    std::atomic_signal_fence(std::memory_order_seq_cst);
    uint32_t v = p->value;
    *out = v;
    return out;
}
}   // namespace f4m_140a93b80

// @f4 0x140a93bc0
// <lambda_b0e581fc9530f97700f72782e96af40b>::operator()   hudquickcontainerdatamodel.cpp:483
namespace f4m_140a93bd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0;
    Object2* m8;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    uint8_t pad0[0x8c];
    int m8c;
};

struct Object4
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

void lambda_4b60d288_op_call(void*, void*);
Object3* BSTCachedCalculation_op_call_2(void*);

bool lambda_b0e581fc_op_call(Object* apArg1)
{
    int tmp;
    Object2* value4 = apArg1->m8;
    if (apArg1->m8->m4 == 0)
    {
        Object2* value = apArg1->m8;
        Object3* result = BSTCachedCalculation_op_call_2(apArg1->m8->m8);
        if (value->m4 == 0)
        {
            (&value->m0)[0] = result->m8c;
            value->m4 = 1;
        }
        else
        {
            (&value->m0)[0] = result->m8c;
        }
        value4 = value;
    }
    Object4* value7 = apArg1->m0;
    if (apArg1->m0->m4 == 0)
    {
        Object4* value5 = apArg1->m0;
        lambda_4b60d288_op_call(apArg1->m0->m8, &tmp);
        if (value5->m4 == 0)
        {
            (&value5->m0)[0] = tmp;
            value5->m4 = 1;
        }
        else
        {
            (&value5->m0)[0] = tmp;
        }
        value7 = value5;
    }
    return (value7->m0 != value4->m0);
}
}   // namespace f4m_140a93bd0

// @f4 0x140a93c50
// <lambda_0caff04b8a7025e2004a5e67a2f5e459>::operator()   hudquickcontainerdatamodel.cpp:484
namespace f4m_140a93c60 {
// The cached type descriptor of the lazily initialised value.  src: reasoned name
struct TypeDescriptor {
    uint8_t m_pad00[0x88];
    uint32_t m_field88;  // +0x88
};

// The source the descriptor is resolved from.  src: reasoned name
struct DescriptorSource {
    uint8_t m_pad00[0x08];
};

// The lazily initialised state.  src: reasoned name
struct CachedState {
    uint32_t m_value;            // +0x00
    uint8_t m_ready;             // +0x04
    uint8_t m_pad05[3];
    DescriptorSource* m_source;  // +0x08
};

// The wrapper holding the state pointer.  src: reasoned name
struct StateWrapper {
    CachedState* m_state;  // +0x00
};

// Resolves the source to its type descriptor.  src: traced callee
extern "C" TypeDescriptor* BSTCachedCalculation_op_call_2(DescriptorSource* source);
// Looks the value up for the state into the caller's slot.  src: traced callee
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_2(CachedState* state, void** out);

// Returns the cached value for the state, resolving its type on first use.
// src: reasoned name
void** GetCachedValue(StateWrapper* wrapper, void** out)
{
    CachedState* state = wrapper->m_state;

    if (state->m_ready == 0) {
        uint32_t& value = BSTCachedCalculation_op_call_2(state->m_source)->m_field88;
        state->m_value = value;
        if (state->m_ready == 0)
            state->m_ready = 1;
    }

    *out = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(state, out);

    return out;
}
}   // namespace f4m_140a93c60

// @f4 0x140a93cd0
// <lambda_0bc2ddeec78ea1263cd251be689ab170>::operator()   hudquickcontainerdatamodel.cpp:485
namespace f4m_140a93ce0 {
struct Object;
struct Type1_0;
struct Result1;

struct Object
{
	Type1_0* p0;
	unsigned __int64 u8;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Membera0_Result1
{
	char data[0x8];
};

struct Result1
{
	char pad00[0xa0];
	Membera0_Result1 ka0;
};

unsigned char lambda_af2669b5_op_call(void*);
Result1* BSTCachedCalculation_op_call_2(unsigned __int64);
unsigned int BSFixedStringCS_QLength(void*);

unsigned char lambda_0bc2ddee_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = lambda_af2669b5_op_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Result1* r1 = BSTCachedCalculation_op_call_2(apThis->u8);
	unsigned int r2 = BSFixedStringCS_QLength(&r1->ka0);
	if ((unsigned int)r2)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140a93ce0

// @f4 0x140a93d60
// <lambda_92bc267eed2a081dd4b2d8c902794701>::operator()   hudquickcontainerdatamodel.cpp:486
namespace f4m_140a93d70 {
extern "C" bool lambda_af2669b5_op_call(void* self);
extern "C" bool lambda_7c8da3a7_op_call(void* self);

struct Cls_140a93d70 {
    void* unk00;
    void* unk08;
};

struct Node_140a93d70 {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t unk02[6];
    uint8_t unk08[1];
};

extern "C" bool lambda_92bc267e_op_call(Cls_140a93d70* self)
{
    Node_140a93d70* a = static_cast<Node_140a93d70*>(self->unk00);
    if (a->flag1 == 0) {
        bool r = lambda_af2669b5_op_call(a->unk08);
        a->flag0 = r;
        if (a->flag1 == 0) {
            a->flag1 = 1;
        }
    }
    Node_140a93d70* b = static_cast<Node_140a93d70*>(self->unk08);
    if (b->flag1 == 0) {
        bool r = lambda_7c8da3a7_op_call(b->unk08);
        b->flag0 = r;
        if (b->flag1 == 0) {
            b->flag1 = 1;
        }
    }
    return a->flag0 != b->flag0;
}
}   // namespace f4m_140a93d70

// @f4 0x140a93df0
// <lambda_1f69866f2c95c14037fe5dfc0b22fd11>::operator()   hudquickcontainerdatamodel.cpp:491
namespace f4m_140a93e00 {
class GlobalCallTarget;
class GlobalCallValue;

extern GlobalCallTarget* DAT_1458d0898;  // the target of the call

GlobalCallValue* InterfaceStrings_QSitWaitMenu(void* first, void* second);   // makes the value from the arguments
void UI_GetMenuOpen(GlobalCallTarget* target, GlobalCallValue* value);  // the call

// src: reasoned name (one instance of a forwarding template). Makes the value from the arguments and passes it to
// 0x142042160 on the global target (read before the first call).
void lambda_1f69866f_op_call(void* first, void* second)
{
    GlobalCallTarget* target = DAT_1458d0898;
    UI_GetMenuOpen(target, InterfaceStrings_QSitWaitMenu(first, second));
}
}   // namespace f4m_140a93e00

// @f4 0x140a93e20
// <lambda_1f69866f2c95c14037fe5dfc0b22fd11>::<helper_func_cdecl>   hudquickcontainerdatamodel.cpp:491
namespace f4m_140a93e30 {
class GlobalCallTarget;
class GlobalCallValue;

extern GlobalCallTarget* DAT_1458d0898;  // the target of the call

GlobalCallValue* InterfaceStrings_QSitWaitMenu(void* first, void* second);   // makes the value from the arguments
void UI_GetMenuOpen(GlobalCallTarget* target, GlobalCallValue* value);  // the call

// src: reasoned name (one instance of a forwarding template). Makes the value from the arguments and passes it to
// 0x142042160 on the global target (read before the first call).
void lambda_1f69866f(void* first, void* second)
{
    GlobalCallTarget* target = DAT_1458d0898;
    UI_GetMenuOpen(target, InterfaceStrings_QSitWaitMenu(first, second));
}
}   // namespace f4m_140a93e30

// @f4 0x140a93e80
// <lambda_8bbd63e63c24e4b924879e798b326d42>::operator()   hudquickcontainerdatamodel.cpp:492
namespace f4m_140a93e90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x88];
    int m88; // +0x88
};

struct Object5
{
    unsigned char m0; // +0x0
};

unsigned char lambda_7c8da3a7_op_call(void*);
Object5* BSTCachedCalculation_op_call_3(void*, void*);

// src: PC_PDB_2019 names this a lambda's operator(), which has no name a source can spell, so the placeholder stays
bool lambda_8bbd63e6_op_call(Object* apArg1)
{
    Object2* value2 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        value->m0 = lambda_7c8da3a7_op_call(&apArg1->m0->m8);
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value2 = value;
    }
    if (value2->m0 != 0)
    {
        Object3* value6 = apArg1->m8;
        if (apArg1->m8->m4 == 0)
        {
            Object3* value3 = apArg1->m8;
            apArg1->m8->m0 = apArg1->m8->m8->m88;
            value3->m4 = 1;
            value6 = value3;
        }
        if (value6->m0 == 2 && (BSTCachedCalculation_op_call_3(apArg1->m10, value6))->m0 == 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140a93e90

// @f4 0x140a93f10
// <lambda_02b2de47ee87a9e4f40fbd9985f7b425>::operator()   hudquickcontainerdatamodel.cpp:493
namespace f4m_140a93f20 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Returns a copy of the info block (+0x20) of the first entry in the referenced small array (BSTSmallArray layout:
// top bit of the capacity word marks the inline buffer): its BSString text (set via BSStringT_Set, "" when empty),
// counted object, value and flag. Real names unknown.

extern const char DAT_142c4bb83[];   // ""

// src: modding community (BSStringT<char>)
struct BSString140abaed0
{
    BSString140abaed0(const BSString140abaed0& other) : data(0), length(0), capacity(0)
    {
        BSStringT_Set(other.data ? other.data : DAT_142c4bb83, 0);
    }
    void BSStringT_Set(const char* text, uint32_t length) throw();

    char* data;         // 00
    uint16_t length;    // 08
    uint16_t capacity;  // 0a
};

// src: Gamebryo (NiRefObject)
struct NiRefObject140abaed0
{
    void* vtable;                 // 00
    volatile long m_uiRefCount;   // 08
};

// src: Gamebryo (NiPointer<T> copy)
struct NiPointer140abaed0
{
    NiPointer140abaed0(const NiPointer140abaed0& other) : m_pObject(other.m_pObject)
    {
        if (other.m_pObject)
            _InterlockedIncrement(&other.m_pObject->m_uiRefCount);
    }

    NiRefObject140abaed0* m_pObject;
};

struct Info140abaed0
{
    BSString140abaed0 text;          // 00
    NiPointer140abaed0 object;       // 10
    uint32_t value;                  // 18
    bool flag;                       // 1c
};

struct Entry140abaed0
{
    char unk00[0x20];
    Info140abaed0 info;              // 20
};

struct EntrySmallArray140abaed0
{
    const Entry140abaed0& front() const
    {
        const Entry140abaed0* items = (capacity & 0x80000000) ? (const Entry140abaed0*)local : (const Entry140abaed0*)heap;
        return items[0];
    }

    uint32_t capacity;   // 00
    union
    {
        void* heap;      // 08
        char local[8];
    };
};

struct Owner140abaed0
{
    Info140abaed0 GetFirstInfo_140a93f20() const;

    EntrySmallArray140abaed0* entries;   // 00
};

Info140abaed0 Owner140abaed0::GetFirstInfo_140a93f20() const
{
    return entries->front().info;
}
}   // namespace f4m_140a93f20

// @f4 0x140a93fa0
// <lambda_b11b1b1d11b753ddabc9687a2ea81bb8>::operator()   hudquickcontainerdatamodel.cpp:494
namespace f4m_140a93fb0 {
class NameKeyFB0;
const char** BSTCachedCalculation_op_call_4(NameKeyFB0* key);  // the name slot for the key

extern const char DAT_142c4bb83[];  // the empty text

// src: reasoned name. Returns the held key's name, or the empty text.
const char* lambda_b11b1b1d_op_call(NameKeyFB0* const* holder)
{
    const char* name = *BSTCachedCalculation_op_call_4(*holder);
    const char* result = DAT_142c4bb83;
    if (name) {
        result = name;
    }
    return result;
}
}   // namespace f4m_140a93fb0

// @f4 0x140a93ff0
// <lambda_37a85bee5962714dc23fae5919702cfb>::operator()   hudquickcontainerdatamodel.cpp:495
namespace f4m_140a94000 {
struct FeatureControls;
struct PanelState;

extern FeatureControls* DAT_1458d0780;
bool BSInputEnableManager_UserEventEnabled(FeatureControls* controls, uint32_t featureMask);

struct PanelOptions
{
    const char* label;
    uint32_t labelCapacity;
    void* presentation;
    uint32_t flags;
    bool enabled;
};

const PanelOptions* BSTCachedCalculation_op_call_4(PanelState* state);

struct CachedAvailability
{
    bool available;
    bool initialized;

    void Set(bool value)
    {
        available = value;
        if (!initialized)
            initialized = true;
    }
};

struct PanelAvailability
{
    CachedAvailability* feature;
    PanelState* panel;
};

bool lambda_37a85bee_op_call(PanelAvailability* state)
{
    CachedAvailability* feature = state->feature;
    if (!feature->initialized)
        feature->Set(BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 0xc));

    if (feature->available && BSTCachedCalculation_op_call_4(state->panel)->enabled)
        return true;
    return false;
}
}   // namespace f4m_140a94000

// @f4 0x140a94090
// <lambda_c31f32b312da455b7b0ad503990115d0>::operator()   hudquickcontainerdatamodel.cpp:501
namespace f4m_140a940a0 {
struct FlagSlot {
    uint8_t value;
    uint8_t ready;
    uint8_t pad2[6];
    uint8_t payload;
};

unsigned char lambda_92bc267e_op_call(uint8_t* payload);
unsigned char lambda_af2669b5_op_call(uint8_t* payload);
unsigned char lambda_7c8da3a7_op_call(uint8_t* payload);
unsigned char lambda_f37007fb_op_call(uint8_t* payload);
unsigned char lambda_b0e581fc_op_call(uint8_t* payload);

// Evaluates five cached flags, computing each once. src: reasoned from the ready byte and the short-circuit.
class FlagSet {
public:
    FlagSlot* first;
    FlagSlot* second;
    FlagSlot* third;
    FlagSlot* fourth;
    FlagSlot* fifth;
    bool lambda_c31f32b3_op_call();
};

bool FlagSet::lambda_c31f32b3_op_call() {
    FlagSlot* slot = first;
    if (slot->ready == 0) {
        slot->value = lambda_92bc267e_op_call(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value != 0)
        goto found;

    slot = second;
    if (slot->ready == 0) {
        slot->value = lambda_af2669b5_op_call(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value == 0)
        goto missing;

    slot = third;
    if (slot->ready == 0) {
        slot->value = lambda_7c8da3a7_op_call(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value == 0)
        goto missing;

    slot = fourth;
    if (slot->ready == 0) {
        slot->value = lambda_f37007fb_op_call(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value != 0)
        goto found;

    slot = fifth;
    if (slot->ready == 0) {
        slot->value = lambda_b0e581fc_op_call(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value != 0)
        goto found;
missing:
    return false;
found:
    return true;
}
}   // namespace f4m_140a940a0

// @f4 0x140a941a0
// <lambda_ed4f5924dfd3ea63ec9e8a79992ab3f4>::operator()   hudquickcontainerdatamodel.cpp:522
namespace f4m_140a941b0 {
extern "C" bool lambda_0bc2ddee_op_call(void* self);
extern "C" bool lambda_8bbd63e6_op_call(void* self);

struct Cls_140a93d70 {
    void* unk00;
    void* unk08;
};

struct Node_140a93d70 {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t unk02[6];
    uint8_t unk08[1];
};

extern "C" bool lambda_ed4f5924_op_call(Cls_140a93d70* self)
{
    Node_140a93d70* a = static_cast<Node_140a93d70*>(self->unk00);
    if (a->flag1 == 0) {
        bool r = lambda_0bc2ddee_op_call(a->unk08);
        a->flag0 = r;
        if (a->flag1 == 0) {
            a->flag1 = 1;
        }
    }
    Node_140a93d70* b = static_cast<Node_140a93d70*>(self->unk08);
    if (b->flag1 == 0) {
        bool r = lambda_8bbd63e6_op_call(b->unk08);
        b->flag0 = r;
        if (b->flag1 == 0) {
            b->flag1 = 1;
        }
    }
    return a->flag0 != b->flag0;
}
}   // namespace f4m_140a941b0

// @f4 0x140a94230
// <lambda_85629900c8dbf7d3bc1050fc05b5437e>::operator()   hudquickcontainerdatamodel.cpp:523
namespace f4m_140a94240 {
extern "C" unsigned char lambda_c31f32b3_op_call(void*);
extern "C" unsigned char lambda_8bbd63e6_op_call(void*);
extern "C" unsigned char lambda_ed4f5924_op_call(void*);
unsigned char lambda_85629900_op_call(void* self) {

    unsigned char* node = (unsigned char*)*(void**)self;
    if (!node[1]) {
        node[0] = lambda_c31f32b3_op_call(node + 8);
        if (!node[1]) node[1] = 1;
    }
    unsigned char* target;
    if (node[0]) {
        target = (unsigned char*)*(void**)((char*)self + 8);
        if (!target[1]) target[0] = lambda_8bbd63e6_op_call(target + 8);
    } else {
        target = (unsigned char*)*(void**)((char*)self + 0x10);
        if (!target[1]) target[0] = lambda_ed4f5924_op_call(target + 8);
    }
    if (!target[1]) target[1] = 1;
    return target[0];
}
}   // namespace f4m_140a94240

// @f4 0x140a942d0
// <lambda_9dd40702ab64d94a2bf9bbe3db929d55>::operator()   hudquickcontainerdatamodel.cpp:536
namespace f4m_140a942e0 {
class LinkKey2E0;
class LinkValue2E0;

// src: reasoned name. A pair: the target and the key whose slot is looked up.
struct LinkPair2E0 {
    void* target;      // 00
    LinkKey2E0* key;   // 08
};

LinkValue2E0** BSTCachedCalculation_op_call(LinkKey2E0* key);  // the slot for the key
void HUDQuickContainerDataModel_CalculateMode(void* target, LinkValue2E0* value);  // the call

// src: reasoned name. Passes what the key's slot holds to 0x140a91cd0 with the target.
void lambda_9dd40702_op_call(LinkPair2E0* pair)
{
    HUDQuickContainerDataModel_CalculateMode(pair->target, *BSTCachedCalculation_op_call(pair->key));
}
}   // namespace f4m_140a942e0

// @f4 0x140a94310
// <lambda_db61711d54a53af7eec081e445ab3e79>::operator()   hudquickcontainerdatamodel.cpp:537
namespace f4m_140a94320 {
extern "C" void* BSTCachedCalculation_op_call(void* self);
extern "C" uint32_t HUDQuickContainerDataModel_CalculateMode(void* self, void* arg);
extern "C" void* GetAButtonText_f(uint32_t index);
extern "C" void BSFixedStringCS_ctor(void* self, void* arg);

struct Cls_140a94320 {
    uint32_t value;
    uint8_t initialized;
    uint8_t unk_field_1[3];
    void* unk08;
    void* unk10;
};

extern "C" void* lambda_db61711d_op_call(Cls_140a94320** self, void* arg)
{
    Cls_140a94320* obj = *self;
    if (obj->initialized == 0) {
        void* p = BSTCachedCalculation_op_call(obj->unk10);
        uint32_t v = HUDQuickContainerDataModel_CalculateMode(obj->unk08, *static_cast<void**>(p));
        obj->value = v;
        if (obj->initialized == 0) {
            obj->initialized = 1;
        }
    }
    void* r = GetAButtonText_f(obj->value);
    BSFixedStringCS_ctor(arg, r);
    return arg;
}
}   // namespace f4m_140a94320

// @f4 0x140a94380
// <lambda_1881dc9e45838e6bcd06ae74d60fd91b>::operator()   hudquickcontainerdatamodel.cpp:538
namespace f4m_140a94390 {
extern "C" void* BSTCachedCalculation_op_call(void* self);
extern "C" void* TESObjectREFR_GetExtraLock(void* self);
extern "C" void* TESObjectREFR_GetLock(void* self);

extern "C" bool lambda_1881dc9e_op_call(void* self)
{
    void* a = BSTCachedCalculation_op_call(*reinterpret_cast<void**>(self));
    void* b = *reinterpret_cast<void**>(a);
    void* r = TESObjectREFR_GetExtraLock(b);
    void* p;
    if (r != nullptr) {
        p = *reinterpret_cast<void**>(static_cast<uint8_t*>(TESObjectREFR_GetExtraLock(b)) + 0x18);
    } else {
        p = TESObjectREFR_GetLock(b);
    }
    if (p != nullptr && (*reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(p) + 0x10) & 1) != 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a94390

// @f4 0x140a943f0
// <lambda_9477ea5c4bdb0ad45982fa851c797f29>::operator()   hudquickcontainerdatamodel.cpp:539
namespace f4m_140a94400 {
class ChainKey;
class ChainLink;
class ChainTarget;

ChainLink* BSTCachedCalculation_op_call(ChainKey* key);    // finds the link for the key
void* TESObjectREFR_GetDisplayFullName(ChainTarget* target);  // works on the link's target

// src: reasoned name. Holds a chain key.
struct ChainHolder {
    ChainKey* key;  // 00
};

// src: reasoned name. A link whose first field is its target.
class ChainLink {
public:
    ChainTarget* target;  // 00
};

// src: reasoned name (one instance of a forwarding template). Looks up the held key's link and forwards its target.
void* lambda_9477ea5c_op_call(const ChainHolder* holder)
{
    return TESObjectREFR_GetDisplayFullName(BSTCachedCalculation_op_call(holder->key)->target);
}
}   // namespace f4m_140a94400

// @f4 0x140a94430
// <lambda_9be080464fa2a9dc6a7f0607edb97208>::operator()   hudquickcontainerdatamodel.cpp:540
namespace f4m_140a94440 {
// src: PC_PDB_2019 0x140a94440 (declaration types; members are read and written at byte offsets)

struct ExtraDataList_140a94440;

// reference whose extra data list holds the dropped items
struct Ref_140a94440
{
    uint8_t pad0[0x100];
    ExtraDataList_140a94440* extraList;  // 100
};

// lazily resolved reference handle; the getter returns itself
struct LazyRef_140a94440
{
    Ref_140a94440* ref;  // 00
};

struct Owner_140a94440
{
    void* vtbl;                  // 00
    uint64_t lazyRef;            // 08
};

// functor handed to the dropped-item walk: target reference and the "added anything" flag
struct DroppedItemFunctor_140a94440
{
    DroppedItemFunctor_140a94440(Ref_140a94440* a_ref, bool* a_added) : ref(a_ref), added(a_added) {}
    Ref_140a94440* ref;  // 00
    bool* added;         // 08
};

LazyRef_140a94440* BSTCachedCalculation_op_call(uint64_t);
void ExtraDataList_ForEachDroppedItem(ExtraDataList_140a94440*, const DroppedItemFunctor_140a94440&);

inline bool AddDroppedItems_140a94440(Ref_140a94440* a_ref)
{
    bool added = false;
    ExtraDataList_ForEachDroppedItem(a_ref->extraList, DroppedItemFunctor_140a94440(a_ref, &added));
    return added;
}

bool lambda_9be08046_op_call(Owner_140a94440* a0)
{
    return AddDroppedItems_140a94440(BSTCachedCalculation_op_call(a0->lazyRef)->ref);
}
}   // namespace f4m_140a94440

// @f4 0x140a94490
// <lambda_b56a7b69effa2d5a07db6a9841781796>::operator()   hudquickcontainerdatamodel.cpp:541
namespace f4m_140a944a0 {
class ByteLookupKey_140a944a0;

// src: reasoned name. The record the lookup returns; the test reads its byte at +0xb2.
struct ByteLookupRecord_140a944a0 {
    char unk00[0xb2];
    bool value;  // b2
};

ByteLookupRecord_140a944a0* BSTCachedCalculation_op_call_2(ByteLookupKey_140a944a0* key);  // finds the record for the key

// src: reasoned name (one instance of a getter template). Looks the held key up and returns the record's flag.
bool lambda_b56a7b69_op_call(ByteLookupKey_140a944a0** holder)
{
    return BSTCachedCalculation_op_call_2(*holder)->value;
}
}   // namespace f4m_140a944a0

// @f4 0x140a944d0
// <lambda_e659b7110c1769d5847a9e0dd511195a>::operator()   hudquickcontainerdatamodel.cpp:542
namespace f4m_140a944e0 {
// addr: 0x140a944e0
// src: reasoned, PC_PDB_2019 0x140a944e0
// <lambda_e659b7110c1769d5847a9e0dd511195a>::operator()
// HUDQuickContainerDataModel: combines four lazily evaluated, cached conditions.

struct CachedBool_140a944e0
{
    bool value;
    bool hasValue;

    void Assign(bool v) {
        if (hasValue) {
            value = v;
        } else {
            new (&value) bool(v);
            hasValue = true;
        }
    }
};

struct ItemList_140a944e0;

struct QuickContainerEntry_140a944e0
{
    uint8_t pad0[0x100];
    ItemList_140a944e0* list;
};

struct ItemCheck_140a944e0
{
    QuickContainerEntry_140a944e0* entry;
    bool* found;

    ItemCheck_140a944e0(QuickContainerEntry_140a944e0* e, bool* f) : entry(e), found(f) {}
};

struct ItemState_140a944e0
{
    uint8_t pad0[0xb2];
    bool enabled;
};

extern "C" bool lambda_c31f32b3_op_call(void*);
extern "C" bool lambda_af2669b5_op_call(void*);
extern "C" QuickContainerEntry_140a944e0** BSTCachedCalculation_op_call(void*);
extern "C" void ExtraDataList_ForEachDroppedItem(ItemList_140a944e0*, const ItemCheck_140a944e0&);
extern "C" ItemState_140a944e0* BSTCachedCalculation_op_call_2(void*);

struct CalcA_140a944e0
{
    CachedBool_140a944e0 cache;
    uint8_t pad2[0x6];
    uint8_t capture[1];

    bool& GetA() {
        if (!cache.hasValue)
            cache.Assign(lambda_c31f32b3_op_call(capture));
        return cache.value;
    }
    bool& GetC() {
        if (!cache.hasValue)
            cache.Assign(lambda_af2669b5_op_call(capture));
        return cache.value;
    }
};

inline bool HasQuickItems_140a944e0(QuickContainerEntry_140a944e0* entry)
{
    bool found = false;
    ExtraDataList_ForEachDroppedItem(entry->list, ItemCheck_140a944e0(entry, &found));
    return found;
}

struct CalcB_140a944e0
{
    CachedBool_140a944e0 cache;
    uint8_t pad2[0xe];
    void* source;
};

struct CalcD_140a944e0
{
    CachedBool_140a944e0 cache;
    uint8_t pad2[0x6];
    void* source;

    bool& Get() {
        if (!cache.hasValue)
            cache.Assign(BSTCachedCalculation_op_call_2(source)->enabled);
        return cache.value;
    }
};

struct QuickContainerLambda_140a944e0
{
    CalcA_140a944e0* a;
    CalcB_140a944e0* b;
    CalcA_140a944e0* c;
    CalcD_140a944e0* d;

    bool lambda_e659b711_op_call();
};

bool QuickContainerLambda_140a944e0::lambda_e659b711_op_call()
{
    bool result;
    if (a->GetA())
    {
        CalcB_140a944e0* second = b;
        if (!second->cache.hasValue)
        {
            second->cache.value = HasQuickItems_140a944e0(*BSTCachedCalculation_op_call(second->source));
            if (!second->cache.hasValue)
                second->cache.hasValue = true;
        }
        result = second->cache.value;
    }
    else
    {
        result = c->GetC() && d->Get();
    }
    return result;
}
}   // namespace f4m_140a944e0

// @f4 0x140a945e0
// <lambda_db78e9c787e785edc037b9ec235d4bb4>::operator()   hudquickcontainerdatamodel.cpp:545
namespace f4m_140a945f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void vf250();
    virtual void vf251();
    virtual void vf252();
    virtual void vf253();
    virtual unsigned char vf254();
};

struct Object3
{
    void* m0; // +0x0
};

extern Object2* pPlayer;
unsigned char TESFurniture_CanUseForCombat(void*);
unsigned char TESObjectREFR_IsFurniture(void*);
Object3* BSTCachedCalculation_op_call(void*);

// src: PC_PDB_2019 names this a lambda's operator(), which has no name a source can spell, so the placeholder stays
bool lambda_db78e9c7_op_call(Object* apArg1)
{
    void* value = apArg1->m0;
    if (((pPlayer->vf254() != 0 && BSTCachedCalculation_op_call(value)->m0 != 0) && TESObjectREFR_IsFurniture(BSTCachedCalculation_op_call(value)->m0) != 0) && TESFurniture_CanUseForCombat(BSTCachedCalculation_op_call(apArg1->m0)->m0) == 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_140a945f0

// @f4 0x140a94840
// <lambda_7fcb73db1a3b9651340cd23572e11868>::operator()   hudquickcontainerdatamodel.cpp:614
namespace f4m_140a94850 {
extern void* DAT_1458d0780;
int BSInputEnableManager_UserEventEnabled(void* source, int mode);

struct ThreadState_140a94850
{
    uint8_t unk00;
    uint8_t unk01;
};

struct Queue_140a94850
{
    uint8_t unk00[0x80];
    int enabled;
};

struct Owner_140a94850
{
    uint8_t unk00[0x10];
    int* counters;
};

struct Handle_140a94850
{
    Queue_140a94850* queue;
    ThreadState_140a94850* state;
};

int lambda_7fcb73db_op_call(Handle_140a94850* handle)
{
    Queue_140a94850* queue = handle->queue;
    if (queue->enabled != 0)
    {
        ThreadState_140a94850* state = handle->state;
        if (state->unk01 == 0)
        {
            uint8_t result = (uint8_t)BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 0xc);
            state->unk00 = result;
            if (state->unk01 == 0)
                state->unk01 = 1;
        }

        if (state->unk00 != 0)
        {
            int* counters = (int*)((Owner_140a94850*)handle)->counters;
            return counters[0x274 / 4] - counters[0x270 / 4];
        }
    }

    return -1;
}
}   // namespace f4m_140a94850

// @f4 0x140a948e0
// <lambda_8f1d8f8f3713bbf1734e788c9eb83bfb>::operator()   hudquickcontainerdatamodel.cpp:618
namespace f4m_140a948f0 {
// A lazily evaluated flag with its initialisation state.  src: reasoned name
struct LazyFlag {
    uint8_t value;    // +0x00
    uint8_t ready;    // +0x01
    char pad02[0x06];
    char payload;     // +0x08
};

// The state block cleared at the end.  src: reasoned name
struct RunState {
    char pad00[0x282];
    uint8_t pending;  // +0x282
};

// The object evaluated here.  src: reasoned name
struct RunInfo {
    char pad00[0xb7];
    uint8_t flag;     // +0xb7
};

// The owner of the lazily evaluated flags.  src: reasoned name
struct RunOwner {
    LazyFlag* first;    // +0x00
    LazyFlag* second;   // +0x08
    void* extra;        // +0x10
    RunState* state;    // +0x18
};

uint8_t lambda_c31f32b3_op_call(void* payload);
uint8_t lambda_af2669b5_op_call(void* payload);
RunInfo* BSTCachedCalculation_op_call_2(void* object);

// Evaluates one lazy flag, computing it on first use.  src: reasoned name
static inline uint8_t Evaluate(LazyFlag* flag, uint8_t (*compute)(void*))
{
    if (!flag->ready) {
        flag->value = compute(&flag->payload);
        if (!flag->ready)
            flag->ready = 1;
    }
    return flag->value;
}

// Tells whether the run should continue, clearing the pending bit.  src: reasoned name
bool lambda_8f1d8f8f_op_call(RunOwner* self)
{
    bool result;

    if (Evaluate(self->first, lambda_c31f32b3_op_call) != 0)
        goto fail;
    if (Evaluate(self->second, lambda_af2669b5_op_call) != 0 && BSTCachedCalculation_op_call_2(self->extra)->flag != 0)
        goto succeed;
    if (self->state->pending == 0)
        goto fail;

succeed:
    result = true;
    goto done;

fail:
    result = false;

done:
    self->state->pending = 0;
    return result;
}
}   // namespace f4m_140a948f0

// @f4 0x140a949c0
// <lambda_e3098e7f731784d3c4ccc30c70878a0d>::operator()   hudquickcontainerdatamodel.cpp:630
namespace f4m_140a949d0 {
// Item data with size at offset 0x80 // src: PDB 1.10.155
struct ItemData {
    char pad[0x80];
    unsigned int iSize;
};

// State object: result byte, ready byte, then a pointer at offset 8 // src: PDB 1.10.155
struct CachedState {
    char result;
    char ready;
    char pad2[6];
    void* pLock;
};

// Lambda capture for HUDQuickContainerDataModel // src: PDB 1.10.155
struct LambdaCapture {
    CachedState* pState;
    void* pLock;
    ItemData* pItem;
};

extern "C" bool __fastcall lambda_af2669b5_op_call(void*);
extern "C" ItemData* __fastcall BSTCachedCalculation_op_call_2(void*);

bool __fastcall lambda_e3098e7f_op_call(LambdaCapture* capture) {
    CachedState* state = capture->pState;
    if (!state->ready) {
        state->result = lambda_af2669b5_op_call(&state->pLock);
        if (!state->ready) {
            state->ready = 1;
        }
    }
    if (state->result) {
        ItemData* calcResult = BSTCachedCalculation_op_call_2(capture->pLock);
        if (calcResult->iSize < capture->pItem->iSize) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140a949d0

// @f4 0x140a94a50
// <lambda_547025661f76f7e43c054b6dfb7c0651>::operator()   hudquickcontainerdatamodel.cpp:631
namespace f4m_140a94a60 {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Type1_0
{
	char pad00[0x280];
	unsigned char u280;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

unsigned char lambda_e3098e7f_op_call(void*);

unsigned char lambda_54702566_op_call(Object* apThis)
{
	if (!apThis->p0->u280)
	{
	Type2_8* v0 = apThis->p8;
	if (!v0->u1)
	{
	unsigned char r0 = lambda_e3098e7f_op_call(&apThis->p8->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (!v0->u0)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_140a94a60

// @f4 0x140a94b10
// <lambda_2f38d4d2ff201d31d55862725bde4b6d>::operator()   hudquickcontainerdatamodel.cpp:547
namespace f4m_140a94b20 {
// src: reasoned name. Holds a pointer to the object tested.
struct TestedObjectSlot {
    void* object;  // 00
};

TestedObjectSlot* BSTCachedCalculation_op_call(void* source);  // the slot for the source
bool TESObjectREFR_IsFurniture(void* object);               // the test

// src: reasoned name. Holds the source.
struct TestedSourceHolder {
    void* source;  // 00
};

// src: reasoned name (one instance of a condition template). Whether the source has an object and it passes the
// test.
bool lambda_2f38d4d2_op_call(TestedSourceHolder* holder)
{
    return BSTCachedCalculation_op_call(holder->source)->object && TESObjectREFR_IsFurniture(BSTCachedCalculation_op_call(holder->source)->object);
}
}   // namespace f4m_140a94b20

// @f4 0x140a94b60
// <lambda_c8b619b893f782d645518415d4445507>::operator()   hudquickcontainerdatamodel.cpp:671
namespace f4m_140a94b70 {
class CheckedForm;

// src: reasoned name. What is checked: a form pointer first.
struct CheckedHolder {
    CheckedForm* form;  // 00
};

bool InventoryUserUIUtils_IsValidItem(CheckedHolder* holder, uint32_t kind);  // the first check
bool TESContainer_IsGold(CheckedForm* form);                      // the second check

// src: reasoned name (one instance of a template; the first parameter is unused). Whether either check passes.
bool lambda_c8b619b8_op_call(void* owner, CheckedHolder* holder, uint32_t kind)
{
    if (InventoryUserUIUtils_IsValidItem(holder, kind) || TESContainer_IsGold(holder->form)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a94b70

// @f4 0x140a94ba0
// <lambda_c8b619b893f782d645518415d4445507>::<helper_func_cdecl>   hudquickcontainerdatamodel.cpp:673
namespace f4m_140a94bb0 {
bool InventoryUserUIUtils_IsValidItem(void* object);  // the first test
bool TESContainer_IsGold(void* target);  // the second test

// src: reasoned name. True when the object passes 0x140aed530 or its target passes 0x14014f320.
bool lambda_c8b619b8(void** object)
{
    if (InventoryUserUIUtils_IsValidItem(object) || TESContainer_IsGold(*object)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a94bb0

// @f4 0x140a94c00
// <lambda_9bc426d7931c3496ef1fe326bbbbbdfe>::operator()   hudquickcontainerdatamodel.cpp:698
namespace f4m_140a94c10 {
// src: PC_PDB_2019 0x140a94c10 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c49db8[];
bool BGSInventoryInterface_IsValidHandle(uint8_t*);
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);

uint32_t lambda_9bc426d7_op_call(uint64_t a0, uint64_t a1)
{
    uint64_t l18[2];
    bool r0;
    uint64_t t1;
    uint32_t t2;
    uint32_t r3;
    r0 = BGSInventoryInterface_IsValidHandle((uint8_t*)a1);
    if (((uint8_t)r0 != (uint8_t)0x0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
        t2 = *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x10);
        *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c49db8;
        *(uint64_t*)((uint8_t*)l18 + 0x8) = t1;
        r3 = BSTArrayBase_AddUninitialized((uint8_t*)(t1 + (uint64_t)0x18), ((uint8_t*)l18), t2, 8);
        if (((*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x8) + ((uint64_t)r3 * (uint64_t)8)) != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x8) + ((uint64_t)r3 * (uint64_t)8))) = a1;
            return 1;
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_140a94c10

// @f4 0x140a94ca0
// <lambda_bba0e22ebf88619a891ea9a12638ea7e>::operator()   hudquickcontainerdatamodel.cpp:750
namespace f4m_140a94cb0 {
struct Arg1;
struct Localm18;
struct Object;
struct Type3_8;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	unsigned __int64 ue0;
	char pade8[0x18];
	unsigned __int64 u100;
};

struct Localm18
{
	char pad00[0x10];
};

struct Object
{
	unsigned __int64 u0;
	Type3_8* p8;
};

struct Type3_8
{
	unsigned char u0;
};

unsigned char ExtraDataList_GetIsPlayableDroppedWeapon(Arg1*);
void BGSInventoryItem_ctor(void*, unsigned __int64, unsigned __int64, unsigned int);
void TESObjectREFR_AddTemporaryInventoryItem(unsigned __int64, void*);
void BGSInventoryItem_dtor(void*);

unsigned int lambda_bba0e22e_op_call(Object* apThis, Arg1* apArg1)
{
	Localm18 kLocalm18;
	unsigned char r0 = ExtraDataList_GetIsPlayableDroppedWeapon(apArg1);
	if ((unsigned char)r0)
	{
	unsigned int v0 = apArg1->u10;
	if (!((unsigned char)(v0 >> 0xb) & 1))
	{
	if (!((unsigned char)(v0 >> 5) & 1))
	{
	BGSInventoryItem_ctor(&kLocalm18, apArg1->ue0, apArg1->u100, 1);
	TESObjectREFR_AddTemporaryInventoryItem(apThis->u0, &kLocalm18);
	apThis->p8->u0 = 1;
	BGSInventoryItem_dtor(&kLocalm18);
	}
	}
	}
	return 1;
}
}   // namespace f4m_140a94cb0

// @f4 0x140a94d40
// <lambda_511d3e0555175a4419828d3ba3d3cd03>::operator()   hudquickcontainerdatamodel.cpp:952
namespace f4m_140a94d50 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

void BSPointerHandleManagerInterface_GetSmartPointer_2(unsigned __int64);

Arg1* lambda_511d3e05_op_call(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u0;
	apArg1->u0 = 0;
	BSPointerHandleManagerInterface_GetSmartPointer_2(v0);
	return apArg1;
}
}   // namespace f4m_140a94d50

// @f4 0x140a94e00
// <lambda_5a817d1a51e58d98ce435a5a6af3486f>::operator()   hudquickcontainerdatamodel.cpp:960
namespace f4m_140a94e10 {
class LookupKey4E10;
void** BSTCachedCalculation_op_call_5(LookupKey4E10* key);  // the slot for the key
void* TESObjectREFR_HasContainer(void* object);  // what the object refers to

// src: reasoned name. Whether the object in the held key's slot refers to something.
bool lambda_5a817d1a_op_call(LookupKey4E10* const* holder)
{
    return TESObjectREFR_HasContainer(*BSTCachedCalculation_op_call_5(*holder)) != 0;
}
}   // namespace f4m_140a94e10

// @f4 0x140a94eb0
// <lambda_f3285d063ef72f40b3b2c7e40a4ff0a1>::operator()   hudquickcontainerdatamodel.cpp:966
namespace f4m_140a94ec0 {
struct Object;
struct Result1;

struct Object
{
	unsigned __int64 u0;
};

struct Result1
{
	unsigned __int64 u0;
};

extern unsigned __int64 pPlayer;
unsigned __int64 PlayerCharacter_GetActorDoingPlayerCommand(unsigned __int64);
Result1* BSTCachedCalculation_op_call_5(unsigned __int64);
unsigned char PlayerCharacter_CloseEnoughForPlayerToActivate(unsigned __int64, unsigned __int64);

unsigned char lambda_f3285d06_op_call(Object* apThis)
{
	unsigned __int64 r0 = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer);
	if (r0)
	{
	Result1* r1 = BSTCachedCalculation_op_call_5(apThis->u0);
	unsigned char r2 = PlayerCharacter_CloseEnoughForPlayerToActivate(pPlayer, r1->u0);
	unsigned __int64 v0 = r2;
	if (!(unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140a94ec0

// @f4 0x140a94f10
// <lambda_fe182d9de1d09ef0bc25aeb21a9db7b0>::operator()   hudquickcontainerdatamodel.cpp:969
namespace f4m_140a94f20 {
extern void* pPlayer;

extern "C" void* BSTCachedCalculation_op_call_5(void* value) throw();
extern "C" void* PowerArmor_GetFurnitureKeyword() throw();
extern "C" bool TESObjectREFR_HasUsersOtherThan(void* refr, void* actor, bool check) throw();

struct QuickContainerFilter
{
    uint8_t pad00[8];
    bool (*matches)(void* self, void* keyword, bool allow);
};

struct QuickContainerEntry
{
    void* object;
    uint8_t pad08[0x48];
    QuickContainerFilter* filter;
};

struct QuickContainerLambda
{
    void* source;
    bool operator()() const throw();
};

// src: PC_PDB_2019 0x140a94f20
bool QuickContainerLambda::operator()() const throw()
{
    QuickContainerEntry* entry = (QuickContainerEntry*)BSTCachedCalculation_op_call_5(source);
    QuickContainerEntry* object = (QuickContainerEntry*)entry->object;
    QuickContainerFilter* filter = object->filter;
    void* keyword = PowerArmor_GetFurnitureKeyword();
    if (filter->matches((uint8_t*)object + 0x50, keyword, false))
    {
        void* actor = pPlayer;
        void* refr = *(void**)BSTCachedCalculation_op_call_5(source);
        if (TESObjectREFR_HasUsersOtherThan(refr, actor, false))
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140a94f20

// @f4 0x140a94fe0
// <lambda_88e080b27a7537b119f8756d366d16eb>::operator()   hudquickcontainerdatamodel.cpp:977
namespace f4m_140a94ff0 {
class ChainKey;
class ChainLink;
class ChainTarget;

ChainLink* BSTCachedCalculation_op_call_5(ChainKey* key);    // finds the link for the key
void* TESObjectREFR_IsFurniture(ChainTarget* target);  // works on the link's target

// src: reasoned name. Holds a chain key.
struct ChainHolder {
    ChainKey* key;  // 00
};

// src: reasoned name. A link whose first field is its target.
class ChainLink {
public:
    ChainTarget* target;  // 00
};

// src: reasoned name (one instance of a forwarding template). Looks up the held key's link and forwards its target.
void* lambda_88e080b2_op_call(const ChainHolder* holder)
{
    return TESObjectREFR_IsFurniture(BSTCachedCalculation_op_call_5(holder->key)->target);
}
}   // namespace f4m_140a94ff0

// @f4 0x140a95010
// <lambda_ea1c383d366daef3c641ba416c26af41>::operator()   hudquickcontainerdatamodel.cpp:979
namespace f4m_140a95020 {
struct Object;
struct Result0;
struct Type2_0;
struct Type3_e0;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	Type2_0* p0;
};

struct Type2_0
{
	char pad00[0xe0];
	Type3_e0* pe0;
};

struct Type3_e0
{
	char pad00[0x178];
	unsigned char u178;
};

Result0* BSTCachedCalculation_op_call_5(unsigned __int64);
unsigned char TESFurniture_IsWorkbench(Type3_e0*, unsigned int);

unsigned char lambda_ea1c383d_op_call(Object* apThis)
{
	Result0* r0 = BSTCachedCalculation_op_call_5(apThis->u0);
	Type3_e0* v0 = r0->p0->pe0;
	unsigned char r1 = TESFurniture_IsWorkbench(v0, 0);
	unsigned __int64 v1 = r1;
	if ((unsigned char)v1)
	{
	if (v0->u178 == 8)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140a95020

// @f4 0x140a95080
// <lambda_d65899276d8088e205b86681a6baceb8>::operator()   hudquickcontainerdatamodel.cpp:983
namespace f4m_140a95090 {
uint64_t BSTCachedCalculation_op_call_5(uint64_t);
uint64_t TESObjectREFR_IsFurniture(uint64_t);
uint64_t TESFurniture_IsWorkbench(uint64_t, uint64_t);

uint8_t lambda_d6589927_op_call(uint64_t *argument1)

{
  char *destination1;
  int64_t value2;
  uint64_t *value3;
  int64_t *value4;
  char value5;
  
  destination1 = (char *)*argument1;
  if (destination1[1] == '\0') {
    value3 = (uint64_t *)BSTCachedCalculation_op_call_5((uint64_t)(*(uint64_t *)(destination1 + 8)));
    value5 = (char)(TESObjectREFR_IsFurniture((uint64_t)(*value3)));
    *destination1 = value5;
    if (destination1[1] == '\0') {
      destination1[1] = '\x01';
    }
  }
  if (*destination1 != '\0') {
    value4 = (int64_t *)BSTCachedCalculation_op_call_5((uint64_t)(*(uint64_t *)argument1[1]));
    value2 = *(int64_t *)(*value4 + 0xe0);
    value5 = (char)(TESFurniture_IsWorkbench((uint64_t)(value2),(uint64_t)(0)));
    if ((value5 != '\0') && (*(char *)(value2 + 0x178) == '\b')) {
      return 1;
    }
  }
  return 0;
}
}   // namespace f4m_140a95090

// @f4 0x140a95130
// <lambda_5a6b4f602613dffc714d091c0c2dc180>::operator()   hudquickcontainerdatamodel.cpp:985
namespace f4m_140a95140 {
struct Object;
struct Result0;
struct Type2_8;

struct Object
{
	unsigned __int64 u0;
	Type2_8* p8;
};

struct Result0
{
	unsigned __int64 u0;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

Result0* BSTCachedCalculation_op_call_5(unsigned __int64);
unsigned char TESObjectREFR_IsActivationBlocked(unsigned __int64);
unsigned char lambda_d6589927_op_call(void*);

unsigned char lambda_5a6b4f60_op_call(Object* apThis)
{
	Result0* r0 = BSTCachedCalculation_op_call_5(apThis->u0);
	unsigned char r1 = TESObjectREFR_IsActivationBlocked(r0->u0);
	if ((unsigned char)r1)
	{
	Type2_8* v0 = apThis->p8;
	if (!v0->u1)
	{
	unsigned char r2 = lambda_d6589927_op_call(&apThis->p8->k8);
	v0->u0 = (unsigned char)r2;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (!v0->u0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140a95140

// @f4 0x140a951a0
// <lambda_d010c3386b2efab8ac6e32fb56b41b26>::operator()   hudquickcontainerdatamodel.cpp:986
namespace f4m_140a951b0 {
// Block whose word at 0x10 carries the flag in bit 23.
struct FlagBlock
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t word;  // 0x10
};

FlagBlock** BSTCachedCalculation_op_call_5(void* object);

// Tells whether the flag of the state found through the object's key is set.
bool lambda_d010c338_op_call(void** object)
{
    FlagBlock* block = *BSTCachedCalculation_op_call_5(*object);
    if ((block->word >> 0x17) & 1)
        return true;
    return false;
}
}   // namespace f4m_140a951b0

// @f4 0x140a951e0
// <lambda_95a50307905c15a26f11d48ccdd95c66>::operator()   hudquickcontainerdatamodel.cpp:987
namespace f4m_140a951f0 {
class LookupKey;
class LinkedObject;

// src: reasoned name. A record that points at a linked object at +0x100.
struct LinkRecord {
    char unk000[0x100];
    LinkedObject* linked;  // 100
};

// src: reasoned name. What the lookup returns: a pointer to the record.
struct LinkRecordRef {
    LinkRecord* record;
};

LinkRecordRef* BSTCachedCalculation_op_call_5(LookupKey* key);  // finds the record for the key
void* ExtraDataList_IsActivateParentOnly(LinkedObject* object);     // works on the linked object

// src: reasoned name. Holds a lookup key.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a forwarding getter). Forwards the held key's linked object.
void* lambda_95a50307_op_call(const LookupHolder* holder)
{
    return ExtraDataList_IsActivateParentOnly(BSTCachedCalculation_op_call_5(holder->key)->record->linked);
}
}   // namespace f4m_140a951f0

// @f4 0x140a95370
// <lambda_5a79f59def4810b86e91026cf7975d2b>::operator()   hudquickcontainerdatamodel.cpp:1008
namespace f4m_140a95380 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct Object13;
struct Object14;
struct Object15;
struct Object16;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
    Object5* m10; // +0x10
    Object7* m18; // +0x18
    Object8* m20; // +0x20
    void* m28; // +0x28
    Object11* m30; // +0x30
    Object13* m38; // +0x38
    Object14* m40; // +0x40
    Object15* m48; // +0x48
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object3
{
    uint8_t pad0[0x134];
    int m134; // +0x134
    uint8_t pad138[0xbb0];
    int mce8; // +0xce8
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object5
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object6
{
    Object12* m0; // +0x0
};

struct Object7
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object8
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object9* m8; // +0x8
};

struct Object9
{
    uint8_t pad0[0x118];
    unsigned char m118; // +0x118
};

struct Object10
{
    unsigned char m0; // +0x0
};

struct Object11
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object12
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xec];
    void* m100; // +0x100
};

struct Object13
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object14
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object15
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object16* m8; // +0x8
};

struct Object16
{
    uint8_t pad0[0x250];
    unsigned char m250; // +0x250
};

extern Object3* pPlayer;
extern void* DAT_1458d0ac8;
unsigned char ExtraDataList_IsActivateParentOnly(void*);
unsigned char HUDQuickContainerDataModel_GetPipboyActive(void*);
unsigned char lambda_fe182d9d_op_call(void*);
Object6* BSTCachedCalculation_op_call_5(void*);
Object10* BSTCachedCalculation_op_call_6(void*, void*);
void* PlayerCharacter_GetActorDoingPlayerCommand(void*);
unsigned char PlayerCharacter_CloseEnoughForPlayerToActivate(void*, void*);
unsigned char UIMessageQueue_HasMessage(void*, void*, int);

bool lambda_5a79f59d_op_call(Object* apArg1)
{
    Object2* value4;
    Object2* value;
    unsigned int value2;
    bool value3;
    void* value51;
    Object4* value7;
    Object4* value5;
    bool value6;
    void* value50;
    Object5* value13;
    Object5* value8;
    void* result;
    Object6* result2;
    unsigned char result3;
    void* value48;
    void* value49;
    Object7* value16;
    Object7* value14;
    unsigned char result4;
    void* value46;
    void* value47;
    Object8* value20;
    Object8* value17;
    void* value18;
    int value19;
    void* value44;
    void* value45;
    Object10* result5;
    void* value42;
    void* value43;
    Object11* value26;
    Object11* value22;
    Object6* result6;
    void* value24;
    unsigned int value25;
    void* value40;
    void* value41;
    Object13* value30;
    Object13* value27;
    Object6* result7;
    unsigned char result8;
    void* value38;
    void* value39;
    Object14* value33;
    Object14* value31;
    unsigned char result9;
    void* value37;
    Object15* value36;
    Object15* value34;
    unsigned char result10;
    value4 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        value = apArg1->m0;
        value2 = (((unsigned int)pPlayer->m134 >> 0xe) & 0xf) - 6;
        apArg1->m0->m0 = ((((((unsigned int)pPlayer->m134 >> 0xe) & 0xf) - 6) & 0xfffffffd) == 0);
        value3 = ((((((unsigned int)pPlayer->m134 >> 0xe) & 0xf) - 6) & 0xfffffffd) == 0);
        value->m1 = 1;
        value4 = value;
    }
    value51 = apArg1;
    if (value4->m0 == 0)
    {
        value7 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            value5 = apArg1->m8;
            apArg1->m8->m0 = (pPlayer->mce8 == 1);
            value6 = (pPlayer->mce8 == 1);
            value5->m1 = 1;
            value7 = value5;
        }
        value50 = apArg1;
        if (value7->m0 == 0)
        {
            value13 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                value8 = apArg1->m10;
                result = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer);
                unsigned char value12;
                if (result != 0)
                {
                    result2 = (Object6*)BSTCachedCalculation_op_call_5(value8->m8);
                    result3 = PlayerCharacter_CloseEnoughForPlayerToActivate(pPlayer, result2->m0);
                    if (result3 != 0)
                    {
                        goto L_aa;
                    }
                    value12 = 1;
                }
                else
                {
                    L_aa: ;
                    value12 = 0;
                }
                value8->m0 = value12;
                if (value8->m1 == 0)
                {
                    value8->m1 = 1;
                }
                value13 = value8;
            }
            value48 = apArg1;
            value49 = value13;
            if (value13->m0 == 0)
            {
                value16 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    value14 = apArg1->m18;
                    result4 = lambda_fe182d9d_op_call(&apArg1->m18->m8);
                    value14->m0 = result4;
                    if (value14->m1 == 0)
                    {
                        value14->m1 = 1;
                    }
                    value16 = value14;
                }
                value46 = apArg1;
                value47 = value16;
                if (value16->m0 == 0)
                {
                    value20 = apArg1->m20;
                    if (apArg1->m20->m1 == 0)
                    {
                        value17 = apArg1->m20;
                        value18 = apArg1->m20->m8;
                        apArg1->m20->m0 = apArg1->m20->m8->m118;
                        value19 = apArg1->m20->m8->m118;
                        value17->m1 = 1;
                        value20 = value17;
                    }
                    value44 = apArg1;
                    value45 = value16;
                    if (value20->m0 == 0)
                    {
                        result5 = (Object10*)(BSTCachedCalculation_op_call_6(apArg1->m28, value20));
                        value42 = apArg1;
                        value43 = value16;
                        if (result5->m0 == 0)
                        {
                            value26 = apArg1->m30;
                            if (apArg1->m30->m1 == 0)
                            {
                                value22 = apArg1->m30;
                                result6 = (Object6*)BSTCachedCalculation_op_call_5(apArg1->m30->m8);
                                value24 = result6->m0;
                                value22->m0 = ((unsigned int)result6->m0->m10 >> 0x17) & 1;
                                if (value22->m1 == 0)
                                {
                                    value25 = ((unsigned int)result6->m0->m10 >> 0x17) & 1;
                                    value22->m1 = 1;
                                }
                                value26 = value22;
                            }
                            value40 = apArg1;
                            value41 = value26;
                            if (value26->m0 == 0)
                            {
                                value30 = apArg1->m38;
                                if (apArg1->m38->m1 == 0)
                                {
                                    value27 = apArg1->m38;
                                    result7 = (Object6*)BSTCachedCalculation_op_call_5(apArg1->m38->m8);
                                    result8 = ExtraDataList_IsActivateParentOnly(result7->m0->m100);
                                    value27->m0 = result8;
                                    if (value27->m1 == 0)
                                    {
                                        value27->m1 = 1;
                                    }
                                    value30 = value27;
                                }
                                value38 = apArg1;
                                value39 = value30;
                                if (value30->m0 == 0)
                                {
                                    value33 = apArg1->m40;
                                    if (apArg1->m40->m1 == 0)
                                    {
                                        value31 = apArg1->m40;
                                        result9 = HUDQuickContainerDataModel_GetPipboyActive(apArg1->m40->m8);
                                        value31->m0 = result9;
                                        if (value31->m1 == 0)
                                        {
                                            value31->m1 = 1;
                                        }
                                        value33 = value31;
                                    }
                                    value37 = apArg1;
                                    if (value33->m0 == 0)
                                    {
                                        value36 = apArg1->m48;
                                        if (apArg1->m48->m1 == 0)
                                        {
                                            value34 = apArg1->m48;
                                            result10 = UIMessageQueue_HasMessage(DAT_1458d0ac8, &apArg1->m48->m8->m250, 1);
                                            value34->m0 = result10;
                                            if (value34->m1 == 0)
                                            {
                                                value34->m1 = 1;
                                            }
                                            value36 = value34;
                                        }
                                        if (value36->m0 == 0)
                                        {
                                            return false;
                                        }
                                        value37 = value36;
                                    }
                                    value38 = value37;
                                    value39 = value33;
                                }
                                value40 = value38;
                                value41 = value39;
                            }
                            value42 = value40;
                            value43 = value41;
                        }
                        value44 = value42;
                        value45 = value43;
                    }
                    value46 = value44;
                    value47 = value45;
                }
                value48 = value46;
                value49 = value47;
            }
            value50 = value48;
        }
        value51 = value50;
    }
    return true;
}
}   // namespace f4m_140a95380

// @f4 0x140a95590
// <lambda_0aa34b3418d7cdfb257d3ca4345a91a5>::operator()   hudquickcontainerdatamodel.cpp:1010
namespace f4m_140a955a0 {
class FormKey;

// src: modding community (TESForm: form type byte at +0x1a)
struct TESForm {
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

// src: reasoned name. A record that points at its form at +0xe0.
struct FormRecord {
    char unk00[0xe0];
    TESForm* form;  // e0
};

// src: reasoned name. What the lookup returns: a pointer to the record.
struct FormRecordRef {
    FormRecord* record;
};

FormRecordRef* BSTCachedCalculation_op_call_5(FormKey* key);  // finds the record for the key

// src: reasoned name. Holds a key.
struct FormHolder {
    FormKey* key;  // 00
};

// src: reasoned name. Returns the form type of the held key's record's form.
uint8_t lambda_0aa34b34_op_call(const FormHolder* holder)
{
    return BSTCachedCalculation_op_call_5(holder->key)->record->form->formType;
}
}   // namespace f4m_140a955a0

// @f4 0x140a95790
// <lambda_1da150df81d4fdeeaf99c21bc593b428>::operator()   hudquickcontainerdatamodel.cpp:1052
namespace f4m_140a957a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Object
{
    void* m0;
    Object3* m8;
    Object5* m10;
    Object6* m18;
    Object7* m20;
    Object9* m28;
    Object10* m30;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x24c];
    unsigned char m24c;
};

struct Object5
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    void* m8;
};

struct Object6
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    unsigned char m8;
};

struct Object7
{
    unsigned char m0;
    unsigned char m1;
};

struct Object8
{
    uint8_t pad0[0xc0];
    int mc0;
    uint8_t padc4[0x1c];
    unsigned char me0;
};

struct Object9
{
    unsigned char m0;
    unsigned char m1;
};

struct Object10
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    void* m8;
};

extern Object8* DAT_145a65b00;
void* TESObjectREFR_HasContainer(void*);
unsigned char lambda_5a79f59d_op_call(void*);
unsigned char lambda_7523a3a4_op_call(void*, void*);
Object2* BSTCachedCalculation_op_call_5(void*);

bool lambda_1da150df_op_call(Object* apArg1)
{
    Object2* result = (Object2*)BSTCachedCalculation_op_call_5(apArg1->m0);
    if (result->m0 != 0)
    {
        Object3* value5 = apArg1->m8;
        if (value5->m1 == 0)
        {
            (&value5->m0)[0] = value5->m8->m24c;
            value5->m1 = 1;
        }
        if (value5->m0 != 0)
        {
            Object5* value9 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object5* value6 = apArg1->m10;
                Object2* result2 = (Object2*)BSTCachedCalculation_op_call_5(apArg1->m10->m8);
                void* result3 = TESObjectREFR_HasContainer(result2->m0);
                value6->m0 = (result3 != 0);
                if (value6->m1 == 0)
                {
                    value6->m1 = 1;
                }
                value9 = value6;
            }
            void* value23 = value9;
            if (value9->m0 != 0)
            {
                Object6* value12 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object6* value10 = apArg1->m18;
                    unsigned char result4 = lambda_5a79f59d_op_call(&apArg1->m18->m8);
                    value10->m0 = result4;
                    if (value10->m1 == 0)
                    {
                        value10->m1 = 1;
                    }
                    value12 = value10;
                }
                void* value22 = value12;
                if (value12->m0 == 0)
                {
                    Object7* value15 = apArg1->m20;
                    if (apArg1->m20->m1 == 0)
                    {
                        Object7* value13 = apArg1->m20;
                        apArg1->m20->m0 = DAT_145a65b00->me0;
                        value13->m1 = 1;
                        value15 = value13;
                    }
                    if (value15->m0 != 0)
                    {
                        Object9* value18 = apArg1->m28;
                        if (apArg1->m28->m1 == 0)
                        {
                            Object9* value16 = apArg1->m28;
                            apArg1->m28->m0 = (DAT_145a65b00->mc0 == 2);
                            value16->m1 = 1;
                            value18 = value16;
                        }
                        if (value18->m0 == 0)
                        {
                            return false;
                        }
                    }
                    Object10* value21 = apArg1->m30;
                    if (apArg1->m30->m1 == 0)
                    {
                        Object10* value19 = apArg1->m30;
                        unsigned char result5 = lambda_7523a3a4_op_call(apArg1->m30->m8, value15);
                        value19->m0 = result5;
                        if (value19->m1 == 0)
                        {
                            value19->m1 = 1;
                        }
                        value21 = value19;
                    }
                    if (value21->m0 != 0)
                    {
                        return true;
                    }
                    value22 = value21;
                }
                value23 = value22;
            }
        }
    }
    return false;
}
}   // namespace f4m_140a957a0

// @f4 0x140a95910
// <lambda_edeabe2bff99d74d7eca467979348bd3>::operator()   hudquickcontainerdatamodel.cpp:1030
namespace f4m_140a95920 {
// The accepting filter at +0x50 and the value at +0x100.  src: reasoned name
struct Target
{
    uint8_t pad000[0x50];
    struct
    {
        virtual void slot0();
        virtual bool slot1(void* argument, void* value);
    } filter;   // +0x50
    uint8_t pad058[0xa8];
    void*   field100;   // +0x100
};

// The holder whose pointers are dereferenced.  src: reasoned name
struct Holder
{
    Target** field0;   // +0x00
    void**   field8;   // +0x08
};

extern "C" void* ExtraDataList_GetInstanceData(void* value);

// Reports whether the target's filter accepts the holder's argument.  src: reasoned name
bool lambda_edeabe2b_op_call(Holder* self)
{
    if (*self->field0 != NULL && *self->field8 != NULL)
    {
        void* value = ExtraDataList_GetInstanceData((*self->field0)->field100);
        if ((*self->field0)->filter.slot1(*self->field8, value))
            return true;
    }
    return false;
}
}   // namespace f4m_140a95920

// @f4 0x140a95990
// <lambda_c4ac2de4f7b30c1b0afc96df90aed784>::operator()   hudquickcontainerdatamodel.cpp:1101
namespace f4m_140a959a0 {
// Collector callback: adds the reported item's amount (+0x20) to the captured total and appends the reported
// 32-bit value to the captured BSTSmallArray (16 bytes inline); keeps going (returns 1). Real names unknown.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

class ValueSmallArray140a959a0 : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
public:
    void push_back(uint32_t value)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(this);
        uint32_t index = AddUninitialized(functor, capacity & 0x7FFFFFFF, sizeof(uint32_t));
        if (index != 0xFFFFFFFF) {
            uint32_t* items = (capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap;
            new (&items[index]) uint32_t(value);
        }
    }
};

struct Item140a959a0
{
    char unk00[0x20];
    int32_t amount;   // 20
};

struct Collector140a959a0
{
    int operator()(const Item140a959a0& item, uint32_t value) const;

    int32_t* total;                       // 00
    ValueSmallArray140a959a0* values;     // 08
};

int Collector140a959a0::operator()(const Item140a959a0& item, uint32_t value) const
{
    *total += item.amount;
    values->push_back(value);
    return 1;
}
}   // namespace f4m_140a959a0

// @f4 0x140a95a40
// <lambda_b0f377e19c8651595a730af915aa861f>::operator()   hudquickcontainerdatamodel.cpp:1133
namespace f4m_140a95a50 {
// Collector callback: appends each reported 32-bit value to the captured BSTSmallArray (16 bytes inline) and
// keeps going (returns 1). Real names unknown.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

class ValueSmallArray140a95a50 : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
public:
    void push_back(uint32_t value)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(this);
        uint32_t index = AddUninitialized(functor, capacity & 0x7FFFFFFF, sizeof(uint32_t));
        if (index != 0xFFFFFFFF) {
            uint32_t* items = (capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap;
            new (&items[index]) uint32_t(value);
        }
    }
};

struct Collector140a95a50
{
    int operator()(void* source, uint32_t value) const;

    ValueSmallArray140a95a50* values;
};

int Collector140a95a50::operator()(void* source, uint32_t value) const
{
    values->push_back(value);
    return 1;
}
}   // namespace f4m_140a95a50

// @f4 0x140a95b80
// <lambda_aa23153962d2a728f1f11bbe47e48116>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a95b90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_aa231539_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a95b90

// @f4 0x140a95e60
// <lambda_4cbd9047a35b62bc549d0c02d3108da2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a95e70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4cbd9047_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a95e70

// @f4 0x140a95e80
// <lambda_4cbd9047a35b62bc549d0c02d3108da2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a95e90 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_4cbd9047(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a95e90

// @f4 0x140a95f60
// <lambda_127c4e59d8646b47e4800b38fc61d614>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a95f70 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_127c4e59_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140a95f70

// @f4 0x140a95f80
// <lambda_127c4e59d8646b47e4800b38fc61d614>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a95f90 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_127c4e59(void* object) {
    BSResource_EntryDB_Force_2(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_140a95f90

// @f4 0x140a96040
// <lambda_9e6bff8b1a74fabc665ec2088b6c2eac>::operator()   inventoryuseruiinterface.h:105
namespace f4m_140a96050 {
// A small array of 16-bit indices that keeps up to four of them inline.  src: reasoned name
struct SmallIndexArray {
    const uint16_t* Data() const {
        return (capacity & 0x80000000) ? inlineData : heapData;
    }

    uint32_t capacity;
    union {
        uint16_t* heapData;
        uint16_t inlineData[4];
    };
    uint32_t size;
};

// The owner of the index list.  src: reasoned name
struct IndexListOwner {
    void* vtable;
    SmallIndexArray indices;
};

int lambda_c4ac2de4_op_call(void* context, void* item, uint32_t position);

// Visits every item, forwarding only those whose position is in the owner's index list.  src: reasoned name
struct IndexedItemVisitor {
    int operator()(void* item);

    IndexListOwner* owner;
    uint32_t* nextIndex;
    uint32_t* position;
    void* context;
};

int IndexedItemVisitor::operator()(void* item)
{
    int result = 1;
    if (owner->indices.Data()[*nextIndex] == *position) {
        result = lambda_c4ac2de4_op_call(context, item, *position);
        ++*nextIndex;
        if (result == 1 && *nextIndex == owner->indices.size) {
            result = 0;
        }
    }
    ++*position;
    return result;
}
}   // namespace f4m_140a96050

// @f4 0x140a960e0
// <lambda_49a499eaaacc6a9ffc017933e91c6e65>::operator()   inventoryuseruiinterface.h:105
namespace f4m_140a960f0 {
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

uint32_t lambda_b0f377e1_op_call(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t lambda_49a499ea_op_call(IndexListVisitor* visitor, void* item)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = lambda_b0f377e1_op_call(visitor->context, item, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace f4m_140a960f0

// @f4 0x140a96180
// <lambda_c6d5208141a8f8e131c7d218662d2f99>::operator()   tesobjectrefr.h:1015
namespace f4m_140a96190 {
// Per-item callback: 1 for no item. Otherwise points the first captured object at the item's data (and gives its
// child the item's count, at least 1), hands it to the second captured object (+0x10, with its +0x1c reset) for
// BGSInventoryItem_ForEachStack, and returns whether the threshold DAT_14372a848 is above the result (+0x18). Real names unknown.

extern const float DAT_14372a848;

struct Item140a96190
{
    uint32_t count;   // 00
    void* data;       // 08
};

struct Child140a96190
{
    char unk00[0x20];
    uint32_t count;   // 20
};

struct First140a96190
{
    void Set(void* newData, uint32_t count)
    {
        data = newData;
        if (child)
            child->count = count < 1 ? 1 : count;
    }

    void* data;              // 00
    Child140a96190* child;   // 08
};

struct Second140a96190;
void BGSInventoryItem_ForEachStack(First140a96190* first, Second140a96190* second);

struct Second140a96190
{
    bool Evaluate(First140a96190* newFirst)
    {
        first = newFirst;
        unk1c = 0;
        BGSInventoryItem_ForEachStack(newFirst, this);
        return DAT_14372a848 > result;
    }

    char unk00[0x10];
    First140a96190* first;   // 10
    float result;            // 18
    uint32_t unk1c;          // 1c
};


struct Callback140a96190
{
    uint32_t operator()(const Item140a96190* item) const;

    First140a96190* first;     // 00
    Second140a96190* second;   // 08
};

uint32_t Callback140a96190::operator()(const Item140a96190* item) const
{
    uint32_t result = 1;
    if (item) {
        first->Set(item->data, item->count);
        result = second->Evaluate(first);
    }
    return result;
}
}   // namespace f4m_140a96190

// @f4 0x140a96a60
// UIUtils::ArraysEqual<BSTSmallArray<InventoryItemDisplayData,5>,BSTSmallArray<InventoryItemDisplayData,5> >   uiutils.h:86
namespace f4m_140a96a70 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// src: reasoned name. One 0x18-byte element of the compared arrays.
struct CompareElement18 {
    char bytes[0x18];
};

bool InventoryItemDisplayData_op_equals(const CompareElement18* left, const CompareElement18* right);  // whether two elements are equal

// A small array of 0x18-byte elements keeping up to 0x78 bytes inline (count at +0x80).
struct SmallElementArray78 : public BSTSmallArrayHeapAllocator<0x78>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::operator==, one instance of the template). Whether both arrays have the
// same count and equal elements in order.
bool UIUtils_ArraysEqual(const SmallElementArray78* array, const SmallElementArray78* other)
{
    bool equal = array->size == other->size;
    for (uint32_t i = 0; equal && i < array->size; ++i) {
        const CompareElement18* theirs = (other->capacityAndFlag & 0x80000000)
                                             ? reinterpret_cast<const CompareElement18*>(other->inlineData)
                                             : static_cast<const CompareElement18*>(other->heapData);
        const CompareElement18* ours = (array->capacityAndFlag & 0x80000000)
                                           ? reinterpret_cast<const CompareElement18*>(array->inlineData)
                                           : static_cast<const CompareElement18*>(array->heapData);
        equal = InventoryItemDisplayData_op_equals(&ours[i], &theirs[i]);
    }
    return equal;
}
}   // namespace f4m_140a96a70

// @f4 0x140a96ae0
// ConditionalClearValue<BSTValueEventSource<QuickContainerStateEvent> >   bstoptional.h:106
namespace f4m_140a96af0 {
// The object whose state is refreshed; its type is not in the shared headers.
struct TrackedObject;

void BSTValueEventSource_ClearValue(TrackedObject* object);
bool BSTValueEventSource_QHasValue(TrackedObject* object);

bool ConditionalClearValue_f(TrackedObject* object, int force) {
    if (force && !BSTValueEventSource_QHasValue(object))
        return false;
    BSTValueEventSource_ClearValue(object);
    return true;
}
}   // namespace f4m_140a96af0

// @f4 0x140a97470
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::CopyTo<unsigned short,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:166
namespace f4m_140a97480 {
template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> > : public BSTSmallArrayHeapAllocator<8>, public BSTArrayBase
{
    typedef uint16_t T;

public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(ExtendedBuffer + 8) : *reinterpret_cast<T**>(ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140a97480
template <>
bool BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> >::CopyTo<uint16_t, BSTSmallArrayHeapAllocator<8> >(BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >(&arDestArray), uiCapacity, size, sizeof(T)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140a97480

// @f4 0x140a975f0
// BSTArray<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >::CopyTo<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >   bstarray.inl:166
namespace f4m_140a97600 {
class BSFixedStringCS
{
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);

private:
    const char* pData;
};

class InventoryItemDisplayData
{
public:
    BSFixedStringCS itemName;  // 0x00
    uint32_t uiItemCount;      // 0x08
    uint32_t uiEquipState;     // 0x0C
    uint32_t uiFilterFlag;     // 0x10
    bool bLegendary;           // 0x14
    bool bFavorite;            // 0x15
    bool bTaggedForSearch;     // 0x16
    bool bBetterThanEquipped;  // 0x17
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t QCapacity() const { return uiCapacity; }

    const void* QBuffer() const
    {
        return bLocal ? static_cast<const void*>(localBuffer) : pHeapBuffer;
    }

    void* QBuffer()
    {
        return bLocal ? static_cast<void*>(localBuffer) : pHeapBuffer;
    }

private:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union
    {
        void* pHeapBuffer;
        char localBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}

        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        const T* pCurrent;
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::QBuffer()));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::QBuffer()) + size);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140a97600
template <>
template <>
bool BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >::CopyTo<
    InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >(
        BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >(&arDestArray),
                                      uiCapacity, size, sizeof(InventoryItemDisplayData))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140a97600

// @f4 0x140a98180
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_6e1e06659427c058fd2796349d0fbc26> >   bstarray.h:712
namespace f4m_140a98190 {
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

uint32_t lambda_6e1e0665_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_6e1e0665_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140a98190

// @f4 0x140a981f0
// BGSInventoryList::ForEach<<lambda_6e1e06659427c058fd2796349d0fbc26> >   bgsinventorylist.h:151
namespace f4m_140a98200 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_ForEach(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140a98200

// @f4 0x140a98240
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::HealthiestBatteryCollector>   bstarray.h:688
namespace f4m_140a98250 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    TESBoundObject* pObject;
    void* pStackData;
};

namespace
{
    // Finds the power armor battery stack with the most charge.  src: PC_PDB_2019 (HealthiestBatteryCollector; layout
    // from its use: the current item at 0x10, the best charge at 0x18, the stack index at 0x1c)
    class HealthiestBatteryCollector
    {
    public:
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        const BGSInventoryItem* pBestItem;
        unsigned int uiBestStackID;
        unsigned int uiPad0C;
        const BGSInventoryItem* pCurrItem;
        float fBestHealth;
        unsigned int uiStackID;
    };
}

extern const float DAT_14372a848;   // the full battery charge (100)

BSContainer::ForEachResult BGSInventoryItem_ForEachStack(const BGSInventoryItem& arItem, HealthiestBatteryCollector& arFunctor);   // BGSInventoryItem::ForEachStack<HealthiestBatteryCollector>

// Visits the item's stacks; stops once a full battery was found.
inline BSContainer::ForEachResult HealthiestBatteryCollector::operator()(const BGSInventoryItem& arItem)
{
    pCurrItem = &arItem;
    uiStackID = 0;
    BGSInventoryItem_ForEachStack(arItem, *this);
    if (fBestHealth < DAT_14372a848)
        return BSContainer::Continue;
    return BSContainer::Stop;
}

// BSTArray<BGSInventoryItem>::ForEach<HealthiestBatteryCollector>: visits the items until the functor stops.
// src: PC_PDB_2019 0x140a98250
BSContainer::ForEachResult BSTArray_ForEach_2(const BSTArray<BGSInventoryItem>& arItems, HealthiestBatteryCollector& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArray<BGSInventoryItem>::const_iterator it = arItems.begin(), itEnd = arItems.end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140a98250

// @f4 0x140a982c0
// BGSInventoryList::ForEach<`anonymous namespace'::HealthiestBatteryCollector>   bgsinventorylist.h:147
namespace f4m_140a982d0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach_2(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_2(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_ForEach_2(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_140a982d0

// @f4 0x140a98310
// TESContainer::ForEachContainerObject<<lambda_8fb24c643efb6ef93430a5855b653bf9> >   tescontainer.h:183
namespace f4m_140a98320 {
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

uint32_t lambda_6e1e0665_op_call(void* owner, Target* target);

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
        result = lambda_6e1e0665_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140a98320

// @f4 0x140a983a0
// TESContainer::ForEachContainerObject<<lambda_c6d5208141a8f8e131c7d218662d2f99> >   tescontainer.h:183
namespace f4m_140a983b0 {
namespace BSContainer {enum ForEachResult{kStop,kContinue};}
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;};
class TESBoundObject;
class ExtraDataList;
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;};
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
namespace {
class HealthiestBatteryCollector {
public:TESBoundObject* pBestObj;unsigned int uiBestStackID;const BGSInventoryItem* pCurrItem;float fBestHealth;unsigned int uiStackID;
};
}
// BGSInventoryItem::ForEachStack<HealthiestBatteryCollector>, whose name is not yet bound.
BSContainer::ForEachResult BGSInventoryItem_ForEachStack(const BGSInventoryItem*,HealthiestBatteryCollector&);
extern float DAT_14372a848;
struct ItemBatteryVisitor {
 mutable HealthiestBatteryCollector collector;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  collector.pCurrItem=&item;collector.uiStackID=0;
  BGSInventoryItem_ForEachStack(&item,collector);
  return static_cast<BSContainer::ForEachResult>(DAT_14372a848>collector.fBestHealth);
 }
};
struct ContainerBatteryVisitor {
 BGSInventoryItem& item;ItemBatteryVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140a983b0
// src: reasoned name for the container battery visitor and captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerBatteryVisitor>(const ContainerBatteryVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_140a983b0

// @f4 0x140a98460
// ExtraDataList::ForEachDroppedItem<<lambda_bba0e22ebf88619a891ea9a12638ea7e> >   extradatalist.h:1110
namespace f4m_140a98470 {
// ExtraDataList_ForEachDroppedItem: ExtraDataList::ForEachDroppedItem<lambda>  // src: PC_PDB_2019 0x140a98470

struct TESObjectREFR;

struct DropItemHandle
{
    unsigned int iBits;
};

typedef BSSimpleList<DropItemHandle> DroppedItemList;

struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;
};

struct DropItemFunc
{
    void* arContainer;
    bool* addedTempItem;
};

// BSHandleRefObject subobject of TESObjectREFR. // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // +8
};

// Layout of TESObjectREFR for the fields this walk touches. // src: PDB 1.10.155
struct TESObjectREFR
{
    char pad0[0x10];
    unsigned int iFormFlags; // +0x10
    char pad1[0x0c];
    BSHandleRefObject handleRefObject; // +0x20
    char pad2[0xb0];
    void* dataObjectReference; // +0xe0
    char pad3[0x18];
    void* extraListPtr; // +0x100
};

struct BGSInventoryItem
{
    char itemData[0x10];
};

extern "C" {
DroppedItemList* ExtraDataList_GetDroppedItemList(void* extraDataList);
__declspec(noalias) void BSPointerHandleManagerInterface_GetSmartPointer_2(unsigned int* handle, BSPointerHandleSmartPointer* out);
bool ExtraDataList_GetIsPlayableDroppedWeapon(TESObjectREFR* object);
void BGSInventoryItem_ctor(void* item, void* form, void* extraList, unsigned int count);
void TESObjectREFR_AddTemporaryInventoryItem(void* container, void* item);
void BGSInventoryItem_dtor(void* item);
void BSSimpleList_RemoveAll(void* list, void* unused1, void* unused2);
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool useTempAllocator);
}

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void ExtraDataList_ForEachDroppedItem(void* thisPtr, const DropItemFunc* arFunc)
{
    DroppedItemList* dropped = ExtraDataList_GetDroppedItemList(thisPtr);
    if (dropped != nullptr)
    {
        DropItemHandle href;
        BSPointerHandleSmartPointer spref;
        while (dropped != nullptr)
        {
            if (dropped->m_item.iBits == 0)
                break;

            href.iBits = dropped->m_item.iBits;
            spref.m_pObject = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_2(&href.iBits, &spref);
            TESObjectREFR* object = spref.m_pObject;
            if (object != nullptr)
            {
                if (ExtraDataList_GetIsPlayableDroppedWeapon(object))
                {
                    unsigned int formFlags = object->iFormFlags;
                    unsigned char batteryFlag = (unsigned char)((formFlags >> 11) & 1);
                    unsigned char questFlag = (unsigned char)((formFlags >> 5) & 1);
                    if (batteryFlag == 0 && questFlag == 0)
                    {
                        BGSInventoryItem item;
                        BGSInventoryItem_ctor(&item, object->dataObjectReference, object->extraListPtr, 1);
                        TESObjectREFR_AddTemporaryInventoryItem(arFunc->arContainer, &item);
                        *arFunc->addedTempItem = true;
                        BGSInventoryItem_dtor(&item);
                    }
                }

                dropped = dropped->m_pkNext;
                BSHandleRefObject* refObject = &object->handleRefObject;
                if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3ff) == 0)
                    refObject->DeleteThis();
            }
            else
            {
                DroppedItemList* next = dropped->m_pkNext;
                if (next != nullptr)
                {
                    dropped->m_pkNext = next->m_pkNext;
                    dropped->m_item.iBits = next->m_item.iBits;
                    next->m_pkNext = nullptr;
                    BSSimpleList_RemoveAll(next, nullptr, nullptr);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(DAT_1438cc980, next, false);
                }
                else
                {
                    dropped->m_item.iBits = 0;
                }
            }
        }
    }
}
}   // namespace f4m_140a98470

// @f4 0x140a985b0
// InventoryUserUIInterface::ForEachEntry<<lambda_9bc426d7931c3496ef1fe326bbbbbdfe> >   inventoryuseruiinterface.h:188
namespace f4m_140a985c0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140a985c0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BGSInventoryInterface.  src: f4decomp_symbols.json (BGSInventoryInterface::IsValidHandle)
class BGSInventoryInterface {
public:
    static bool IsValidHandle(const uint32_t& handle);
};

// A BSTSmallArray<unsigned short, 4>: the capacity with a "local storage" flag in the top bit, then the items.
struct Unknown140a985c0StackIndexArray {
    uint32_t capacityAndFlag;
    union {
        uint16_t* heap;
        uint16_t local[4];
    };
    BSTArrayBase base;
};

// InventoryUserUIInterfaceEntry: an inventory handle and the indices of its stacks.
// src: PC_PDB_2019 InventoryUserUIInterfaceEntry (layout)
struct Unknown140a985c0Entry {
    uint32_t hInvHandle;
    Unknown140a985c0StackIndexArray usStackIndexA;
};

// A BSScrapArray<const InventoryUserUIInterfaceEntry*>.
class Unknown140a985c0EntryList : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const Unknown140a985c0Entry* const& item)
    {
        Unknown140a985c0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(const Unknown140a985c0Entry*));
        functor.vtable = DAT_142c496c8;
        new (static_cast<const Unknown140a985c0Entry**>(pBuffer) + index) const Unknown140a985c0Entry*(item);
    }
};

// The lambda's capture: the list, by reference.
struct Unknown140a985c0Lambda {
    Unknown140a985c0EntryList& entries;
};

// A position in the array.
class Unknown140a985c0Iterator {
public:
    explicit Unknown140a985c0Iterator(Unknown140a985c0Entry* item) : item(item) {}
    Unknown140a985c0Entry& operator*() const { return *item; }
    Unknown140a985c0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140a985c0Iterator& other) const { return item != other.item; }

    Unknown140a985c0Entry* item;
};

// A BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>.
class Unknown140a985c0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140a985c0Iterator begin()
    {
        Unknown140a985c0Entry* first = nullptr;
        if (size) {
            first = static_cast<Unknown140a985c0Entry*>(data);
        }
        return Unknown140a985c0Iterator(first);
    }
    Unknown140a985c0Iterator end()
    {
        Unknown140a985c0Entry* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140a985c0Entry*>(data) + size;
        }
        return Unknown140a985c0Iterator(last);
    }
};

// A BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>.
class Unknown140a985c0SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// BSTEventSource<InvInterfaceStateChangeEvent>: its lock, sinks, pending sinks and notification depth.
struct Unknown140a985c0EventSource {
    BSSpinLock lock;
    Unknown140a985c0SinkArray sinks;
    Unknown140a985c0SinkArray pendingRegisters;
    Unknown140a985c0SinkArray pendingUnregisters;
    int8_t notifying;
};

// InventoryUserUIInterface.  src: PC_PDB_2019 InventoryUserUIInterface (layout)
class InventoryUserUIInterface {
public:
    // InventoryUserUIInterface::ForEachEntry<lambda>  src: PC_PDB_2019 0x140a985c0
    void InventoryUserUIInterface_ForEachEntry(Unknown140a985c0Lambda& arForEachFunc);

    Unknown140a985c0EventSource eventSource;
    uint32_t hInventoryRef;
    Unknown140a985c0Array StackedEntriesA;
    bool bEntriesInvalid;
};

// Collects every entry with a valid handle, stopping when the entries become invalid.
void InventoryUserUIInterface::InventoryUserUIInterface_ForEachEntry(Unknown140a985c0Lambda& arForEachFunc)
{
    for (auto& entry : StackedEntriesA) {
        if (bEntriesInvalid) {
            break;
        }
        if (BGSInventoryInterface::IsValidHandle(entry.hInvHandle)) {
            arForEachFunc.entries.Add(&entry);
        }
    }
}
}   // namespace f4m_140a985c0

// @f4 0x140a98680
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_b0f377e19c8651595a730af915aa861f> >   inventoryuseruiinterface.h:95
namespace f4m_140a98690 {
struct InventoryInterfaceHandle
{
    uint64_t value;
};

struct BGSInventoryItem;
struct BGSInventoryInterface;

extern BGSInventoryInterface* DAT_1458d4980;

const BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface* interface, const InventoryInterfaceHandle& handle);

struct lambda_9e6bff8b1a74fabc665ec2088b6c2eac
{
    const InventoryInterfaceHandle* handle;
    uint32_t* itemStackID;
    uint32_t* ourStackID;
    const void* functor;
};

void BGSInventoryItem_ForEachStack_2(const BGSInventoryItem* item, const lambda_9e6bff8b1a74fabc665ec2088b6c2eac& functor);

struct InventoryUserUIInterfaceEntry
{
    InventoryInterfaceHandle hInvHandle;
    uint8_t usStackIndexA[24];

};

void InventoryUserUIInterfaceEntry_ForEachEntryStack(const InventoryUserUIInterfaceEntry* self, const void* arFunctor)
{
    const BGSInventoryItem* item = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, self->hInvHandle);
    if (item) {
        uint32_t uiitemStackID = 0;
        uint32_t uiourStackID = 0;
        lambda_9e6bff8b1a74fabc665ec2088b6c2eac functor;
        functor.handle = &self->hInvHandle;
        functor.itemStackID = &uiitemStackID;
        functor.ourStackID = &uiourStackID;
        functor.functor = arFunctor;
        BGSInventoryItem_ForEachStack_2(item, functor);
    }
}
}   // namespace f4m_140a98690

// @f4 0x140a986f0
// InventoryUserUIInterfaceEntry::ForEachEntryStack<<lambda_c4ac2de4f7b30c1b0afc96df90aed784> >   inventoryuseruiinterface.h:95
namespace f4m_140a98700 {
struct InventoryInterfaceHandle
{
    uint64_t value;
};

struct BGSInventoryItem;
struct BGSInventoryInterface;

extern BGSInventoryInterface* DAT_1458d4980;

const BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface* interface, const InventoryInterfaceHandle& handle);

struct lambda_9e6bff8b1a74fabc665ec2088b6c2eac
{
    const InventoryInterfaceHandle* handle;
    uint32_t* itemStackID;
    uint32_t* ourStackID;
    const void* functor;
};

void BGSInventoryItem_ForEachStack_3(const BGSInventoryItem* item, const lambda_9e6bff8b1a74fabc665ec2088b6c2eac& functor);

struct InventoryUserUIInterfaceEntry
{
    InventoryInterfaceHandle hInvHandle;
    uint8_t usStackIndexA[24];

    void ForEachEntryStack(const void* arFunctor) const;
};

// src: PC_PDB_2019 0x140a98700
void InventoryUserUIInterfaceEntry::ForEachEntryStack(const void* arFunctor) const
{
    const BGSInventoryItem* item = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, hInvHandle);
    if (item) {
        uint32_t uiitemStackID = 0;
        uint32_t uiourStackID = 0;
        lambda_9e6bff8b1a74fabc665ec2088b6c2eac functor;
        functor.handle = &hInvHandle;
        functor.itemStackID = &uiitemStackID;
        functor.ourStackID = &uiourStackID;
        functor.functor = arFunctor;
        BGSInventoryItem_ForEachStack_3(item, functor);
    }
}
}   // namespace f4m_140a98700

// @f4 0x140a98ae0
// BGSInventoryItem::ForEachStack<<lambda_49a499eaaacc6a9ffc017933e91c6e65> >   bgsinventoryitem.h:265
namespace f4m_140a98af0 {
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
extern "C" ForEachResult_140b01300 lambda_b0f377e1_op_call(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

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
			res = lambda_b0f377e1_op_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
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
}   // namespace f4m_140a98af0

// @f4 0x140a98b90
// BGSInventoryItem::ForEachStack<<lambda_9e6bff8b1a74fabc665ec2088b6c2eac> >   bgsinventoryitem.h:265
namespace f4m_140a98ba0 {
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
extern "C" ForEachResult_140b01300 lambda_c4ac2de4_op_call(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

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
			res = lambda_c4ac2de4_op_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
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
}   // namespace f4m_140a98ba0

// @f4 0x140a99ed0
// InventoryUserUIInterface::UpdateInventory_Full<<lambda_c8b619b893f782d645518415d4445507>,InventoryUserUIUtils::ItemSorter>   inventoryuseruiinterface.h:179
namespace f4m_140a99ee0 {
struct Object;

struct Object
{
	char pad00[0x78];
	unsigned char u78;
};

unsigned __int64 InventoryUserUIInterface_ClearEntries();
unsigned __int64 InventoryUserUIInterface_AddEntries(Object*, unsigned __int64, unsigned __int64);

void InventoryUserUIInterface_UpdateInventory_Full(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = InventoryUserUIInterface_ClearEntries();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = InventoryUserUIInterface_AddEntries(apThis, auiArg1, auiArg2);
	unsigned __int64 v1 = r1;
	apThis->u78 = 0;
}
}   // namespace f4m_140a99ee0

// @f4 0x140a9c220
// BSScrapArray<InventoryUserUIInterfaceEntry const *>::~BSScrapArray<InventoryUserUIInterfaceEntry const *>
namespace f4m_140a9c230 {
struct InventoryUserUIInterfaceEntry;  // InventoryUserUIInterfaceEntry
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<InventoryUserUIInterfaceEntry*, BSScrapArrayAllocator>
struct InventoryUserUIInterfaceEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void InventoryUserUIInterfaceEntryPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140a9c230

// @f4 0x140a9c7a0
// BSTCachedCalculation<<lambda_02b2de47ee87a9e4f40fbd9985f7b425> >::~BSTCachedCalculation<<lambda_02b2de47ee87a9e4f40fbd9985f7b425> >
namespace f4m_140a9c7b0 {
extern "C" {
    void MultiActivateManager_ButtonInfo_dtor(void* param);
}

void BSTCachedCalculation_dtor(void* param) {
    if (((uint8_t*)param)[0x20] != 0) {
        MultiActivateManager_ButtonInfo_dtor(param);
        ((uint8_t*)param)[0x20] = 0;
    }
}
}   // namespace f4m_140a9c7b0

// @f4 0x140a9c7f0
// BSTCachedCalculation<<lambda_0caff04b8a7025e2004a5e67a2f5e459> >::~BSTCachedCalculation<<lambda_0caff04b8a7025e2004a5e67a2f5e459> >
namespace f4m_140a9c800 {
class RefCounted
{
public:
    virtual void unknown000();
    virtual void unknown008();

    long refCount;
};

struct InnerObject
{
    uint8_t unknown000[0x20];
    RefCounted counted;
};

struct Object
{
    InnerObject* inner;
    bool flag;
};

void BSTCachedCalculation_dtor_2(Object* object)
{
    if (object->flag)
    {
        InnerObject* inner = object->inner;
        if (inner != NULL)
        {
            RefCounted* counted = &inner->counted;
            if ((_InterlockedDecrement(&counted->refCount) & 0x3FF) == 0)
                counted->unknown008();
        }
        object->flag = false;
    }
}
}   // namespace f4m_140a9c800

// @f4 0x140a9c840
// BSTCachedCalculation<<lambda_170b21eabf05880ff4a60108ac67bcc6> >::~BSTCachedCalculation<<lambda_170b21eabf05880ff4a60108ac67bcc6> >
namespace f4m_140a9c850 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_dtor_3(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140a9c850

// @f4 0x140a9c910
// BSTCachedCalculation<<lambda_511d3e0555175a4419828d3ba3d3cd03> >::~BSTCachedCalculation<<lambda_511d3e0555175a4419828d3ba3d3cd03> >
namespace f4m_140a9c920 {
struct FUN_140a9c920_Counter {
    virtual void Unknown00();
    virtual void Destroy();
    uint32_t refCount;
};

struct FUN_140a9c920_Object {
    uint8_t base[0x20];
    FUN_140a9c920_Counter counter;
};

struct FUN_140a9c920_Optional {
    FUN_140a9c920_Object* object;
    uint8_t hasValue;
};

// Clears the optional: drops the held reference, destroying the object when the count reaches zero, and marks it empty.
void BSTCachedCalculation_dtor_4(FUN_140a9c920_Optional* optional)
{
    if (optional->hasValue) {
        FUN_140a9c920_Object* object = optional->object;
        if (object) {
            FUN_140a9c920_Counter* counter = &object->counter;
            if ((_InterlockedDecrement((long*)&counter->refCount) & 0x3ff) == 0) {
                counter->Destroy();
            }
        }
        optional->hasValue = 0;
    }
}
}   // namespace f4m_140a9c920

// @f4 0x140a9cad0
// BSTCachedCalculation<<lambda_b5a70c2fe226e064e7bcbb89b13326fb> >::~BSTCachedCalculation<<lambda_b5a70c2fe226e064e7bcbb89b13326fb> >
namespace f4m_140a9cae0 {
// src: reasoned name. An optional holding a value whose base part (0x90 bytes) is followed by three strings.
struct OptionalStringRecord {
    char base[0x90];   // 00  destroyed by 0x140a8c770
    void* string90;    // 90
    void* string98;    // 98
    void* stringA0;    // A0
    char unkA8[0x10];  // A8
    bool present;      // B8
};

void BSFixedStringCS_dtor(void* string);  // BSFixedString's destructor
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)
void BSTArray_dtor_14(void* record);  // destroys the base part

// src: reasoned name (one instance of an optional's reset, written out as a free function). When it holds a value,
// destroys the three strings (last first) and the base part, then marks it empty.
void BSTCachedCalculation_dtor_5(OptionalStringRecord* optional)
{
    if (optional->present) {
        BSFixedStringCS_dtor(&optional->stringA0);
        BSFixedString_dtor(&optional->string98);
        BSFixedStringCS_dtor(&optional->string90);
        BSTArray_dtor_14(optional);
        optional->present = false;
    }
}
}   // namespace f4m_140a9cae0

// @f4 0x140a9cb90
// BSTCachedCalculation<<lambda_db61711d54a53af7eec081e445ab3e79> >::~BSTCachedCalculation<<lambda_db61711d54a53af7eec081e445ab3e79> >
namespace f4m_140a9cba0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedStringCS_dtor(NiAVObject* object);

void BSTCachedCalculation_dtor_6(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedStringCS_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a9cba0

// @f4 0x140a9d520
// BSTSmallArray<MultiActivateManager::ButtonInfo,4>::~BSTSmallArray<MultiActivateManager::ButtonInfo,4>
namespace f4m_140a9d530 {
struct InlineByteArray128 {
  uint32_t capacityFlags;
  union Storage {
    void *heap;
    uint8_t inlineBytes[128];
  } storage;
  BSTArrayBase elements;
  void *Data() {
    return capacityFlags & 0x80000000 ? storage.inlineBytes : storage.heap;
  }
};
static_assert(offsetof(InlineByteArray128, elements) == 0x88,
              "inline array layout");
extern void BSTArray_DestructItems(InlineByteArray128 *array, uint32_t begin,
                          uint32_t end);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(InlineByteArray128 *array);
extern void BSTArrayBase_dtor(BSTArrayBase *array);
// src: reasoned — destroys the live inline-array range and releases its
// storage.
void DestroyAlternateInlineByteArray128(InlineByteArray128 *array) {
  if (array->Data()) {
    BSTArray_DestructItems(array, 0, array->elements.size);
    BSTSmallArrayHeapAllocatorCore_Deallocate(array);
    array->elements.size = 0;
  }
  BSTArrayBase_dtor(&array->elements);
}
}   // namespace f4m_140a9d530

// @f4 0x140a9dd40
// InventoryItemDisplayData::operator=
namespace f4m_140a9dd50 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

void BSFixedStringCS_op_assign();

Object* InventoryItemDisplayData_op_assign(Object* apThis, Arg1* apArg1)
{
	BSFixedStringCS_op_assign();
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = (unsigned char)apArg1->u14;
	apThis->u15 = (unsigned char)apArg1->u15;
	apThis->u16 = (unsigned char)apArg1->u16;
	apThis->u17 = (unsigned char)apArg1->u17;
	return apThis;
}
}   // namespace f4m_140a9dd50

// @f4 0x140a9e340
// BSTCachedCalculation<<lambda_0aa34b3418d7cdfb257d3ca4345a91a5> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e350 {
uint64_t BSTCachedCalculation_op_call_5(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSTCachedCalculation_op_call_7(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x4);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t callResult1 = BSTCachedCalculation_op_call_5(value2, arg2, arg3, arg4);
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg1 + 0x4);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(callResult1);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0xe0);
        const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value6 + 0x1a);
        *reinterpret_cast<uint32_t*>(arg1) = static_cast<uint32_t>(value7);
        if (!(value4 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x4) = 1;
            return arg1;
        }
        return arg1;
    }
    return arg1;
}
}   // namespace f4m_140a9e350

// @f4 0x140a9e390
// BSTCachedCalculation<<lambda_0bc2ddeec78ea1263cd251be689ab170> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e3a0 {
// _lambda_0bc2ddeec78ea1263cd251be689ab170_: computes the value (its type has no name in C++).
struct Calculation0bc2ddeec78ea1263cd251be689ab170 {
    void* owner;  // the captured object

    // _lambda_0bc2ddeec78ea1263cd251be689ab170_::operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_0bc2ddee_op_call();
};

// BSTCachedCalculation<_lambda_0bc2ddeec78ea1263cd251be689ab170_>: a value computed on first use.
struct CachedCalculation0bc2ddeec78ea1263cd251be689ab170 {
    bool value;
    bool cached;
    Calculation0bc2ddeec78ea1263cd251be689ab170 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_op_call_8();
};

// Computes the value the first time and returns it.
bool& CachedCalculation0bc2ddeec78ea1263cd251be689ab170::BSTCachedCalculation_op_call_8()
{
    if (!cached) {
        value = calculation.lambda_0bc2ddee_op_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a9e3a0

// @f4 0x140a9e400
// BSTCachedCalculation<<lambda_0caff04b8a7025e2004a5e67a2f5e459> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e410 {
// addr: 0x140a9e410
// src: reasoned, PC_PDB_2019 0x140a9e410
// BSTCachedCalculation<lambda>::operator() from HUDQuickContainerDataModel.

struct BSHandleRefObject_140a9e410 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_140a9e410 {
    char pad00[0x20];
    BSHandleRefObject_140a9e410 handleRef;
};

struct NiPointer_140a9e410 {
    TESObjectREFR_140a9e410* m_pObject;

    NiPointer_140a9e410() throw() : m_pObject(0) {}
    NiPointer_140a9e410(const NiPointer_140a9e410& a_rhs) throw() : m_pObject(a_rhs.m_pObject) {
        if (a_rhs.m_pObject) {
            _InterlockedIncrement(&a_rhs.m_pObject->handleRef.m_uiRefCount);
        }
        m_pObject = a_rhs.m_pObject;
    }
    ~NiPointer_140a9e410() throw() {
        if (m_pObject) {
            BSHandleRefObject_140a9e410* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
    NiPointer_140a9e410& operator=(const NiPointer_140a9e410& a_rhs) throw() {
        if (m_pObject != a_rhs.m_pObject) {
            TESObjectREFR_140a9e410* old = m_pObject;
            if (a_rhs.m_pObject) {
                _InterlockedIncrement(&a_rhs.m_pObject->handleRef.m_uiRefCount);
            }
            m_pObject = a_rhs.m_pObject;
            if (old) {
                BSHandleRefObject_140a9e410* ref = &old->handleRef;
                if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                    ref->DeleteThis();
                }
            }
        }
        return *this;
    }
};

struct Source_140a9e410 {
    char pad00[0x88];
    uint32_t handle;
};

Source_140a9e410* BSTCachedCalculation_op_call_2(void* a_source);

struct HandleCalc_140a9e410 {
    uint32_t value;
    bool cached;
    void* source;

    uint32_t& operator()() {
        if (!cached) {
            const uint32_t& result = BSTCachedCalculation_op_call_2(source)->handle;
            if (cached) {
                value = result;
            } else {
                new (&value) uint32_t(result);
                cached = true;
            }
        }
        return value;
    }
};

bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t& a_handle, NiPointer_140a9e410& a_out) throw();

struct RefCalc_140a9e410 {
    NiPointer_140a9e410 value;
    bool cached;
    HandleCalc_140a9e410* source;

    NiPointer_140a9e410& BSTCachedCalculation_op_call_9();
};

NiPointer_140a9e410& RefCalc_140a9e410::BSTCachedCalculation_op_call_9()
{
    if (!cached) {
        const uint32_t& handle = (*source)();
        NiPointer_140a9e410 result;
        BSPointerHandleManagerInterface_GetSmartPointer_2(handle, result);
        if (cached) {
            value = result;
        } else {
            new (&value) NiPointer_140a9e410(result);
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a9e410

// @f4 0x140a9e4f0
// BSTCachedCalculation<<lambda_148fcaf6d99a4a7489e252c128890fbf> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e500 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x8c.
struct CacheRecord_8c {
    char unk00[0x8c];
    uint32_t field;  // 8c
};

CacheRecord_8c* BSTCachedCalculation_op_call_2(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_8c {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_8c* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_8c* BSTCachedCalculation_op_call_10(CachedFieldU32_8c* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_op_call_2(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140a9e500

// @f4 0x140a9e530
// BSTCachedCalculation<<lambda_170b21eabf05880ff4a60108ac67bcc6> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e540 {
// addr: 0x140a9e540
// src: reasoned from disassembly; PC_PDB_2019 0x140a9e540 (cached calculation call operator)

struct BSHandleRefObject_140a9e540 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_140a9e540 {
    char pad00[0x20];
    BSHandleRefObject_140a9e540 handleRef;
};

struct NiPointer_140a9e540 {
    TESObjectREFR_140a9e540* m_pObject;
};

struct CachedHandle_140a9e540 {
    uint32_t value;
    bool valid;
    void* source;
};

struct CachedCalc_140a9e540 {
    NiPointer_140a9e540 result;
    bool initialized;
    CachedHandle_140a9e540* cache;
};

uint32_t lambda_9da4e5f4_op_call(void* source, uint32_t* out) throw();
bool BSPointerHandleManagerInterface_GetSmartPointer_2(CachedHandle_140a9e540* handle, NiPointer_140a9e540& out) throw();

CachedCalc_140a9e540* BSTCachedCalculation_op_call(CachedCalc_140a9e540* self)
{
    if (!self->initialized) {
        CachedHandle_140a9e540* c = self->cache;
        if (!c->valid) {
            uint32_t v;
            lambda_9da4e5f4_op_call(c->source, &v);
            uint8_t* raw = reinterpret_cast<uint8_t*>(c);
            if (!raw[4]) {
                c->value = v;
                raw[4] = 1;
            } else {
                c->value = v;
            }
        }
        NiPointer_140a9e540 np;
        np.m_pObject = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_2(c, np);
        if (self->initialized) {
            TESObjectREFR_140a9e540* old = self->result.m_pObject;
            if (old != np.m_pObject) {
                if (np.m_pObject)
                    _InterlockedIncrement(&np.m_pObject->handleRef.m_uiRefCount);
                self->result.m_pObject = np.m_pObject;
                if (old) {
                    BSHandleRefObject_140a9e540* r = &old->handleRef;
                    if ((_InterlockedDecrement(&r->m_uiRefCount) & 0x3ff) == 0)
                        r->DeleteThis();
                }
            }
        } else {
            self->result.m_pObject = np.m_pObject;
            if (np.m_pObject)
                _InterlockedIncrement(&np.m_pObject->handleRef.m_uiRefCount);
            self->result.m_pObject = np.m_pObject;
            self->initialized = true;
        }
        if (np.m_pObject) {
            BSHandleRefObject_140a9e540* r = &np.m_pObject->handleRef;
            if ((_InterlockedDecrement(&r->m_uiRefCount) & 0x3ff) == 0)
                r->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140a9e540

// @f4 0x140a9e640
// BSTCachedCalculation<<lambda_1881dc9e45838e6bcd06ae74d60fd91b> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e650 {
extern "C" void* BSTCachedCalculation_op_call(void* self);
extern "C" void* TESObjectREFR_GetExtraLock(void* self);
extern "C" void* TESObjectREFR_GetLock(void* self);

struct Cls_140a9e650 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02[6];
    void* unk08;
};

extern "C" Cls_140a9e650* BSTCachedCalculation_op_call_11(Cls_140a9e650* self)
{
    if (self->unk01 == 0) {
        void* p = BSTCachedCalculation_op_call(self->unk08);
        void* rdi = *static_cast<void**>(p);
        void* rax = TESObjectREFR_GetExtraLock(rdi);
        if (rax != nullptr) {
            rax = TESObjectREFR_GetExtraLock(rdi);
            rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x18);
        } else {
            rax = TESObjectREFR_GetLock(rdi);
        }
        uint8_t al;
        if (rax != nullptr && (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rax) + 0x10) & 1) != 0) {
            al = 1;
        } else {
            al = 0;
        }
        self->unk00 = al;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a9e650

// @f4 0x140a9e6c0
// BSTCachedCalculation<<lambda_1da150df81d4fdeeaf99c21bc593b428> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e6d0 {
// _lambda_1da150df81d4fdeeaf99c21bc593b428_: computes the value (its type has no name in C++).
struct Calculation1da150df81d4fdeeaf99c21bc593b428 {
    void* owner;  // the captured object

    // _lambda_1da150df81d4fdeeaf99c21bc593b428_::operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_1da150df_op_call();
};

// BSTCachedCalculation<_lambda_1da150df81d4fdeeaf99c21bc593b428_>: a value computed on first use.
struct CachedCalculation1da150df81d4fdeeaf99c21bc593b428 {
    bool value;
    bool cached;
    Calculation1da150df81d4fdeeaf99c21bc593b428 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_op_call_12();
};

// Computes the value the first time and returns it.
bool& CachedCalculation1da150df81d4fdeeaf99c21bc593b428::BSTCachedCalculation_op_call_12()
{
    if (!cached) {
        value = calculation.lambda_1da150df_op_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a9e6d0

// @f4 0x140a9e700
// BSTCachedCalculation<<lambda_1f69866f2c95c14037fe5dfc0b22fd11> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e710 {
uint64_t InterfaceStrings_QSitWaitMenu();
uint64_t UI_GetMenuOpen(uint64_t, uint64_t);

extern uint64_t DAT_1458d0898;

uint64_t BSTCachedCalculation_op_call_3(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = DAT_1458d0898;
        const uint64_t callResult271 = InterfaceStrings_QSitWaitMenu();
        const uint64_t callResult381 = UI_GetMenuOpen(value201, callResult271);
        const uint8_t value431 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(callResult381);
        if (!(value431 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x1) = 1;
        }
    }
    return arg1;
}
}   // namespace f4m_140a9e710

// @f4 0x140a9e750
// BSTCachedCalculation<<lambda_2e7a72e89fc0e14b336d3c972283ce70> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e760 {
class CachedByteKey;

uint8_t lambda_5a8bd09f_op_call(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByteV* BSTCachedCalculation_op_call_13(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, lambda_5a8bd09f_op_call(cache->key));
    }
    return cache;
}
}   // namespace f4m_140a9e760

// @f4 0x140a9e790
// BSTCachedCalculation<<lambda_2f38d4d2ff201d31d55862725bde4b6d> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e7a0 {
extern void** BSTCachedCalculation_op_call(void* holder);
extern bool TESObjectREFR_IsFurniture(void* item);

struct LazyResult {
    bool value;
    bool computed;
    uint8_t reserved02[6];
    void* source;
};

LazyResult* BSTCachedCalculation_op_call_14(LazyResult* self) {
    if (!self->computed) {
        bool result;
        if (*BSTCachedCalculation_op_call(self->source) != nullptr && TESObjectREFR_IsFurniture(*BSTCachedCalculation_op_call(self->source))) {
            result = true;
        } else {
            result = false;
        }
        self->value = result;
        if (!self->computed) {
            self->computed = true;
        }
    }
    return self;
}
}   // namespace f4m_140a9e7a0

// @f4 0x140a9e7f0
// BSTCachedCalculation<<lambda_340334c41122079dd1df893f71da525e> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e800 {
// src: reasoned name. The object asked (virtual slot 192).
class FlagSource192 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual void UnkB2();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void UnkB7();
    virtual void UnkB8();
    virtual void UnkB9();
    virtual void UnkBA();
    virtual void UnkBB();
    virtual void UnkBC();
    virtual void UnkBD();
    virtual void UnkBE();
    virtual void UnkBF();
    virtual bool GetFlag(bool option);  // C0 (reasoned name)
};

// src: reasoned name. A bool computed on first use.
struct LazyFlagSrc {
    bool value;    // 00
    bool present;  // 01
    char unk02[6];
    FlagSource192** source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlagSrc* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Asks the source (with the option set) the first time
// and returns the cache.
LazyFlagSrc* BSTCachedCalculation_op_call_15(LazyFlagSrc* cache)
{
    if (!cache->present) {
        AssignCached(cache, (*cache->source)->GetFlag(true));
    }
    return cache;
}
}   // namespace f4m_140a9e800

// @f4 0x140a9e830
// BSTCachedCalculation<<lambda_37a85bee5962714dc23fae5919702cfb> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e840 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_16();
};

uint8_t lambda_37a85bee_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_16()
{
    if (!ready) {
        value = lambda_37a85bee_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9e840

// @f4 0x140a9e8a0
// BSTCachedCalculation<<lambda_511d3e0555175a4419828d3ba3d3cd03> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e8b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object3* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void BSPointerHandleManagerInterface_GetSmartPointer_2(void*, void*);

Object* BSTCachedCalculation_op_call_5(Object* apArg1)
{
    Object2* tmp;
    void* value;
    void* result;
    Object3* value4;
    void* value3;
    Object4* sub;
    long result2;
    void* result3;
    Object5* sub2;
    if (apArg1->m8 == 0)
    {
        value = apArg1->m10;
        tmp = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_2(value, &tmp);
        result = (void*)0;
        if (apArg1->m8 != 0)
        {
            if ((void*)apArg1->m0 == (void*)tmp)
            {
                goto L_94;
            }
            value4 = apArg1->m0;
            if (tmp != 0)
            {
                value3 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value4 = (Object3*)value3;
            }
            apArg1->m0 = (Object3*)tmp;
            if (value4 == 0)
            {
                goto L_94;
            }
            sub = (Object4*)&value4->m20;
            result2 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result2 - 1) & 0x3ff) == 0)
            {
                result3 = sub->vf1();
            }
        }
        else
        {
            apArg1->m0 = (Object3*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object3*)tmp;
            apArg1->m8 = 1;
        }
L_94:
        if (tmp != 0)
        {
            sub2 = (Object5*)&tmp->m20;
            if (((_InterlockedExchangeAdd((long*)&sub2->m8, -1) - 1) & 0x3ff) == 0)
            {
                sub2->vf1();
            }
        }
    }
    return apArg1;
}
}   // namespace f4m_140a9e8b0

// @f4 0x140a9e970
// BSTCachedCalculation<<lambda_52a60ba7af7eec7b00e29c31aad2fec7> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e980 {
class CachedByteKey;

uint8_t lambda_db78e9c7_op_call(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByteV* BSTCachedCalculation_op_call_17(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, lambda_db78e9c7_op_call(cache->key));
    }
    return cache;
}
}   // namespace f4m_140a9e980

// @f4 0x140a9e9b0
// BSTCachedCalculation<<lambda_547025661f76f7e43c054b6dfb7c0651> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9e9c0 {
// addr: 0x140a9e9c0
// src: reasoned from PC_PDB_2019 0x140a9e9c0
// BSTCachedCalculation<<lambda_547025661f76f7e43c054b6dfb7c0651> >::operator()

extern "C" bool lambda_e3098e7f_op_call(void* self);

struct NestedCalc_140a9e9c0 {
    bool value;
    bool calculated;
    char pad[6];
    char lambda;
};

struct OwnerData_140a9e9c0 {
    char pad[0x280];
    bool flag;
};

struct CachedCalc_140a9e9c0 {
    bool value;
    bool calculated;
    char pad[6];
    OwnerData_140a9e9c0* owner;
    NestedCalc_140a9e9c0* nested;
};

bool& BSTCachedCalculation_op_call_18(CachedCalc_140a9e9c0* self) {
    if (!self->calculated) {
        // inlined nested cached calculation: compute once, then read its value
        NestedCalc_140a9e9c0* n;
        bool result = self->owner->flag
            || (n = self->nested,
                n->calculated
                    || (n->value = lambda_e3098e7f_op_call(&n->lambda),
                        n->calculated || (n->calculated = true)),
                n->value);
        self->value = result;
        if (!self->calculated)
            self->calculated = true;
    }
    return self->value;
}
}   // namespace f4m_140a9e9c0

// @f4 0x140a9ea20
// BSTCachedCalculation<<lambda_5a6b4f602613dffc714d091c0c2dc180> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9ea30 {
// BSTCachedCalculation_op_call_6: BSTCachedCalculation<lambda>::operator() (PDB 1.10.155)

struct TESObjectREFR {
    bool IsActivationBlocked() const;
};
struct ActivationSource {};
struct RefrResult {
    TESObjectREFR* refr;
};
RefrResult* BSTCachedCalculation_op_call_5(ActivationSource* source);

struct InnerSource {};
struct InnerCached {
    bool value;
    bool cached;
    char reserved[6];
    InnerSource source;
};
bool lambda_d6589927_op_call(InnerSource* source);

struct OuterCached {
    bool value;
    bool cached;
    char reserved[6];
    ActivationSource* source;
    InnerCached* inner;
};

OuterCached* BSTCachedCalculation_op_call_6(OuterCached* self) {
    if (self->cached)
        goto done;

    bool result;
    if (BSTCachedCalculation_op_call_5(self->source)->refr->IsActivationBlocked()) {
        InnerCached* inner = self->inner;
        if (!inner->cached) {
            inner->value = lambda_d6589927_op_call(&inner->source);
            if (!inner->cached)
                inner->cached = true;
        }
        if (inner->value != 0)
            goto set_false;
        result = true;
    } else {
    set_false:
        result = false;
    }

    self->value = result;
    if (!self->cached)
        self->cached = true;

done:
    return self;
}
}   // namespace f4m_140a9ea30

// @f4 0x140a9eaa0
// BSTCachedCalculation<<lambda_5a79f59def4810b86e91026cf7975d2b> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9eab0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_19();
};

uint8_t lambda_5a79f59d_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_19()
{
    if (!ready) {
        value = lambda_5a79f59d_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9eab0

// @f4 0x140a9eae0
// BSTCachedCalculation<<lambda_5a817d1a51e58d98ce435a5a6af3486f> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9eaf0 {
extern "C" void* BSTCachedCalculation_op_call_5(void* self);
extern "C" void* TESObjectREFR_HasContainer(void* self);

struct FUN_140a9eaf0_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    uint64_t unk08;
};

extern "C" FUN_140a9eaf0_Struct* BSTCachedCalculation_op_call_20(FUN_140a9eaf0_Struct* self)
{
    if (self->unk01 == 0) {
        void* p = BSTCachedCalculation_op_call_5(reinterpret_cast<void*>(self->unk08));
        void* r = TESObjectREFR_HasContainer(*reinterpret_cast<void**>(p));
        self->unk00 = (r != nullptr) ? 1 : 0;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a9eaf0

// @f4 0x140a9eb30
// BSTCachedCalculation<<lambda_69cb218bf5802bd1d513e645e636259c> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9eb40 {
class CachedByteKey;

uint8_t lambda_8f1d8f8f_op_call(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByteV* BSTCachedCalculation_op_call_21(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, lambda_8f1d8f8f_op_call(cache->key));
    }
    return cache;
}
}   // namespace f4m_140a9eb40

// @f4 0x140a9eb70
// BSTCachedCalculation<<lambda_741ff5bc659b311d702e7123f99f5304> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9eb80 {
extern "C" void* DAT_1458d0ac8;
extern "C" uint8_t UIMessageQueue_HasMessage(void* self, void* ptr, uint32_t flag);

struct Cls_140a9eb80 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02[6];
    void* unk08;
};

extern "C" Cls_140a9eb80* BSTCachedCalculation_op_call_22(Cls_140a9eb80* self)
{
    if (self->unk01 == 0) {
        void* p = static_cast<uint8_t*>(self->unk08) + 0x250;
        self->unk00 = UIMessageQueue_HasMessage(DAT_1458d0ac8, p, 1);
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a9eb80

// @f4 0x140a9ebe0
// BSTCachedCalculation<<lambda_7c8da3a72b17a623e1911844f0870ba3> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9ebf0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_23();
};

uint8_t lambda_7c8da3a7_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_23()
{
    if (!ready) {
        value = lambda_7c8da3a7_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9ebf0

// @f4 0x140a9ec20
// BSTCachedCalculation<<lambda_7fcb73db1a3b9651340cd23572e11868> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9ec30 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t lambda_7fcb73db_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedWord* BSTCachedCalculation_op_call_24(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_7fcb73db_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140a9ec30

// @f4 0x140a9ec60
// BSTCachedCalculation<<lambda_85629900c8dbf7d3bc1050fc05b5437e> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9ec70 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_25();
};

uint8_t lambda_85629900_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_25()
{
    if (!ready) {
        value = lambda_85629900_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9ec70

// @f4 0x140a9eca0
// BSTCachedCalculation<<lambda_88e080b27a7537b119f8756d366d16eb> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9ecb0 {
class LazySource;
void* const* BSTCachedCalculation_op_call_5(LazySource* source);  // the slot for the source
bool TESObjectREFR_IsFurniture(void* object);  // the test

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b_src {
    bool value;  // 00
    bool present;  // 1
    char unk2[0x6];
    LazySource* source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b_src* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b_src* BSTCachedCalculation_op_call_26(LazyFlag_1_b_src* cache)
{
    if (!cache->present) {
        AssignCached(cache, TESObjectREFR_IsFurniture(*BSTCachedCalculation_op_call_5(cache->source)));
    }
    return cache;
}
}   // namespace f4m_140a9ecb0

// @f4 0x140a9ece0
// BSTCachedCalculation<<lambda_8bbd63e63c24e4b924879e798b326d42> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9ecf0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_27();
};

uint8_t lambda_8bbd63e6_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_27()
{
    if (!ready) {
        value = lambda_8bbd63e6_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9ecf0

// @f4 0x140a9ed20
// BSTCachedCalculation<<lambda_92bc267eed2a081dd4b2d8c902794701> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9ed30 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_28();
};

uint8_t lambda_92bc267e_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_28()
{
    if (!ready) {
        value = lambda_92bc267e_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9ed30

// @f4 0x140a9ed60
// BSTCachedCalculation<<lambda_9477ea5c4bdb0ad45982fa851c797f29> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9ed70 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct CachedLookup_140a9ed70 {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call(CacheSource* source);  // finds the slot for the source
CachedObject* TESObjectREFR_GetDisplayFullName(CachedObject* object);   // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedLookup_140a9ed70* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the value up the first time and returns the
// cache.
CachedLookup_140a9ed70* BSTCachedCalculation_op_call_29(CachedLookup_140a9ed70* cache)
{
    if (!cache->present) {
        AssignCached(cache, TESObjectREFR_GetDisplayFullName(*BSTCachedCalculation_op_call(cache->source)));
    }
    return cache;
}
}   // namespace f4m_140a9ed70

// @f4 0x140a9eda0
// BSTCachedCalculation<<lambda_95a50307905c15a26f11d48ccdd95c66> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9edb0 {
extern "C" void* BSTCachedCalculation_op_call_5(void* self);
extern "C" uint8_t ExtraDataList_IsActivateParentOnly(void* self);

struct FUN_140a9edb0_Struct
{
    uint8_t unk00;
    uint8_t unk01;
    uint64_t unk08;
};

extern "C" FUN_140a9edb0_Struct* BSTCachedCalculation_op_call_30(FUN_140a9edb0_Struct* self)
{
    if (self->unk01 == 0)
    {
        void* p = BSTCachedCalculation_op_call_5(reinterpret_cast<void*>(self->unk08));
        void* q = *reinterpret_cast<void**>(p);
        void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x100);
        uint8_t result = ExtraDataList_IsActivateParentOnly(r);
        self->unk00 = result;
        if (self->unk01 == 0)
        {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a9edb0

// @f4 0x140a9edf0
// BSTCachedCalculation<<lambda_9be080464fa2a9dc6a7f0607edb97208> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9ee00 {
// addr: 0x140a9ee00
// src: reasoned, PC_PDB_2019 0x140a9ee00
// BSTCachedCalculation<lambda>::operator() from HUDQuickContainerDataModel.

struct Container_140a9ee00;
Container_140a9ee00** BSTCachedCalculation_op_call(void* a_source);

struct ContainerScanFunctor_140a9ee00
{
    ContainerScanFunctor_140a9ee00(Container_140a9ee00* a_container, bool& a_result) : container(a_container), result(&a_result) {}
    Container_140a9ee00* container;
    bool* result;
};

struct ItemList_140a9ee00
{
    void ExtraDataList_ForEachDroppedItem(const ContainerScanFunctor_140a9ee00& a_functor);
};

struct Container_140a9ee00
{
    char pad[0x100];
    ItemList_140a9ee00* list;   // 100
};

struct CachedQuickContainerCalc_140a9ee00
{
    bool value;     // 00
    bool cached;    // 01
    char pad02[0xE];
    void* source;   // 10

    // operator()
    bool& BSTCachedCalculation_op_call_31();
};

inline bool HasQuickItems(Container_140a9ee00* a_container)
{
    bool found = false;
    a_container->list->ExtraDataList_ForEachDroppedItem(ContainerScanFunctor_140a9ee00(a_container, found));
    return found;
}

bool& CachedQuickContainerCalc_140a9ee00::BSTCachedCalculation_op_call_31()
{
    if (!cached) {
        value = HasQuickItems(*BSTCachedCalculation_op_call(source));
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a9ee00

// @f4 0x140a9ee60
// BSTCachedCalculation<<lambda_9dd40702ab64d94a2bf9bbe3db929d55> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9ee70 {
extern "C" void* BSTCachedCalculation_op_call(void* self);
extern "C" int HUDQuickContainerDataModel_CalculateMode(void* self, void* key);

extern "C" void* BSTCachedCalculation_op_call_32(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (p[4] == 0) {
        void* result = BSTCachedCalculation_op_call(*reinterpret_cast<void**>(p + 0x10));
        int value = HUDQuickContainerDataModel_CalculateMode(*reinterpret_cast<void**>(p + 8), *reinterpret_cast<void**>(result));
        *reinterpret_cast<int*>(p) = value;
        if (p[4] == 0) {
            p[4] = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a9ee70

// @f4 0x140a9eeb0
// BSTCachedCalculation<<lambda_a98a829f5d2c1021ed143857cb00cca7> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9eec0 {
extern "C" uint32_t lambda_4b60d288_op_call(void* self, uint32_t* out);

struct Cls_140a9eec0 {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    void* unk08;
};

extern "C" Cls_140a9eec0* BSTCachedCalculation_op_call_33(Cls_140a9eec0* self)
{
    if (self->unk04 == 0) {
        uint32_t val;
        lambda_4b60d288_op_call(self->unk08, &val);
        uint32_t v = val;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        bool flag = (self->unk04 == 0);
        self->unk00 = v;
        if (flag) {
            self->unk04 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a9eec0

// @f4 0x140a9ef20
// BSTCachedCalculation<<lambda_af2669b5e089136cc35272d88343fea2> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9ef30 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_34();
};

uint8_t lambda_af2669b5_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_34()
{
    if (!ready) {
        value = lambda_af2669b5_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9ef30

// @f4 0x140a9ef60
// BSTCachedCalculation<<lambda_b0e581fc9530f97700f72782e96af40b> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9ef70 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_35();
};

uint8_t lambda_b0e581fc_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_35()
{
    if (!ready) {
        value = lambda_b0e581fc_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9ef70

// @f4 0x140a9efa0
// BSTCachedCalculation<<lambda_b11b1b1d11b753ddabc9687a2ea81bb8> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9efb0 {
struct FixedName
{
    const char* data;

    const char* c_str() const { return data ? data : ""; }
};

struct NameSource;

const FixedName& BSTCachedCalculation_op_call_4(NameSource* source);

// Value plus an engaged flag: assignment overwrites an engaged value, otherwise constructs it and sets the flag.
template <class T>
struct Optional
{
    T value;
    bool engaged;

    Optional& operator=(const T& other)
    {
        if (engaged)
            value = other;
        else
        {
            value = other;
            engaged = true;
        }
        return *this;
    }
};

// Name fetched from its source on first use and kept.
struct CachedName
{
    Optional<const char*> name;
    NameSource* source;

    CachedName* BSTCachedCalculation_op_call_36();
};

CachedName* CachedName::BSTCachedCalculation_op_call_36()
{
    if (!name.engaged)
        name = BSTCachedCalculation_op_call_4(source).c_str();
    return this;
}
}   // namespace f4m_140a9efb0

// @f4 0x140a9eff0
// BSTCachedCalculation<<lambda_b56a7b69effa2d5a07db6a9841781796> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f000 {
// src: reasoned name. The record the lookup returns; its byte at +0xb2 is cached.
struct CachedByteSourceRecordb2 {
    char unk00[0xb2];
    uint8_t value;   // b2
};

class CachedByteKey;

CachedByteSourceRecordb2* BSTCachedCalculation_op_call_2(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_op_call_37(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_op_call_2(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140a9f000

// @f4 0x140a9f030
// BSTCachedCalculation<<lambda_b5a70c2fe226e064e7bcbb89b13326fb> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f040 {
extern "C" void QuickContainerStateData_ctor(void* self, const void* other);
extern "C" void QuickContainerStateData_op_assign(void* self, const void* other);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTArray_dtor_14(void* self);

struct Cls_140a9f040 {
    uint8_t unk00[0xb8];
    uint8_t unk_b8;
    uint8_t unk_b9[7];
    void* unk_c0;
};

extern "C" void* BSTCachedCalculation_op_call_2(Cls_140a9f040* self)
{
    if (self->unk_b8 == 0) {
        uint8_t buf[0xc0];
        QuickContainerStateData_ctor(buf, reinterpret_cast<uint8_t*>(self->unk_c0) + 0x48);
        if (self->unk_b8 != 0) {
            QuickContainerStateData_op_assign(self, buf);
        } else {
            QuickContainerStateData_ctor(self, buf);
            self->unk_b8 = 1;
        }
        BSFixedStringCS_dtor(buf + 0xa0);
        BSFixedString_dtor(buf + 0x98);
        BSFixedStringCS_dtor(buf + 0x90);
        BSTArray_dtor_14(buf);
    }
    return self;
}
}   // namespace f4m_140a9f040

// @f4 0x140a9f0c0
// BSTCachedCalculation<<lambda_c31f32b312da455b7b0ad503990115d0> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f0d0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_38();
};

uint8_t lambda_c31f32b3_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_38()
{
    if (!ready) {
        value = lambda_c31f32b3_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f0d0

// @f4 0x140a9f100
// BSTCachedCalculation<<lambda_ceaaa464ce59300213030e2cc19335c0> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f110 {
class CachedByteKey;

uint8_t lambda_7523a3a4_op_call(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByteV* BSTCachedCalculation_op_call_39(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, lambda_7523a3a4_op_call(cache->key));
    }
    return cache;
}
}   // namespace f4m_140a9f110

// @f4 0x140a9f140
// BSTCachedCalculation<<lambda_d010c3386b2efab8ac6e32fb56b41b26> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f150 {
class LazySource;

// src: reasoned name. The object found through the slot: its flags word at +0x10.
struct SlotFlags {
    char unk00[0x10];
    uint32_t flags;  // 10
};

void* const* BSTCachedCalculation_op_call_5(LazySource* source);  // the slot for the source

// src: reasoned name. A bool computed on first use from the source held at +8.
struct LazySlotBit {
    bool value;           // 00
    bool present;         // 01
    char unk02[6];
    LazySource* source;   // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazySlotBit* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads bit 23 of the found object's flags the first
// time and returns the cache.
LazySlotBit* BSTCachedCalculation_op_call_40(LazySlotBit* cache)
{
    if (!cache->present) {
        AssignCached(cache, (static_cast<SlotFlags*>(*BSTCachedCalculation_op_call_5(cache->source))->flags >> 23) & 1);
    }
    return cache;
}
}   // namespace f4m_140a9f150

// @f4 0x140a9f1b0
// BSTCachedCalculation<<lambda_d5b6c110d88948892be712b2b4fa3a5c> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f1c0 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x88.
struct CacheRecord_88 {
    char unk00[0x88];
    uint32_t field;  // 88
};

CacheRecord_88* BSTCachedCalculation_op_call_2(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_88 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_88* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_88* BSTCachedCalculation_op_call_41(CachedFieldU32_88* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_op_call_2(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140a9f1c0

// @f4 0x140a9f1f0
// BSTCachedCalculation<<lambda_d65899276d8088e205b86681a6baceb8> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f200 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_42();
};

uint8_t lambda_d6589927_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_42()
{
    if (!ready) {
        value = lambda_d6589927_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f200

// @f4 0x140a9f250
// BSTCachedCalculation<<lambda_db61711d54a53af7eec081e445ab3e79> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f260 {
struct Object;
struct Type1_10;
struct Result0;
struct Local8;

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7];
	Type1_10* p10;
};

struct Type1_10
{
	unsigned int u0;
	unsigned char u4;
	char pad05[0x3];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Result0
{
	unsigned __int64 u0;
};

struct Local8
{
	char pad00[0x8];
};

Result0* BSTCachedCalculation_op_call(unsigned __int64);
unsigned int HUDQuickContainerDataModel_CalculateMode(unsigned __int64, unsigned __int64);
unsigned __int64 GetAButtonText_f(unsigned int);
void BSFixedStringCS_ctor(void*, unsigned __int64);
void BSFixedStringCS_op_assign_2(Object*, void*);
void BSFixedStringCS_dtor(void*);
void BSFixedStringCS_ctor_2(Object*, void*);

Object* BSTCachedCalculation_op_call_43(Object* apThis)
{
	Local8 kLocal8;
	if (!apThis->u8)
	{
	Type1_10* v0 = apThis->p10;
	if (!v0->u4)
	{
	Result0* r0 = BSTCachedCalculation_op_call(v0->u10);
	unsigned int r1 = HUDQuickContainerDataModel_CalculateMode(v0->u8, r0->u0);
	v0->u0 = (unsigned int)r1;
	if (!v0->u4)
	{
	v0->u4 = 1;
	}
	}
	unsigned __int64 r2 = GetAButtonText_f(v0->u0);
	BSFixedStringCS_ctor(&kLocal8, r2);
	if (apThis->u8)
	{
	BSFixedStringCS_op_assign_2(apThis, &kLocal8);
	BSFixedStringCS_dtor(&kLocal8);
	return apThis;
	}
	BSFixedStringCS_ctor_2(apThis, &kLocal8);
	apThis->u8 = 1;
	BSFixedStringCS_dtor(&kLocal8);
	}
	return apThis;
}
}   // namespace f4m_140a9f260

// @f4 0x140a9f2f0
// BSTCachedCalculation<<lambda_e3098e7f731784d3c4ccc30c70878a0d> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f300 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_44();
};

uint8_t lambda_e3098e7f_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_44()
{
    if (!ready) {
        value = lambda_e3098e7f_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f300

// @f4 0x140a9f330
// BSTCachedCalculation<<lambda_e659b7110c1769d5847a9e0dd511195a> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f340 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_45();
};

uint8_t lambda_e659b711_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_45()
{
    if (!ready) {
        value = lambda_e659b711_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f340

// @f4 0x140a9f370
// BSTCachedCalculation<<lambda_ed4f5924dfd3ea63ec9e8a79992ab3f4> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f380 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_46();
};

uint8_t lambda_ed4f5924_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_46()
{
    if (!ready) {
        value = lambda_ed4f5924_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f380

// @f4 0x140a9f3b0
// BSTCachedCalculation<<lambda_edeabe2bff99d74d7eca467979348bd3> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f3c0 {
// addr: 0x140a9f3c0
// src: PC_PDB_2019 0x140a9f3c0
// src: reasoned from disassembly
class TBO_InstanceData;
struct ExtraDataListBase_140a9f3c0 { char pad[8]; };
class ExtraDataList : public ExtraDataListBase_140a9f3c0 { public: TBO_InstanceData* GetInstanceData() const; };
struct Sub_140a9f3c0 { virtual void v0(); virtual bool Check(void* a, TBO_InstanceData* b); };
struct Obj_140a9f3c0 { char pad[0x50]; Sub_140a9f3c0 sub; char pad2[0xA8]; ExtraDataList* extra; };
struct Cache_140a9f3c0 { bool value; bool valid; Obj_140a9f3c0** a; void** b; };
bool* BSTCachedCalculation_op_call_47(Cache_140a9f3c0* self)
{
    if (!self->valid) {
        auto calc = [](Cache_140a9f3c0* c) -> bool {
            if (*c->a && *c->b) {
                TBO_InstanceData* inst = (*c->a)->extra->GetInstanceData();
                if ((*c->a)->sub.Check(*c->b, inst))
                    return true;
            }
            return false;
        };
        self->value = calc(self);
        if (!self->valid)
            self->valid = true;
    }
    return &self->value;
}
}   // namespace f4m_140a9f3c0

// @f4 0x140a9f430
// BSTCachedCalculation<<lambda_f3285d063ef72f40b3b2c7e40a4ff0a1> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f440 {
// Lazily evaluated flag: on first use, true when the manager (pPlayer) has a current entry and does not report
// the item's key (BSTCachedCalculation_op_call_5 of +8) via PlayerCharacter_CloseEnoughForPlayerToActivate; the result is cached. Real names unknown.

struct Manager140a9f440;
extern Manager140a9f440* pPlayer;
void* PlayerCharacter_GetActorDoingPlayerCommand(Manager140a9f440* manager);
bool PlayerCharacter_CloseEnoughForPlayerToActivate(Manager140a9f440* manager, void* key);

struct Item140a9f440;
void** BSTCachedCalculation_op_call_5(Item140a9f440* item);

struct LazyFlag140a9f440
{
    LazyFlag140a9f440& Evaluate();
    bool Compute() const
    {
        if (PlayerCharacter_GetActorDoingPlayerCommand(pPlayer) && !PlayerCharacter_CloseEnoughForPlayerToActivate(pPlayer, *BSTCachedCalculation_op_call_5(item)))
            return true;
        return false;
    }

    bool value;             // 00
    bool evaluated;         // 01
    Item140a9f440* item;    // 08
};

LazyFlag140a9f440& LazyFlag140a9f440::Evaluate()
{
    if (!evaluated) {
        value = Compute();
        if (!evaluated)
            evaluated = true;
    }
    return *this;
}
}   // namespace f4m_140a9f440

// @f4 0x140a9f490
// BSTCachedCalculation<<lambda_f37007fb35cded416410319f8be137b6> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f4a0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_48();
};

uint8_t lambda_f37007fb_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_48()
{
    if (!ready) {
        value = lambda_f37007fb_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f4a0

// @f4 0x140a9f520
// BSTCachedCalculation<<lambda_f59d514123139a09d1879ccdb436b9da> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f530 {
class LazySource;
class LazyGlobalOwner;
extern LazyGlobalOwner* DAT_1458d0780;  // the object asked

bool BSInputEnableManager_UserEventEnabled(LazyGlobalOwner* owner, uint32_t which);  // the test

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b {
    bool value;  // 00
    bool present;  // 1
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b* BSTCachedCalculation_op_call_49(LazyFlag_1_b* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 12));
    }
    return cache;
}
}   // namespace f4m_140a9f530

// @f4 0x140a9f560
// BSTCachedCalculation<<lambda_f7e23cd07eb9714fef8b5041b08eccbc> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f570 {
// src: reasoned name. The global object asked (virtual slot 254).
class FlagSource254 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual void UnkB2();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void UnkB7();
    virtual void UnkB8();
    virtual void UnkB9();
    virtual void UnkBA();
    virtual void UnkBB();
    virtual void UnkBC();
    virtual void UnkBD();
    virtual void UnkBE();
    virtual void UnkBF();
    virtual void UnkC0();
    virtual void UnkC1();
    virtual void UnkC2();
    virtual void UnkC3();
    virtual void UnkC4();
    virtual void UnkC5();
    virtual void UnkC6();
    virtual void UnkC7();
    virtual void UnkC8();
    virtual void UnkC9();
    virtual void UnkCA();
    virtual void UnkCB();
    virtual void UnkCC();
    virtual void UnkCD();
    virtual void UnkCE();
    virtual void UnkCF();
    virtual void UnkD0();
    virtual void UnkD1();
    virtual void UnkD2();
    virtual void UnkD3();
    virtual void UnkD4();
    virtual void UnkD5();
    virtual void UnkD6();
    virtual void UnkD7();
    virtual void UnkD8();
    virtual void UnkD9();
    virtual void UnkDA();
    virtual void UnkDB();
    virtual void UnkDC();
    virtual void UnkDD();
    virtual void UnkDE();
    virtual void UnkDF();
    virtual void UnkE0();
    virtual void UnkE1();
    virtual void UnkE2();
    virtual void UnkE3();
    virtual void UnkE4();
    virtual void UnkE5();
    virtual void UnkE6();
    virtual void UnkE7();
    virtual void UnkE8();
    virtual void UnkE9();
    virtual void UnkEA();
    virtual void UnkEB();
    virtual void UnkEC();
    virtual void UnkED();
    virtual void UnkEE();
    virtual void UnkEF();
    virtual void UnkF0();
    virtual void UnkF1();
    virtual void UnkF2();
    virtual void UnkF3();
    virtual void UnkF4();
    virtual void UnkF5();
    virtual void UnkF6();
    virtual void UnkF7();
    virtual void UnkF8();
    virtual void UnkF9();
    virtual void UnkFA();
    virtual void UnkFB();
    virtual void UnkFC();
    virtual void UnkFD();
    virtual bool GetFlag();  // FE (reasoned name)
};

extern FlagSource254* pPlayer;  // the object asked

// src: reasoned name. A bool computed on first use.
struct LazyFlagGlobal {
    bool value;    // 00
    bool present;  // 01
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlagGlobal* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Asks the global object the first time and returns the
// cache.
LazyFlagGlobal* BSTCachedCalculation_op_call_50(LazyFlagGlobal* cache)
{
    if (!cache->present) {
        AssignCached(cache, pPlayer->GetFlag());
    }
    return cache;
}
}   // namespace f4m_140a9f570

// @f4 0x140a9f5a0
// BSTCachedCalculation<<lambda_fd9b4f0cb691fa1011a772ef8bd80d29> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f5b0 {
extern "C" uint32_t lambda_9da4e5f4_op_call(void* self, uint32_t* out);

struct Cls_140a9eec0 {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    void* unk08;
};

extern "C" Cls_140a9eec0* BSTCachedCalculation_op_call_51(Cls_140a9eec0* self)
{
    if (self->unk04 == 0) {
        uint32_t val;
        lambda_9da4e5f4_op_call(self->unk08, &val);
        uint32_t v = val;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        bool flag = (self->unk04 == 0);
        self->unk00 = v;
        if (flag) {
            self->unk04 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140a9f5b0

// @f4 0x140a9f5e0
// BSTCachedCalculation<<lambda_fe182d9de1d09ef0bc25aeb21a9db7b0> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f5f0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_52();
};

uint8_t lambda_fe182d9d_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_52()
{
    if (!ready) {
        value = lambda_fe182d9d_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140a9f5f0

// @f4 0x140a9f620
// BSTCachedCalculation<<lambda_fe8ac9a1ca2120f2acf2b495f28fcab8> >::operator()   bstcachedcalculation.h:54
namespace f4m_140a9f630 {
class CachedByteKey;

uint8_t HUDQuickContainerDataModel_GetPipboyActive(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByteV* BSTCachedCalculation_op_call_53(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, HUDQuickContainerDataModel_GetPipboyActive(cache->key));
    }
    return cache;
}
}   // namespace f4m_140a9f630

// @f4 0x140a9f680
// `anonymous namespace'::HealthiestBatteryCollector::operator()   hudquickcontainerdatamodel.cpp:322
namespace f4m_140a9f690 {
extern "C" void BGSInventoryItem_ForEachStack(void* a, void* b);

struct Cls_140a9f690 {
    uint8_t unk00[0x10];
    void* unk10;
    float unk18;
    uint32_t unk1c;
};

extern "C" uint32_t HealthiestBatteryCollector_op_call(Cls_140a9f690* self, void* arg)
{
    self->unk10 = arg;
    self->unk1c = 0;
    BGSInventoryItem_ForEachStack(arg, self);
    return 100.0f > self->unk18;
}
}   // namespace f4m_140a9f690

// @f4 0x140a9f6c0
// `anonymous namespace'::HealthiestBatteryCollector::operator()   hudquickcontainerdatamodel.cpp:333
namespace f4m_140a9f6d0 {
uint64_t PowerArmor_IsPowerArmorBattery(uint64_t);
float ExtraDataList_GetHealthPerc(uint64_t);

extern float DAT_14372a848;

uint64_t HealthiestBatteryCollector_op_call_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101);
    const uint64_t callResult231 = PowerArmor_IsPowerArmorBattery(value201);
    if (!(static_cast<uint8_t>(callResult231) == 0)) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg2 + 0x18);
        const float callResult361 = ExtraDataList_GetHealthPerc(value321);
        if (callResult361 >= _mm_cvtss_f32(_mm_setzero_ps())) {
            const float value571 = *reinterpret_cast<const float*>(arg1 + 0x18);
            if (!(!(callResult361 > value571))) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value631);
                const uint32_t value701 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1c);
                *reinterpret_cast<float*>(arg1 + 0x18) = callResult361;
                *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value701;
                *reinterpret_cast<uint64_t*>(arg1) = value671;
            }
        } else {
            const float value491 = DAT_14372a848;
            const float value571 = *reinterpret_cast<const float*>(arg1 + 0x18);
            if (!(!(value491 > value571))) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value631);
                const uint32_t value701 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1c);
                *reinterpret_cast<float*>(arg1 + 0x18) = value491;
                *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value701;
                *reinterpret_cast<uint64_t*>(arg1) = value671;
            }
        }
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x1c) + 1);
    const float value871 = DAT_14372a848;
    const float value971 = *reinterpret_cast<const float*>(arg1 + 0x18);
    return static_cast<uint8_t>(value871 > value971);
}
}   // namespace f4m_140a9f6d0

// @f4 0x140aa0160
// HUDQuickContainerDataModel::`scalar deleting destructor'
namespace f4m_140aa0170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDQuickContainerDataModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDQuickContainerDataModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDQuickContainerDataModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140aa0170

// @f4 0x140aa08c0
// InventoryUserUIInterfaceEntry::AddStackID   inventoryuseruiinterface.h:74
namespace f4m_140aa08d0 {
// BSTArrayBase::InsertUninitialized, bound by address (the shared BSTArrayBase does not declare it yet).
struct BSTArrayBaseInsert : BSTArrayBase {
    bool BSTArrayBase_InsertUninitialized(const IAllocatorFunctor& arFunctor, void* apBuffer, unsigned int auiAllocSize, unsigned int auiIndex,
                       unsigned int auiElemSize) throw();
};

template <unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[N];
    } storage;
    void* GetData() { return (capacity & 0x80000000u) ? storage.local : storage.heap; }
    unsigned int GetCapacity() const { return capacity & 0x7fffffffu; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBaseInsert {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(this->GetData())[i]; }
    void Insert(unsigned int auiIndex, const T& arValue) {
        if (BSTArrayBase_InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->GetData(), this->GetCapacity(), auiIndex, sizeof(T)))
            new (&static_cast<T*>(this->GetData())[auiIndex]) T(arValue);
    }
};

template <class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

template <class T, class Allocator>
__forceinline unsigned int BinarySearch(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int index = ~0u;
    bool bFound = false;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned int>(middle)];
            if (!(arValue > element)) {
                if (element > arValue) {
                    high = middle - 1;
                } else {
                    index = middle;
                    bFound = true;
                }
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    return bFound ? index : ~0u;
}

template <class T, class Allocator>
__forceinline unsigned int SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int index = ~0u;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned int>(middle)];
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
        arArray.Insert(index, arValue);
    return index;
}

namespace InventoryInterface {
struct Handle {
    unsigned int id;
};
}

class InventoryUserUIInterfaceEntry {
public:
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
    void AddStackID(unsigned int auiStackID);
};

// src: PC_PDB_2019 0x140aa08d0
void InventoryUserUIInterfaceEntry::AddStackID(unsigned int auiStackID)
{
    unsigned short usStackID = static_cast<unsigned short>(auiStackID);
    if (BinarySearch(usStackIndexA, usStackID) == ~0u)
        SortedInsert(usStackIndexA, usStackID);
}
}   // namespace f4m_140aa08d0

// @f4 0x140aa46d0
// UserEvents::QQCOpenTransferMenu   usereventdefines.h:161
namespace f4m_140aa46e0 {
extern int DAT_145a65ad8;
extern unsigned char DAT_145a65ad0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQCOpenTransferMenu_2_destroy_QCOpenTransferMenuStr();

void* UserEvents_QQCOpenTransferMenu()
{
    if ((DAT_145a65ad8 & 1) == 0)
    {
        DAT_145a65ad8 = DAT_145a65ad8 | 1;
        BSFixedString_ctor(DAT_145a65ad0, "QCOpenTransferMenu");
        atexit_f(QQCOpenTransferMenu_2_destroy_QCOpenTransferMenuStr);
    }
    return DAT_145a65ad0;
}
}   // namespace f4m_140aa46e0

// @f4 0x140aa4730
// UserEvents::QQCTakeItem   usereventdefines.h:162
namespace f4m_140aa4740 {
extern int DAT_145a65ae8;
extern unsigned char DAT_145a65ae0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQCTakeItem_2_destroy_QCTakeItemStr();

void* UserEvents_QQCTakeItem()
{
    if ((DAT_145a65ae8 & 1) == 0)
    {
        DAT_145a65ae8 = DAT_145a65ae8 | 1;
        BSFixedString_ctor(DAT_145a65ae0, "QCTakeItem");
        atexit_f(QQCTakeItem_2_destroy_QCTakeItemStr);
    }
    return DAT_145a65ae0;
}
}   // namespace f4m_140aa4740

// @f4 0x140aa4790
// UserEvents::QQuickContainerDown   usereventdefines.h:159
namespace f4m_140aa47a0 {
extern int DAT_145a65ab8;
extern unsigned char DAT_145a65ab0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickContainerDown_2_destroy_QuickContainerDownStr();

void* UserEvents_QQuickContainerDown()
{
    if ((DAT_145a65ab8 & 1) == 0)
    {
        DAT_145a65ab8 = DAT_145a65ab8 | 1;
        BSFixedString_ctor(DAT_145a65ab0, "QuickContainerDown");
        atexit_f(QQuickContainerDown_2_destroy_QuickContainerDownStr);
    }
    return DAT_145a65ab0;
}
}   // namespace f4m_140aa47a0

// @f4 0x140aa47f0
// UserEvents::QQuickContainerPerk   usereventdefines.h:163
namespace f4m_140aa4800 {
extern int DAT_145a65af8;
extern unsigned char DAT_145a65af0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickContainerPerk_2_destroy_QuickContainerPerkStr();

void* UserEvents_QQuickContainerPerk()
{
    if ((DAT_145a65af8 & 1) == 0)
    {
        DAT_145a65af8 = DAT_145a65af8 | 1;
        BSFixedString_ctor(DAT_145a65af0, "QuickContainerPerk");
        atexit_f(QQuickContainerPerk_2_destroy_QuickContainerPerkStr);
    }
    return DAT_145a65af0;
}
}   // namespace f4m_140aa4800

// @f4 0x140aa4850
// UserEvents::QQuickContainerUp   usereventdefines.h:160
namespace f4m_140aa4860 {
extern int DAT_145a65ac8;
extern unsigned char DAT_145a65ac0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickContainerUp_2_destroy_QuickContainerUpStr();

void* UserEvents_QQuickContainerUp()
{
    if ((DAT_145a65ac8 & 1) == 0)
    {
        DAT_145a65ac8 = DAT_145a65ac8 | 1;
        BSFixedString_ctor(DAT_145a65ac0, "QuickContainerUp");
        atexit_f(QQuickContainerUp_2_destroy_QuickContainerUpStr);
    }
    return DAT_145a65ac0;
}
}   // namespace f4m_140aa4860

// @f4 0x142a80ab0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a80ac0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a80ac0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a80ac0

// @f4 0x142a80b40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a80b50 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_5;

void init_MaxKeyValue_5()
{
    atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a80b50

// @f4 0x142a80b50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a80b60 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_6;

void init_MaxKeyValue_6()
{
    atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a80b60

// @f4 0x142a80bb0
// `anonymous namespace'::`dynamic initializer for 'craft_SC''   hudquickcontainerdatamodel.cpp:209
namespace f4m_142a80bc0 {
struct BSFixedString;
extern BSFixedString craft_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_craft_SC();
int atexit_f(void (*function)());

// Builds the global "$CRAFT" string and schedules its release.  src: STRING "$CRAFT"
int init_craft_SC()
{
    BSFixedStringCS_ctor_3(&craft_SC_f, "$CRAFT");
    return atexit_f(destroy_craft_SC);
}
}   // namespace f4m_142a80bc0

// @f4 0x142a80be0
// `anonymous namespace'::`dynamic initializer for 'enter_SC''   hudquickcontainerdatamodel.cpp:206
namespace f4m_142a80bf0 {
struct BSFixedString;
extern BSFixedString enter_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_enter_SC();
int atexit_f(void (*function)());

// Builds the global "$ENTER" string and schedules its release.  src: STRING "$ENTER"
int init_enter_SC()
{
    BSFixedStringCS_ctor_3(&enter_SC_f, "$ENTER");
    return atexit_f(destroy_enter_SC);
}
}   // namespace f4m_142a80bf0

// @f4 0x142a80c10
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a80c20 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a80c20

// @f4 0x142a80c90
// `anonymous namespace'::`dynamic initializer for 'steal_SC''   hudquickcontainerdatamodel.cpp:210
namespace f4m_142a80ca0 {
struct BSFixedString;
extern BSFixedString steal_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_steal_SC();
int atexit_f(void (*function)());

// Builds the global "$STEAL" string and schedules its release.  src: STRING "$STEAL"
int init_steal_SC()
{
    BSFixedStringCS_ctor_3(&steal_SC_f, "$STEAL");
    return atexit_f(destroy_steal_SC);
}
}   // namespace f4m_142a80ca0

// @f4 0x142a80cc0
// `anonymous namespace'::`dynamic initializer for 'take_SC''   hudquickcontainerdatamodel.cpp:205
namespace f4m_142a80cd0 {
struct BSFixedString;
extern BSFixedString take_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_take_SC();
int atexit_f(void (*function)());

// Builds the global "$TAKE" string and schedules its release.  src: STRING "$TAKE"
int init_take_SC()
{
    BSFixedStringCS_ctor_3(&take_SC_f, "$TAKE");
    return atexit_f(destroy_take_SC);
}
}   // namespace f4m_142a80cd0

// @f4 0x142a80cf0
// `anonymous namespace'::`dynamic initializer for 'talk_SC''   hudquickcontainerdatamodel.cpp:207
namespace f4m_142a80d00 {
struct BSFixedString;
extern BSFixedString talk_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_talk_SC();
int atexit_f(void (*function)());

// Builds the global "$TALK" string and schedules its release.  src: STRING "$TALK"
int init_talk_SC()
{
    BSFixedStringCS_ctor_3(&talk_SC_f, "$TALK");
    return atexit_f(destroy_talk_SC);
}
}   // namespace f4m_142a80d00

// @f4 0x142a80d80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a80d90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a65aa4;
extern float DAT_145a65aa8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a65aa4 = fBS2HkScaleSC_f;
    DAT_145a65aa8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a80d90

// @f4 0x142a80db0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a80dc0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a65a94;
extern float DAT_145a65a98;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a65a94 = fHk2BSScaleSC;
    DAT_145a65a98 = fHk2BSScaleSC;
}
}   // namespace f4m_142a80dc0

// @f4 0x142a80de0
// `anonymous namespace'::`dynamic initializer for 'workshop_SC''   hudquickcontainerdatamodel.cpp:208
namespace f4m_142a80df0 {
struct BSFixedString;
extern BSFixedString workshop_SC_f;
void BSFixedStringCS_ctor_3(BSFixedString* string, const char* text);
void destroy_workshop_SC();
int atexit_f(void (*function)());

// Builds the global "$WORKSHOP" string and schedules its release.  src: STRING "$WORKSHOP"
int init_workshop_SC()
{
    BSFixedStringCS_ctor_3(&workshop_SC_f, "$WORKSHOP");
    return atexit_f(destroy_workshop_SC);
}
}   // namespace f4m_142a80df0

// @f4 0x142bcab20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcab30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bcab30

// @f4 0x142bcab30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bcab40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bcab40

// @f4 0x142bcab40
// `UserEvents::QQCOpenTransferMenu'::`2'::`dynamic atexit destructor for 'QCOpenTransferMenuStr''
namespace f4m_142bcab50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65ad0;
void BSFixedString_dtor(void *object);

void QQCOpenTransferMenu_2_destroy_QCOpenTransferMenuStr() { BSFixedString_dtor(&DAT_145a65ad0); }
}   // namespace f4m_142bcab50

// @f4 0x142bcab50
// `UserEvents::QQCTakeItem'::`2'::`dynamic atexit destructor for 'QCTakeItemStr''
namespace f4m_142bcab60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65ae0;
void BSFixedString_dtor(void *object);

void QQCTakeItem_2_destroy_QCTakeItemStr() { BSFixedString_dtor(&DAT_145a65ae0); }
}   // namespace f4m_142bcab60

// @f4 0x142bcab60
// `UserEvents::QQuickContainerDown'::`2'::`dynamic atexit destructor for 'QuickContainerDownStr''
namespace f4m_142bcab70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65ab0;
void BSFixedString_dtor(void *object);

void QQuickContainerDown_2_destroy_QuickContainerDownStr() { BSFixedString_dtor(&DAT_145a65ab0); }
}   // namespace f4m_142bcab70

// @f4 0x142bcab70
// `UserEvents::QQuickContainerPerk'::`2'::`dynamic atexit destructor for 'QuickContainerPerkStr''
namespace f4m_142bcab80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65af0;
void BSFixedString_dtor(void *object);

void QQuickContainerPerk_2_destroy_QuickContainerPerkStr() { BSFixedString_dtor(&DAT_145a65af0); }
}   // namespace f4m_142bcab80

// @f4 0x142bcab80
// `UserEvents::QQuickContainerUp'::`2'::`dynamic atexit destructor for 'QuickContainerUpStr''
namespace f4m_142bcab90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a65ac0;
void BSFixedString_dtor(void *object);

void QQuickContainerUp_2_destroy_QuickContainerUpStr() { BSFixedString_dtor(&DAT_145a65ac0); }
}   // namespace f4m_142bcab90

// @f4 0x142bcab90
// `anonymous namespace'::`dynamic atexit destructor for 'craft_SC''
namespace f4m_142bcaba0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char craft_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_craft_SC() { BSFixedStringCS_dtor(&craft_SC_f); }
}   // namespace f4m_142bcaba0

// @f4 0x142bcaba0
// `anonymous namespace'::`dynamic atexit destructor for 'enter_SC''
namespace f4m_142bcabb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char enter_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_enter_SC() { BSFixedStringCS_dtor(&enter_SC_f); }
}   // namespace f4m_142bcabb0

// @f4 0x142bcabb0
// `anonymous namespace'::`dynamic atexit destructor for 'steal_SC''
namespace f4m_142bcabc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char steal_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_steal_SC() { BSFixedStringCS_dtor(&steal_SC_f); }
}   // namespace f4m_142bcabc0

// @f4 0x142bcabc0
// `anonymous namespace'::`dynamic atexit destructor for 'take_SC''
namespace f4m_142bcabd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char take_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_take_SC() { BSFixedStringCS_dtor(&take_SC_f); }
}   // namespace f4m_142bcabd0

// @f4 0x142bcabd0
// `anonymous namespace'::`dynamic atexit destructor for 'talk_SC''
namespace f4m_142bcabe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char talk_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_talk_SC() { BSFixedStringCS_dtor(&talk_SC_f); }
}   // namespace f4m_142bcabe0

// @f4 0x142bcac20
// `anonymous namespace'::`dynamic atexit destructor for 'workshop_SC''
namespace f4m_142bcac30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char workshop_SC_f;
void BSFixedStringCS_dtor(void *object);

void destroy_workshop_SC() { BSFixedStringCS_dtor(&workshop_SC_f); }
}   // namespace f4m_142bcac30
