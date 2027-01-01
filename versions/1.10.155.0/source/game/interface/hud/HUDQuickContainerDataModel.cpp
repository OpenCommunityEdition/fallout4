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

// @f4 0x140a8f820
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a8f830 {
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
}   // namespace f4m_140a8f830

// @f4 0x140a8f870
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a8f880 {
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
}   // namespace f4m_140a8f880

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

// @f4 0x140a95b00
// <lambda_af38984a8d3fee08e10144e94f9e2913>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a95b10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_af38984a_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a95b10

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

// @f4 0x140a95c00
// <lambda_a15344ecca9e4b65feca7f9f51844923>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a95c10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a15344ec_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a95c10

// @f4 0x140a95c80
// <lambda_75442c76f0bf34596a93bed3c9259b19>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a95c90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_75442c76_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_4(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a95c90

// @f4 0x140a95d00
// <lambda_f73edb67ad1004cd9b4856c2907753f9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a95d10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_f73edb67_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_5(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a95d10

// @f4 0x140a95d90
// <lambda_e7be69d2790d560a8e3de1b0a1f264b9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a95da0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a95da0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a95da0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a95da0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140a95da0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_e7be69d2_op_call(void* context, Entry140a95da0** item)
{
    EntryManager140a95da0* manager = DAT_1438ccfd0;
    Entry140a95da0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a95da0

// @f4 0x140a95de0
// <lambda_e7be69d2790d560a8e3de1b0a1f264b9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a95df0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e7be69d2(ManagedObject* const& object)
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
}   // namespace f4m_140a95df0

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

// @f4 0x140a95eb0
// <lambda_77a6e7efb91a3aa05cf91c87df2ad339>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a95ec0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a95ec0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a95ec0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a95ec0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140a95ec0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_77a6e7ef_op_call(void* context, Entry140a95ec0** item)
{
    EntryManager140a95ec0* manager = DAT_1458cd0a0;
    Entry140a95ec0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a95ec0

// @f4 0x140a95f00
// <lambda_77a6e7efb91a3aa05cf91c87df2ad339>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a95f10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_77a6e7ef(ManagedObject* const& object)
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
}   // namespace f4m_140a95f10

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

// @f4 0x140a95fb0
// <lambda_c05f8b97c8a2a43fcebaeb9e1a11855a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a95fc0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_c05f8b97_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140a95fc0

// @f4 0x140a95fd0
// <lambda_c05f8b97c8a2a43fcebaeb9e1a11855a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a95fe0 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_c05f8b97(void* object) {
    BSResource_EntryDB_Force_3(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_140a95fe0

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

// @f4 0x140a96b10
// ConditionalSetValue<BSTValueEventSource<QuickContainerStateEvent> >   bstoptional.h:48
namespace f4m_140a96b20 {
void BSTValueEventSource_SetValue(void* first, void* second, uint32_t mode);  // the mode-0 step
bool BSTValueEventSource_SetValueIfDifferent(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140aa5f10 and succeeds; other modes go to 0x140aa60e0.
bool ConditionalSetValue_f(void* first, void* second, uint32_t mode)
{
    if (mode == 0) {
        BSTValueEventSource_SetValue(first, second, mode);
        return true;
    }
    return BSTValueEventSource_SetValueIfDifferent(first, second, mode);
}
}   // namespace f4m_140a96b20

// @f4 0x140a97270
// BSTArray<BSTEventSink<IsPipboyActiveEvent> *,BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<IsPipboyActiveEvent> * const &>   bstarray.inl:1352
namespace f4m_140a97280 {
// src: reasoned name. A pointer-sized item stored in a BSTArray block.
struct PointerSlotItem {
    void* value;
};

// src: reasoned name. An array whose block is at +0.
struct PointerSlotArray {
    PointerSlotItem* data;  // 00
};

// src: reasoned name (one instance of an array template: constructs count copies of the value from the index on,
// as BSTArray does after making room).
void BSTArray_ConstructItems(PointerSlotArray* array, uint32_t index, uint32_t count, const PointerSlotItem* value)
{
    PointerSlotItem* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            new (slot) PointerSlotItem(*value);
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a97280

// @f4 0x140a972a0
// BSTArray<BSTEventSink<MenuModeChangeEvent> *,BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<MenuModeChangeEvent> * const &>   bstarray.inl:1352
namespace f4m_140a972b0 {
// src: reasoned name. A pointer-sized item stored in a BSTArray block.
struct PointerSlotItem {
    void* value;
};

// src: reasoned name. An array whose block is at +0.
struct PointerSlotArray {
    PointerSlotItem* data;  // 00
};

// src: reasoned name (one instance of an array template: constructs count copies of the value from the index on,
// as BSTArray does after making room).
void BSTArray_ConstructItems_2(PointerSlotArray* array, uint32_t index, uint32_t count, const PointerSlotItem* value)
{
    PointerSlotItem* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            new (slot) PointerSlotItem(*value);
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a972b0

// @f4 0x140a972d0
// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<QuickContainerStateRequiresUpdate> * const &>   bstarray.inl:1352
namespace f4m_140a972e0 {
// src: reasoned name. A pointer-sized item stored in a BSTArray block.
struct PointerSlotItem {
    void* value;
};

// src: reasoned name. An array whose block is at +0.
struct PointerSlotArray {
    PointerSlotItem* data;  // 00
};

// src: reasoned name (one instance of an array template: constructs count copies of the value from the index on,
// as BSTArray does after making room).
void BSTArray_ConstructItems_3(PointerSlotArray* array, uint32_t index, uint32_t count, const PointerSlotItem* value)
{
    PointerSlotItem* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            new (slot) PointerSlotItem(*value);
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a972e0

// @f4 0x140a97300
// BSTArray<BSTEventSink<RolloverSuppressedEvent> *,BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<RolloverSuppressedEvent> * const &>   bstarray.inl:1352
namespace f4m_140a97310 {
// src: reasoned name. A pointer-sized item stored in a BSTArray block.
struct PointerSlotItem {
    void* value;
};

// src: reasoned name. An array whose block is at +0.
struct PointerSlotArray {
    PointerSlotItem* data;  // 00
};

// src: reasoned name (one instance of an array template: constructs count copies of the value from the index on,
// as BSTArray does after making room).
void BSTArray_ConstructItems_4(PointerSlotArray* array, uint32_t index, uint32_t count, const PointerSlotItem* value)
{
    PointerSlotItem* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            new (slot) PointerSlotItem(*value);
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a97310

// @f4 0x140a97330
// BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::ConstructItems<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> > co   bstarray.inl:1352
namespace f4m_140a97340 {
class BGSInventoryItem {
public:
    class Stack;
};
class ScrapHeap;
template<class T, unsigned N>
class BSTSmallArray {
public:
    BSTSmallArray(const BSTSmallArray&);
private:
    unsigned capacityAndFlags;
    union { T* heap; T local[N]; };
    unsigned size;
};
typedef BSTSmallArray<unsigned short, 4> StackIndices;
extern void BSTArray_ctor(StackIndices*, const StackIndices&) throw();
template<>
inline StackIndices::BSTSmallArray(const StackIndices& other) { BSTArray_ctor(this, other); }

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
};
typedef BSTTuple<const BGSInventoryItem::Stack*, StackIndices> StackEntry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x140a97340
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<StackEntry, BSScrapArrayAllocator>::ConstructItems<const StackEntry&>(
    unsigned, unsigned, const StackEntry&);
}   // namespace f4m_140a97340

// @f4 0x140a97390
// BSTArray<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >::ConstructItems<InventoryItemDisplayData const &>   bstarray.inl:1352
namespace f4m_140a973a0 {
class BSFixedStringCS {
    const char* data;
};

class InventoryItemDisplayData;
extern InventoryItemDisplayData* InventoryItemDisplayData_ctor(InventoryItemDisplayData*, const InventoryItemDisplayData&) throw();

class InventoryItemDisplayData {
public:
    InventoryItemDisplayData(const InventoryItemDisplayData& other) throw() { InventoryItemDisplayData_ctor(this, other); }
private:
    BSFixedStringCS itemName;
    unsigned itemCount;
    unsigned equipState;
    unsigned filterFlag;
    bool isLegendary;
    bool isFavorite;
    bool isTaggedForSearch;
    bool isBetterThanEquippedItem;
};

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    void* GetData() {
        return (capacity & 0x80000000u) ? local : heap;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

typedef BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> > InventoryArray;

template <>
template <>
// src: PC_PDB_2019 0x140a973a0
void InventoryArray::ConstructItems<const InventoryItemDisplayData&>(
    unsigned aiStartIndex, unsigned aiCount, const InventoryItemDisplayData& aP0)
{
    InventoryItemDisplayData* next = static_cast<InventoryItemDisplayData*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) InventoryItemDisplayData(aP0);
}
}   // namespace f4m_140a973a0

// @f4 0x140a973f0
// BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::ConstructItems<InventoryUserUIInterfaceEntry const &>   bstarray.inl:1352
namespace f4m_140a97400 {
class InventoryInterface {
public:
    struct Handle {
        unsigned id;
        void InventoryInterface_Handle_ctor(const Handle&) throw();
    };
};

struct StackIndices {
    unsigned capacity;
    union {
        unsigned char local[4];
        unsigned char* heap;
    };
    BSTArrayBase base;
    void BSTArray_CopyTo_2(StackIndices&) const throw();
};
void BSTArrayBase_ctor(BSTArrayBase*) throw();

class InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle invHandle;
    StackIndices stackIndex;
public:
    InventoryUserUIInterfaceEntry(const InventoryUserUIInterfaceEntry& entry) {
        invHandle.InventoryInterface_Handle_ctor(entry.invHandle);
        stackIndex.capacity = 0x80000000u;
        BSTArrayBase_ctor(&stackIndex.base);
        entry.stackIndex.BSTArray_CopyTo_2(stackIndex);
    }
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140a97400
void BSTArray<InventoryUserUIInterfaceEntry>::ConstructItems<const InventoryUserUIInterfaceEntry&>(
    unsigned aiStartIndex, unsigned aiCount, const InventoryUserUIInterfaceEntry& aP0)
{
    InventoryUserUIInterfaceEntry* next = static_cast<InventoryUserUIInterfaceEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) InventoryUserUIInterfaceEntry(aP0);
}
}   // namespace f4m_140a97400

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

// @f4 0x140a978a0
// Find<BSTEventSink<InvInterfaceStateChangeEvent> *,ArrayEqualFunctor<BSTEventSink<InvInterfaceStateChangeEvent> *,BSTEventSink<InvInterfaceStateChangeEvent> *>,BSTArrayHeapAllocator,BSTEventSink<InvInt   bstarrayalg.h:197
namespace f4m_140a978b0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a978b0

// @f4 0x140a978f0
// Find<BSTEventSink<InvInterfaceStateChangeEvent> *,BSTArrayHeapAllocator,BSTEventSink<InvInterfaceStateChangeEvent> *>   bstarrayalg.h:220
namespace f4m_140a97900 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97900

// @f4 0x140a97940
// Find<BSTEventSink<OpenContainerMenuEventData> *,ArrayEqualFunctor<BSTEventSink<OpenContainerMenuEventData> *,BSTEventSink<OpenContainerMenuEventData> *>,BSTArrayHeapAllocator,BSTEventSink<OpenContaine   bstarrayalg.h:197
namespace f4m_140a97950 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97950

// @f4 0x140a97990
// Find<BSTEventSink<OpenContainerMenuEventData> *,BSTArrayHeapAllocator,BSTEventSink<OpenContainerMenuEventData> *>   bstarrayalg.h:220
namespace f4m_140a979a0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a979a0

// @f4 0x140a979e0
// Find<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,BSTEventSink<BSTValueRequestEvent<BlockPipboyOpenin   bstarrayalg.h:197
namespace f4m_140a979f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a979f0

// @f4 0x140a97a30
// Find<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *>   bstarrayalg.h:220
namespace f4m_140a97a40 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97a40

// @f4 0x140a97a80
// Find<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *>   bstarrayalg.h:197
namespace f4m_140a97a90 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_7(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97a90

// @f4 0x140a97ad0
// Find<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *>   bstarrayalg.h:220
namespace f4m_140a97ae0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_8(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97ae0

// @f4 0x140a97b20
// Find<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,BSTEventSink<BSTValueRequestEvent<RolloverSuppresse   bstarrayalg.h:197
namespace f4m_140a97b30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_9(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97b30

// @f4 0x140a97b70
// Find<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *>   bstarrayalg.h:220
namespace f4m_140a97b80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_10(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97b80

// @f4 0x140a97bc0
// Find<BSTEventSink<BlockPipboyOpeningEvent> *,ArrayEqualFunctor<BSTEventSink<BlockPipboyOpeningEvent> *,BSTEventSink<BlockPipboyOpeningEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BlockPipboyOpeningEve   bstarrayalg.h:197
namespace f4m_140a97bd0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_11(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97bd0

// @f4 0x140a97c10
// Find<BSTEventSink<BlockPipboyOpeningEvent> *,BSTArrayHeapAllocator,BSTEventSink<BlockPipboyOpeningEvent> *>   bstarrayalg.h:220
namespace f4m_140a97c20 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_12(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97c20

// @f4 0x140a97c60
// Find<BSTEventSink<IsPipboyActiveEvent> *,ArrayEqualFunctor<BSTEventSink<IsPipboyActiveEvent> *,BSTEventSink<IsPipboyActiveEvent> *>,BSTArrayHeapAllocator,BSTEventSink<IsPipboyActiveEvent> *>   bstarrayalg.h:197
namespace f4m_140a97c70 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_13(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97c70

// @f4 0x140a97cb0
// Find<BSTEventSink<IsPipboyActiveEvent> *,BSTArrayHeapAllocator,BSTEventSink<IsPipboyActiveEvent> *>   bstarrayalg.h:220
namespace f4m_140a97cc0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_14(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97cc0

// @f4 0x140a97d00
// Find<BSTEventSink<MenuModeChangeEvent> *,ArrayEqualFunctor<BSTEventSink<MenuModeChangeEvent> *,BSTEventSink<MenuModeChangeEvent> *>,BSTArrayHeapAllocator,BSTEventSink<MenuModeChangeEvent> *>   bstarrayalg.h:197
namespace f4m_140a97d10 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_15(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97d10

// @f4 0x140a97d50
// Find<BSTEventSink<MenuModeChangeEvent> *,BSTArrayHeapAllocator,BSTEventSink<MenuModeChangeEvent> *>   bstarrayalg.h:220
namespace f4m_140a97d60 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_16(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97d60

// @f4 0x140a97da0
// Find<BSTEventSink<QuickContainerStateRequiresUpdate> *,ArrayEqualFunctor<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTEventSink<QuickContainerStateRequiresUpdate> *>,BSTArrayHeapAllocator,BSTE   bstarrayalg.h:197
namespace f4m_140a97db0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_17(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97db0

// @f4 0x140a97df0
// Find<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTArrayHeapAllocator,BSTEventSink<QuickContainerStateRequiresUpdate> *>   bstarrayalg.h:220
namespace f4m_140a97e00 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_18(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97e00

// @f4 0x140a97e40
// Find<BSTEventSink<RolloverSuppressedEvent> *,ArrayEqualFunctor<BSTEventSink<RolloverSuppressedEvent> *,BSTEventSink<RolloverSuppressedEvent> *>,BSTArrayHeapAllocator,BSTEventSink<RolloverSuppressedEve   bstarrayalg.h:197
namespace f4m_140a97e50 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_19(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97e50

// @f4 0x140a97e90
// Find<BSTEventSink<RolloverSuppressedEvent> *,BSTArrayHeapAllocator,BSTEventSink<RolloverSuppressedEvent> *>   bstarrayalg.h:220
namespace f4m_140a97ea0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_20(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a97ea0

// @f4 0x140a97ee0
// FindFirstGreaterEqualSorted<unsigned short,ArrayQuickSortFunctor<unsigned short>,BSTSmallArrayHeapAllocator<8>,unsigned short>   bstarrayalg.inl:262
namespace f4m_140a97ef0 {
// Strict ordering comparator used by QuickSort and the sorted array searches.  src: PC_PDB_2019 (class key)
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& arLeft, const T& arRight) const
    {
        if (arLeft > arRight)
            return 1;
        if (arRight > arLeft)
            return -1;
        return 0;
    }
};

template <class T, class SortFunctor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const SortFunctor& arFunctor);

// src: PC_PDB_2019 0x140a97ef0
template <>
unsigned int FindFirstGreaterEqualSorted<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSTSmallArrayHeapAllocator<8>, unsigned short>(
    const BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >& arArray,
    const unsigned short& arValue,
    const ArrayQuickSortFunctor<unsigned short>& arFunctor)
{
    int iResult = -1;
    int iLow = 0;
    unsigned int uiSize = arArray.size;
    if (!uiSize)
    {
        iResult = iLow;
    }
    else
    {
        // Q14: binding the loop bounds to inner locals before the binary search keeps iResult in r8d and the buffer in r10.
        int iMin = iLow;
        int iMax = uiSize - 1;
        while (iMin <= iMax && iResult == -1)
        {
            int iMid = iMin + ((iMax - iMin) >> 1);
            const unsigned short* pBuffer = (*reinterpret_cast<const uint32_t*>(arArray.ExtendedBuffer) & 0x80000000u)
                ? reinterpret_cast<const unsigned short*>(arArray.ExtendedBuffer + 8)
                : *reinterpret_cast<const unsigned short* const*>(arArray.ExtendedBuffer + 8);
            int iCmp = arFunctor(arValue, pBuffer[static_cast<unsigned int>(iMid)]);
            if (iCmp < 0)
                iMax = iMid - 1;
            else if (iCmp > 0)
                iMin = iMid + 1;
            else
                iResult = iMid;
        }
        if (iResult == -1)
            iResult = iMin;
    }
    return iResult;
}
}   // namespace f4m_140a97ef0

// @f4 0x140a97f70
// FindFirstGreaterEqualSorted<unsigned short,ArrayQuickSortFunctor<unsigned short>,BSTSmallArrayHeapAllocator<8>,unsigned short>   bstarrayalg.inl:210
namespace f4m_140a97f80 {
// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    const void* GetData() const {
        return (uiCapacity & 0x80000000u) ? static_cast<const void*>(&kData) : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};

template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& left, const T& right) const {
        if (left > right)
            return 1;
        if (right > left)
            return -1;
        return 0;
    }
};

// src: PC_PDB_2019 0x140a97f80
template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue,
                                         const Functor& arFunctor, bool& arbFoundExact)
{
    unsigned int found = 0xffffffffu;
    arbFoundExact = false;
    if (!arArray.size) {
        found = 0;
    } else {
        int low = 0;
        int high = arArray.size - 1;
        while (low <= high && found == 0xffffffffu) {
            int mid = low + ((high - low) >> 1);
            int comparison = arFunctor(arValue, arArray[mid]);
            if (comparison < 0)
                high = mid - 1;
            else if (comparison > 0)
                low = mid + 1;
            else {
                found = mid;
                arbFoundExact = true;
            }
        }
        if (found == 0xffffffffu)
            found = low;
    }
    return found;
}

template unsigned int FindFirstGreaterEqualSorted<unsigned short, ArrayQuickSortFunctor<unsigned short>,
    BSTSmallArrayHeapAllocator<8>, unsigned short>(const BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >&,
    const unsigned short&, const ArrayQuickSortFunctor<unsigned short>&, bool&);
}   // namespace f4m_140a97f80

// @f4 0x140a98020
// FindFirstGreaterEqualSorted<InventoryUserUIInterfaceEntry,InventoryUserUIUtils::ItemSorter,BSTArrayHeapAllocator,InventoryUserUIInterfaceEntry>   bstarrayalg.inl:262
namespace f4m_140a98030 {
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
class InventoryUserUIUtils {
public:
    class ItemSorter {
    public:
        int operator()(const InventoryUserUIInterfaceEntry&, const InventoryUserUIInterfaceEntry&) const;
        unsigned char sorterState[152];
        bool sortByCategory;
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

// src: PC_PDB_2019 0x140a98030
template <>
unsigned int FindFirstGreaterEqualSorted<InventoryUserUIInterfaceEntry, InventoryUserUIUtils::ItemSorter, BSTArrayHeapAllocator, InventoryUserUIInterfaceEntry>(
    const BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>& arr,
    const InventoryUserUIInterfaceEntry& value,
    const InventoryUserUIUtils::ItemSorter& sorter)
{
    bool foundExact = false;
    return FindFirstGreaterEqualSortedImpl(arr, value, sorter, foundExact);
}
}   // namespace f4m_140a98030

// @f4 0x140a980d0
// FindFirstGreaterEqualSorted<InventoryUserUIInterfaceEntry,InventoryUserUIUtils::ItemSorter,BSTArrayHeapAllocator,InventoryUserUIInterfaceEntry>   bstarrayalg.inl:210
namespace f4m_140a980e0 {
class InventoryUserUIInterfaceEntry {
public:
    uint64_t hInvHandle;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

namespace InventoryUserUIUtils {
class ItemSorter {
public:
    int operator()(const InventoryUserUIInterfaceEntry& arA, const InventoryUserUIInterfaceEntry& arB) const;
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(data)[auiIndex];
    }
};

// src: PC_PDB_2019 0x140a980e0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(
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

template unsigned int FindFirstGreaterEqualSorted<
    InventoryUserUIInterfaceEntry,
    InventoryUserUIUtils::ItemSorter,
    BSTArrayHeapAllocator,
    InventoryUserUIInterfaceEntry>(
    const BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>& arArray,
    const InventoryUserUIInterfaceEntry& arValue,
    const InventoryUserUIUtils::ItemSorter& arFunctor,
    bool& arbFoundExact);
}   // namespace f4m_140a980e0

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

// @f4 0x140a98ce0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<OpenContainerMenuEventData>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a98cf0 {
extern unsigned char DAT_145a65b50[];
extern void* DAT_145a65b08;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_145a65b08 == 0)
    {
        DAT_145a65b08 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65b50, apArg1);
    }
}
}   // namespace f4m_140a98cf0

// @f4 0x140a98d10
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a98d20 {
extern unsigned char DAT_145a65ca0[];
extern void* DAT_145a65b20;
void* BSTGlobalEvent_EventSource_ctor_3(void*, void*);

void BSTSingletonSDM_InitSDM_2(void* apArg1)
{
    if (DAT_145a65b20 == 0)
    {
        DAT_145a65b20 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a65ca0, apArg1);
    }
}
}   // namespace f4m_140a98d20

// @f4 0x140a98d40
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a98d50 {
extern unsigned char DAT_145a65d80[];
extern void* DAT_145a65b30;
void* BSTGlobalEvent_EventSource_ctor_4(void*, void*);

void BSTSingletonSDM_InitSDM_3(void* apArg1)
{
    if (DAT_145a65b30 == 0)
    {
        DAT_145a65b30 = BSTGlobalEvent_EventSource_ctor_4(DAT_145a65d80, apArg1);
    }
}
}   // namespace f4m_140a98d50

// @f4 0x140a98d70
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a98d80 {
extern unsigned char DAT_145a65c30[];
extern void* DAT_145a65b18;
void* BSTGlobalEvent_EventSource_ctor_5(void*, void*);

void BSTSingletonSDM_InitSDM_4(void* apArg1)
{
    if (DAT_145a65b18 == 0)
    {
        DAT_145a65b18 = BSTGlobalEvent_EventSource_ctor_5(DAT_145a65c30, apArg1);
    }
}
}   // namespace f4m_140a98d80

// @f4 0x140a98da0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a98db0 {
extern unsigned char DAT_145a65e60[];
extern void* DAT_145a65b40;
void* BSTGlobalEvent_EventSource_ctor_6(void*, void*);

void BSTSingletonSDM_InitSDM_5(void* apArg1)
{
    if (DAT_145a65b40 == 0)
    {
        DAT_145a65b40 = BSTGlobalEvent_EventSource_ctor_6(DAT_145a65e60, apArg1);
    }
}
}   // namespace f4m_140a98db0

// @f4 0x140a98dd0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<IsPipboyActiveEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a98de0 {
extern unsigned char DAT_145a65d10[];
extern void* DAT_145a65b28;
void* BSTGlobalEvent_EventSource_ctor_7(void*, void*);

void BSTSingletonSDM_InitSDM_6(void* apArg1)
{
    if (DAT_145a65b28 == 0)
    {
        DAT_145a65b28 = BSTGlobalEvent_EventSource_ctor_7(DAT_145a65d10, apArg1);
    }
}
}   // namespace f4m_140a98de0

// @f4 0x140a98e00
// BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a98e10 {
struct KillSDMEventSource; // src: PDB 1.10.155

extern void* DAT_145a65b10;
extern unsigned char DAT_145a65bc0[];

void* BSTGlobalEvent_EventSource_ctor(void* cBuffer, KillSDMEventSource* aArg1);

// src: PDB 1.10.155
// BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>
void BSTSingletonSDM_InitSDM_7(KillSDMEventSource* aArg1)
{
    if (DAT_145a65b10 == nullptr) {
        DAT_145a65b10 = BSTGlobalEvent_EventSource_ctor(DAT_145a65bc0, aArg1);
    }
}
}   // namespace f4m_140a98e10

// @f4 0x140a98e30
// BSTSingletonSDM<BSTGlobalEvent::EventSource<RolloverSuppressedEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a98e40 {
extern unsigned char DAT_145a65df0[];
extern void* DAT_145a65b38;
void* BSTGlobalEvent_EventSource_ctor_8(void*, void*);

void BSTSingletonSDM_InitSDM_8(void* apArg1)
{
    if (DAT_145a65b38 == 0)
    {
        DAT_145a65b38 = BSTGlobalEvent_EventSource_ctor_8(DAT_145a65df0, apArg1);
    }
}
}   // namespace f4m_140a98e40

// @f4 0x140a98e60
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<OpenContainerMenuEventData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<OpenContainerMenuEventData> > > >::InitSDM<BSTGlobalE   bstsingleton.h:111
namespace f4m_140a98e70 {
extern unsigned char DAT_145a65b50[];
extern void* DAT_145a65b08;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145a65b08 == 0)
    {
        DAT_145a65b08 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65b50, apArg1);
    }
}
}   // namespace f4m_140a98e70

// @f4 0x140a98e90
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyO   bstsingleton.h:111
namespace f4m_140a98ea0 {
extern unsigned char DAT_145a65ca0[];
extern void* DAT_145a65b20;
void* BSTGlobalEvent_EventSource_ctor_3(void*, void*);

void BSTSingletonSDMBase_InitSDM_2(void* apArg1)
{
    if (DAT_145a65b20 == 0)
    {
        DAT_145a65b20 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a65ca0, apArg1);
    }
}
}   // namespace f4m_140a98ea0

// @f4 0x140a98ec0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEv   bstsingleton.h:111
namespace f4m_140a98ed0 {
extern unsigned char DAT_145a65d80[];
extern void* DAT_145a65b30;
void* BSTGlobalEvent_EventSource_ctor_4(void*, void*);

void BSTSingletonSDMBase_InitSDM_3(void* apArg1)
{
    if (DAT_145a65b30 == 0)
    {
        DAT_145a65b30 = BSTGlobalEvent_EventSource_ctor_4(DAT_145a65d80, apArg1);
    }
}
}   // namespace f4m_140a98ed0

// @f4 0x140a98ef0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSupp   bstsingleton.h:111
namespace f4m_140a98f00 {
extern unsigned char DAT_145a65c30[];
extern void* DAT_145a65b18;
void* BSTGlobalEvent_EventSource_ctor_5(void*, void*);

void BSTSingletonSDMBase_InitSDM_4(void* apArg1)
{
    if (DAT_145a65b18 == 0)
    {
        DAT_145a65b18 = BSTGlobalEvent_EventSource_ctor_5(DAT_145a65c30, apArg1);
    }
}
}   // namespace f4m_140a98f00

// @f4 0x140a98f20
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent> > > >::InitSDM<BSTGlobalEvent::   bstsingleton.h:111
namespace f4m_140a98f30 {
extern unsigned char DAT_145a65e60[];
extern void* DAT_145a65b40;
void* BSTGlobalEvent_EventSource_ctor_6(void*, void*);

void BSTSingletonSDMBase_InitSDM_5(void* apArg1)
{
    if (DAT_145a65b40 == 0)
    {
        DAT_145a65b40 = BSTGlobalEvent_EventSource_ctor_6(DAT_145a65e60, apArg1);
    }
}
}   // namespace f4m_140a98f30

// @f4 0x140a98f50
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<IsPipboyActiveEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<IsPipboyActiveEvent> > > >::InitSDM<BSTGlobalEvent::KillSDME   bstsingleton.h:111
namespace f4m_140a98f60 {
extern unsigned char DAT_145a65d10[];
extern void* DAT_145a65b28;
void* BSTGlobalEvent_EventSource_ctor_7(void*, void*);

void BSTSingletonSDMBase_InitSDM_6(void* apArg1)
{
    if (DAT_145a65b28 == 0)
    {
        DAT_145a65b28 = BSTGlobalEvent_EventSource_ctor_7(DAT_145a65d10, apArg1);
    }
}
}   // namespace f4m_140a98f60

// @f4 0x140a98f80
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate> > > >::Init   bstsingleton.h:111
namespace f4m_140a98f90 {
extern unsigned char DAT_145a65bc0[];
extern void* DAT_145a65b10;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_7(void* apArg1)
{
    if (DAT_145a65b10 == 0)
    {
        DAT_145a65b10 = BSTGlobalEvent_EventSource_ctor(DAT_145a65bc0, apArg1);
    }
}
}   // namespace f4m_140a98f90

// @f4 0x140a98fb0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RolloverSuppressedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RolloverSuppressedEvent> > > >::InitSDM<BSTGlobalEvent::   bstsingleton.h:111
namespace f4m_140a98fc0 {
extern unsigned char DAT_145a65df0[];
extern void* DAT_145a65b38;
void* BSTGlobalEvent_EventSource_ctor_8(void*, void*);

void BSTSingletonSDMBase_InitSDM_8(void* apArg1)
{
    if (DAT_145a65b38 == 0)
    {
        DAT_145a65b38 = BSTGlobalEvent_EventSource_ctor_8(DAT_145a65df0, apArg1);
    }
}
}   // namespace f4m_140a98fc0

// @f4 0x140a98fe0
// IsInArray<BSTEventSink<InvInterfaceStateChangeEvent> *,ArrayEqualFunctor<BSTEventSink<InvInterfaceStateChangeEvent> *,BSTEventSink<InvInterfaceStateChangeEvent> *>,BSTArrayHeapAllocator,BSTEventSink<I   bstarrayalg.h:305
namespace f4m_140a98ff0 {
struct RegistryEntry;

struct RegistryEntries
{
    RegistryEntry** entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;

    RegistryEntry* At(uint32_t index) const
    {
        return entries[index];
    }
};

bool IsInArray_f(const RegistryEntries* entries, RegistryEntry* const& key)
{
    const uint32_t count = entries->count;
    int32_t match = -1;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (match != -1)
            break;
        if (entries->At(index) == key)
            match = index;
    }
    return match != -1;
}
}   // namespace f4m_140a98ff0

// @f4 0x140a99040
// IsInArray<BSTEventSink<InvInterfaceStateChangeEvent> *,BSTArrayHeapAllocator,BSTEventSink<InvInterfaceStateChangeEvent> *>   bstarrayalg.h:310
namespace f4m_140a99050 {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkInvInterfaceStateChangeEventPtrArray& array, BSTEventSinkInvInterfaceStateChangeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInvInterfaceStateChangeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99050

// @f4 0x140a990a0
// IsInArray<BSTEventSink<OpenContainerMenuEventData> *,ArrayEqualFunctor<BSTEventSink<OpenContainerMenuEventData> *,BSTEventSink<OpenContainerMenuEventData> *>,BSTArrayHeapAllocator,BSTEventSink<OpenCon   bstarrayalg.h:305
namespace f4m_140a990b0 {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<OpenContainerMenuEventData>*, BSTEventSink<OpenContainerMenuEventData>*>: tells whether two items are the same.
struct BSTEventSinkOpenContainerMenuEventDataEqualFunctor {
    bool operator()(const BSTEventSinkOpenContainerMenuEventData* a, const BSTEventSinkOpenContainerMenuEventData* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkOpenContainerMenuEventDataPtrArray& array, BSTEventSinkOpenContainerMenuEventData*& key, BSTEventSinkOpenContainerMenuEventDataEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkOpenContainerMenuEventData**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a990b0

// @f4 0x140a99100
// IsInArray<BSTEventSink<OpenContainerMenuEventData> *,BSTArrayHeapAllocator,BSTEventSink<OpenContainerMenuEventData> *>   bstarrayalg.h:310
namespace f4m_140a99110 {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkOpenContainerMenuEventDataPtrArray& array, BSTEventSinkOpenContainerMenuEventData*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkOpenContainerMenuEventData**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99110

// @f4 0x140a99160
// IsInArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,BSTEventSink<BSTValueRequestEvent<BlockPipboyO   bstarrayalg.h:305
namespace f4m_140a99170 {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent* a, const BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray& array, BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent*& key, BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99170

// @f4 0x140a991c0
// IsInArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *>   bstarrayalg.h:310
namespace f4m_140a991d0 {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray& array, BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a991d0

// @f4 0x140a99220
// IsInArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>   bstarrayalg.h:305
namespace f4m_140a99230 {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent* a, const BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray& array, BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent*& key, BSTEventSinkBSTValueRequestEventIsPipboyActiveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99230

// @f4 0x140a99280
// IsInArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *>   bstarrayalg.h:310
namespace f4m_140a99290 {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray& array, BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99290

// @f4 0x140a992e0
// IsInArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,BSTEventSink<BSTValueRequestEvent<RolloverSupp   bstarrayalg.h:305
namespace f4m_140a992f0 {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent* a, const BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray& array, BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent*& key, BSTEventSinkBSTValueRequestEventRolloverSuppressedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a992f0

// @f4 0x140a99340
// IsInArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *>   bstarrayalg.h:310
namespace f4m_140a99350 {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray& array, BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99350

// @f4 0x140a993a0
// IsInArray<BSTEventSink<BlockPipboyOpeningEvent> *,ArrayEqualFunctor<BSTEventSink<BlockPipboyOpeningEvent> *,BSTEventSink<BlockPipboyOpeningEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BlockPipboyOpeni   bstarrayalg.h:305
namespace f4m_140a993b0 {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BlockPipboyOpeningEvent>*, BSTEventSink<BlockPipboyOpeningEvent>*>: tells whether two items are the same.
struct BSTEventSinkBlockPipboyOpeningEventEqualFunctor {
    bool operator()(const BSTEventSinkBlockPipboyOpeningEvent* a, const BSTEventSinkBlockPipboyOpeningEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBlockPipboyOpeningEventPtrArray& array, BSTEventSinkBlockPipboyOpeningEvent*& key, BSTEventSinkBlockPipboyOpeningEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBlockPipboyOpeningEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a993b0

// @f4 0x140a99400
// IsInArray<BSTEventSink<BlockPipboyOpeningEvent> *,BSTArrayHeapAllocator,BSTEventSink<BlockPipboyOpeningEvent> *>   bstarrayalg.h:310
namespace f4m_140a99410 {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBlockPipboyOpeningEventPtrArray& array, BSTEventSinkBlockPipboyOpeningEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBlockPipboyOpeningEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99410

// @f4 0x140a99460
// IsInArray<BSTEventSink<IsPipboyActiveEvent> *,ArrayEqualFunctor<BSTEventSink<IsPipboyActiveEvent> *,BSTEventSink<IsPipboyActiveEvent> *>,BSTArrayHeapAllocator,BSTEventSink<IsPipboyActiveEvent> *>   bstarrayalg.h:305
namespace f4m_140a99470 {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<IsPipboyActiveEvent>*, BSTEventSink<IsPipboyActiveEvent>*>: tells whether two items are the same.
struct BSTEventSinkIsPipboyActiveEventEqualFunctor {
    bool operator()(const BSTEventSinkIsPipboyActiveEvent* a, const BSTEventSinkIsPipboyActiveEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkIsPipboyActiveEventPtrArray& array, BSTEventSinkIsPipboyActiveEvent*& key, BSTEventSinkIsPipboyActiveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkIsPipboyActiveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99470

// @f4 0x140a994c0
// IsInArray<BSTEventSink<IsPipboyActiveEvent> *,BSTArrayHeapAllocator,BSTEventSink<IsPipboyActiveEvent> *>   bstarrayalg.h:310
namespace f4m_140a994d0 {
struct RegistryEntry;

struct RegistryEntries
{
    RegistryEntry** entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;

    RegistryEntry* At(uint32_t index) const
    {
        return entries[index];
    }
};

bool IsInArray_2(const RegistryEntries* entries, RegistryEntry* const& key)
{
    const uint32_t count = entries->count;
    int32_t match = -1;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (match != -1)
            break;
        if (entries->At(index) == key)
            match = index;
    }
    return match != -1;
}
}   // namespace f4m_140a994d0

// @f4 0x140a99520
// IsInArray<BSTEventSink<MenuModeChangeEvent> *,ArrayEqualFunctor<BSTEventSink<MenuModeChangeEvent> *,BSTEventSink<MenuModeChangeEvent> *>,BSTArrayHeapAllocator,BSTEventSink<MenuModeChangeEvent> *>   bstarrayalg.h:305
namespace f4m_140a99530 {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MenuModeChangeEvent>*, BSTEventSink<MenuModeChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkMenuModeChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkMenuModeChangeEvent* a, const BSTEventSinkMenuModeChangeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMenuModeChangeEventPtrArray& array, BSTEventSinkMenuModeChangeEvent*& key, BSTEventSinkMenuModeChangeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMenuModeChangeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99530

// @f4 0x140a99580
// IsInArray<BSTEventSink<MenuModeChangeEvent> *,BSTArrayHeapAllocator,BSTEventSink<MenuModeChangeEvent> *>   bstarrayalg.h:310
namespace f4m_140a99590 {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMenuModeChangeEventPtrArray& array, BSTEventSinkMenuModeChangeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMenuModeChangeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99590

// @f4 0x140a995e0
// IsInArray<BSTEventSink<QuickContainerStateRequiresUpdate> *,ArrayEqualFunctor<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTEventSink<QuickContainerStateRequiresUpdate> *>,BSTArrayHeapAllocator   bstarrayalg.h:305
namespace f4m_140a995f0 {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTEventSink<QuickContainerStateRequiresUpdate>*>: tells whether two items are the same.
struct BSTEventSinkQuickContainerStateRequiresUpdateEqualFunctor {
    bool operator()(const BSTEventSinkQuickContainerStateRequiresUpdate* a, const BSTEventSinkQuickContainerStateRequiresUpdate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkQuickContainerStateRequiresUpdatePtrArray& array, BSTEventSinkQuickContainerStateRequiresUpdate*& key, BSTEventSinkQuickContainerStateRequiresUpdateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkQuickContainerStateRequiresUpdate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a995f0

// @f4 0x140a99640
// IsInArray<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTArrayHeapAllocator,BSTEventSink<QuickContainerStateRequiresUpdate> *>   bstarrayalg.h:310
namespace f4m_140a99650 {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkQuickContainerStateRequiresUpdatePtrArray& array, BSTEventSinkQuickContainerStateRequiresUpdate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkQuickContainerStateRequiresUpdate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99650

// @f4 0x140a996a0
// IsInArray<BSTEventSink<RolloverSuppressedEvent> *,ArrayEqualFunctor<BSTEventSink<RolloverSuppressedEvent> *,BSTEventSink<RolloverSuppressedEvent> *>,BSTArrayHeapAllocator,BSTEventSink<RolloverSuppress   bstarrayalg.h:305
namespace f4m_140a996b0 {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RolloverSuppressedEvent>*, BSTEventSink<RolloverSuppressedEvent>*>: tells whether two items are the same.
struct BSTEventSinkRolloverSuppressedEventEqualFunctor {
    bool operator()(const BSTEventSinkRolloverSuppressedEvent* a, const BSTEventSinkRolloverSuppressedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRolloverSuppressedEventPtrArray& array, BSTEventSinkRolloverSuppressedEvent*& key, BSTEventSinkRolloverSuppressedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkRolloverSuppressedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a996b0

// @f4 0x140a99700
// IsInArray<BSTEventSink<RolloverSuppressedEvent> *,BSTArrayHeapAllocator,BSTEventSink<RolloverSuppressedEvent> *>   bstarrayalg.h:310
namespace f4m_140a99710 {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRolloverSuppressedEventPtrArray& array, BSTEventSinkRolloverSuppressedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRolloverSuppressedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a99710

// @f4 0x140a99760
// BSTGlobalEvent::Notify<BSTValueRequestEvent<IsPipboyActiveEvent> >   bstglobalevent.h:86
namespace f4m_140a99770 {
struct Manager140a99770 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a99770 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a99770* DAT_145a65b30;
extern Source140a99770* DAT_1458cec18;
extern char DAT_145a65d80[];
Manager140a99770* BSTGlobalEvent_EventSource_ctor_4(void* storage, void* source);
void BSTEventSource_Notify_2(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140a99770* manager = DAT_145a65b30;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_4(DAT_145a65d80, DAT_1458cec18->data);
        DAT_145a65b30 = manager;
    }
    BSTEventSource_Notify_2(manager->items, item);
}
}   // namespace f4m_140a99770

// @f4 0x140a997b0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<ViewCasterUpdateEvent> >   bstglobalevent.h:86
namespace f4m_140a997c0 {
struct Manager140a997c0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a997c0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a997c0* DAT_145a5f750;
extern Source140a997c0* DAT_1458cec18;
extern char DAT_145a5f760[];
Manager140a997c0* BSTGlobalEvent_EventSource_ctor_9(void* storage, void* source);
void BSTEventSource_Notify_3(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_2(void* item)
{
    Manager140a997c0* manager = DAT_145a5f750;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_9(DAT_145a5f760, DAT_1458cec18->data);
        DAT_145a5f750 = manager;
    }
    BSTEventSource_Notify_3(manager->items, item);
}
}   // namespace f4m_140a997c0

// @f4 0x140a99800
// BSTGlobalEvent::Notify<BlockPipboyOpeningEvent>   bstglobalevent.h:86
namespace f4m_140a99810 {
struct Manager140a99810 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a99810 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a99810* DAT_145a65b40;
extern Source140a99810* DAT_1458cec18;
extern char DAT_145a65e60[];
Manager140a99810* BSTGlobalEvent_EventSource_ctor_6(void* storage, void* source);
void BSTEventSource_Notify_4(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_3(void* item)
{
    Manager140a99810* manager = DAT_145a65b40;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_6(DAT_145a65e60, DAT_1458cec18->data);
        DAT_145a65b40 = manager;
    }
    BSTEventSource_Notify_4(manager->items, item);
}
}   // namespace f4m_140a99810

// @f4 0x140a99850
// BSTGlobalEvent::Notify<QuickContainerStateEvent>   bstglobalevent.h:86
namespace f4m_140a99860 {
struct Manager140a99860 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a99860 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a99860* DAT_145a65868;
extern Source140a99860* DAT_1458cec18;
extern char DAT_145a658f0[];
Manager140a99860* BSTGlobalEvent_EventSource_ctor_10(void* storage, void* source);
void BSTEventSource_Notify_5(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_4(void* item)
{
    Manager140a99860* manager = DAT_145a65868;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_10(DAT_145a658f0, DAT_1458cec18->data);
        DAT_145a65868 = manager;
    }
    BSTEventSource_Notify_5(manager->items, item);
}
}   // namespace f4m_140a99860

// @f4 0x140a998a0
// BSTGlobalEvent::Notify<QuickContainerStateRequiresUpdate>   bstglobalevent.h:86
namespace f4m_140a998b0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65b10;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65bc0;
Owner* BSTGlobalEvent_EventSource_ctor(Pool* pool, Part* part);
void BSTEventSource_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_5(Item* item)
{
    if (!DAT_145a65b10)
        DAT_145a65b10 = BSTGlobalEvent_EventSource_ctor(&DAT_145a65bc0, &DAT_1458cec18->part);
    BSTEventSource_Notify(&DAT_145a65b10->part, item);
}
}   // namespace f4m_140a998b0

// @f4 0x140a998f0
// BSTGlobalEvent::Notify<RolloverSuppressedEvent>   bstglobalevent.h:86
namespace f4m_140a99900 {
struct Manager140a99900 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a99900 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a99900* DAT_145a65b38;
extern Source140a99900* DAT_1458cec18;
extern char DAT_145a65df0[];
Manager140a99900* BSTGlobalEvent_EventSource_ctor_8(void* storage, void* source);
void BSTEventSource_Notify_6(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_6(void* item)
{
    Manager140a99900* manager = DAT_145a65b38;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_8(DAT_145a65df0, DAT_1458cec18->data);
        DAT_145a65b38 = manager;
    }
    BSTEventSource_Notify_6(manager->items, item);
}
}   // namespace f4m_140a99900

// @f4 0x140a99b70
// SortedFind<unsigned short,ArrayQuickSortFunctor<unsigned short>,BSTSmallArrayHeapAllocator<8>,unsigned short>   bstarrayalg.inl:372
namespace f4m_140a99b80 {
template <uint32_t N> class BSTSmallArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class T> struct ArrayQuickSortFunctor;

template <uint32_t N>
struct SmallArrayLayout_140a99b80
{
    uint32_t capacityAndFlags;
    union
    {
        void* heap;
        uint8_t local[N];
    } data;

    const void* GetData() const
    {
        return (capacityAndFlags & 0x80000000u) ? static_cast<const void*>(data.local) : data.heap;
    }
};

template <class T, class Allocator>
struct SortedArrayLayout_140a99b80 : SmallArrayLayout_140a99b80<8>, BSTArrayBase
{
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(SmallArrayLayout_140a99b80<8>::GetData())[index];
    }

    uint32_t GetSize() const
    {
        return size;
    }
};

template <class T, class Allocator>
inline bool FindInsertIndex_140a99b80(
    const SortedArrayLayout_140a99b80<T, Allocator>& arArray,
    const T& arValue,
    uint32_t& auiIndex)
{
    auiIndex = 0xFFFFFFFFu;
    bool bFound = false;

    if (arArray.GetSize() == 0)
    {
        auiIndex = 0;
    }
    else
    {
        int32_t iLow = 0;
        int32_t iHigh = static_cast<int32_t>(arArray.GetSize()) - 1;
        while (iLow <= iHigh && auiIndex == 0xFFFFFFFFu)
        {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            const T& rMid = arArray[static_cast<uint32_t>(iMid)];
            if (arValue <= rMid)
            {
                if (rMid > arValue)
                {
                    iHigh = iMid - 1;
                }
                else
                {
                    auiIndex = static_cast<uint32_t>(iMid);
                    bFound = true;
                }
            }
            else
            {
                iLow = iMid + 1;
            }
        }
        if (auiIndex == 0xFFFFFFFFu)
        {
            auiIndex = static_cast<uint32_t>(iLow);
        }
    }

    return bFound;
}

template <class T, class Functor, class Allocator, class Value>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor);

// src: PC_PDB_2019 0x140a99b80
template <>
unsigned int SortedFind<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSTSmallArrayHeapAllocator<8>, unsigned short>(
    const BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >& arArray,
    const unsigned short& arValue,
    const ArrayQuickSortFunctor<unsigned short>& arFunctor)
{
    uint32_t uiResult = 0xFFFFFFFFu;
    const SortedArrayLayout_140a99b80<unsigned short, BSTSmallArrayHeapAllocator<8> >& view =
        *static_cast<const SortedArrayLayout_140a99b80<unsigned short, BSTSmallArrayHeapAllocator<8> >*>(static_cast<const void*>(&arArray));
    return FindInsertIndex_140a99b80(view, arValue, uiResult) ? uiResult : 0xFFFFFFFFu;
}

}   // namespace f4m_140a99b80

// @f4 0x140a99c20
// SortedFind<unsigned short,BSTSmallArrayHeapAllocator<8> >   bstarrayalg.inl:381
namespace f4m_140a99c30 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* GetData() const
    {
        return (m_uiCapacityAndFlags & 0x80000000u) ? static_cast<const void*>(m_kData.aLocal) : m_kData.pHeap;
    }

    uint32_t m_uiCapacityAndFlags;
    union
    {
        void* pHeap;
        uint8_t aLocal[N];
    } m_kData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(Allocator::GetData())[auiIndex];
    }

    uint32_t GetSize() const
    {
        return size;
    }
};

template <class T, class Allocator>
inline bool FindInsertIndex(
    const BSTArray<T, Allocator>& arArray,
    const T& arValue,
    uint32_t& auiIndex)
{
    auiIndex = 0xFFFFFFFFu;
    bool bFound = false;

    if (arArray.GetSize() == 0)
    {
        auiIndex = 0;
    }
    else
    {
        int32_t iLow = 0;
        int32_t iHigh = static_cast<int32_t>(arArray.GetSize()) - 1;
        while (iLow <= iHigh && auiIndex == 0xFFFFFFFFu)
        {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            const T& rMid = arArray[static_cast<uint32_t>(iMid)];
            if (arValue <= rMid)
            {
                if (rMid > arValue)
                {
                    iHigh = iMid - 1;
                }
                else
                {
                    auiIndex = static_cast<uint32_t>(iMid);
                    bFound = true;
                }
            }
            else
            {
                iLow = iMid + 1;
            }
        }
        if (auiIndex == 0xFFFFFFFFu)
        {
            auiIndex = static_cast<uint32_t>(iLow);
        }
    }

    return bFound;
}

template <class T, class Allocator>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x140a99c30
template <>
unsigned int SortedFind<unsigned short, BSTSmallArrayHeapAllocator<8> >(
    const BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >& arArray,
    const unsigned short& arValue)
{
    uint32_t uiResult = 0xFFFFFFFFu;
    return FindInsertIndex(arArray, arValue, uiResult) ? uiResult : 0xFFFFFFFFu;
}
}   // namespace f4m_140a99c30

// @f4 0x140a99cd0
// SortedInsert<unsigned short,ArrayQuickSortFunctor<unsigned short>,BSTSmallArrayHeapAllocator<8> >   bstarrayalg.inl:336
namespace f4m_140a99ce0 {
class SortedArray;

extern int32_t FindFirstGreaterEqualSorted_f(const SortedArray* entries, const uint16_t& entry);
extern void BSTArray_Insert(SortedArray* entries, uint32_t index, const uint16_t& entry);

int32_t SortedInsert_f(SortedArray* entries, const uint16_t& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_f(entries, entry);
    if (index != -1)
        BSTArray_Insert(entries, index, entry);
    return index;
}
}   // namespace f4m_140a99ce0

// @f4 0x140a99d10
// SortedInsert<unsigned short,BSTSmallArrayHeapAllocator<8> >   bstarrayalg.inl:346
namespace f4m_140a99d20 {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[N];
    } storage;
    void* GetData() {
        if (capacity & 0x80000000u)
            return storage.local;
        return storage.heap;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->GetData())[i]; }
    void BSTArray_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140a99d20
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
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

template unsigned SortedInsert(BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >&, const unsigned short&);
}   // namespace f4m_140a99d20

// @f4 0x140a99db0
// SortedInsert<InventoryUserUIInterfaceEntry,InventoryUserUIUtils::ItemSorter,BSTArrayHeapAllocator>   bstarrayalg.inl:336
namespace f4m_140a99dc0 {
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
}   // namespace f4m_140a99dc0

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

// @f4 0x140a99f90
// BSScrapArray<InventoryUserUIInterfaceEntry const *>::BSScrapArray<InventoryUserUIInterfaceEntry const *>   bsscraparray.inl:23
namespace f4m_140a99fa0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140a99fa0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140a99fa0* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls140a99fa0* Cls140a99fa0::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140a99fa0

// @f4 0x140a99fc0
// BSScrapArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> > >::BSScrapArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> > >   bsscraparray.inl:23
namespace f4m_140a99fd0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140a99fd0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140a99fd0* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls140a99fd0* Cls140a99fd0::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140a99fd0

// @f4 0x140a99ff0
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:102
namespace f4m_140a9a000 {
// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown140a9a000Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140a9a000Functor& functor, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown140a9a000Iterator {
public:
    explicit Unknown140a9a000Iterator(const uint16_t* item) : item(item) {}
    const uint16_t& operator*() const { return *item; }
    Unknown140a9a000Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140a9a000Iterator& other) const { return item != other.item; }

    const uint16_t* item;
};

// A BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >.  src: PC_PDB_2019 0x140a9a000
class Unknown140a9a000Array {
public:
    uint16_t* GetData()
    {
        uint16_t* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<uint16_t*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }
    const uint16_t* GetData() const
    {
        const uint16_t* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<const uint16_t*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }

    Unknown140a9a000Iterator begin() const
    {
        const uint16_t* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = GetData();
        }
        return Unknown140a9a000Iterator(first);
    }
    Unknown140a9a000Iterator end() const
    {
        const uint16_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = GetData() + base.size;
        }
        return Unknown140a9a000Iterator(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140a9a000Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(uint16_t));
    }

    void Add(const uint16_t& item)
    {
        Unknown140a9a000Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(uint16_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&GetData()[index]) uint16_t(item);
        }
    }

    // Copies aCopy.
    Unknown140a9a000Array* BSTArray_ctor(const Unknown140a9a000Array& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        uint16_t* heap;
        uint8_t local[8];
    };
    BSTArrayBase base;
};

Unknown140a9a000Array* Unknown140a9a000Array::BSTArray_ctor(const Unknown140a9a000Array& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace f4m_140a9a000

// @f4 0x140a9a110
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:43
namespace f4m_140a9a120 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_2(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140a9a120

// @f4 0x140a9a140
// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<InvInterfaceStateChangeEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a9a150 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a9a150

// @f4 0x140a9a160
// BSTArray<BSTEventSink<OpenContainerMenuEventData> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<OpenContainerMenuEventData> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a9a170 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a9a170

// @f4 0x140a9a180
// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a9a190 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a9a190

// @f4 0x140a9a1a0
// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a9a1b0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a9a1b0

// @f4 0x140a9a1c0
// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a9a1d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_7(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a9a1d0

// @f4 0x140a9a1e0
// BSTArray<BSTEventSink<BlockPipboyOpeningEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BlockPipboyOpeningEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a9a1f0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_8(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a9a1f0

// @f4 0x140a9a200
// BSTArray<BSTEventSink<IsPipboyActiveEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<IsPipboyActiveEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a9a210 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_9(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a9a210

// @f4 0x140a9a220
// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a9a230 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_10(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a9a230

// @f4 0x140a9a240
// BSTArray<BSTEventSink<RolloverSuppressedEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<RolloverSuppressedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a9a250 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_11(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a9a250

// @f4 0x140a9a260
// BSTArray<InventoryUserUIInterfaceEntry const *,BSScrapArrayAllocator>::BSTArray<InventoryUserUIInterfaceEntry const *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140a9a270 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140a9a270 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140a9a270* BSTArray_ctor_12();
};

extern void BSTArrayBase_ctor(void*);

Cls140a9a270* Cls140a9a270::BSTArray_ctor_12()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140a9a270

// @f4 0x140a9a290
// BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapA   bstarray.inl:43
namespace f4m_140a9a2a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140a9a2a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140a9a2a0* BSTArray_ctor_13();
};

extern void BSTArrayBase_ctor(void*);

Cls140a9a2a0* Cls140a9a2a0::BSTArray_ctor_13()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140a9a2a0

// @f4 0x140a9a2c0
// BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >::BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >   bstarray.inl:43
namespace f4m_140a9a2d0 {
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

// A small array keeping up to 0x80 bytes inline (count after the inline space).
struct SmallArray80 : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray80* BSTArray_ctor_14(SmallArray80* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace f4m_140a9a2d0

// @f4 0x140a9a420
// BSTArray<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >::BSTArray<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >   bstarray.inl:43
namespace f4m_140a9a430 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

void* BSTArray_ctor_15(void* self) {
    *(int32_t*)self = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x80);
    return self;
}
}   // namespace f4m_140a9a430

// @f4 0x140a9a450
// BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a9a460 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_16(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a9a460

// @f4 0x140a9ac30
// BSTEventSource<InvInterfaceStateChangeEvent>::BSTEventSource<InvInterfaceStateChangeEvent>   bstevent.h:126
namespace f4m_140a9ac40 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A9AC40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AC40();
};

// Starts unlocked with empty lists.
LockedLists140A9AC40::LockedLists140A9AC40() : flag(false)
{
}
}   // namespace f4m_140a9ac40

// @f4 0x140a9aca0
// BSTEventSource<OpenContainerMenuEventData>::BSTEventSource<OpenContainerMenuEventData>   bstevent.h:126
namespace f4m_140a9acb0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A9ACB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9ACB0();
};

// Starts unlocked with empty lists.
LockedLists140A9ACB0::LockedLists140A9ACB0() : flag(false)
{
}
}   // namespace f4m_140a9acb0

// @f4 0x140a9ad10
// BSTEventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >::BSTEventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >   bstevent.h:126
namespace f4m_140a9ad20 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A9AD20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AD20();
};

// Starts unlocked with empty lists.
LockedLists140A9AD20::LockedLists140A9AD20() : flag(false)
{
}
}   // namespace f4m_140a9ad20

// @f4 0x140a9ad80
// BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >::BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >   bstevent.h:126
namespace f4m_140a9ad90 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A9AD90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AD90();
};

// Starts unlocked with empty lists.
LockedLists140A9AD90::LockedLists140A9AD90() : flag(false)
{
}
}   // namespace f4m_140a9ad90

// @f4 0x140a9adf0
// BSTEventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >::BSTEventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >   bstevent.h:126
namespace f4m_140a9ae00 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A9AE00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AE00();
};

// Starts unlocked with empty lists.
LockedLists140A9AE00::LockedLists140A9AE00() : flag(false)
{
}
}   // namespace f4m_140a9ae00

// @f4 0x140a9ae60
// BSTEventSource<BlockPipboyOpeningEvent>::BSTEventSource<BlockPipboyOpeningEvent>   bstevent.h:126
namespace f4m_140a9ae70 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A9AE70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AE70();
};

// Starts unlocked with empty lists.
LockedLists140A9AE70::LockedLists140A9AE70() : flag(false)
{
}
}   // namespace f4m_140a9ae70

// @f4 0x140a9aed0
// BSTEventSource<IsPipboyActiveEvent>::BSTEventSource<IsPipboyActiveEvent>   bstevent.h:126
namespace f4m_140a9aee0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A9AEE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AEE0();
};

// Starts unlocked with empty lists.
LockedLists140A9AEE0::LockedLists140A9AEE0() : flag(false)
{
}
}   // namespace f4m_140a9aee0

// @f4 0x140a9af40
// BSTEventSource<QuickContainerStateRequiresUpdate>::BSTEventSource<QuickContainerStateRequiresUpdate>   bstevent.h:126
namespace f4m_140a9af50 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A9AF50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AF50();
};

// Starts unlocked with empty lists.
LockedLists140A9AF50::LockedLists140A9AF50() : flag(false)
{
}
}   // namespace f4m_140a9af50

// @f4 0x140a9afb0
// BSTEventSource<RolloverSuppressedEvent>::BSTEventSource<RolloverSuppressedEvent>   bstevent.h:126
namespace f4m_140a9afc0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A9AFC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AFC0();
};

// Starts unlocked with empty lists.
LockedLists140A9AFC0::LockedLists140A9AFC0() : flag(false)
{
}
}   // namespace f4m_140a9afc0

// @f4 0x140a9b050
// BSTOptional<QuickContainerStateData>::BSTOptional<QuickContainerStateData>   bstoptional.h:155
namespace f4m_140a9b060 {
// src: reasoned name. An optional value constructed in place, with its flag at +0xb8.
struct OptionalInPlaceFb8 {
    char value[0xb8];  // 00
    bool present;       // b8
};

void QuickContainerStateData_ctor(OptionalInPlaceFb8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceFb8* BSTOptional_ctor(OptionalInPlaceFb8* optional)
{
    optional->present = false;
    QuickContainerStateData_ctor(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a9b060

// @f4 0x140a9b4a0
// BSTSmallArray<unsigned short,4>::BSTSmallArray<unsigned short,4>   bstsmallarray.inl:165
namespace f4m_140a9b4b0 {
void BSTArray_ctor(void* apThis);

void* BSTSmallArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140a9b4b0

// @f4 0x140a9b4c0
// BSTSmallArray<unsigned short,4>::BSTSmallArray<unsigned short,4>   bstsmallarray.inl:129
namespace f4m_140a9b4d0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_2(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140a9b4d0

// @f4 0x140a9b4f0
// BSTSmallArray<MultiActivateManager::ButtonInfo,4>::BSTSmallArray<MultiActivateManager::ButtonInfo,4>   bstsmallarray.inl:129
namespace f4m_140a9b500 {
extern "C" void BSTArrayBase_ctor(void* obj);

struct TargetObject {
    uint32_t status; // 0x00
    uint32_t unk04;  // 0x04
    uint64_t unk08;  // 0x08
    uint64_t unk10;  // 0x10
    uint64_t unk18;  // 0x18
    uint64_t unk20;  // 0x20
    uint64_t unk28;  // 0x28
    uint64_t unk30;  // 0x30
    uint64_t unk38;  // 0x38
    uint64_t unk40;  // 0x40
    uint64_t unk48;  // 0x48
    uint64_t unk50;  // 0x50
    uint64_t unk58;  // 0x58
    uint64_t unk60;  // 0x60
    uint64_t unk68;  // 0x68
    uint64_t unk70;  // 0x70
    uint64_t unk78;  // 0x78
    uint64_t unk80;  // 0x80
    uint64_t subObject; // 0x88
};

// src: reasoned from the 0x80000000 sentinel store and the sub-object constructor at +0x88
TargetObject* initialize(TargetObject* self) {
    self->status = 0x80000000u;
    BSTArrayBase_ctor(&self->subObject);
    return self;
}
}   // namespace f4m_140a9b500

// @f4 0x140a9b520
// BSTSmallArray<InventoryItemDisplayData,5>::BSTSmallArray<InventoryItemDisplayData,5>   bstsmallarray.inl:165
namespace f4m_140a9b530 {
void BSTArray_ctor_17(void* apThis);

void* BSTSmallArray_ctor_3(void* apThis)
{
	BSTArray_ctor_17(apThis);
	return apThis;
}
}   // namespace f4m_140a9b530

// @f4 0x140a9b540
// BSTSmallArray<InventoryItemDisplayData,5>::BSTSmallArray<InventoryItemDisplayData,5>   bstsmallarray.inl:129
namespace f4m_140a9b550 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

void* BSTSmallArray_ctor_4(void* self) {
    *(int32_t*)self = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x80);
    return self;
}
}   // namespace f4m_140a9b550

// @f4 0x140a9b5c0
// BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >::BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >   bsttuple.h:31
namespace f4m_140a9b5d0 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void BSTArray_ctor(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* BSTTuple_ctor(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    BSTArray_ctor(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_140a9b5d0

// @f4 0x140a9b5f0
// BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >::BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >   bsttuple.h:29
namespace f4m_140a9b600 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0xc];
	Member18 k18;
};
void BSTArrayBase_ctor(void* apThis);

Object* BSTTuple_ctor_2(Object* apThis)
{
	apThis->u8 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k18);
	return apThis;
}
}   // namespace f4m_140a9b600

// @f4 0x140a9b620
// BSTValueEvent<QuickContainerStateData>::BSTValueEvent<QuickContainerStateData>   bstvalueevent.h:133
namespace f4m_140a9b630 {
// src: reasoned name. An optional value constructed in place, with its flag at +0xb8.
struct OptionalInPlaceFb8 {
    char value[0xb8];  // 00
    bool present;       // b8
};

void QuickContainerStateData_ctor(OptionalInPlaceFb8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceFb8* BSTValueEvent_ctor(OptionalInPlaceFb8* optional)
{
    optional->present = false;
    QuickContainerStateData_ctor(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a9b630

// @f4 0x140a9b660
// BSTValueEventSink<IsPipboyActiveEvent>::BSTValueEventSink<IsPipboyActiveEvent>   bstvalueevent.h:192
namespace f4m_140a9b670 {
// Value event IsPipboyActiveEvent.  src: RTTI
class IsPipboyActiveEvent {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65b28;
extern GlobalEventSourceHolder* DAT_145a65b30;
extern char DAT_145a65d10[];
extern char DAT_145a65d80[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_7(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_4(void* buffer, void* manager);
void BSTEventSource_RegisterSink(void* source, BSTEventSink<IsPipboyActiveEvent>* sink);
void BSTEventSource_Notify_2(void* source, BSTValueRequestEvent<IsPipboyActiveEvent>* event);

template <>
BSTValueEventSink<IsPipboyActiveEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a65b28;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_7(DAT_145a65d10, DAT_1458cec18 + 0x10);
        DAT_145a65b28 = holder;
    }
    BSTEventSource_RegisterSink(holder->source, this);

    BSTValueRequestEvent<IsPipboyActiveEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65b30;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_4(DAT_145a65d80, DAT_1458cec18 + 0x10);
        DAT_145a65b30 = requestHolder;
    }
    BSTEventSource_Notify_2(requestHolder->source, &request);
}
}   // namespace f4m_140a9b670

// @f4 0x140a9b710
// BSTValueEventSink<ViewCasterUpdateEvent>::BSTValueEventSink<ViewCasterUpdateEvent>   bstvalueevent.h:192
namespace f4m_140a9b720 {
// vtable of BSTValueEventSink<ViewCasterUpdateEvent> (src: RTTI)
extern const void* const DAT_142d18ab8[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a9b720 {
    const void* const* vtable;
    SinkVtableSlot140a9b720() : vtable(DAT_142d18ab8) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a9b720 {
    bool value;
    SinkFlag140a9b720() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a9b720 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a9b720() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<ViewCasterUpdateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_ViewCasterUpdateEvent {
public: // members
    BSTValueEventSink_ViewCasterUpdateEvent();

    SinkVtableSlot140a9b720 vtable;
    uint8_t value[56];
    SinkFlag140a9b720 hasValue;
    uint8_t pad41[7];
    SinkFlag140a9b720 pending;
    uint8_t pad49[7];
    SinkLock140a9b720 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a5f758;
extern char* DAT_145a5f750;
extern uint8_t DAT_145a5f7d0[];
extern uint8_t DAT_145a5f760[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_11(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_9(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink_2(void* source, BSTValueEventSink_ViewCasterUpdateEvent* sink);
void BSTEventSource_Notify_3(void* source, BSTValueEventSink_ViewCasterUpdateEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<ViewCasterUpdateEvent> (registers with the value event source)
BSTValueEventSink_ViewCasterUpdateEvent::BSTValueEventSink_ViewCasterUpdateEvent()
{
    char* source = DAT_145a5f758;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_11(DAT_145a5f7d0, DAT_1458cec18 + 0x10);
        DAT_145a5f758 = source;
    }
    BSTEventSource_RegisterSink_2(source + 0x10, this);
    BSTValueEventSink_ViewCasterUpdateEvent* self = this;
    char* requests = DAT_145a5f750;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_9(DAT_145a5f760, DAT_1458cec18 + 0x10);
        DAT_145a5f750 = requests;
    }
    BSTEventSource_Notify_3(requests + 0x10, &self);
}
}   // namespace f4m_140a9b720

// @f4 0x140a9b7c0
// BSTValueEventSource<BlockPipboyOpeningEvent>::BSTValueEventSource<BlockPipboyOpeningEvent>   bstvalueevent.h:332
namespace f4m_140a9b7d0 {
// The event type the source holds.  src: RTTI
class BlockPipboyOpeningEvent {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* DAT_145a65b20;
extern char DAT_145a65ca0;
extern HubKey* DAT_1458cec18;
EventHub* BSTGlobalEvent_EventSource_ctor_3(void* storage, void* key);
void BSTEventSource_RegisterSink_3(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_BroadcastEvent(BSTValueEventSource<BlockPipboyOpeningEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<BlockPipboyOpeningEvent>::BSTValueEventSource(const BlockPipboyOpeningEvent& initial)
    : current(initial)
{
    if (!DAT_145a65b20)
        DAT_145a65b20 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a65ca0, DAT_1458cec18->key);
    BSTEventSource_RegisterSink_3(DAT_145a65b20->dispatcher, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_140a9b7d0

// @f4 0x140a9b840
// BSTValueEventSource<QuickContainerStateEvent>::BSTValueEventSource<QuickContainerStateEvent>   bstvalueevent.h:323
namespace f4m_140a9b850 {
extern "C" void* DAT_142d18a28[];
extern "C" uint8_t* DAT_145a65860;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a65880[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_12(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_4(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent_2(void* self);

struct LockFields_140a9b850 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a9b850() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a9b850 {
    uint8_t pad00[0xb8];
    uint8_t flag;
    PadBase_140a9b850() { flag = 0; }
};

struct EventSink_140a9b850 {
    void* vtbl;
    EventSink_140a9b850() { vtbl = DAT_142d18a28; }
};

struct EventSource_140a9b850 : EventSink_140a9b850, PadBase_140a9b850 {
    uint8_t pad_mid[0x7];
    LockFields_140a9b850 lock;
    EventSource_140a9b850();
};

// Constructs the 7_BSTValueEventSource_VQuickContainerStateEvent_ value event source and registers it with its manager.
// src: reasoned name
EventSource_140a9b850::EventSource_140a9b850()
{
    if (!DAT_145a65860) {
        DAT_145a65860 = BSTGlobalEvent_EventSource_ctor_12(DAT_145a65880, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink_4(DAT_145a65860 + 0x10, this);
    BSTValueEventSource_BroadcastEvent_2(this);
}
}   // namespace f4m_140a9b850

// @f4 0x140a9b8c0
// BSTValueEventSource<RolloverSuppressedEvent>::BSTValueEventSource<RolloverSuppressedEvent>   bstvalueevent.h:332
namespace f4m_140a9b8d0 {
// The event type the source holds.  src: RTTI
class RolloverSuppressedEvent {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* DAT_145a65b18;
extern char DAT_145a65c30;
extern HubKey* DAT_1458cec18;
EventHub* BSTGlobalEvent_EventSource_ctor_5(void* storage, void* key);
void BSTEventSource_RegisterSink_5(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_BroadcastEvent_3(BSTValueEventSource<RolloverSuppressedEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<RolloverSuppressedEvent>::BSTValueEventSource(const RolloverSuppressedEvent& initial)
    : current(initial)
{
    if (!DAT_145a65b18)
        DAT_145a65b18 = BSTGlobalEvent_EventSource_ctor_5(&DAT_145a65c30, DAT_1458cec18->key);
    BSTEventSource_RegisterSink_5(DAT_145a65b18->dispatcher, this);
    BSTValueEventSource_BroadcastEvent_3(this);
}
}   // namespace f4m_140a9b8d0

// @f4 0x140a9bfb0
// MultiActivateManager::ButtonInfo::ButtonInfo
namespace f4m_140a9bfc0 {
uint64_t BSStringT_Set(uint64_t, uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142c4bb83[];

uint64_t MultiActivateManager_ButtonInfo_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    BSStringT_Set(arg1, (value3 != 0) ? value3 : reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (value7 == 0) {
        const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
        *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value8;
        const uint8_t value10 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1c);
        *reinterpret_cast<uint8_t*>(arg1 + 0x1c) = static_cast<uint8_t>(static_cast<uint32_t>(value10));
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value7)->value);
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value9;
    const uint8_t value11 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c) = static_cast<uint8_t>(static_cast<uint32_t>(value11));
    return arg1;
}
}   // namespace f4m_140a9bfc0

// @f4 0x140a9c050
// InventoryUserUIInterface::InventoryUserUIInterface   inventoryuseruiinterface.h:170
namespace f4m_140a9c060 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// The inventory lists the inventory menus show.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class InventoryUserUIInterface {
public:
    InventoryUserUIInterface();

    BSReadWriteLock lock;
    BSTArray items;
    BSTArray changedItems;
    BSTArray removedItems;
    bool dirty;
    // The category list and the count it was built from.  src: reasoned
    struct Categories {
        Categories() : stamp(0) {}

        uint32_t stamp;
        BSTArray list;
    } categories;
    bool enabled;
};

// src: modding community (Buffout 4 PDB)
InventoryUserUIInterface::InventoryUserUIInterface() : dirty(false), enabled(true)
{
}
}   // namespace f4m_140a9c060

// @f4 0x140a9c0e0
// InventoryUserUIInterfaceEntry::InventoryUserUIInterfaceEntry   inventoryuseruiinterface.h:60
namespace f4m_140a9c0f0 {
extern "C" void InventoryInterface_Handle_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArray_CopyTo_2(void* a, void* b);

struct Cls_140a9c0f0 {
    uint8_t unk00[8];
    uint32_t size;
    uint32_t pad0c;
    uint8_t unk10[8];
};

extern "C" Cls_140a9c0f0* InventoryUserUIInterfaceEntry_ctor(Cls_140a9c0f0* self, void* other)
{
    InventoryInterface_Handle_ctor(self);
    self->size = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x18);
    BSTArray_CopyTo_2(reinterpret_cast<uint8_t*>(other) + 8, &self->size);
    return self;
}
}   // namespace f4m_140a9c0f0

// @f4 0x140a9c130
// InventoryUserUIInterfaceEntry::InventoryUserUIInterfaceEntry   inventoryuseruiinterface.h:57
namespace f4m_140a9c140 {
extern "C" void InventoryInterface_Handle_ctor_2(void* self, void* src);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void InventoryUserUIInterfaceEntry_AddStackID(void* self, uint32_t value);

struct Cls_140a9c140 {
    uint8_t unk00[8];
    uint32_t capacity;
    uint8_t unk0c[0xc];
    uint32_t size;
    uint32_t pad1c;
    void* data;
};

extern "C" Cls_140a9c140* InventoryUserUIInterfaceEntry_ctor_2(Cls_140a9c140* self, uint32_t* src, uint32_t unused, uint32_t value)
{
    uint32_t v = *src;
    InventoryInterface_Handle_ctor_2(self, &v);
    self->capacity = 0x80000000U;
    BSTArrayBase_ctor(&self->size);
    InventoryUserUIInterfaceEntry_AddStackID(self, value);
    return self;
}
}   // namespace f4m_140a9c140

// @f4 0x140a9c180
// InventoryUserUIUtils::ItemSorter::ItemSorter   inventoryuseruiinterface.h:453
namespace f4m_140a9c190 {
// src: reasoned name. The fields this function touches.
struct Record_140a9c190 {
    char unk0[0x98];
    bool flag;  // 98
};

void InventoryUserUIUtils_ItemChangeComparator_ctor(Record_140a9c190* record);  // sets up the base part

// src: reasoned name. Sets up the base part, stores the flag and returns the record (a constructor, written out).
Record_140a9c190* InventoryUserUIUtils_ItemSorter_ctor(Record_140a9c190* record, bool flag)
{
    InventoryUserUIUtils_ItemChangeComparator_ctor(record);
    record->flag = flag;
    return record;
}
}   // namespace f4m_140a9c190

// @f4 0x140a9c1b0
// QuickContainerStateEvent::QuickContainerStateEvent   hudquickcontainerdatamodel.h:111
namespace f4m_140a9c1c0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0xb8.
struct OptionalInPlaceFb8 {
    char value[0xb8];  // 00
    bool present;       // b8
};

void QuickContainerStateData_ctor(OptionalInPlaceFb8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceFb8* QuickContainerStateEvent_ctor(OptionalInPlaceFb8* optional)
{
    optional->present = false;
    QuickContainerStateData_ctor(optional);
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a9c1c0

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

// @f4 0x140a9c260
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::~BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >   bstarray.inl:155
namespace f4m_140a9c270 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140a9c270

// @f4 0x140a9c2a0
// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<InvInterfaceStateChangeEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a9c2b0 {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInvInterfaceStateChangeEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a9c2b0

// @f4 0x140a9c2e0
// BSTArray<BSTEventSink<OpenContainerMenuEventData> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<OpenContainerMenuEventData> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a9c2f0 {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkOpenContainerMenuEventDataPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a9c2f0

// @f4 0x140a9c320
// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a9c330 {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a9c330

// @f4 0x140a9c360
// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a9c370 {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a9c370

// @f4 0x140a9c3a0
// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a9c3b0 {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a9c3b0

// @f4 0x140a9c3e0
// BSTArray<BSTEventSink<BlockPipboyOpeningEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BlockPipboyOpeningEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a9c3f0 {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBlockPipboyOpeningEventPtrArray::BSTArray_dtor_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a9c3f0

// @f4 0x140a9c420
// BSTArray<BSTEventSink<IsPipboyActiveEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<IsPipboyActiveEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a9c430 {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_8();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkIsPipboyActiveEventPtrArray::BSTArray_dtor_8()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a9c430

// @f4 0x140a9c460
// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a9c470 {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_9();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkQuickContainerStateRequiresUpdatePtrArray::BSTArray_dtor_9()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a9c470

// @f4 0x140a9c4a0
// BSTArray<BSTEventSink<RolloverSuppressedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<RolloverSuppressedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a9c4b0 {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRolloverSuppressedEventPtrArray::BSTArray_dtor_10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a9c4b0

// @f4 0x140a9c4e0
// BSTArray<InventoryUserUIInterfaceEntry const *,BSScrapArrayAllocator>::~BSTArray<InventoryUserUIInterfaceEntry const *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140a9c4f0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_11();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_11()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_140a9c4f0

// @f4 0x140a9c510
// BSTArray<BSTTuple<float,TESForm *>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<float,TESForm *>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a9c520 {
struct BSTTupleFloatTESForm;  // BSTTuple<float,TESForm*>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,TESForm*>, BSTArrayHeapAllocator>
struct BSTTupleFloatTESFormArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_12();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatTESFormArray::BSTArray_dtor_12()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a9c520

// @f4 0x140a9c550
// BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::~BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrap   bstarray.inl:155
namespace f4m_140a9c560 {
// src: PC_PDB_2019 0x140a9c560
// BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short,4> >, BSScrapArrayAllocator>
// ::~BSTArray() (Game/Interface/HUD/HUDQuickContainerDataModel.cpp): destroys the tuples (each frees its small
// array), frees the scrap storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BGSInventoryItem
{
public:
    class Stack;
};

template class BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> >, BSScrapArrayAllocator>;
}   // namespace f4m_140a9c560

// @f4 0x140a9c5e0
// BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >::~BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >   bstarray.inl:155
namespace f4m_140a9c5f0 {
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
void DestroyInlineByteArray128(InlineByteArray128 *array) {
  if (array->Data()) {
    BSTArray_DestructItems(array, 0, array->elements.size);
    BSTSmallArrayHeapAllocatorCore_Deallocate(array);
    array->elements.size = 0;
  }
  BSTArrayBase_dtor(&array->elements);
}
}   // namespace f4m_140a9c5f0

// @f4 0x140a9c630
// BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::~BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a9c640 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_13(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_140a9c640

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

// @f4 0x140a9cd10
// BSTEventSource<InvInterfaceStateChangeEvent>::~BSTEventSource<InvInterfaceStateChangeEvent>
namespace f4m_140a9cd20 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140a9cd20

// @f4 0x140a9cdb0
// BSTEventSource<OpenContainerMenuEventData>::~BSTEventSource<OpenContainerMenuEventData>
namespace f4m_140a9cdc0 {
struct ArrayStorage;
struct ArrayCount;

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage) throw();
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage) throw();
void BSTArrayBase_dtor(ArrayCount* size) throw();

struct ArrayStorage
{
    void* entries;
    uint32_t capacity;

    ~ArrayStorage() throw()
    {
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ArrayCount
{
    uint32_t count;

    ~ArrayCount() throw()
    {
        BSTArrayBase_dtor(this);
    }
};

struct BufferArray : ArrayStorage, ArrayCount
{
    __forceinline ~BufferArray() throw()
    {
        if (entries)
        {
            BSTArrayHeapAllocator_Deallocate(this);
            count = 0;
        }
    }
};

struct EffectBuffers
{
    void* owner;
    BufferArray pending;
    BufferArray active;
    BufferArray retired;

    __forceinline ~EffectBuffers() throw() {}
    void BSTEventSource_dtor_2();
};

void EffectBuffers::BSTEventSource_dtor_2()
{
    this->EffectBuffers::~EffectBuffers();
}
}   // namespace f4m_140a9cdc0

// @f4 0x140a9ce50
// BSTEventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >::~BSTEventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >
namespace f4m_140a9ce60 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_3(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140a9ce60

// @f4 0x140a9cef0
// BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >::~BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >
namespace f4m_140a9cf00 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_4(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140a9cf00

// @f4 0x140a9cf90
// BSTEventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >::~BSTEventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >
namespace f4m_140a9cfa0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_5(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140a9cfa0

// @f4 0x140a9d030
// BSTEventSource<BlockPipboyOpeningEvent>::~BSTEventSource<BlockPipboyOpeningEvent>
namespace f4m_140a9d040 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_6(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140a9d040

// @f4 0x140a9d0d0
// BSTEventSource<IsPipboyActiveEvent>::~BSTEventSource<IsPipboyActiveEvent>
namespace f4m_140a9d0e0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_7(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140a9d0e0

// @f4 0x140a9d170
// BSTEventSource<QuickContainerStateRequiresUpdate>::~BSTEventSource<QuickContainerStateRequiresUpdate>
namespace f4m_140a9d180 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_8(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140a9d180

// @f4 0x140a9d210
// BSTEventSource<RolloverSuppressedEvent>::~BSTEventSource<RolloverSuppressedEvent>
namespace f4m_140a9d220 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_9(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140a9d220

// @f4 0x140a9d2d0
// BSTOptional<MultiActivateManager::ButtonInfo>::~BSTOptional<MultiActivateManager::ButtonInfo>   bstoptional.h:178
namespace f4m_140a9d2e0 {
extern "C" {
    void MultiActivateManager_ButtonInfo_dtor(void* param);
}

void BSTOptional_dtor(void* param) {
    if (((uint8_t*)param)[0x20] != 0) {
        MultiActivateManager_ButtonInfo_dtor(param);
        ((uint8_t*)param)[0x20] = 0;
    }
}
}   // namespace f4m_140a9d2e0

// @f4 0x140a9d2f0
// BSTOptional<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> > >::~BSTOptional<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleM   bstoptional.h:178
namespace f4m_140a9d300 {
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
void BSTOptional_dtor_2(OptionalHandleRef* optional)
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
}   // namespace f4m_140a9d300

// @f4 0x140a9d4e0
// BSTSmallArray<unsigned short,4>::~BSTSmallArray<unsigned short,4>
namespace f4m_140a9d4f0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140a9d4f0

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

// @f4 0x140a9d590
// BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >::~BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >
namespace f4m_140a9d5a0 {
struct Inner
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[0x8];
    Inner inner;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Inner* inner);
void BSTArrayBase_dtor(uint32_t* value);

void BSTTuple_dtor(Object* object)
{
    Inner* inner = &object->inner;
    void* target = (inner->flags & 0x80000000) != 0 ? (void*)&inner->pointer : inner->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(inner);
        inner->value = 0;
    }
    BSTArrayBase_dtor(&inner->value);
}
}   // namespace f4m_140a9d5a0

// @f4 0x140a9d5d0
// BSTValueEvent<QuickContainerStateData>::~BSTValueEvent<QuickContainerStateData>
namespace f4m_140a9d5e0 {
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
void BSTValueEvent_dtor(OptionalStringRecord* optional)
{
    if (optional->present) {
        BSFixedStringCS_dtor(&optional->stringA0);
        BSFixedString_dtor(&optional->string98);
        BSFixedStringCS_dtor(&optional->string90);
        BSTArray_dtor_14(optional);
        optional->present = false;
    }
}
}   // namespace f4m_140a9d5e0

// @f4 0x140a9d620
// BSTValueEventSink<IsPipboyActiveEvent>::~BSTValueEventSink<IsPipboyActiveEvent>   bstvalueevent.h:201
namespace f4m_140a9d630 {
struct PipboyActiveSink
{
    const void* volatile dispatch;
    bool active;
    bool hasValue;
};

struct PipboyActiveSource;
struct PipboyEventState
{
    const void* dispatch;
    uint64_t eventState;
    PipboyActiveSource* Source()
    {
        return reinterpret_cast<PipboyActiveSource*>(this + 1);
    }
};

extern PipboyEventState* DAT_145a65b28;
extern const char DAT_142d18ae8;
extern const char DAT_142d18ad0;
void BSTEventSource_UnregisterSink(PipboyActiveSource* source, PipboyActiveSink* sink);

void BSTValueEventSink_dtor(PipboyActiveSink* sink)
{
    sink->dispatch = &DAT_142d18ae8;
    if (PipboyEventState* events = DAT_145a65b28)
        BSTEventSource_UnregisterSink(events->Source(), sink);
    if (sink->hasValue)
        sink->hasValue = false;
    sink->dispatch = &DAT_142d18ad0;
}
}   // namespace f4m_140a9d630

// @f4 0x140a9d670
// BSTValueEventSink<ViewCasterUpdateEvent>::~BSTValueEventSink<ViewCasterUpdateEvent>   bstvalueevent.h:201
namespace f4m_140a9d680 {
extern "C" void* DAT_142d18ab8;
extern "C" void* DAT_142d18aa0;
extern "C" void* DAT_145a5f758;
extern "C" void BSTEventSource_UnregisterSink_2(void* self, void* sink);

struct BSTValueEventSink_140a9d680 {
    void* vtable;
    uint8_t unk08[0x30];
    uint8_t f38;
    uint8_t unk39[7];
    uint8_t f40;
};

extern "C" void BSTValueEventSink_dtor_2(BSTValueEventSink_140a9d680* self)
{
    self->vtable = &DAT_142d18ab8;
    void* p = DAT_145a5f758;
    if (p != nullptr) {
        BSTEventSource_UnregisterSink_2(reinterpret_cast<uint8_t*>(p) + 0x10, self);
    }
    if (self->f40 != 0) {
        if (self->f38 != 0) {
            self->f38 = 0;
        }
        self->f40 = 0;
    }
    self->vtable = &DAT_142d18aa0;
}
}   // namespace f4m_140a9d680

// @f4 0x140a9d6c0
// BSTValueEventSource<BlockPipboyOpeningEvent>::~BSTValueEventSource<BlockPipboyOpeningEvent>   bstvalueevent.h:343
namespace f4m_140a9d6d0 {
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

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (BlockPipboyOpeningEvent): the event; its value is one byte.
class BlockPipboyOpeningEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<BlockPipboyOpeningEvent>>* DAT_145a65b20;  // where requests come from

void BSTEventSource_UnregisterSink_3(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_BroadcastEvent(BSTValueEventSource<BlockPipboyOpeningEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<BlockPipboyOpeningEvent>::~BSTValueEventSource()
{
    if (DAT_145a65b20) {
        BSTEventSource_UnregisterSink_3(DAT_145a65b20->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<BlockPipboyOpeningEvent>'s destructor, written out as a free function).
void BSTValueEventSource_dtor(BSTValueEventSource<BlockPipboyOpeningEvent>* source)
{
    source->BSTValueEventSource<BlockPipboyOpeningEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140a9d6d0

// @f4 0x140a9d750
// BSTValueEventSource<QuickContainerStateEvent>::~BSTValueEventSource<QuickContainerStateEvent>   bstvalueevent.h:343
namespace f4m_140a9d760 {
// BSTValueEventSource<QuickContainerStateEvent>::~BSTValueEventSource<QuickContainerStateEvent>
//   src: PC_PDB_2019 0x140a9d760
// Drops the requested value events of a HUD quick container: the source leaves the global request-event
// source, the pending value is cleared, and the class falls back to its base vtable.

// Member destroys that stay out of line in the game.
void BSTArray_dtor_14(void *items);  // ~BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >
void BSFixedStringCS_dtor(void *text);   // ~BSFixedStringCS
void BSFixedString_dtor(void *text);   // ~BSFixedString
void BSTValueEventSource_ClearValue(void *source); // BSTValueEventSource<QuickContainerStateEvent>::ClearValue
void BSTEventSource_UnregisterSink_4(void *source, void *sink); // BSTEventSource<BSTValueRequestEvent<QuickContainerStateEvent> >::UnregisterSink

extern const unsigned char DAT_142d18a10[]; // vtable of BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent> >
extern const unsigned char DAT_142d18a28[]; // vtable of BSTValueEventSource<QuickContainerStateEvent>
extern unsigned __int64 DAT_145a65860; // pinstanceS of the global request-event source

struct BSFixedStringCS { // src: PDB 1.10.155
    const char *data;
};

struct QuickContainerStateData { // src: PDB 1.10.155
    unsigned char ItemDataA[0x88]; // BSTSmallArray<InventoryItemDisplayData, 5>
    unsigned int hContainerRef;
    unsigned int hInventoryRef;
    BSFixedStringCS AButtonText;    // 0x98
    BSFixedString ContainerName;    // 0xA0
    BSFixedStringCS PerkButtonText; // 0xA8
    int SelectedClipIndex;          // 0xB0
    int eMode;                      // 0xB4
    bool PerkButtonEnabled;
    bool IsNewContainer;
    bool AddedDroppedItems;
    bool IsLocked;
    bool ButtonAEnabled;
    bool ButtonXEnabled;
    bool RefreshContainerSize;
    bool ContainerActivated;
};

struct BSTOptional { // src: PDB 1.10.155
    union {
        __declspec(align(8)) unsigned char AlignedBuffer[184];
        QuickContainerStateData Value;
    };
    bool hasValue;
};

class BSTValueEventSource { // src: PDB 1.10.155
public:
    void BSTValueEventSource_dtor_2();

    void *__vftable;            // 0x000
    BSTOptional OptionalValue;  // 0x008
    BSSpinLock DataLock;        // 0x0C8
};

void BSTValueEventSource::BSTValueEventSource_dtor_2() {
    BSTOptional *optionalValue = &this->OptionalValue;

    this->__vftable = (void *)DAT_142d18a28;
    if (DAT_145a65860)
        BSTEventSource_UnregisterSink_4((void *)(DAT_145a65860 + 0x10), this);
    BSTValueEventSource_ClearValue(this);
    if (optionalValue->hasValue) {
        BSFixedStringCS_dtor(&optionalValue->Value.PerkButtonText);
        BSFixedString_dtor(&optionalValue->Value.ContainerName);
        BSFixedStringCS_dtor(&optionalValue->Value.AButtonText);
        BSTArray_dtor_14(&optionalValue->Value.ItemDataA);
        optionalValue->hasValue = false;
    }
    this->__vftable = (void *)DAT_142d18a10;
}
}   // namespace f4m_140a9d760

// @f4 0x140a9d7e0
// BSTValueEventSource<RolloverSuppressedEvent>::~BSTValueEventSource<RolloverSuppressedEvent>   bstvalueevent.h:343
namespace f4m_140a9d7f0 {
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

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (RolloverSuppressedEvent): the event; its value is one byte.
class RolloverSuppressedEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<RolloverSuppressedEvent>>* DAT_145a65b18;  // where requests come from

void BSTEventSource_UnregisterSink_5(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_BroadcastEvent_3(BSTValueEventSource<RolloverSuppressedEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<RolloverSuppressedEvent>::~BSTValueEventSource()
{
    if (DAT_145a65b18) {
        BSTEventSource_UnregisterSink_5(DAT_145a65b18->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_BroadcastEvent_3(this);
    }
}

// src: RTTI (BSTValueEventSource<RolloverSuppressedEvent>'s destructor, written out as a free function).
void BSTValueEventSource_dtor_3(BSTValueEventSource<RolloverSuppressedEvent>* source)
{
    source->BSTValueEventSource<RolloverSuppressedEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140a9d7f0

// @f4 0x140a9d870
// BSTGlobalEvent::EventSource<OpenContainerMenuEventData>::~EventSource<OpenContainerMenuEventData>
namespace f4m_140a9d880 {
struct RegisteredObject140a9d880 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_2(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65b08;

void BSTGlobalEvent_EventSource_dtor(RegisteredObject140a9d880* self)
{
    BSTEventSource_dtor_2(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65b08 = nullptr;
}
}   // namespace f4m_140a9d880

// @f4 0x140a9d8a0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >::~EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >
namespace f4m_140a9d8b0 {
struct RegisteredObject140a9d8b0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_3(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65b20;

void BSTGlobalEvent_EventSource_dtor_2(RegisteredObject140a9d8b0* self)
{
    BSTEventSource_dtor_3(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65b20 = nullptr;
}
}   // namespace f4m_140a9d8b0

// @f4 0x140a9d8d0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >::~EventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >
namespace f4m_140a9d8e0 {
struct RegisteredObject140a9d8e0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_4(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65b30;

void BSTGlobalEvent_EventSource_dtor_3(RegisteredObject140a9d8e0* self)
{
    BSTEventSource_dtor_4(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65b30 = nullptr;
}
}   // namespace f4m_140a9d8e0

// @f4 0x140a9d900
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >::~EventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >
namespace f4m_140a9d910 {
namespace BSTGlobalEvent
{
struct KillSDMEvent;
}

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

class BehaviorGraphSpecificDataLookupSingleton;
extern BehaviorGraphSpecificDataLookupSingleton* DAT_145a65b18; // singleton instance

struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Op>
struct BSTSingletonSDM {
    ~BSTSingletonSDM() { DAT_145a65b18 = nullptr; }
};

struct SpecificDataLookupMap;
void BSTEventSource_dtor_5(SpecificDataLookupMap* lookup) throw();

struct SpecificDataLookupMap {
    ~SpecificDataLookupMap() { BSTEventSource_dtor_5(this); }
    void* entries[6];
};

class BehaviorGraphSpecificDataLookupSingleton
    : public BSTSingletonSDM<BehaviorGraphSpecificDataLookupSingleton, BSTSingletonSDMOpStaticBuffer>,
      public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    int ProcessEvent(const BSTGlobalEvent::KillSDMEvent& event, void* source);

    uint64_t unknown08;
    SpecificDataLookupMap lookup;
};

// src: RTTI (BehaviorGraphSpecificDataLookupSingleton, BSTEventSink<BSTGlobalEvent::KillSDMEvent>, BSTSingletonSDM)
void DestroyBehaviorGraphSpecificDataLookupSingleton(BehaviorGraphSpecificDataLookupSingleton* singleton)
{
    singleton->BehaviorGraphSpecificDataLookupSingleton::~BehaviorGraphSpecificDataLookupSingleton();
}
}   // namespace f4m_140a9d910

// @f4 0x140a9d930
// BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>::~EventSource<BlockPipboyOpeningEvent>
namespace f4m_140a9d940 {
struct RegisteredObject140a9d940 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_6(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65b40;

void BSTGlobalEvent_EventSource_dtor_4(RegisteredObject140a9d940* self)
{
    BSTEventSource_dtor_6(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65b40 = nullptr;
}
}   // namespace f4m_140a9d940

// @f4 0x140a9d960
// BSTGlobalEvent::EventSource<IsPipboyActiveEvent>::~EventSource<IsPipboyActiveEvent>
namespace f4m_140a9d970 {
struct RegisteredObject140a9d970 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_7(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65b28;

void BSTGlobalEvent_EventSource_dtor_5(RegisteredObject140a9d970* self)
{
    BSTEventSource_dtor_7(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65b28 = nullptr;
}
}   // namespace f4m_140a9d970

// @f4 0x140a9d990
// BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>::~EventSource<QuickContainerStateRequiresUpdate>
namespace f4m_140a9d9a0 {
struct RegisteredObject140a9d9a0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_8(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65b10;

void BSTGlobalEvent_EventSource_dtor_6(RegisteredObject140a9d9a0* self)
{
    BSTEventSource_dtor_8(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65b10 = nullptr;
}
}   // namespace f4m_140a9d9a0

// @f4 0x140a9d9c0
// BSTGlobalEvent::EventSource<RolloverSuppressedEvent>::~EventSource<RolloverSuppressedEvent>
namespace f4m_140a9d9d0 {
struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct KillEventSource
{
    const void* sinkVtable;
    void* globalEventSource;
    EventSource source;
};

extern const void* const DAT_142c4b900[];
extern KillEventSource* DAT_145a65b38;
void BSTEventSource_dtor_9(EventSource* source);

void BSTGlobalEvent_EventSource_dtor_7(KillEventSource* eventSource)
{
    BSTEventSource_dtor_9(&eventSource->source);
    eventSource->sinkVtable = DAT_142c4b900;
    DAT_145a65b38 = 0;
}
}   // namespace f4m_140a9d9d0

// @f4 0x140a9da50
// MultiActivateManager::ButtonInfo::~ButtonInfo
namespace f4m_140a9da60 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class RefObj_140a9da60
{
public:
    virtual ~RefObj_140a9da60();
    volatile long refCount;   // 0x08
};

struct Holder_140a9da60
{
    void* buffer;            // 0
    uint64_t pad8;
    RefObj_140a9da60* ref;   // 0x10
    void MultiActivateManager_ButtonInfo_dtor();
};

void Holder_140a9da60::MultiActivateManager_ButtonInfo_dtor()
{
    RefObj_140a9da60* r = ref;
    if (r && _InterlockedDecrement(&r->refCount) == 0)
        delete r;
    void* mem = buffer;
    if (mem) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, mem, false);
        buffer = 0;
    }
}
}   // namespace f4m_140a9da60

// @f4 0x140a9dac0
// InventoryUserUIInterface::~InventoryUserUIInterface
namespace f4m_140a9dad0 {
void BSTArray_Clear(void* apArray, bool abClear);              // BSTArray<...>::Clear
void BSTArrayBase_dtor(BSTArrayBase* apBase);                     // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);       // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void BSTEventSource_dtor(void* apThis);                             // BSTEventSource<InvInterfaceStateChangeEvent>::~BSTEventSource

// InventoryUserUIInterface  // src: PDB 1.10.155
struct InventoryUserUIInterface
{
    char base[0x60];                    // BSTEventSource<InvInterfaceStateChangeEvent>
    struct StackedEntriesArray
    {
        BSTArrayHeapAllocator allocator;   // 0x60
        BSTArrayBase arrayBase;            // 0x70
    } StackedEntriesA;
};

// InventoryUserUIInterface::~InventoryUserUIInterface  // src: PDB 1.10.155
void InventoryUserUIInterface_dtor(InventoryUserUIInterface* apThis)
{
    BSTArray_Clear(&apThis->StackedEntriesA, true);
    BSTArrayBase_dtor(&apThis->StackedEntriesA.arrayBase);
    BSTArrayHeapAllocator_dtor(&apThis->StackedEntriesA.allocator);
    BSTEventSource_dtor(apThis);
}
}   // namespace f4m_140a9dad0

// @f4 0x140a9db00
// InventoryUserUIInterfaceEntry::~InventoryUserUIInterfaceEntry
namespace f4m_140a9db10 {
struct SmallArray;
struct ArrayCount;
void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
};

// A small array: capacity with an inline-storage flag, data, count.  src: reasoned name
struct SmallArray {
    uint32_t capacity;
    char unknown004[4];
    void* data;
    ArrayCount count;

    void* Data() { return (capacity & 0x80000000) ? (void*)&data : data; }
    void Destroy()
    {
        if (Data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            count.size = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

// src: reasoned name
struct Object {
    void** vtable;
    SmallArray array;
};

void InventoryInterface_Handle_dtor(Object* object);

// Frees the array, then runs the base teardown.
void InventoryUserUIInterfaceEntry_dtor(Object* object)
{
    object->array.Destroy();
    InventoryInterface_Handle_dtor(object);
}
}   // namespace f4m_140a9db10

// @f4 0x140a9db50
// InventoryUserUIUtils::ItemChangeComparator::~ItemChangeComparator
namespace f4m_140a9db60 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void InventoryUserUIUtils_ItemChangeComparator_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140a9db60

// @f4 0x140a9db90
// InventoryUserUIUtils::ItemSorter::~ItemSorter
namespace f4m_140a9dba0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void InventoryUserUIUtils_ItemSorter_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140a9dba0

// @f4 0x140a9dbd0
// QuickContainerStateEvent::~QuickContainerStateEvent
namespace f4m_140a9dbe0 {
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
void QuickContainerStateEvent_dtor(OptionalStringRecord* optional)
{
    if (optional->present) {
        BSFixedStringCS_dtor(&optional->stringA0);
        BSFixedString_dtor(&optional->string98);
        BSFixedStringCS_dtor(&optional->string90);
        BSTArray_dtor_14(optional);
        optional->present = false;
    }
}
}   // namespace f4m_140a9dbe0

// @f4 0x140a9dc40
// BSTOptional<ViewCasterUpdateData>::operator=   bstoptional.h:200
namespace f4m_140a9dc50 {
extern "C" void BSTOptional_SetValue(void* self, void* other);

struct Obj_140a9dc50 {
    uint8_t unk00[0x30];
    uint8_t unk30;
    uint8_t unk31[7];
    uint8_t unk38;
};

extern "C" Obj_140a9dc50* BSTOptional_op_assign(Obj_140a9dc50* self, Obj_140a9dc50* other)
{
    if (other != self) {
        if (other->unk38 != 0) {
            BSTOptional_SetValue(self, other);
            return self;
        }
        if (self->unk38 != 0) {
            if (self->unk30 != 0) {
                self->unk30 = 0;
            }
            self->unk38 = 0;
        }
    }
    return self;
}
}   // namespace f4m_140a9dc50

// @f4 0x140a9dc80
// BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_140a9dc90 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted140a9dc90 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer140a9dc90 {
    RefCounted140a9dc90* object;

    SmartPointer140a9dc90* BSTSmartPointer_op_assign(const SmartPointer140a9dc90& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer140a9dc90* SmartPointer140a9dc90::BSTSmartPointer_op_assign(const SmartPointer140a9dc90& other)
{
    RefCounted140a9dc90* newObject = other.object;
    RefCounted140a9dc90* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_140a9dc90

// @f4 0x140a9dcc0
// MultiActivateManager::ButtonInfo::operator=
namespace f4m_140a9dcd0 {
extern "C" void BSStringT_Set(void* self, void* name, uint32_t flags);
extern "C" char DAT_142c4bb83;

struct Cls_140a9dcd0 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint8_t unk1c;
};

struct RefCounted_140a9dcd0 {
    void** vtable;
    volatile long refCount;
};

extern "C" Cls_140a9dcd0* MultiActivateManager_ButtonInfo_op_assign(Cls_140a9dcd0* self, Cls_140a9dcd0* other)
{
    void* rax = other->unk00;
    void* rdx = &DAT_142c4bb83;
    if (rax != nullptr) {
        rdx = rax;
    }
    BSStringT_Set(self, rdx, 0);

    void* src = other->unk10;
    void* dst = self->unk10;
    if (src != dst) {
        if (src != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_140a9dcd0*>(src)->refCount);
        }
        self->unk10 = src;
        if (dst != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140a9dcd0*>(dst)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(dst);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(dst, 1);
            }
        }
    }

    self->unk18 = other->unk18;
    self->unk1c = other->unk1c;
    return self;
}
}   // namespace f4m_140a9dcd0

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

// @f4 0x140a9f780
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >::`scalar deleting destructor'
namespace f4m_140a9f790 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a9f790

// @f4 0x140a9f7d0
// BSTEventSink<ClearQuickContainerEvent>::`scalar deleting destructor'
namespace f4m_140a9f7e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct ClearQuickContainerEvent;

// src: RTTI (BSTEventSink<ClearQuickContainerEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<ClearQuickContainerEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a9f7e0

// @f4 0x140a9f820
// BSTEventSink<OpenContainerMenuEventData>::`scalar deleting destructor'
namespace f4m_140a9f830 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct OpenContainerMenuEventData;

// src: RTTI (BSTEventSink<OpenContainerMenuEventData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<OpenContainerMenuEventData>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a9f830

// @f4 0x140a9f870
// BSTEventSink<TESContainerChangedEvent>::`scalar deleting destructor'
namespace f4m_140a9f880 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESContainerChangedEvent;

// src: RTTI (BSTEventSink<TESContainerChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* BSTEventSink<TESContainerChangedEvent>::BSTEventSink_scalar_deleting_destructor_3(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a9f880

// @f4 0x140a9f8c0
// BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> >::`scalar deleting destructor'
namespace f4m_140a9f8d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d18a70[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    *self = DAT_142d18a70;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a9f8d0

// @f4 0x140a9f910
// BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent> >::`scalar deleting destructor'
namespace f4m_140a9f920 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d18a10[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    *self = DAT_142d18a10;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a9f920

// @f4 0x140a9f960
// BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> >::`scalar deleting destructor'
namespace f4m_140a9f970 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d18a40[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    *self = DAT_142d18a40;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a9f970

// @f4 0x140a9f9b0
// BSTEventSink<IsPipboyActiveEvent>::`scalar deleting destructor'
namespace f4m_140a9f9c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class IsPipboyActiveEvent;

// src: RTTI (BSTEventSink<IsPipboyActiveEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_7(unsigned int flags);
};

template <>
void* BSTEventSink<IsPipboyActiveEvent>::BSTEventSink_scalar_deleting_destructor_7(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a9f9c0

// @f4 0x140a9fa00
// BSTEventSink<MenuModeChangeEvent>::`scalar deleting destructor'
namespace f4m_140a9fa10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MenuModeChangeEvent;

// src: RTTI (BSTEventSink<MenuModeChangeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_8(unsigned int flags);
};

template <>
void* BSTEventSink<MenuModeChangeEvent>::BSTEventSink_scalar_deleting_destructor_8(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a9fa10

// @f4 0x140a9fa50
// BSTEventSink<ViewCasterUpdateEvent>::`scalar deleting destructor'
namespace f4m_140a9fa60 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ViewCasterUpdateEvent;

// src: RTTI (BSTEventSink<ViewCasterUpdateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_9(unsigned int flags);
};

template <>
void* BSTEventSink<ViewCasterUpdateEvent>::BSTEventSink_scalar_deleting_destructor_9(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a9fa60

// @f4 0x140a9faa0
// BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >::`scalar deleting destructor'
namespace f4m_140a9fab0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Small-array block: one pointer inline (flag bit 31 set), otherwise on the heap.
struct SmallPointerAllocator
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        void** heapItems;
        void* localItems[1];
    };  // 0x08

    void** data() { return (capacityAndFlags & 0x80000000) ? localItems : heapItems; }
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallPointerAllocator* allocator);
void BSTArrayBase_dtor(uint32_t* arrayBase);

// Small pointer array: the block followed by the element count.
struct SmallPointerArray
{
    SmallPointerAllocator allocator;  // 0x00
    uint32_t size;                    // 0x10

    ~SmallPointerArray()
    {
        if (allocator.data())
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};

// Heap object holding a small pointer array.
struct PointerListHolder
{
    void* owner;
    SmallPointerArray items;  // 0x08

    PointerListHolder* BSTTuple_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: frees the array's heap block, then the holder itself when asked to.
PointerListHolder* PointerListHolder::BSTTuple_scalar_deleting_destructor(uint32_t flags)
{
    items.~SmallPointerArray();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140a9fab0

// @f4 0x140a9fb30
// BSTValueEventSink<IsPipboyActiveEvent>::`scalar deleting destructor'
namespace f4m_140a9fb40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (IsPipboyActiveEvent): the event; its value is one byte.
class IsPipboyActiveEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<IsPipboyActiveEvent>* DAT_145a65b28;  // the event's value source

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<IsPipboyActiveEvent>::~BSTValueEventSink()
{
    if (DAT_145a65b28) {
        BSTEventSource_UnregisterSink(DAT_145a65b28->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<IsPipboyActiveEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<IsPipboyActiveEvent>* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<IsPipboyActiveEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<IsPipboyActiveEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a9fb40

// @f4 0x140a9fbc0
// BSTValueEventSink<ViewCasterUpdateEvent>::`scalar deleting destructor'
namespace f4m_140a9fbd0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2* DAT_145a5f758;
extern int DAT_1438cce00;
extern unsigned char DAT_142d18aa0[];
extern unsigned char DAT_142d18ab8[];
extern unsigned char DAT_1438cc980[];
void* BSTEventSource_UnregisterSink_2(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSink_scalar_deleting_destructor_2(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d18ab8;
    if (DAT_145a5f758 != 0)
    {
        BSTEventSource_UnregisterSink_2(&DAT_145a5f758->m10, apArg1);
    }
    if (apArg1->m40 != 0)
    {
        if (apArg1->m38 != 0)
        {
            apArg1->m38 = 0;
        }
        apArg1->m40 = 0;
    }
    apArg1->m0 = DAT_142d18aa0;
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
}   // namespace f4m_140a9fbd0

// @f4 0x140a9fc60
// BSTValueEventSource<BlockPipboyOpeningEvent>::`scalar deleting destructor'
namespace f4m_140a9fc70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a9fc70

// @f4 0x140a9fcc0
// BSTValueEventSource<QuickContainerStateEvent>::`scalar deleting destructor'
namespace f4m_140a9fcd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor_2(apArg1, apArg2);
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
}   // namespace f4m_140a9fcd0

// @f4 0x140a9fd20
// BSTValueEventSource<RolloverSuppressedEvent>::`scalar deleting destructor'
namespace f4m_140a9fd30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor_3(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor_3(apArg1, apArg2);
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
}   // namespace f4m_140a9fd30

// @f4 0x140a9fd80
// BSTGlobalEvent::EventSource<OpenContainerMenuEventData>::`scalar deleting destructor'
namespace f4m_140a9fd90 {
extern void* DAT_145a65b08;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfOpenContainerMenuEventData; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfOpenContainerMenuEventData(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65b08 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a9fd90

// @f4 0x140a9fdf0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >::`scalar deleting destructor'
namespace f4m_140a9fe00 {
extern void* DAT_145a65b20;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_3(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventBlockPipboyOpeningEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventBlockPipboyOpeningEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_3(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65b20 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a9fe00

// @f4 0x140a9fe60
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >::`scalar deleting destructor'
namespace f4m_140a9fe70 {
extern void* DAT_145a65b30;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_4(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventIsPipboyActiveEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventIsPipboyActiveEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_4(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65b30 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a9fe70

// @f4 0x140a9fed0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >::`scalar deleting destructor'
namespace f4m_140a9fee0 {
extern void* DAT_145a65b18;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_5(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventRolloverSuppressedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventRolloverSuppressedEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_5(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65b18 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a9fee0

// @f4 0x140a9ff40
// BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>::`scalar deleting destructor'
namespace f4m_140a9ff50 {
extern void* DAT_145a65b40;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_6(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfBlockPipboyOpeningEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfBlockPipboyOpeningEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_6(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65b40 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a9ff50

// @f4 0x140a9ffb0
// BSTGlobalEvent::EventSource<IsPipboyActiveEvent>::`scalar deleting destructor'
namespace f4m_140a9ffc0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a65b28;

struct EventSource140a9ffc0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a9ffc0* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_7(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a9ffc0* EventSource140a9ffc0::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor_7(source);
    vftable = DAT_142c4b900;
    DAT_145a65b28 = NULL;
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
}   // namespace f4m_140a9ffc0

// @f4 0x140aa0020
// BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>::`scalar deleting destructor'
namespace f4m_140aa0030 {
extern void* DAT_145a65b10;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_8(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfQuickContainerStateRequiresUpdate; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfQuickContainerStateRequiresUpdate(void* object, uint32_t flags) {
    BSTEventSource_dtor_8(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65b10 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aa0030

// @f4 0x140aa0090
// BSTGlobalEvent::EventSource<RolloverSuppressedEvent>::`scalar deleting destructor'
namespace f4m_140aa00a0 {
extern void* DAT_145a65b38;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_9(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfRolloverSuppressedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfRolloverSuppressedEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_9(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65b38 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aa00a0

// @f4 0x140aa0100
// MultiActivateManager::ButtonInfo::`scalar deleting destructor'
namespace f4m_140aa0110 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MultiActivateManager_ButtonInfo_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MultiActivateManager_ButtonInfo_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MultiActivateManager_ButtonInfo_dtor(apArg1, apArg2);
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
}   // namespace f4m_140aa0110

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

// @f4 0x140aa01c0
// InventoryUserUIInterfaceEntry::`scalar deleting destructor'
namespace f4m_140aa01d0 {
class MemoryManager
{
    friend class InventoryUserUIInterfaceEntry;

public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

extern MemoryManager DAT_1438cc980;     // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

namespace InventoryInterface
{
    class Handle
    {
    public:
        ~Handle() throw();

        uint32_t id;
    };
}

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate() throw();

    uint32_t uiCapacity;        // 0x00 (bit 31: local storage)
    char pad04[4];
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return (uiCapacity & 0x80000000) ? (void*)Local : Heap; }

    union
    {
        void* Heap;
        char Local[N];
    };
};

// BSTArrayBase with its out-of-line (protected) destructor 0x141b10fc0.
class BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
public:
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTSmallArray() throw()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class InventoryUserUIInterfaceEntry
{
public:
    static void operator delete(void* apMemory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(apMemory, false);
    }

    void* InventoryUserUIInterfaceEntry_scalar_deleting_destructor(uint32_t auiFlags);

    InventoryInterface::Handle hInvHandle;              // 0x00
    BSTSmallArray<unsigned short, 4> usStackIndexA;     // 0x08
};

// src: PC_PDB_2019 0x140aa01d0 (InventoryUserUIInterfaceEntry::`scalar deleting destructor')
void* InventoryUserUIInterfaceEntry::InventoryUserUIInterfaceEntry_scalar_deleting_destructor(uint32_t auiFlags)
{
    this->InventoryUserUIInterfaceEntry::~InventoryUserUIInterfaceEntry();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140aa01d0

// @f4 0x140aa0270
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::Add   bstarray.inl:584
namespace f4m_140aa0280 {
extern void* DAT_142c4b9d0;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor_140aa0280 {
    void* vftable;
    void* allocator;
};

struct SmallArray_140aa0280 {
    uint32_t m_o0;
    uint32_t m_pad;
    uint16_t* m_o8;
    uint8_t m_o10;
};

uint32_t BSTArray_Add(SmallArray_140aa0280* pThis, uint16_t* pVal) {
    Functor_140aa0280 functor;
    functor.vftable = &DAT_142c4b9d0;
    functor.allocator = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->m_o0 & 0x7FFFFFFF, 2);
    if (idx != 0xFFFFFFFF) {
        uint16_t* pData = (pThis->m_o0 & 0x80000000) ? (uint16_t*)&pThis->m_o8 : pThis->m_o8;
        uint16_t* pElem = pData + idx;
        if (pElem) {
            *pElem = *pVal;
        }
    }
    return idx;
}
}   // namespace f4m_140aa0280

// @f4 0x140aa02f0
// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aa0300 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa0300

// @f4 0x140aa0350
// BSTArray<BSTEventSink<OpenContainerMenuEventData> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aa0360 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa0360

// @f4 0x140aa03b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aa03c0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa03c0

// @f4 0x140aa0410
// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aa0420 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_5(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa0420

// @f4 0x140aa0470
// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aa0480 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_6(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa0480

// @f4 0x140aa04d0
// BSTArray<BSTEventSink<BlockPipboyOpeningEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aa04e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_7(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa04e0

// @f4 0x140aa0530
// BSTArray<BSTEventSink<IsPipboyActiveEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aa0540 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_8(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa0540

// @f4 0x140aa0590
// BSTArray<BSTEventSink<MenuModeChangeEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aa05a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_9(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa05a0

// @f4 0x140aa05f0
// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aa0600 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_10(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa0600

// @f4 0x140aa0650
// BSTArray<BSTEventSink<RolloverSuppressedEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aa0660 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_11(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa0660

// @f4 0x140aa06b0
// BSTArray<InventoryUserUIInterfaceEntry const *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_140aa06c0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_Add_12(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_140aa06c0

// @f4 0x140aa0710
// BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140aa0720 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140aa0720Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class Unknown140aa0720Stack;
class Unknown140aa0720Indices;

// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::BSTArray(const BSTArray&)  src: f4decomp_symbols.json
void BSTArray_ctor(Unknown140aa0720Indices* array, const Unknown140aa0720Indices* other) throw();

// A BSTSmallArray<unsigned short,4>: up to four indices kept in place, more on the heap.
// src: PC_PDB_2019 BSTSmallArray<unsigned short,4>
class Unknown140aa0720Indices {
public:
    Unknown140aa0720Indices(const Unknown140aa0720Indices& other) { BSTArray_ctor(this, &other); }

    uint32_t capacityAndFlag;
    void* heapOrLocal;
    BSTArrayBase base;
};

// An inventory stack and the indices that belong to it.
// src: PC_PDB_2019 BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >
struct Unknown140aa0720Tuple {
    Unknown140aa0720Tuple(const Unknown140aa0720Tuple& other) : first(other.first), second(other.second) {}

    const Unknown140aa0720Stack* first;
    Unknown140aa0720Indices second;
};

// A BSScrapArray of stack/index pairs.
class Unknown140aa0720Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Adds a copy of aValue and returns its index.
    // src: PC_PDB_2019 0x140aa0720 (BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::Add)
    uint32_t BSTArray_Add_13(const Unknown140aa0720Tuple& aValue);
};

uint32_t Unknown140aa0720Array::BSTArray_Add_13(const Unknown140aa0720Tuple& aValue)
{
    Unknown140aa0720Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(Unknown140aa0720Tuple));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown140aa0720Tuple*>(pBuffer) + index) Unknown140aa0720Tuple(aValue);
    }
    return index;
}
}   // namespace f4m_140aa0720

// @f4 0x140aa07a0
// BSTArray<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >::Add   bstarray.inl:602
namespace f4m_140aa07b0 {
extern void* DAT_142d18d38;
extern void* DAT_142c496c8;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall InventoryItemDisplayData_ctor(void* a1, void* a2);

struct Functor_140aa07b0 {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall BSTArray_Add_14(void* pThis, void* a2) {
    Functor_140aa07b0 functor;
    functor.m_o0 = &DAT_142d18d38;
    functor.m_o8 = pThis;
    uint32_t cap = *reinterpret_cast<uint32_t*>(pThis) & 0x7fffffffu;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<uint8_t*>(pThis) + 0x80, &functor, cap, 0x18);
    functor.m_o0 = &DAT_142c496c8;
    uint8_t* base = (*reinterpret_cast<uint32_t*>(pThis) & 0x80000000u)
        ? (static_cast<uint8_t*>(pThis) + 8)
        : *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pThis) + 8);
    uint8_t* elem = base + static_cast<uint64_t>(idx) * 0x18;
    if (elem) {
        InventoryItemDisplayData_ctor(elem, a2);
    }
    return idx;
}
}   // namespace f4m_140aa07b0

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

// @f4 0x140aa0a50
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0a60 {
extern const void* const DAT_142c4b9d0[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize2(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142c4b9d0, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x2);
}
}   // namespace f4m_140aa0a60

// @f4 0x140aa0a90
// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0aa0 {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInvInterfaceStateChangeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInvInterfaceStateChangeEvent*));
}
}   // namespace f4m_140aa0aa0

// @f4 0x140aa0ad0
// BSTArray<BSTEventSink<OpenContainerMenuEventData> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0ae0 {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkOpenContainerMenuEventDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkOpenContainerMenuEventData*));
}
}   // namespace f4m_140aa0ae0

// @f4 0x140aa0b10
// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0b20 {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent*));
}
}   // namespace f4m_140aa0b20

// @f4 0x140aa0b50
// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0b60 {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent*));
}
}   // namespace f4m_140aa0b60

// @f4 0x140aa0b90
// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0ba0 {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent*));
}
}   // namespace f4m_140aa0ba0

// @f4 0x140aa0bd0
// BSTArray<BSTEventSink<BlockPipboyOpeningEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0be0 {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBlockPipboyOpeningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBlockPipboyOpeningEvent*));
}
}   // namespace f4m_140aa0be0

// @f4 0x140aa0c10
// BSTArray<BSTEventSink<IsPipboyActiveEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0c20 {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkIsPipboyActiveEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkIsPipboyActiveEvent*));
}
}   // namespace f4m_140aa0c20

// @f4 0x140aa0c50
// BSTArray<BSTEventSink<MenuModeChangeEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0c60 {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMenuModeChangeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMenuModeChangeEvent*));
}
}   // namespace f4m_140aa0c60

// @f4 0x140aa0c90
// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0ca0 {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkQuickContainerStateRequiresUpdatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkQuickContainerStateRequiresUpdate*));
}
}   // namespace f4m_140aa0ca0

// @f4 0x140aa0cd0
// BSTArray<BSTEventSink<RolloverSuppressedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0ce0 {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRolloverSuppressedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRolloverSuppressedEvent*));
}
}   // namespace f4m_140aa0ce0

// @f4 0x140aa0d10
// BSTArray<InventoryUserUIInterfaceEntry const *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0d20 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140aa0d20

// @f4 0x140aa0d50
// BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0d60 {
// A BSTArray of 0x20-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray20 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x20-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(ScrapArray20* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x20);
}
}   // namespace f4m_140aa0d60

// @f4 0x140aa0d90
// BSTArray<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0da0 {
extern const void* const DAT_142d18d38[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize18(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142d18d38, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x80)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x18);
}
}   // namespace f4m_140aa0da0

// @f4 0x140aa0dd0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >::Allocate   bstarray.h:838
namespace f4m_140aa0de0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 120); }
}   // namespace f4m_140aa0de0

// @f4 0x140aa0de0
// BSTSmallArrayHeapAllocator<120>::Allocate   bstsmallarray.inl:36
namespace f4m_140aa0df0 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x78);
}
}   // namespace f4m_140aa0df0

// @f4 0x140aa0df0
// BSTValueEventSource<BlockPipboyOpeningEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140aa0e00 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a65b40;
extern char DAT_145a65e60;
extern char* DAT_1458cec18;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ctor_6(void* table, char* name);
void BSTEventSource_Notify_4(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a65b40)
            DAT_145a65b40 = BSTGlobalEvent_EventSource_ctor_6(&DAT_145a65e60, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_4(&DAT_145a65b40->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a65b40)
            DAT_145a65b40 = BSTGlobalEvent_EventSource_ctor_6(&DAT_145a65e60, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_4(&DAT_145a65b40->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140aa0e00

// @f4 0x140aa1040
// BSTValueEventSource<RolloverSuppressedEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140aa1050 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a65b38;
extern char DAT_145a65df0;
extern char* DAT_1458cec18;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ctor_8(void* table, char* name);
void BSTEventSource_Notify_6(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_BroadcastEvent_3(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a65b38)
            DAT_145a65b38 = BSTGlobalEvent_EventSource_ctor_8(&DAT_145a65df0, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_6(&DAT_145a65b38->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a65b38)
            DAT_145a65b38 = BSTGlobalEvent_EventSource_ctor_8(&DAT_145a65df0, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_6(&DAT_145a65b38->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140aa1050

// @f4 0x140aa1110
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::Clear   bstarray.inl:1188
namespace f4m_140aa1120 {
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

// A small array keeping up to 0x8 bytes inline (count after the inline space).
struct SmallArray8 : public BSTSmallArrayHeapAllocator<0x8>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void BSTArray_Clear_2(SmallArray8* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_140aa1120

// @f4 0x140aa1150
// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa1160 {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInvInterfaceStateChangeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa1160

// @f4 0x140aa1180
// BSTArray<BSTEventSink<OpenContainerMenuEventData> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa1190 {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkOpenContainerMenuEventDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa1190

// @f4 0x140aa11b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa11c0 {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa11c0

// @f4 0x140aa11e0
// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa11f0 {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa11f0

// @f4 0x140aa1210
// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa1220 {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa1220

// @f4 0x140aa1240
// BSTArray<BSTEventSink<BlockPipboyOpeningEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa1250 {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBlockPipboyOpeningEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa1250

// @f4 0x140aa1270
// BSTArray<BSTEventSink<IsPipboyActiveEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa1280 {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkIsPipboyActiveEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa1280

// @f4 0x140aa12a0
// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa12b0 {
struct Buffer
{
    void* data;
    uint64_t capacity;
    uint32_t size;
};

void BSTArrayHeapAllocator_Deallocate(Buffer* buffer);

void BSTArray_Clear_3(Buffer* buffer, bool release)
{
    if (buffer->data)
    {
        if (release)
            BSTArrayHeapAllocator_Deallocate(buffer);
        buffer->size = 0;
    }
}
}   // namespace f4m_140aa12b0

// @f4 0x140aa12d0
// BSTArray<BSTEventSink<RolloverSuppressedEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa12e0 {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRolloverSuppressedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa12e0

// @f4 0x140aa1300
// BSTArray<InventoryUserUIInterfaceEntry const *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa1310 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_4(bool enable);
};

void NiCamera::BSTArray_Clear_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140aa1310

// @f4 0x140aa1330
// BSTArray<BSTTuple<float,TESForm *>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa1340 {
struct BSTTupleFloatTESForm;  // BSTTuple<float,TESForm*>

// BSTArray<BSTTuple<float,TESForm*>, BSTArrayHeapAllocator>
struct BSTTupleFloatTESFormArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatTESFormArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aa1340

// @f4 0x140aa1360
// BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa1370 {
// src: PC_PDB_2019 0x140aa1370
// void BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short,4> >, BSScrapArrayAllocator>
// ::Clear(bool abFreeMemory) (Game/Interface/HUD/HUDQuickContainerDataModel.cpp): destroys the tuples (each frees its
// small array) and, when asked, frees the scrap storage.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BGSInventoryItem
{
public:
    class Stack;
};

template void BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> >, BSScrapArrayAllocator>::Clear(
    bool abFreeMemory);
}   // namespace f4m_140aa1370

// @f4 0x140aa1400
// BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >::Clear   bstarray.inl:1188
namespace f4m_140aa1410 {
extern "C" void BSTArray_DestructItems(void* self, uint32_t a, uint32_t b);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

struct Cls_140aa1410 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x78];
    uint32_t count88;
};

extern "C" void BSTArray_Clear_5(Cls_140aa1410* self, uint8_t flag)
{
    void* p;
    if (self->flags & 0x80000000U) {
        p = &self->data;
    } else {
        p = self->data;
    }
    if (p != nullptr) {
        BSTArray_DestructItems(self, 0, self->count88);
        if (flag != 0) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        }
        self->count88 = 0;
    }
}
}   // namespace f4m_140aa1410

// @f4 0x140aa1540
// BSTOptional<MultiActivateManager::ButtonInfo>::ClearValue   bstoptional.h:187
namespace f4m_140aa1550 {
extern "C" {
    void MultiActivateManager_ButtonInfo_dtor(void* param);
}

void BSTOptional_ClearValue(void* param) {
    if (((uint8_t*)param)[0x20] != 0) {
        MultiActivateManager_ButtonInfo_dtor(param);
        ((uint8_t*)param)[0x20] = 0;
    }
}
}   // namespace f4m_140aa1550

// @f4 0x140aa1560
// BSTOptional<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> > >::ClearValue   bstoptional.h:187
namespace f4m_140aa1570 {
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
void BSTOptional_ClearValue_2(OptionalHandleRef* optional)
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
}   // namespace f4m_140aa1570

// @f4 0x140aa15d0
// BSTValueEventSource<BlockPipboyOpeningEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140aa15e0 {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ClearValue_2(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BroadcastEvent(source);
}
}   // namespace f4m_140aa15e0

// @f4 0x140aa16e0
// BSTValueEventSource<RolloverSuppressedEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140aa16f0 {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_BroadcastEvent_3(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ClearValue_3(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BroadcastEvent_3(source);
}
}   // namespace f4m_140aa16f0

// @f4 0x140aa1750
// BSTArray<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140aa1760 {
class BSFixedStringCS {
    const char* data;
};

class InventoryItemDisplayData;
extern InventoryItemDisplayData* InventoryItemDisplayData_ctor_2(InventoryItemDisplayData*);

class InventoryItemDisplayData {
    BSFixedStringCS itemName;
    unsigned itemCount;
    unsigned equipState;
    unsigned filterFlag;
    bool isLegendary;
    bool isFavorite;
    bool isTaggedForSearch;
    bool isBetterThanEquippedItem;
};

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    void* GetData() {
        return (capacity & 0x80000000u) ? local : heap;
    }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140aa1760
void BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    InventoryItemDisplayData* next = static_cast<InventoryItemDisplayData*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        if (next)
            InventoryItemDisplayData_ctor_2(next);
}
}   // namespace f4m_140aa1760

// @f4 0x140aa18d0
// BSTOptional<MultiActivateManager::ButtonInfo>::Create   bstoptional.h:358
namespace f4m_140aa18e0 {
// addr: 0x140aa18e0
// src: reasoned name, PC_PDB_2019 0x140aa18e0

extern "C" char DAT_142c4bb83[];
extern "C" bool BSStringT_Set(void* apString, const char* apText, unsigned __int64 auiLength);

struct RefCounted_140aa18e0
{
    void* vtbl;
    long refCount;
};

struct ButtonInfo_140aa18e0
{
    char* pString;
    unsigned short uiLength;
    unsigned short uiCapacity;
    RefCounted_140aa18e0* pObject;
    unsigned int uiValue;
    bool bFlag;
};

struct BSTOptional_140aa18e0
{
    ButtonInfo_140aa18e0 value;
    bool hasValue;
};

void BSTOptional_Create(BSTOptional_140aa18e0* self, const ButtonInfo_140aa18e0& arValue)
{
    if (self) {
        ButtonInfo_140aa18e0* pInfo = &self->value;
        pInfo->pString = 0;
        pInfo->uiLength = 0;
        pInfo->uiCapacity = 0;
        BSStringT_Set(pInfo, arValue.pString ? arValue.pString : DAT_142c4bb83, 0);
        pInfo->pObject = arValue.pObject;
        if (arValue.pObject)
            _InterlockedIncrement(&arValue.pObject->refCount);
        pInfo->uiValue = arValue.uiValue;
        pInfo->bFlag = arValue.bFlag;
    }
    self->hasValue = true;
}
}   // namespace f4m_140aa18e0

// @f4 0x140aa1990
// BSTOptional<BSFixedStringCS>::Create   bstoptional.h:358
namespace f4m_140aa19a0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalPlacedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedStringCS_ctor_2(OptionalPlacedF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_Create_2(OptionalPlacedF8* optional)
{
    if (optional) {
        BSFixedStringCS_ctor_2(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140aa19a0

// @f4 0x140aa19e0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >::Deallocate   bstarray.h:847
namespace f4m_140aa19f0 {
class ForwardTarget;

void* BSTSmallArrayHeapAllocatorCore_Deallocate(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* BSTArrayAllocatorFunctor_Deallocate(ForwardOwner8* owner)
{
    return BSTSmallArrayHeapAllocatorCore_Deallocate(owner->target);
}
}   // namespace f4m_140aa19f0

// @f4 0x140aa19f0
// BSTSmallArrayHeapAllocator<128>::Deallocate   bstsmallarray.inl:59
namespace f4m_140aa1a00 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_140aa1a00

// @f4 0x140aa1a00
// BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<OpenContainerMenuEventData> >::Destroy   bstsingleton.h:225
namespace f4m_140aa1a10 {
// BSTSingletonSDMOpStaticBuffer_Destroy: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aa1a10 {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy();
};

void Object_140aa1a10::BSTSingletonSDMOpStaticBuffer_Destroy()
{
    Unk00(0);
}
}   // namespace f4m_140aa1a10

// @f4 0x140aa1a10
// BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> > >::Destroy   bstsingleton.h:225
namespace f4m_140aa1a20 {
// BSTSingletonSDMOpStaticBuffer_Destroy_2: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aa1a20 {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_2();
};

void Object_140aa1a20::BSTSingletonSDMOpStaticBuffer_Destroy_2()
{
    Unk00(0);
}
}   // namespace f4m_140aa1a20

// @f4 0x140aa1a20
// BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent> > >::Destroy   bstsingleton.h:225
namespace f4m_140aa1a30 {
// BSTSingletonSDMOpStaticBuffer_Destroy_3: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aa1a30 {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_3();
};

void Object_140aa1a30::BSTSingletonSDMOpStaticBuffer_Destroy_3()
{
    Unk00(0);
}
}   // namespace f4m_140aa1a30

// @f4 0x140aa1a30
// BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent> > >::Destroy   bstsingleton.h:225
namespace f4m_140aa1a40 {
struct Object_140aa1a40
{
    virtual void Call(uint32_t flags); // slot 0

    void BSTSingletonSDMOpStaticBuffer_Destroy_4();
};

// Calls virtual function 0 with 0.
void Object_140aa1a40::BSTSingletonSDMOpStaticBuffer_Destroy_4()
{
    Call(0);
}
}   // namespace f4m_140aa1a40

// @f4 0x140aa1a40
// BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent> >::Destroy   bstsingleton.h:225
namespace f4m_140aa1a50 {
// BSTSingletonSDMOpStaticBuffer_Destroy_5: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aa1a50 {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_5();
};

void Object_140aa1a50::BSTSingletonSDMOpStaticBuffer_Destroy_5()
{
    Unk00(0);
}
}   // namespace f4m_140aa1a50

// @f4 0x140aa1a50
// BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<IsPipboyActiveEvent> >::Destroy   bstsingleton.h:225
namespace f4m_140aa1a60 {
// BSTSingletonSDMOpStaticBuffer_Destroy_6: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aa1a60 {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_6();
};

void Object_140aa1a60::BSTSingletonSDMOpStaticBuffer_Destroy_6()
{
    Unk00(0);
}
}   // namespace f4m_140aa1a60

// @f4 0x140aa1a60
// BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate> >::Destroy   bstsingleton.h:225
namespace f4m_140aa1a70 {
// BSTSingletonSDMOpStaticBuffer_Destroy_7: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aa1a70 {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_7();
};

void Object_140aa1a70::BSTSingletonSDMOpStaticBuffer_Destroy_7()
{
    Unk00(0);
}
}   // namespace f4m_140aa1a70

// @f4 0x140aa1a70
// BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RolloverSuppressedEvent> >::Destroy   bstsingleton.h:225
namespace f4m_140aa1a80 {
// BSTSingletonSDMOpStaticBuffer_Destroy_8: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aa1a80 {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_8();
};

void Object_140aa1a80::BSTSingletonSDMOpStaticBuffer_Destroy_8()
{
    Unk00(0);
}
}   // namespace f4m_140aa1a80

// @f4 0x140aa1a80
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::DestructItems   bstarray.inl:1452
namespace f4m_140aa1a90 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140aa1a90

// @f4 0x140aa1a90
// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aa1aa0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140aa1aa0

// @f4 0x140aa1aa0
// BSTArray<BSTEventSink<OpenContainerMenuEventData> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aa1ab0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_140aa1ab0

// @f4 0x140aa1ab0
// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aa1ac0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_5()
{
}
}   // namespace f4m_140aa1ac0

// @f4 0x140aa1ac0
// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aa1ad0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_6()
{
}
}   // namespace f4m_140aa1ad0

// @f4 0x140aa1ad0
// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aa1ae0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_7()
{
}
}   // namespace f4m_140aa1ae0

// @f4 0x140aa1ae0
// BSTArray<BSTEventSink<BlockPipboyOpeningEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aa1af0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_8()
{
}
}   // namespace f4m_140aa1af0

// @f4 0x140aa1af0
// BSTArray<BSTEventSink<IsPipboyActiveEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aa1b00 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_9()
{
}
}   // namespace f4m_140aa1b00

// @f4 0x140aa1b00
// BSTArray<BSTEventSink<MenuModeChangeEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aa1b10 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_10()
{
}
}   // namespace f4m_140aa1b10

// @f4 0x140aa1b10
// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aa1b20 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_11()
{
}
}   // namespace f4m_140aa1b20

// @f4 0x140aa1b20
// BSTArray<BSTEventSink<RolloverSuppressedEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aa1b30 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_12()
{
}
}   // namespace f4m_140aa1b30

// @f4 0x140aa1b30
// BSTArray<InventoryUserUIInterfaceEntry const *,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aa1b40 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_13()
{
}
}   // namespace f4m_140aa1b40

// @f4 0x140aa1b40
// BSTArray<BSTTuple<float,TESForm *>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aa1b50 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_14()
{
}
}   // namespace f4m_140aa1b50

// @f4 0x140aa1b50
// BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aa1b60 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocator<8>*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BGSInventoryItem {
public:
    class Stack;
};

template <class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > StackEntry;

template<>
// src: PC_PDB_2019 0x140aa1b60
void BSTArray<StackEntry, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    StackEntry* next = static_cast<StackEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~StackEntry();
}
}   // namespace f4m_140aa1b60

// @f4 0x140aa1bd0
// BSTArray<MultiActivateManager::ButtonInfo,BSTSmallArrayHeapAllocator<128> >::DestructItems   bstarray.inl:1452
namespace f4m_140aa1be0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140aa1be0 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
};

struct Elem_140aa1be0 {
    void* unk00;
    uint8_t unk08[8];
    void* unk10;
};

struct RefCounted_140aa1be0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void BSTArray_DestructItems(Cls_140aa1be0* self, uint32_t index, uint32_t count)
{
    void* base;
    if (self->flags & 0x80000000U) {
        base = &self->data;
    } else {
        base = self->data;
    }
    Elem_140aa1be0* elem = reinterpret_cast<Elem_140aa1be0*>(reinterpret_cast<uint8_t*>(base) + (static_cast<uint64_t>(index) << 5));
    if (count == 0) {
        return;
    }
    uint64_t n = count;
    do {
        void* rc = elem->unk10;
        if (rc != nullptr) {
            RefCounted_140aa1be0* r = reinterpret_cast<RefCounted_140aa1be0*>(rc);
            if (_InterlockedDecrement(&r->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
            }
        }
        void* ptr = elem->unk00;
        if (ptr != nullptr) {
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
            elem->unk00 = nullptr;
        }
        elem = reinterpret_cast<Elem_140aa1be0*>(reinterpret_cast<uint8_t*>(elem) + 0x20);
        --n;
    } while (n != 0);
}
}   // namespace f4m_140aa1be0

// @f4 0x140aa1d30
// BSTOptional<MultiActivateManager::ButtonInfo>::DestructValue   bstoptional.h:368
namespace f4m_140aa1d40 {
// An object with a byte flag at +0x20.  src: reasoned name
struct Object {
    char unknown000[0x20];
    uint8_t flag;

    void BSTOptional_DestructValue();
};

void MultiActivateManager_ButtonInfo_dtor(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::BSTOptional_DestructValue()
{
    MultiActivateManager_ButtonInfo_dtor(this);
    flag = 0;
}
}   // namespace f4m_140aa1d40

// @f4 0x140aa1d50
// BSTOptional<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> > >::DestructValue   bstoptional.h:368
namespace f4m_140aa1d60 {
extern "C" void BSTOptional_DestructValue_2(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* ref = *reinterpret_cast<uint8_t**>(p);
    if (ref != nullptr) {
        ref += 0x20;
        long prev = _InterlockedExchangeAdd(reinterpret_cast<long*>(ref + 8), -1);
        if (((prev - 1) & 0x3FF) == 0) {
            void** vtable = *reinterpret_cast<void***>(ref);
            typedef void (*ReleaseFunc)(void*);
            ReleaseFunc func = reinterpret_cast<ReleaseFunc>(vtable[1]);
            func(ref);
        }
    }
    p[8] = 0;
}
}   // namespace f4m_140aa1d60

// @f4 0x140aa1df0
// BSTValueEventSink<IsPipboyActiveEvent>::HasValueAndValueIs   bstvalueevent.h:224
namespace f4m_140aa1e00 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140aa1e00

// @f4 0x140aa1e70
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::InitialReserve   bstarray.inl:1486
namespace f4m_140aa1e80 {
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

// A small array keeping up to 0x8 bytes inline, seen as its allocator and base parts.
struct SmallArrayParts8 {
    BSTSmallArrayHeapAllocator<0x8> allocator;  // 00
    BSTArrayBase base;                            // after the inline space
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTSmallArray<T>::reserve, one instance of the template). Makes room for count items of 0x2
// bytes through the small-array allocator's functor.
void BSTArray_InitialReserve(SmallArrayParts8* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x8>>(&array->allocator), count, 0x2);
}
}   // namespace f4m_140aa1e80

// @f4 0x140aa1eb0
// BSTArray<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >::InitialReserve   bstarray.inl:1486
namespace f4m_140aa1ec0 {
extern const void* const DAT_142d18d38[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor18ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142d18d38, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x80), callback, count, 0x18);
}
}   // namespace f4m_140aa1ec0

// @f4 0x140aa1ef0
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::Insert   bstarray.inl:745
namespace f4m_140aa1f00 {
// The small-array allocator: the flags/count word at +0x00 and the inline
// elements at +0x08.  src: reasoned name
template <int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t m_uiFlags;   // +0x00
    uint32_t m_uiPad04;   // +0x04
    union {
        void* m_pData;          // +0x08 (heap form)
        uint16_t m_auInline[4]; // +0x08 (inline form)
    };
};

// The small array: the allocator header and the base at +0x10.  src: reasoned name
struct SmallArray {
    BSTSmallArrayHeapAllocator<8> m_kAllocator;  // +0x00
    BSTArrayBase m_kBase;                        // +0x10
};

// Inserts an uninitialised slot and moves the tail.  src: traced callee
extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase* pBase, void* pFunctor, void* pData,
                              uint32_t uiCount, uint32_t uiIndex,
                              uint32_t uiItemSize);

// Inserts the value at the index.  src: reasoned name
bool BSTArray_Insert(SmallArray* self, uint32_t uiIndex, uint16_t* pValue)
{
    int32_t iFlags = self->m_kAllocator.m_uiFlags;
    uint32_t uiCount = iFlags & 0x7fffffff;
    void* pData = (iFlags < 0) ? (void*)self->m_kAllocator.m_auInline
                               : self->m_kAllocator.m_pData;

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >
        functor(&self->m_kAllocator);
    bool ok = BSTArrayBase_InsertUninitialized(&self->m_kBase, &functor, pData, uiCount, uiIndex,
                            sizeof(uint16_t));
    if (ok)
    {
        uint16_t* pSlot = (uint16_t*)((self->m_kAllocator.m_uiFlags & 0x80000000)
                                          ? (void*)self->m_kAllocator.m_auInline
                                          : self->m_kAllocator.m_pData) + uiIndex;
        if (pSlot != NULL)
            *pSlot = *pValue;
    }

    return ok;
}
}   // namespace f4m_140aa1f00

// @f4 0x140aa1f90
// BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::Insert   bstarray.inl:745
namespace f4m_140aa1fa0 {
// BSTArray_Insert_2: 159 bytes.
// Real name (PC_PDB_2019): BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::Insert
// Declaration: bool BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::Insert(unsigned int aiIndex, InventoryUserUIInterfaceEntry const& aValue)
// Decorated: ?Insert@?$BSTArray@VInventoryUserUIInterfaceEntry@@VBSTArrayHeapAllocator@@@@QEAA_NIAEBVInventoryUserUIInterfaceEntry@@@Z
// Original source file: Game/Interface/HUD/HUDQuickContainerDataModel.cpp
// Tag it: // src: PC_PDB_2019 0x140aa1fa0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x140aa1fa0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`



inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) {}

// src: PC_PDB_2019 (BSTArrayBase::InsertUninitialized, not in BSTArray.h; bound by its decorated name)
struct BSTArrayBaseInsert : BSTArrayBase
{
    bool BSTArrayBase_InsertUninitialized(const IAllocatorFunctor& arAllocator, void* apData, uint32_t auiCapacity, uint32_t auiIndex,
        uint32_t auiItemSize);
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<8>: local buffer flagged in the top capacity bit)
template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000) {}

    uint32_t uiCapacity;
    void* pBuffer;
};

void BSTArrayBase_ctor(BSTArrayBase* apThis) throw();   // BSTArrayBase::BSTArrayBase()

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& arDest) const throw();
};

// src: PC_PDB_2019 (BSTSmallArray<unsigned short, 4>)
template <class T, uint32_t COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * COUNT> >
{
public:
    BSTSmallArray(const BSTSmallArray& arArray) { arArray.CopyTo(*this); }
};

namespace InventoryInterface
{
    class Handle
    {
    public:
        Handle(const Handle& arHandle);
        uint64_t uiID;
    };
}

void InventoryInterface_Handle_ctor(InventoryInterface::Handle* apThis, const InventoryInterface::Handle& arHandle) throw();

inline InventoryInterface::Handle::Handle(const Handle& arHandle)
{
    InventoryInterface_Handle_ctor(this, arHandle);
}

class InventoryUserUIInterfaceEntry
{
public:
    InventoryInterface::Handle hInvHandle;              // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;     // 08
};

template <>
class BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBaseInsert
{
public:
    bool Insert(uint32_t aiIndex, const InventoryUserUIInterfaceEntry& aValue);
};

// src: PC_PDB_2019 0x140aa1fa0
bool BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::Insert(uint32_t aiIndex,
    const InventoryUserUIInterfaceEntry& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    bool bResult = BSTArrayBase_InsertUninitialized(functor, data, capacity, aiIndex, sizeof(InventoryUserUIInterfaceEntry));
    if (bResult)
        new (&((InventoryUserUIInterfaceEntry*)data)[aiIndex]) InventoryUserUIInterfaceEntry(aValue);
    return bResult;
}
}   // namespace f4m_140aa1fa0

// @f4 0x140aa2030
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::InsertUninitialized   bstarray.inl:1024
namespace f4m_140aa2040 {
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

// A small array keeping up to 0x8 bytes inline (count after the inline space).
struct SmallArray8 : public BSTSmallArrayHeapAllocator<0x8>, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTSmallArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x2-byte items, passing the current items (inline or on the heap) and capacity with the allocator functor.
void BSTArray_InsertUninitialized(SmallArray8* array, uint32_t count)
{
    uint32_t flags = array->capacityAndFlag;
    uint32_t capacity = flags & 0x7fffffff;
    void* data = (flags & 0x80000000) ? array->inlineData : array->heapData;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x8> > allocator(array);
    BSTArrayBase_InsertUninitialized(array, allocator, data, capacity, count, 0x2);
}
}   // namespace f4m_140aa2040

// @f4 0x140aa2080
// BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::InsertUninitialized   bstarray.inl:1024
namespace f4m_140aa2090 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x20-byte items, passing the current block and capacity with a heap-allocator functor.
void BSTArray_InsertUninitialized_2(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x20);
}
}   // namespace f4m_140aa2090

// @f4 0x140aa20c0
// BSTOptional<QuickContainerStateData>::IsEqualValue   bstoptional.h:306
namespace f4m_140aa20d0 {
// src: reasoned name. The fields this function touches.
struct Record_140aa20d0 {
    char unk0[0xb8];
    bool enabled;  // b8
};

bool QuickContainerStateData_op_equals(Record_140aa20d0* record);  // the further test

// src: reasoned name. True when the record is enabled and passes 0x140a8fb70.
bool BSTOptional_IsEqualValue(Record_140aa20d0* record)
{
    if (record->enabled && QuickContainerStateData_op_equals(record)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140aa20d0

// @f4 0x140aa20f0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<OpenContainerMenuEventData>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140aa2100 {
// BSTGlobalEvent::EventSource<OpenContainerMenuEventData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceOpenContainerMenuEventData {
public:
    virtual ~BSTGlobalEvent_EventSourceOpenContainerMenuEventData();
};

extern BSTGlobalEvent_EventSourceOpenContainerMenuEventData* g_145a65b08;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<OpenContainerMenuEventData>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceOpenContainerMenuEventDataSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceOpenContainerMenuEventDataSDM::KillSDM()
{
    if (g_145a65b08) {
        g_145a65b08->~BSTGlobalEvent_EventSourceOpenContainerMenuEventData();
        g_145a65b08 = nullptr;
    }
}
}   // namespace f4m_140aa2100

// @f4 0x140aa2120
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140aa2130 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent* g_145a65b20;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEventSDM::KillSDM()
{
    if (g_145a65b20) {
        g_145a65b20->~BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent();
        g_145a65b20 = nullptr;
    }
}
}   // namespace f4m_140aa2130

// @f4 0x140aa2150
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140aa2160 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent* g_145a65b30;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEventSDM::KillSDM()
{
    if (g_145a65b30) {
        g_145a65b30->~BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent();
        g_145a65b30 = nullptr;
    }
}
}   // namespace f4m_140aa2160

// @f4 0x140aa2180
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140aa2190 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent* g_145a65b18;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEventSDM::KillSDM()
{
    if (g_145a65b18) {
        g_145a65b18->~BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent();
        g_145a65b18 = nullptr;
    }
}
}   // namespace f4m_140aa2190

// @f4 0x140aa21b0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140aa21c0 {
struct GlobalResource;

struct GlobalResourceDispatch
{
    void (*Destroy)(GlobalResource* resource, uint32_t flags);
};

struct GlobalResource
{
    const GlobalResourceDispatch* dispatch;
};

extern GlobalResource* DAT_145a65b40;

void BSTSingletonSDM_KillSDM()
{
    GlobalResource* resource = DAT_145a65b40;
    if (resource)
    {
        resource->dispatch->Destroy(resource, 0);
        DAT_145a65b40 = 0;
    }
}
}   // namespace f4m_140aa21c0

// @f4 0x140aa21e0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<IsPipboyActiveEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140aa21f0 {
// BSTGlobalEvent::EventSource<IsPipboyActiveEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceIsPipboyActiveEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceIsPipboyActiveEvent();
};

extern BSTGlobalEvent_EventSourceIsPipboyActiveEvent* g_145a65b28;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<IsPipboyActiveEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceIsPipboyActiveEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceIsPipboyActiveEventSDM::KillSDM()
{
    if (g_145a65b28) {
        g_145a65b28->~BSTGlobalEvent_EventSourceIsPipboyActiveEvent();
        g_145a65b28 = nullptr;
    }
}
}   // namespace f4m_140aa21f0

// @f4 0x140aa2210
// BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140aa2220 {
// BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate {
public:
    virtual ~BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate();
};

extern BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate* g_145a65b10;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdateSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdateSDM::KillSDM()
{
    if (g_145a65b10) {
        g_145a65b10->~BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate();
        g_145a65b10 = nullptr;
    }
}
}   // namespace f4m_140aa2220

// @f4 0x140aa2240
// BSTSingletonSDM<BSTGlobalEvent::EventSource<RolloverSuppressedEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140aa2250 {
// BSTGlobalEvent::EventSource<RolloverSuppressedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRolloverSuppressedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRolloverSuppressedEvent();
};

extern BSTGlobalEvent_EventSourceRolloverSuppressedEvent* g_145a65b38;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<RolloverSuppressedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceRolloverSuppressedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRolloverSuppressedEventSDM::KillSDM()
{
    if (g_145a65b38) {
        g_145a65b38->~BSTGlobalEvent_EventSourceRolloverSuppressedEvent();
        g_145a65b38 = nullptr;
    }
}
}   // namespace f4m_140aa2250

// @f4 0x140aa2270
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<OpenContainerMenuEventData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<OpenContainerMenuEventData> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140aa2280 {
// BSTGlobalEvent::EventSource<OpenContainerMenuEventData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceOpenContainerMenuEventData {
public:
    virtual ~BSTGlobalEvent_EventSourceOpenContainerMenuEventData();
};

extern BSTGlobalEvent_EventSourceOpenContainerMenuEventData* g_145a65b08;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<OpenContainerMenuEventData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<OpenContainerMenuEventData>>>>
struct BSTGlobalEvent_EventSourceOpenContainerMenuEventDataSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceOpenContainerMenuEventDataSDMBase::KillSDM()
{
    if (g_145a65b08) {
        g_145a65b08->~BSTGlobalEvent_EventSourceOpenContainerMenuEventData();
        g_145a65b08 = nullptr;
    }
}
}   // namespace f4m_140aa2280

// @f4 0x140aa22a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyO   bstsingleton.h:128
namespace f4m_140aa22b0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent* g_145a65b20;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEventSDMBase::KillSDM()
{
    if (g_145a65b20) {
        g_145a65b20->~BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent();
        g_145a65b20 = nullptr;
    }
}
}   // namespace f4m_140aa22b0

// @f4 0x140aa22d0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEv   bstsingleton.h:128
namespace f4m_140aa22e0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent* g_145a65b30;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEventSDMBase::KillSDM()
{
    if (g_145a65b30) {
        g_145a65b30->~BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent();
        g_145a65b30 = nullptr;
    }
}
}   // namespace f4m_140aa22e0

// @f4 0x140aa2300
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSupp   bstsingleton.h:128
namespace f4m_140aa2310 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent* g_145a65b18;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEventSDMBase::KillSDM()
{
    if (g_145a65b18) {
        g_145a65b18->~BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent();
        g_145a65b18 = nullptr;
    }
}
}   // namespace f4m_140aa2310

// @f4 0x140aa2330
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140aa2340 {
// BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBlockPipboyOpeningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBlockPipboyOpeningEvent();
};

extern BSTGlobalEvent_EventSourceBlockPipboyOpeningEvent* g_145a65b40;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>>>>
struct BSTGlobalEvent_EventSourceBlockPipboyOpeningEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBlockPipboyOpeningEventSDMBase::KillSDM()
{
    if (g_145a65b40) {
        g_145a65b40->~BSTGlobalEvent_EventSourceBlockPipboyOpeningEvent();
        g_145a65b40 = nullptr;
    }
}
}   // namespace f4m_140aa2340

// @f4 0x140aa2360
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<IsPipboyActiveEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<IsPipboyActiveEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140aa2370 {
// BSTGlobalEvent::EventSource<IsPipboyActiveEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceIsPipboyActiveEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceIsPipboyActiveEvent();
};

extern BSTGlobalEvent_EventSourceIsPipboyActiveEvent* g_145a65b28;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<IsPipboyActiveEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<IsPipboyActiveEvent>>>>
struct BSTGlobalEvent_EventSourceIsPipboyActiveEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceIsPipboyActiveEventSDMBase::KillSDM()
{
    if (g_145a65b28) {
        g_145a65b28->~BSTGlobalEvent_EventSourceIsPipboyActiveEvent();
        g_145a65b28 = nullptr;
    }
}
}   // namespace f4m_140aa2370

// @f4 0x140aa2390
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate> > > >::Kill   bstsingleton.h:128
namespace f4m_140aa23a0 {
// BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate {
public:
    virtual ~BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate();
};

extern BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate* g_145a65b10;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>>>>
struct BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdateSDMBase::KillSDM()
{
    if (g_145a65b10) {
        g_145a65b10->~BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate();
        g_145a65b10 = nullptr;
    }
}
}   // namespace f4m_140aa23a0

// @f4 0x140aa23c0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RolloverSuppressedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RolloverSuppressedEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140aa23d0 {
// BSTGlobalEvent::EventSource<RolloverSuppressedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRolloverSuppressedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRolloverSuppressedEvent();
};

extern BSTGlobalEvent_EventSourceRolloverSuppressedEvent* g_145a65b38;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RolloverSuppressedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RolloverSuppressedEvent>>>>
struct BSTGlobalEvent_EventSourceRolloverSuppressedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRolloverSuppressedEventSDMBase::KillSDM()
{
    if (g_145a65b38) {
        g_145a65b38->~BSTGlobalEvent_EventSourceRolloverSuppressedEvent();
        g_145a65b38 = nullptr;
    }
}
}   // namespace f4m_140aa23d0

// @f4 0x140aa23f0
// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140aa2400 {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInvInterfaceStateChangeEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkInvInterfaceStateChangeEvent*));
}
}   // namespace f4m_140aa2400

// @f4 0x140aa2420
// BSTArray<BSTEventSink<OpenContainerMenuEventData> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140aa2430 {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkOpenContainerMenuEventDataPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkOpenContainerMenuEventData*));
}
}   // namespace f4m_140aa2430

// @f4 0x140aa2450
// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140aa2460 {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent*));
}
}   // namespace f4m_140aa2460

// @f4 0x140aa2480
// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140aa2490 {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent*));
}
}   // namespace f4m_140aa2490

// @f4 0x140aa24b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140aa24c0 {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent*));
}
}   // namespace f4m_140aa24c0

// @f4 0x140aa24e0
// BSTArray<BSTEventSink<BlockPipboyOpeningEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140aa24f0 {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBlockPipboyOpeningEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBlockPipboyOpeningEvent*));
}
}   // namespace f4m_140aa24f0

// @f4 0x140aa2510
// BSTArray<BSTEventSink<IsPipboyActiveEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140aa2520 {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkIsPipboyActiveEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkIsPipboyActiveEvent*));
}
}   // namespace f4m_140aa2520

// @f4 0x140aa2540
// BSTArray<BSTEventSink<MenuModeChangeEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140aa2550 {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMenuModeChangeEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMenuModeChangeEvent*));
}
}   // namespace f4m_140aa2550

// @f4 0x140aa2570
// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140aa2580 {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkQuickContainerStateRequiresUpdatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkQuickContainerStateRequiresUpdate*));
}
}   // namespace f4m_140aa2580

// @f4 0x140aa25a0
// BSTArray<BSTEventSink<RolloverSuppressedEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140aa25b0 {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRolloverSuppressedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRolloverSuppressedEvent*));
}
}   // namespace f4m_140aa25b0

// @f4 0x140aa25d0
// BSTEventSource<InvInterfaceStateChangeEvent>::Notify   bstevent.h:207
namespace f4m_140aa25e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aa25e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140aa25e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140aa25e0;
class Unknown140aa25e0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aa25e0 {
public:
    virtual ~UnknownSink140aa25e0();
    virtual int ProcessEvent(const UnknownEvent140aa25e0* event, Unknown140aa25e0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aa25e0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aa25e0*> sinks;
    BSTArray<UnknownSink140aa25e0*> pendingRegisters;
    BSTArray<UnknownSink140aa25e0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_7(const UnknownEvent140aa25e0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aa25e0::BSTEventSource_Notify_7(const UnknownEvent140aa25e0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140aa25e0

// @f4 0x140aa28d0
// BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >::Notify   bstevent.h:207
namespace f4m_140aa28e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aa28e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140aa28e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140aa28e0;
class Unknown140aa28e0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aa28e0 {
public:
    virtual ~UnknownSink140aa28e0();
    virtual int ProcessEvent(const UnknownEvent140aa28e0* event, Unknown140aa28e0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aa28e0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aa28e0*> sinks;
    BSTArray<UnknownSink140aa28e0*> pendingRegisters;
    BSTArray<UnknownSink140aa28e0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140aa28e0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aa28e0::BSTEventSource_Notify_2(const UnknownEvent140aa28e0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140aa28e0

// @f4 0x140aa2bd0
// BSTEventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::Notify   bstevent.h:207
namespace f4m_140aa2be0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aa2be0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140aa2be0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140aa2be0;
class Unknown140aa2be0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aa2be0 {
public:
    virtual ~UnknownSink140aa2be0();
    virtual int ProcessEvent(const UnknownEvent140aa2be0* event, Unknown140aa2be0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aa2be0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aa2be0*> sinks;
    BSTArray<UnknownSink140aa2be0*> pendingRegisters;
    BSTArray<UnknownSink140aa2be0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140aa2be0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aa2be0::BSTEventSource_Notify_3(const UnknownEvent140aa2be0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140aa2be0

// @f4 0x140aa2ed0
// BSTEventSource<BlockPipboyOpeningEvent>::Notify   bstevent.h:207
namespace f4m_140aa2ee0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aa2ee0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140aa2ee0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140aa2ee0;
class Unknown140aa2ee0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aa2ee0 {
public:
    virtual ~UnknownSink140aa2ee0();
    virtual int ProcessEvent(const UnknownEvent140aa2ee0* event, Unknown140aa2ee0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aa2ee0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aa2ee0*> sinks;
    BSTArray<UnknownSink140aa2ee0*> pendingRegisters;
    BSTArray<UnknownSink140aa2ee0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_4(const UnknownEvent140aa2ee0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aa2ee0::BSTEventSource_Notify_4(const UnknownEvent140aa2ee0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140aa2ee0

// @f4 0x140aa31d0
// BSTEventSource<QuickContainerStateEvent>::Notify   bstevent.h:207
namespace f4m_140aa31e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aa31e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140aa31e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140aa31e0;
class Unknown140aa31e0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aa31e0 {
public:
    virtual ~UnknownSink140aa31e0();
    virtual int ProcessEvent(const UnknownEvent140aa31e0* event, Unknown140aa31e0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aa31e0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aa31e0*> sinks;
    BSTArray<UnknownSink140aa31e0*> pendingRegisters;
    BSTArray<UnknownSink140aa31e0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_5(const UnknownEvent140aa31e0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aa31e0::BSTEventSource_Notify_5(const UnknownEvent140aa31e0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140aa31e0

// @f4 0x140aa34d0
// BSTEventSource<QuickContainerStateRequiresUpdate>::Notify   bstevent.h:207
namespace f4m_140aa34e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aa34e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140aa34e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140aa34e0;
class Unknown140aa34e0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aa34e0 {
public:
    virtual ~UnknownSink140aa34e0();
    virtual int ProcessEvent(const UnknownEvent140aa34e0* event, Unknown140aa34e0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aa34e0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aa34e0*> sinks;
    BSTArray<UnknownSink140aa34e0*> pendingRegisters;
    BSTArray<UnknownSink140aa34e0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140aa34e0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aa34e0::BSTEventSource_Notify(const UnknownEvent140aa34e0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140aa34e0

// @f4 0x140aa37d0
// BSTEventSource<RolloverSuppressedEvent>::Notify   bstevent.h:207
namespace f4m_140aa37e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140aa37e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140aa37e0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140aa37e0;
class Unknown140aa37e0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140aa37e0 {
public:
    virtual ~UnknownSink140aa37e0();
    virtual int ProcessEvent(const UnknownEvent140aa37e0* event, Unknown140aa37e0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140aa37e0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140aa37e0*> sinks;
    BSTArray<UnknownSink140aa37e0*> pendingRegisters;
    BSTArray<UnknownSink140aa37e0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_6(const UnknownEvent140aa37e0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140aa37e0::BSTEventSource_Notify_6(const UnknownEvent140aa37e0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140aa37e0

// @f4 0x140aa3bb0
// BSTValueEventSink<IsPipboyActiveEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140aa3bc0 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (IsPipboyActiveEvent): the event; its value is one byte.
class IsPipboyActiveEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<IsPipboyActiveEvent>, called from its ProcessEvent at 0x140aa3d00). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived(ValueEventSinkFields<IsPipboyActiveEvent>* sink, const OptionalEventValue<IsPipboyActiveEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140aa3bc0

// @f4 0x140aa3c50
// BSTValueEventSink<ViewCasterUpdateEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140aa3c60 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Opt_aa3c60 {
    uint8_t unk00[0x30];
    uint8_t flag30;
    uint8_t unk31[7];
    uint8_t has;
    uint8_t unk39[7];
};

struct Obj_aa3c60 {
    uint8_t unk00[8];
    Opt_aa3c60 opt;
    uint8_t flag48;
    uint8_t unk49[7];
    BSSpinLock lock;
};

extern "C" void __fastcall BSTOptional_SetValue(Opt_aa3c60* dst, Opt_aa3c60* src);

void __fastcall target_140aa3c60(Obj_aa3c60* self, Opt_aa3c60* src) {
    LockGuard guard(&self->lock);
    Opt_aa3c60* dst = &self->opt;
    if (src != dst) {
        if (src->has) {
            BSTOptional_SetValue(dst, src);
        } else if (dst->has) {
            if (dst->flag30) {
                dst->flag30 = 0;
            }
            dst->has = 0;
        }
    }
    self->flag48 = 1;
}
}   // namespace f4m_140aa3c60

// @f4 0x140aa3cf0
// BSTValueEventSink<IsPipboyActiveEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140aa3d00 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140aa3d00

// @f4 0x140aa3d00
// BSTValueEventSink<ViewCasterUpdateEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140aa3d10 {
void BSTValueEventSink_OnEventReceived_2();

int BSTValueEventSink_ProcessEvent_2()
{
    BSTValueEventSink_OnEventReceived_2();
    return 0;
}
}   // namespace f4m_140aa3d10

// @f4 0x140aa3d10
// BSTValueEventSource<BlockPipboyOpeningEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140aa3d20 {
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

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (BlockPipboyOpeningEvent): the event; its value is one byte.
class BlockPipboyOpeningEvent {
public:
    uint8_t value;
};

// src: RTTI (BSTValueEvent<Event>): a value event, carrying the value or saying there is none.
template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() : present(false) {}
    explicit BSTValueEvent(const Event& value) : value(value), present(true) {}

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<BlockPipboyOpeningEvent>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ProcessEvent(BSTValueEventSource<BlockPipboyOpeningEvent>* source, const BSTValueRequestEvent<BlockPipboyOpeningEvent>* request)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<BlockPipboyOpeningEvent>* requester = static_cast<ValueEventReceiver<BlockPipboyOpeningEvent>*>(request->requester);
    if (source->value.present) {
        ValueEventReceiver<BlockPipboyOpeningEvent>::Send(requester, BSTValueEvent<BlockPipboyOpeningEvent>(source->value.value), 0);
    } else {
        ValueEventReceiver<BlockPipboyOpeningEvent>::Send(requester, BSTValueEvent<BlockPipboyOpeningEvent>(), 0);
    }
    return 0;
}
}   // namespace f4m_140aa3d20

// @f4 0x140aa3ee0
// BSTValueEventSource<RolloverSuppressedEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140aa3ef0 {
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

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (RolloverSuppressedEvent): the event; its value is one byte.
class RolloverSuppressedEvent {
public:
    uint8_t value;
};

// src: RTTI (BSTValueEvent<Event>): a value event, carrying the value or saying there is none.
template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() : present(false) {}
    explicit BSTValueEvent(const Event& value) : value(value), present(true) {}

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<RolloverSuppressedEvent>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ProcessEvent_2(BSTValueEventSource<RolloverSuppressedEvent>* source, const BSTValueRequestEvent<RolloverSuppressedEvent>* request)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<RolloverSuppressedEvent>* requester = static_cast<ValueEventReceiver<RolloverSuppressedEvent>*>(request->requester);
    if (source->value.present) {
        ValueEventReceiver<RolloverSuppressedEvent>::Send(requester, BSTValueEvent<RolloverSuppressedEvent>(source->value.value), 0);
    } else {
        ValueEventReceiver<RolloverSuppressedEvent>::Send(requester, BSTValueEvent<RolloverSuppressedEvent>(), 0);
    }
    return 0;
}
}   // namespace f4m_140aa3ef0

// @f4 0x140aa3f80
// BSTGlobalEvent::EventSource<OpenContainerMenuEventData>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140aa3f90 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct OpenContainerMenuEventData;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<OpenContainerMenuEventData >* g_145a65b08;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<OpenContainerMenuEventData >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a65b08) {
        g_145a65b08->~EventSource();
        g_145a65b08 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140aa3f90

// @f4 0x140aa3fc0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140aa3fd0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class BlockPipboyOpeningEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent > >* g_145a65b20;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a65b20) {
        g_145a65b20->~EventSource();
        g_145a65b20 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140aa3fd0

// @f4 0x140aa4000
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140aa4010 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class IsPipboyActiveEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent > >* g_145a65b30;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a65b30) {
        g_145a65b30->~EventSource();
        g_145a65b30 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140aa4010

// @f4 0x140aa4040
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140aa4050 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class RolloverSuppressedEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent > >* g_145a65b18;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a65b18) {
        g_145a65b18->~EventSource();
        g_145a65b18 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140aa4050

// @f4 0x140aa4080
// BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140aa4090 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class BlockPipboyOpeningEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent >* g_145a65b40;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a65b40) {
        g_145a65b40->~EventSource();
        g_145a65b40 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140aa4090

// @f4 0x140aa40c0
// BSTGlobalEvent::EventSource<IsPipboyActiveEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140aa40d0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class IsPipboyActiveEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<IsPipboyActiveEvent >* g_145a65b28;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<IsPipboyActiveEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a65b28) {
        g_145a65b28->~EventSource();
        g_145a65b28 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140aa40d0

// @f4 0x140aa4100
// BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140aa4110 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class QuickContainerStateRequiresUpdate;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate >* g_145a65b10;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a65b10) {
        g_145a65b10->~EventSource();
        g_145a65b10 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140aa4110

// @f4 0x140aa4140
// BSTGlobalEvent::EventSource<RolloverSuppressedEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140aa4150 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class RolloverSuppressedEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_6(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<RolloverSuppressedEvent >* g_145a65b38;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<RolloverSuppressedEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_6(this);
    if (g_145a65b38) {
        g_145a65b38->~EventSource();
        g_145a65b38 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140aa4150

// @f4 0x140aa43a0
// BSTValueEventSource<QuickContainerStateEvent>::QHasValue   bstvalueevent.h:385
namespace f4m_140aa43b0 {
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

// src: reasoned name. An object with a flag at +0xc0 guarded by the lock at +0xc8.
struct LockedFlagFc0Lc8 {
    char unk00[0xc0];
    bool flag;            // c0
    char pad[0x7];
    BSSpinLock lock;      // c8
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_QHasValue(LockedFlagFc0Lc8* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_140aa43b0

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

// @f4 0x140aa4970
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >::Reallocate   bstarray.h:844
namespace f4m_140aa4980 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x78-byte elements.
void BSTArrayAllocatorFunctor_Reallocate(BlockStoreOwner* owner, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(owner->store, first, second, third, fourth, fifth, 0x78);
}
}   // namespace f4m_140aa4980

// @f4 0x140aa49a0
// BSTSmallArrayHeapAllocator<120>::Reallocate   bstsmallarray.inl:50
namespace f4m_140aa49b0 {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x78-byte elements.
void BSTSmallArrayHeapAllocator_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(store, first, second, third, fourth, fifth, 0x78);
}
}   // namespace f4m_140aa49b0

// @f4 0x140aa49d0
// BSTEventSource<ClearQuickContainerEvent>::RegisterSink   bstevent.h:131
namespace f4m_140aa49e0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_6(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140aa49e0

// @f4 0x140aa4b80
// BSTEventSource<OpenContainerMenuEventData>::RegisterSink   bstevent.h:131
namespace f4m_140aa4b90 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_7(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140aa4b90

// @f4 0x140aa4d30
// BSTEventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140aa4d40 {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_RegisterSink_3(EntryQueue* queue, void* item)
{
    if (!item)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == item)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace f4m_140aa4d40

// @f4 0x140aa4ee0
// BSTEventSource<BSTValueRequestEvent<QuickContainerStateEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140aa4ef0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_4(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140aa4ef0

// @f4 0x140aa5090
// BSTEventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140aa50a0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink_5(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink_5(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140aa50a0

// @f4 0x140aa5240
// BSTEventSource<IsPipboyActiveEvent>::RegisterSink   bstevent.h:131
namespace f4m_140aa5250 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140aa5250

// @f4 0x140aa53f0
// BSTEventSource<MenuModeChangeEvent>::RegisterSink   bstevent.h:131
namespace f4m_140aa5400 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_8(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140aa5400

// @f4 0x140aa55a0
// BSTEventSource<ViewCasterUpdateEvent>::RegisterSink   bstevent.h:131
namespace f4m_140aa55b0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_2(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140aa55b0

// @f4 0x140aa5750
// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140aa5760 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140aa5760

// @f4 0x140aa57b0
// BSTArray<BSTEventSink<OpenContainerMenuEventData> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140aa57c0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140aa57c0

// @f4 0x140aa5810
// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140aa5820 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140aa5820

// @f4 0x140aa5870
// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140aa5880 {
void BSTArray_RemoveFast_4(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140aa5880

// @f4 0x140aa58d0
// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140aa58e0 {
void BSTArray_RemoveFast_5(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140aa58e0

// @f4 0x140aa5930
// BSTArray<BSTEventSink<BlockPipboyOpeningEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140aa5940 {
void BSTArray_RemoveFast_6(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140aa5940

// @f4 0x140aa5990
// BSTArray<BSTEventSink<IsPipboyActiveEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140aa59a0 {
void BSTArray_RemoveFast_7(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140aa59a0

// @f4 0x140aa59f0
// BSTArray<BSTEventSink<MenuModeChangeEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140aa5a00 {
void BSTArray_RemoveFast_8(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140aa5a00

// @f4 0x140aa5a50
// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140aa5a60 {
void BSTArray_RemoveFast_9(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140aa5a60

// @f4 0x140aa5ab0
// BSTArray<BSTEventSink<RolloverSuppressedEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140aa5ac0 {
void BSTArray_RemoveFast_10(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140aa5ac0

// @f4 0x140aa5b10
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::SetAllocSize   bstarray.inl:451
namespace f4m_140aa5b20 {
// The small-array heap allocator whose allocator functor owns the vtable referenced here.
// src: RTTI/vtable symbol ??_7?$BSTArrayAllocatorFunctor@V?$BSTSmallArrayHeapAllocator@$07@@@@6B@
template <int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    BSTArrayBase array;
};

// Grows an array through its allocator functor. src: callee at 0x141b10f40
bool BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& alloc,
                   uint32_t capacity, uint32_t minCount, uint32_t itemSize);

void BSTArray_SetAllocSize(BSTSmallArrayHeapAllocator<8>* self, uint32_t count) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > functor(self);
    BSTArrayBase_SetAllocSize(&self->array, functor, self->unk00 & 0x7fffffffu, count, 2);
}
}   // namespace f4m_140aa5b20

// @f4 0x140aa5b50
// BSTArray<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >::SetAllocSize   bstarray.inl:451
namespace f4m_140aa5b60 {
struct InventoryItemDisplayData;  // InventoryItemDisplayData

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>>
struct InventoryItemDisplayDataArraySmall120 : BSTSmallArrayHeapAllocator<120>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void InventoryItemDisplayDataArraySmall120::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 24  /* sizeof(InventoryItemDisplayData) */);
}
}   // namespace f4m_140aa5b60

// @f4 0x140aa5ba0
// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::SetSize   bstarray.inl:380
namespace f4m_140aa5bb0 {
struct Ushort;  // ushort

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<ushort, BSTSmallArrayHeapAllocator<8>>
struct UshortArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UshortArraySmall8::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 2  /* sizeof(ushort) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 2  /* sizeof(ushort) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140aa5bb0

// @f4 0x140aa5c50
// BSTArray<InventoryItemDisplayData,BSTSmallArrayHeapAllocator<120> >::SetSize   bstarray.inl:380
namespace f4m_140aa5c60 {
struct Item {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct ItemArray {
    uint32_t capacity;   // 00, top bit set: items stored inline
    uint32_t unk04;
    Item* data;          // 08
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    uint32_t size;       // 80
    uint32_t IsInline() const { return capacity >> 31; }
    Item* Data() { return IsInline() ? (Item*)&data : data; }
};

void BSFixedStringCS_dtor(Item* item) throw();
bool BSTSmallArrayHeapAllocatorCore_Allocate(ItemArray* array, uint32_t newSize, uint32_t itemSize, uint32_t inlineSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(ItemArray* array, uint32_t newSize, uint32_t oldSize, uint32_t front, uint32_t shift, uint32_t itemSize, uint32_t inlineSize);
void BSTArray_ConstructDefaultItems(ItemArray* array, uint32_t first, uint32_t count);
void BSTArray_DestructItems_15(ItemArray* array, uint32_t first, uint32_t count);

bool BSTArray_SetSize(ItemArray* array, uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0) {
        if (array->Data()) {
            uint32_t count = array->size;
            Item* p = array->Data();
            if (count) {
                size_t n = count;
                do {
                    BSFixedStringCS_dtor(p);
                    ++p;
                    --n;
                } while (n);
            }
            array->size = 0;
        }
    } else {
        uint32_t size = array->size;
        if (newSize == size) {
            ok = true;
        } else {
            uint32_t capacity = array->capacity & 0x7fffffff;
            if (newSize > capacity) {
                if (capacity == 0)
                    ok = BSTSmallArrayHeapAllocatorCore_Allocate(array, newSize, 0x18, 0x78);
                else
                    ok = BSTSmallArrayHeapAllocatorCore_Reallocate(array, newSize, size, 0, 0, 0x18, 0x78);
                if (ok)
                    BSTArray_ConstructDefaultItems(array, array->size, newSize - array->size);
            } else if (newSize < size) {
                BSTArray_DestructItems_15(array, newSize, size - newSize);
            } else {
                BSTArray_ConstructDefaultItems(array, array->size, newSize - array->size);
            }
        }
    }
    if (ok)
        array->size = newSize;
    return ok;
}
}   // namespace f4m_140aa5c60

// @f4 0x140aa5db0
// BSTOptional<MultiActivateManager::ButtonInfo>::SetValue   bstoptional.h:258
namespace f4m_140aa5dc0 {
// External engine routines used by this function.
void BSStringT_Set(void* owner, const char* text, uint32_t arg);
void MultiActivateManager_ButtonInfo_op_assign(void* self, void* other);
extern "C" long _InterlockedIncrement(long* Addend);

typedef volatile uint8_t VolatileByte;

// A reference-counted payload: the counter lives at offset 8.
struct RefCountedPayload {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
    uint32_t unk0c;
};

// The object initialized here.
struct Record {
    const char* text;            // 0x00
    uint32_t textLength;         // 0x08
    uint32_t unk0c;              // 0x0c
    RefCountedPayload* payload;  // 0x10
    uint32_t unk18;              // 0x18
    uint8_t unk1c;               // 0x1c
    uint8_t pad1d;               // 0x1d
    uint8_t pad1e;               // 0x1e
    uint8_t pad1f;               // 0x1f
    uint8_t initialized;         // 0x20
};

// BSTOptional_SetValue_2: 119 bytes.
void BSTOptional_SetValue_2(Record* self, Record* source)
{
    if (self->initialized)
        return MultiActivateManager_ButtonInfo_op_assign(self, source);

    self->text = nullptr;
    self->textLength = 0;

    const char* text = source->text ? source->text : "";
    BSStringT_Set(self, text, 0);

    self->payload = source->payload;
    if (source->payload)
        _InterlockedIncrement(reinterpret_cast<long*>(&source->payload->refCount));

    self->unk18 = source->unk18;
    self->unk1c = source->unk1c;
    *reinterpret_cast<VolatileByte*>(&self->initialized) = 1;
}
}   // namespace f4m_140aa5dc0

// @f4 0x140aa5eb0
// BSTOptional<BSFixedStringCS>::SetValue   bstoptional.h:258
namespace f4m_140aa5ec0 {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalAssignedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedStringCS_op_assign_2(OptionalAssignedF8* optional, const void* value);  // assigns over the held value
void BSFixedStringCS_ctor_2(OptionalAssignedF8* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void BSTOptional_SetValue_3(OptionalAssignedF8* optional, const void* value)
{
    if (optional->present) {
        BSFixedStringCS_op_assign_2(optional, value);
    } else {
        BSFixedStringCS_ctor_2(optional, value);
        optional->present = true;
    }
}
}   // namespace f4m_140aa5ec0

// @f4 0x140aa5ee0
// BSTOptional<enum ENUM_FORM_ID>::SetValue   bstoptional.h:258
namespace f4m_140aa5ef0 {
struct TargetStruct
{
    uint32_t unk00;
    uint8_t unk04;
};

extern "C" void BSTOptional_SetValue_4(TargetStruct* self, uint32_t* src)
{
    uint32_t val = *src;
    self->unk00 = val;
    if (self->unk04 == 0)
    {
        self->unk04 = 1;
    }
}
}   // namespace f4m_140aa5ef0

// @f4 0x140aa5ef0
// BSTOptional<enum QuickContainerMode>::SetValue   bstoptional.h:258
namespace f4m_140aa5f00 {
struct TargetStruct
{
    uint32_t unk00;
    uint8_t unk04;
};

extern "C" void BSTOptional_SetValue_5(TargetStruct* self, uint32_t* src)
{
    uint32_t val = *src;
    self->unk00 = val;
    if (self->unk04 == 0)
    {
        self->unk04 = 1;
    }
}
}   // namespace f4m_140aa5f00

// @f4 0x140aa5f90
// BSTOptional<QuickContainerStateData>::SetValueIfDifferent   bstoptional.h:275
namespace f4m_140aa5fa0 {
extern "C" bool QuickContainerStateData_op_equals(void* self);
extern "C" void QuickContainerStateData_op_assign(void* self, void* other);
extern "C" void QuickContainerStateData_ctor(void* self, void* other);

struct Cls_140aa5fa0 {
    uint8_t unk00[0xb8];
    uint8_t unk_b8;
};

extern "C" bool BSTOptional_SetValueIfDifferent(Cls_140aa5fa0* self, void* other)
{
    int flag;
    if (self->unk_b8 != 0 && QuickContainerStateData_op_equals(self)) {
        flag = 1;
    } else {
        flag = 0;
    }
    bool result = (static_cast<uint8_t>(flag) == 0);
    if (result) {
        if (self->unk_b8 != 0) {
            QuickContainerStateData_op_assign(self, other);
        } else {
            QuickContainerStateData_ctor(self, other);
            self->unk_b8 = 1;
        }
    }
    return result;
}
}   // namespace f4m_140aa5fa0

// @f4 0x140aa60d0
// BSTValueEventSource<QuickContainerStateEvent>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140aa60e0 {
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

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0xc8.
struct LockedValueOwnerC8 {
    void* vtable;          // 00
    char value[0xc0];      // 08
    BSSpinLock lock;       // c8
};

bool BSTOptional_SetValueIfDifferent(void* value, const void* newValue) throw();  // stores the value; whether it changed
void BSTValueEventSource_BroadcastEvent_2(LockedValueOwnerC8* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool BSTValueEventSource_SetValueIfDifferent(LockedValueOwnerC8* owner, const void* newValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = BSTOptional_SetValueIfDifferent(owner->value, newValue);
    if (changed) {
        BSTValueEventSource_BroadcastEvent_2(owner);
    }
    return changed;
}
}   // namespace f4m_140aa60e0

// @f4 0x140aa6210
// BSTEventSource<ClearQuickContainerEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140aa6220 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_11(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_7(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_7(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_11(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140aa6220

// @f4 0x140aa63b0
// BSTEventSource<OpenContainerMenuEventData>::UnregisterSink   bstevent.h:166
namespace f4m_140aa63c0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_8(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_8(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140aa63c0

// @f4 0x140aa6550
// BSTEventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140aa6560 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_3(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_3(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_3(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140aa6560

// @f4 0x140aa66f0
// BSTEventSource<BSTValueRequestEvent<QuickContainerStateEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140aa6700 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_12(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_4(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_12(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140aa6700

// @f4 0x140aa6890
// BSTEventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140aa68a0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_5(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_5(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_5(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140aa68a0

// @f4 0x140aa6a30
// BSTEventSource<IsPipboyActiveEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140aa6a40 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_7(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_7(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140aa6a40

// @f4 0x140aa6bd0
// BSTEventSource<MenuModeChangeEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140aa6be0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_8(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_9(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_8(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140aa6be0

// @f4 0x140aa6d70
// BSTEventSource<ViewCasterUpdateEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140aa6d80 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_13(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_13(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140aa6d80

// @f4 0x142a80a70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a80a80 {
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
}   // namespace f4m_142a80a80

// @f4 0x142a80aa0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a80ab0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a80ab0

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

// @f4 0x142a80b00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a80b10 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a80b10

// @f4 0x142a80b10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a80b20 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a80b20

// @f4 0x142a80b20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a80b30 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a80b30

// @f4 0x142a80b30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a80b40 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_4;

void init_MaxKeyValue_4()
{
    atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a80b40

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

// @f4 0x142a80b60
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a80b70 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a80b70

// @f4 0x142a80b80
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a80b90 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a80b90

// @f4 0x142a80ba0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a80bb0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a80bb0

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

// @f4 0x142a80c30
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a80c40 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a80c40

// @f4 0x142a80c50
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a80c60 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a80c60

// @f4 0x142a80c70
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a80c80 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a80c80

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

// @f4 0x142bcaa80
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcaa90 {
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
void DestroyNiPtrArray_142bcaa90() {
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
}   // namespace f4m_142bcaa90

// @f4 0x142bcaae0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcaaf0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bcaaf0

// @f4 0x142bcaaf0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcab00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bcab00

// @f4 0x142bcab00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bcab10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bcab10

// @f4 0x142bcab10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bcab20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bcab20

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
