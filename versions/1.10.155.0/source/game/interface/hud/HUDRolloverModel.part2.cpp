#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include <intrin.h>
#include <emmintrin.h>
#include <stdlib.h>
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"

// @f4 0x140ab60f0
// HUDRolloverModel::HUDRolloverModel   hudrollovermodel.cpp:67
namespace f4m_140ab6100 {
// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;   // +08  src: modding community (CommonLibF4)
};

// The sizes of the value sinks this model holds.  src: reasoned (from the layout)
template <class T>
struct ValueEventSinkSize {
    enum { value = 0x18 };
};
// Receives the events of one kind and keeps the latest value.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSink {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink();
    uint8_t pad00[ValueEventSinkSize<T>::value];
};
// Keeps the latest value of an event and sends it to whoever asks.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSource();
    uint8_t pad00[ValueEventSinkSize<T>::value];
};

struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct PickRefStateChangedEvent;
class QuickContainerStateEvent;
struct HUDReinitializedEvent;
class PlayerCommandTypeEvent;
class CompanionMenuEnabled;
class QuickContainerStateRequiresUpdate;
class RolloverSuppressedEvent;
class IsPipboyActiveEvent;
class PlayerCrosshairModeEvent;
class PlayerActivatePickRefEvent;
template <>
struct ValueEventSinkSize<QuickContainerStateEvent> {
    enum { value = 0xD8 };
};
template <>
struct ValueEventSinkSize<PlayerCommandTypeEvent> {
    enum { value = 0x20 };
};

// The sinks the symbols bind under one name each.  src: PC_PDB_2019 (class names)
class BSTValueEventSink_ViewCasterUpdateEvent {
public:
    BSTValueEventSink_ViewCasterUpdateEvent();
    uint8_t pad00[0x58];
};
class BSTValueEventSink_AutoLoadDoorRolloverEvent {
public:
    BSTValueEventSink_AutoLoadDoorRolloverEvent();
    uint8_t pad00[0x30];
};
class BSTValueEventSink_MultiActivateUseRolloverEvent {
public:
    BSTValueEventSink_MultiActivateUseRolloverEvent();
    uint8_t pad00[0x20];
};
class BSTValueEventSink_InventoryUpdateEvent {
public:
    BSTValueEventSink_InventoryUpdateEvent();
    uint8_t pad00[0x20];
};
// The value sources the symbols bind under one name each.  src: PC_PDB_2019 (class names)
class EventSource_140ac29f0 {
public:
    EventSource_140ac29f0();
    uint8_t pad00[0x18];
};
class EventSource_140ac2ad0 {
public:
    EventSource_140ac2ad0();
    uint8_t pad00[0x40];
};
class EventSource_140ac2a60 {
public:
    EventSource_140ac2a60();
    uint8_t pad00[0x18];
};

// A value that may be absent.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    T value;
    bool hasValue;
};
// The UI's debug log (empty in this build).  src: PC_PDB_2019 (class name)
namespace nsUIDebug {
    class UIDebugLogger_NoOp {
    };
}

// The data of the HUD's quick container.  src: PC_PDB_2019 (class name)
class HUDQuickContainerDataModel {
public:
    // src: PC_PDB_2019 (bound name)
    HUDQuickContainerDataModel();
    uint8_t pad00[0x288];
};

// The events of placed objects.  src: PC_PDB_2019 (namespace name)
namespace TESObjectREFR_Events {
    // TESObjectREFR_Events::RegisterForCommandModeEnter  // src: modding community (Buffout 4 PDB) 0x140435220
    void TESObjectREFR_Events_RegisterForCommandModeEnter(BSTEventSink<TESCommandModeEnterEvent>* sink);
    // TESObjectREFR_Events::RegisterForCommandModeExit  // src: modding community (Buffout 4 PDB) 0x1404352e0
    void TESObjectREFR_Events_RegisterForCommandModeExit(BSTEventSink<TESCommandModeExitEvent>* sink);
}

// The data of the HUD's rollover (what the crosshair is on).  src: PC_PDB_2019 (class name, bases and field names)
class HUDRolloverModel : public nsUIDebug::UIDebugLogger_NoOp, public BSTEventSink<TESCommandModeEnterEvent>,
                         public BSTEventSink<TESCommandModeExitEvent>, public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    HUDRolloverModel();
    virtual ~HUDRolloverModel();

    HUDQuickContainerDataModel QuickContainerModel;                                 // +20
    BSTValueEventSink<PickRefStateChangedEvent> ActivatePromptUpdateQueued;         // +2A8
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;                // +2C0
    BSTValueEventSink<HUDReinitializedEvent> InitHUDValuesQueued;                   // +398
    BSTValueEventSink_ViewCasterUpdateEvent ViewCasterUpdate;                       // +3B0
    BSTValueEventSink_AutoLoadDoorRolloverEvent AutoLoadDoorRollover;               // +408
    BSTValueEventSink<PlayerCommandTypeEvent> PlayerCurrentCommandType;             // +438
    BSTValueEventSink_MultiActivateUseRolloverEvent MultiActivateUseRollover;       // +458
    BSTValueEventSink<CompanionMenuEnabled> CompanionMenuEnabledEvent;              // +478
    BSTValueEventSink_InventoryUpdateEvent InventoryUpdate;                         // +490
    BSTValueEventSink<QuickContainerStateRequiresUpdate> QuickContainerNeedsUpdate;     // +4B0
    BSTValueEventSink<RolloverSuppressedEvent> RolloverSuppressed;                  // +4C8
    BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;                          // +4E0
    EventSource_140ac29f0 InHUDCommandMode;          // +4F8  BSTValueEventSource<HUDCommmandModeEvent>
    EventSource_140ac2ad0 CurrentRolloverState;      // +510  BSTValueEventSource<HUDRolloverStateEvent>
    BSTValueEventSource<PlayerCrosshairModeEvent> CurrentCrosshairMode;             // +550
    EventSource_140ac2a60 RolloverIsCrime;           // +568  BSTValueEventSource<HUDRolloverIsCrime>
    BSTValueEventSource<PlayerActivatePickRefEvent> ActivatePickRef;                // +580
    BSTOptional<BSFixedString> ButtonPressRegistered;                               // +598
};

// Builds the HUD's rollover data: the quick container's data, the value events, and the command mode events.
// src: PC_PDB_2019 0x140ab6100
HUDRolloverModel::HUDRolloverModel()
{
    TESObjectREFR_Events::TESObjectREFR_Events_RegisterForCommandModeEnter(this);
    TESObjectREFR_Events::TESObjectREFR_Events_RegisterForCommandModeExit(this);
}
}   // namespace f4m_140ab6100

// @f4 0x140ab6230
// HUDRolloverModel::~HUDRolloverModel   hudrollovermodel.cpp:73
namespace f4m_140ab6240 {
// src: PC_PDB_2019 0x140ab6240
struct TESCommandModeEnterEvent; struct TESCommandModeExitEvent;
struct PickRefStateChangedEvent { };
class QuickContainerStateEvent { };
struct HUDReinitializedEvent { };
class ViewCasterUpdateEvent { };
struct AutoLoadDoorRolloverEvent { };
class PlayerCommandTypeEvent { int v; };
class MultiActivateUseRolloverEvent { int v; };
class CompanionMenuEnabled { };
class InventoryUpdateEvent { int v; };
class QuickContainerStateRequiresUpdate { };
class RolloverSuppressedEvent { };
class IsPipboyActiveEvent { };
struct HUDCommmandModeEvent { };
class HUDRolloverStateEvent { };
class PlayerCrosshairModeEvent { };
struct HUDRolloverIsCrime { };
class PlayerActivatePickRefEvent { };

template <class T> class BSTEventSink { public: virtual ~BSTEventSink() {} virtual void ProcessEvent() {} };
template <class T> struct BSTEventSource { void UnregisterSink(BSTEventSink<T>* s); char pad[8]; };
template <class T> struct GlobalSource { char pad[0x10]; BSTEventSource<T> src; };

template <class T> struct BSTValueEventSink;
template <class T> struct BSTValueEventSource { virtual ~BSTValueEventSource(); char pad[0x10]; };
template <> struct BSTValueEventSource<HUDRolloverStateEvent> { virtual ~BSTValueEventSource(); char pad[0x38]; };

struct BSFixedString { ~BSFixedString(); char* data; };
struct BSFixedStringCS { ~BSFixedStringCS(); char* data; };
struct HUDQuickContainerDataModel { virtual ~HUDQuickContainerDataModel(); char pad[0x288 - 8]; };


extern GlobalSource<PickRefStateChangedEvent>* DAT_1458d42c0;
template <> struct BSTValueEventSink<PickRefStateChangedEvent> : BSTEventSink<PickRefStateChangedEvent> {
    char pre[9 - 8]; bool has; char post[0x18 - 9 - 1];
    ~BSTValueEventSink() { if (DAT_1458d42c0) DAT_1458d42c0->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<HUDReinitializedEvent>* DAT_145a66358;
template <> struct BSTValueEventSink<HUDReinitializedEvent> : BSTEventSink<HUDReinitializedEvent> {
    char pre[9 - 8]; bool has; char post[0x18 - 9 - 1];
    ~BSTValueEventSink() { if (DAT_145a66358) DAT_145a66358->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<PlayerCommandTypeEvent>* DAT_145a66370;
template <> struct BSTValueEventSink<PlayerCommandTypeEvent> : BSTEventSink<PlayerCommandTypeEvent> {
    char pre[0xc - 8]; bool has; char post[0x20 - 0xc - 1];
    ~BSTValueEventSink() { if (DAT_145a66370) DAT_145a66370->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<MultiActivateUseRolloverEvent>* DAT_145a66100;
template <> struct BSTValueEventSink<MultiActivateUseRolloverEvent> : BSTEventSink<MultiActivateUseRolloverEvent> {
    char pre[0xc - 8]; bool has; char post[0x20 - 0xc - 1];
    ~BSTValueEventSink() { if (DAT_145a66100) DAT_145a66100->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<CompanionMenuEnabled>* DAT_145a60070;
template <> struct BSTValueEventSink<CompanionMenuEnabled> : BSTEventSink<CompanionMenuEnabled> {
    char pre[9 - 8]; bool has; char post[0x18 - 9 - 1];
    ~BSTValueEventSink() { if (DAT_145a60070) DAT_145a60070->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<InventoryUpdateEvent>* DAT_145a66380;
template <> struct BSTValueEventSink<InventoryUpdateEvent> : BSTEventSink<InventoryUpdateEvent> {
    char pre[0xc - 8]; bool has; char post[0x20 - 0xc - 1];
    ~BSTValueEventSink() { if (DAT_145a66380) DAT_145a66380->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<QuickContainerStateRequiresUpdate>* DAT_145a65b10;
template <> struct BSTValueEventSink<QuickContainerStateRequiresUpdate> : BSTEventSink<QuickContainerStateRequiresUpdate> {
    char pre[9 - 8]; bool has; char post[0x18 - 9 - 1];
    ~BSTValueEventSink() { if (DAT_145a65b10) DAT_145a65b10->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<RolloverSuppressedEvent>* DAT_145a65b38;
template <> struct BSTValueEventSink<RolloverSuppressedEvent> : BSTEventSink<RolloverSuppressedEvent> {
    char pre[9 - 8]; bool has; char post[0x18 - 9 - 1];
    ~BSTValueEventSink() { if (DAT_145a65b38) DAT_145a65b38->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<IsPipboyActiveEvent>* DAT_145a65b28;
template <> struct BSTValueEventSink<IsPipboyActiveEvent> : BSTEventSink<IsPipboyActiveEvent> {
    char pre[9 - 8]; bool has; char post[0x18 - 9 - 1];
    ~BSTValueEventSink() { if (DAT_145a65b28) DAT_145a65b28->src.UnregisterSink(this); if (has) has = false; } };

extern GlobalSource<AutoLoadDoorRolloverEvent>* DAT_1458e3c58;
template <> struct BSTValueEventSink<AutoLoadDoorRolloverEvent> : BSTEventSink<AutoLoadDoorRolloverEvent> {
    char pre[8]; char str[8]; bool has; char post[0x17];
    ~BSTValueEventSink() {
        if (DAT_1458e3c58) DAT_1458e3c58->src.UnregisterSink(this);
        if (has) { reinterpret_cast<BSFixedStringCS*>(str)->~BSFixedStringCS(); has = false; }
    } };

extern GlobalSource<ViewCasterUpdateEvent>* DAT_145a5f758;
template <> struct BSTValueEventSink<ViewCasterUpdateEvent> : BSTEventSink<ViewCasterUpdateEvent> {
    char pre[0x30]; bool inner; char mid[7]; bool has; char post[0x17];
    ~BSTValueEventSink() {
        if (DAT_145a5f758) DAT_145a5f758->src.UnregisterSink(this);
        if (has) { if (inner) inner = false; has = false; }
    } };

template <> struct BSTValueEventSink<QuickContainerStateEvent> : BSTEventSink<QuickContainerStateEvent> {
    ~BSTValueEventSink(); char pad[0xd8 - 8]; };

namespace UserEvents { enum INPUT_CONTEXT_ID { ICx }; }
struct ControlMap { bool PopInputContext(UserEvents::INPUT_CONTEXT_ID id); };
extern ControlMap* DAT_1459da210;

struct BSInputEventUser { virtual ~BSInputEventUser() {} bool enabled; };
void TESObjectREFR_Events_UnregisterForCommandModeExit(void*);
void TESObjectREFR_Events_UnregisterForCommandModeEnter(void*);

struct HUDRolloverModel : BSTEventSink<TESCommandModeEnterEvent>, BSTEventSink<TESCommandModeExitEvent>, BSInputEventUser {
    HUDQuickContainerDataModel QuickContainerModel;
    BSTValueEventSink<PickRefStateChangedEvent> ActivatePromptUpdateQueued;
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;
    BSTValueEventSink<HUDReinitializedEvent> InitHUDValuesQueued;
    BSTValueEventSink<ViewCasterUpdateEvent> ViewCasterUpdate;
    BSTValueEventSink<AutoLoadDoorRolloverEvent> AutoLoadDoorRollover;
    BSTValueEventSink<PlayerCommandTypeEvent> PlayerCurrentCommandType;
    BSTValueEventSink<MultiActivateUseRolloverEvent> MultiActivateUseRollover;
    BSTValueEventSink<CompanionMenuEnabled> CompanionMenuEnabledEvent;
    BSTValueEventSink<InventoryUpdateEvent> InventoryUpdate;
    BSTValueEventSink<QuickContainerStateRequiresUpdate> QuickContainerNeedsUpdate;
    BSTValueEventSink<RolloverSuppressedEvent> RolloverSuppressed;
    BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;
    BSTValueEventSource<HUDCommmandModeEvent> InHUDCommandMode;
    BSTValueEventSource<HUDRolloverStateEvent> CurrentRolloverState;
    BSTValueEventSource<PlayerCrosshairModeEvent> CurrentCrosshairMode;
    BSTValueEventSource<HUDRolloverIsCrime> RolloverIsCrime;
    BSTValueEventSource<PlayerActivatePickRefEvent> ActivatePickRef;
    char buttonStorage[8]; bool hasButton;
    virtual ~HUDRolloverModel();
};
struct LockGuard { explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); } ~LockGuard() { if (target) target->Unlock(); } BSSpinLock* target; };

HUDRolloverModel::~HUDRolloverModel() {
    if (DAT_1459da210) {
        char* self = reinterpret_cast<char*>(this);
        bool active;
        {
            LockGuard guard(reinterpret_cast<BSSpinLock*>(self + 0x548));
            active = *reinterpret_cast<bool*>(self + 0x540);
        }
        if (active && *reinterpret_cast<int*>(self + 0x538) != 0x22)
            DAT_1459da210->PopInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(*reinterpret_cast<int*>(self + 0x538)));
    }
    TESObjectREFR_Events_UnregisterForCommandModeExit(static_cast<BSTEventSink<TESCommandModeExitEvent>*>(this));
    TESObjectREFR_Events_UnregisterForCommandModeEnter(static_cast<BSTEventSink<TESCommandModeEnterEvent>*>(this));
    if (hasButton) { reinterpret_cast<BSFixedString*>(buttonStorage)->~BSFixedString(); hasButton = false; }
}
}   // namespace f4m_140ab6240

// @f4 0x140ab6bb0
// HUDRolloverModel::DoUpdateActivatePrompt   hudrollovermodel.cpp:198
namespace f4m_140ab6bc0 {
// Refreshes the activate prompt the HUD shows for the reference under the crosshair. Every input is a deferred value
// (computed on first use, then kept); most inputs only feed other deferred values.
class BSFixedString {
public:
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    const char* data;
};
extern "C" const char DAT_142c4bb83[];
struct BSString {
    char* data;
    uint16_t length;
    uint16_t capacity;
    const char* c_str() const { return data ? data : DAT_142c4bb83; }
};
// A value that may be absent.
template <class T>
struct Opt {
    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type raw;
    bool has;
    Opt() : has(false) {}
    ~Opt() { Reset(); }
    T& ref() { return *reinterpret_cast<T*>(&raw); }
    void Reset() {
        if (has) {
            ref().~T();
            has = false;
        }
    }
    Opt& operator=(const T& x) {
        if (has) {
            ref() = x;
        } else {
            new (&raw) T(x);
            has = true;
        }
        return *this;
    }
};
void BSTOptional_DestructValue(Opt<BSString>* value);
template <> inline Opt<BSString>::~Opt() { if (has) BSTOptional_DestructValue(this); }
// The same pair without clean-up, for values that are used once.
template <class T>
struct Plain {
    T v;
    bool has;
    Plain() : has(false) {}
};
// The inputs of one deferred computation and the function that reads them, one template per input count.
template <class R, R (*Body)(const void*) = 0>
struct In0 {
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In1 {
    void* a;
    In1(void* a_)
        : a(a_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In2 {
    void* a;
    void* b;
    In2(void* a_, void* b_)
        : a(a_), b(b_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In3 {
    void* a;
    void* b;
    void* c;
    In3(void* a_, void* b_, void* c_)
        : a(a_), b(b_), c(c_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In4 {
    void* a;
    void* b;
    void* c;
    void* d;
    In4(void* a_, void* b_, void* c_, void* d_)
        : a(a_), b(b_), c(c_), d(d_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In5 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    In5(void* a_, void* b_, void* c_, void* d_, void* e_)
        : a(a_), b(b_), c(c_), d(d_), e(e_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In6 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    In6(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In7 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    In7(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In8 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    void* h;
    In8(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_, void* h_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_), h(h_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In9 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    void* h;
    void* i;
    In9(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_, void* h_, void* i_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_), h(h_), i(i_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In10 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    void* h;
    void* i;
    void* j;
    In10(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_, void* h_, void* i_, void* j_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_), h(h_), i(i_), j(j_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = 0>
struct In11 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    void* h;
    void* i;
    void* j;
    void* k;
    In11(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_, void* h_, void* i_, void* j_, void* k_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_), h(h_), i(i_), j(j_), k(k_) {}
    R operator()() const { return Body(this); }
};
// A computation that only forwards to another one.
template <class R, class Inner>
struct Via {
    Inner* inner;
    Via(Inner* i) : inner(i) {}
    R operator()() const { return (*inner)(); }
};
// A value computed on first use.
template <class T, class F>
struct Lazy {
    Opt<T> value;
    F fn;
    Lazy() {}
    Lazy(const F& f) : fn(f) {}
    T& Get() {
        if (!value.has) value = fn();
        return value.ref();
    }
};
// A value computed where it is used.
template <class T, class F>
struct Direct {
    Plain<T> value;
    F fn;
    Direct(const F& f) : fn(f) {}
    T& Force() {
        value.v = fn();
        value.has = true;
        return value.v;
    }
};
template <class T, class F>
struct Once {
    T v;
    bool has;
    F fn;
    Once(const F& f) : fn(f) {}
    T& Force() {
        v = fn();
        has = true;
        return v;
    }
};
void BSPointerHandleSmartPointer_scalar_deleting_destructor(void* ref, uint32_t flags);
void BGSObjectInstance_scalar_deleting_destructor(void* ref, uint32_t flags);
void BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor(void* state, uint32_t flags);
void BSFixedStringCS_dtor(void* text);
void MultiActivateManager_ButtonInfo_dtor(void* list);
struct RefA { void* p; ~RefA() { BSPointerHandleSmartPointer_scalar_deleting_destructor(this, 0); } };
struct RefB { void* object; void* instanceData; ~RefB() { BGSObjectInstance_scalar_deleting_destructor(this, 0); } };
struct State { uint64_t d[9]; ~State() { BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor(this, 0); } };
struct Record { uint64_t d[5]; };
struct WideText { void* p; ~WideText() { BSFixedStringCS_dtor(this); } };
struct ItemList { uint64_t d[4]; ~ItemList() { MultiActivateManager_ButtonInfo_dtor(this); } };
struct Flag3 { Opt<bool> state; bool other; };
struct Target { Opt<uint32_t> handle; uint32_t state; };
struct Handle { uint32_t id; Handle() : id(0) {} };
struct Entry { uint64_t d[4]; };
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
struct Snapshot;
void BSTArray_DestructItems(Snapshot* list, uint32_t first, uint32_t count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Snapshot* list);
struct Snapshot {
    struct Header {
        uint32_t capacity : 31;
        uint32_t local : 1;
        Header() : capacity(0) {}
    } header;
    union { Entry* heap; Entry inPlace[4]; };
    BSTArrayBase base;
    Snapshot() { header.local = 1; BSTArrayBase_ctor(&base); }
    ~Snapshot() {
        if (header.local || heap) {
            BSTArray_DestructItems(this, 0, base.size);
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
extern __declspec(thread) int32_t etMemContextS;
struct ContextScope {
    int32_t saved;
    explicit ContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ContextScope() { etMemContextS = saved; }
};
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSFixedString_ctor(BSFixedString* text);
struct Info {
    BSFixedString name;
    BSFixedString action;
    BSFixedString extra;
    bool f0;
    bool f1;
    bool f2;
    bool f3;
    bool f4;
    uint32_t kind;
    Info() { BSFixedString_ctor(&name); BSFixedString_ctor(&action); BSFixedString_ctor(&extra); }
};
void BSTValueEventSource_BroadcastEvent(void* changed);
void BSTValueEventSource_ClearValueIfHasValue(void* changed);
bool BSTOptional_SetValueIfDifferent(void* shown, Info* info);

// The rollover state the HUD shows; its sinks are told when it changes.
struct RolloverStateSource {
    uint64_t sinks;
    uint8_t state[0x30];
    BSSpinLock lock;

    void SetValue(Info& info) {
        BSAutoLock<BSSpinLock> guard(lock);
        if (BSTOptional_SetValueIfDifferent(state, &info)) BSTValueEventSource_BroadcastEvent(this);
    }
};

class HUDRolloverModel {
public:
    uint64_t models[162];    // 0x000: the quick container model and the queued event sinks
    RolloverStateSource rolloverState;
    uint8_t kindSlot[0x18];
    uint8_t flagSlot[0x18];
    uint8_t handleSlot[0x18];
    Opt<BSFixedString> title;

private:
    void DoUpdateActivatePrompt();
};
static_assert(offsetof(HUDRolloverModel, rolloverState) == 0x510, "HUDRolloverModel");
bool lambda_34357358_op_call(const void* in);
bool lambda_f9cf8c49_op_call(const void* in);
bool lambda_ea3ec669_op_call(const void* in);
bool lambda_bda0d8e5_op_call(const void* in);
bool lambda_5a1c4b39_op_call(const void* in);
void* lambda_3ca64c34_op_call(const void* in);
uint32_t lambda_c5c594b1_op_call(const void* in);
uint32_t lambda_d183f9fc_op_call(const void* in);
bool lambda_bb72c6e1_op_call(const void* in);
bool lambda_ea7887a4_op_call(const void* in);
uint32_t lambda_8022aa1e_op_call(const void* in);
extern void* DAT_1458d0780;
bool BSInputEnableManager_UserEventEnabled(void* settings, uint32_t index);
struct ReadSetting {
    bool operator()() const { return BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 12); }
};
struct Handle;
struct Chooser {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    Chooser(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_) {}
    Handle lambda_f68d4242_op_call() const;
    Handle operator()() const { return lambda_f68d4242_op_call(); }
};
extern void* DAT_145a65b00;
void MultiActivateManager_CopyOutButtonDataArray(void* source, Snapshot* out);
BSString* BSTCachedCalculation_op_call(void* lazy);
BSString* BSTCachedCalculation_op_call_2(void* lazy);
BSString* BSTCachedCalculation_op_call_3(void* lazy);
RefA* BSTCachedCalculation_op_call_4(void* lazy);
extern void* DAT_145a5fc90;
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* manager, void* form);
extern void* DAT_1459da210;
void ControlMap_PopInputContext(void* controls, uint32_t context);
void ControlMap_PushInputContext(void* controls, uint32_t context);
bool BSTOptional_SetValueIfDifferent(void* shown, Info* info);
void BSTValueEventSource_BroadcastEvent(void* changed);
void BSTValueEventSource_SetValueIfDifferent(void* slot, bool* value);
bool BSTValueEventSource_SetValueIfDifferent_2(void* slot, Handle* value);
void BSTValueEventSource_SetValueIfDifferent_3(void* slot, uint32_t* value);
void BSTValueEventSource_ClearValueIfHasValue(void* changed);
void BSTValueEventSource_ClearValueIfHasValue_2(void* slot);
void BSTValueEventSource_ClearValueIfHasValue_3(void* slot);
typedef In1<bool > B1;
typedef In2<bool > B2;
typedef In3<bool > B3;
typedef In4<bool > B4;
typedef In5<bool > B5;
typedef In8<bool > B8;
typedef In9<bool > B9;
typedef In11<bool > B11;
typedef Lazy<bool, In0<bool > > LB0;
typedef Lazy<bool, B1> LB1;
typedef Lazy<bool, B2> LB2;
typedef Lazy<bool, B3> LB3;
typedef Lazy<bool, B4> LB4;
typedef Lazy<bool, B5> LB5;
typedef In1<uint32_t > U1;
typedef Lazy<uint32_t, U1> LU1;
typedef In1<void* > P1;
typedef In2<void* > P2;
typedef Lazy<void*, In0<void* > > LP0;
typedef Lazy<void*, P1> LP1;
typedef In1<RefA > RA1;
typedef Lazy<RefA, RA1> LRA1;
typedef In1<BSString > S1;
typedef Lazy<BSString, S1> LS1;
typedef In1<Flag3 > F1;
typedef In1<ItemList > I1;
typedef In2<uint32_t, lambda_c5c594b1_op_call > KindPick;
typedef In6<uint32_t, lambda_8022aa1e_op_call > StatePick;
template <class TForm>
inline bool QTagged(void* ref, TForm& form) {
    if (ref != 0 && FavoritesManager_DoesItemProvideComponentForFavoritedItem(DAT_145a5fc90, form.Get()))
        return true;
    return false;
}
// src: PC_PDB_2019 0x140ab6bc0
void HUDRolloverModel::DoUpdateActivatePrompt() {
    HUDRolloverModel* const owner = this;
    ContextScope context(66);
    Lazy<State, In1<State > > q1((In1<State >(owner)));
    Lazy<Flag3, F1> q2((F1(owner)));
    LB1 q3((B1(&q2)));
    LB0 q4;
    Lazy<Record, In1<Record > > q5((In1<Record >(&q1)));
    LU1 q6((U1(&q5)));
    LU1 q7((U1(&q5)));
    LU1 q8((U1(&q5)));
    LB0 q9;
    Lazy<uint32_t, In0<uint32_t > > q10;
    LRA1 q11((RA1(&q6)));
    LRA1 q12((RA1(&q7)));
    LRA1 q13((RA1(&q8)));
    LRA1 q14((RA1(&q10)));
    LB2 q15((B2(&q1, &q11)));
    LB2 q16((B2(&q1, &q12)));
    LB2 q17((B2(&q1, &q13)));
    LB1 q18((B1(&q14)));
    Chooser pick(&q15, &q6, &q16, &q7, &q17, &q8);
    Lazy<Handle, Via<Handle, Chooser> > q19((Via<Handle, Chooser>(&pick)));
    LRA1 q20((RA1(&q19)));
    Lazy<RefB, In1<RefB > > q21((In1<RefB >(&q20)));
    LB0 q22;
    LB4 q23((B4(&q16, &q19, &q7, &q22)));
    LB3 q24((B3(&q17, &q19, &q8)));
    LB4 q25((B4(&q9, &q18, &q19, &q10)));
    LB2 q26((B2(&q23, &q24)));
    LP1 q27((P1(&q20)));
    LB1 q28((B1(&q27)));
    LB0 q29;
    LB2 q30((B2(&q28, &q27)));
    LB0 q31;
    LB0 q32;
    LB0 q33;
    LB1 q34((B1(&q20)));
    LB0 q35;
    LB1 q36((B1(&q27)));
    LB1 q37((B1(&q27)));
    LB1 q38((B1(&q27)));
    LB1 q39((B1(&q27)));
    LB1 q40((B1(&q27)));
    LB1 q41((B1(owner)));
    LB1 q42((B1(&q20)));
    LP0 q43;
    LB3 q44((B3(&q28, &q27, &q43)));
    LB2 q45((B2(&q28, &q27)));
    LB1 q46((B1(&q43)));
    LB1 q47((B1(&q43)));
    LB3 q48((B3(&q43, &q46, &q47)));
    LP1 q49((P1(&q43)));
    LB2 q50((B2(&q34, &q48)));
    LB1 q51((B1(&q1)));
    LB1 q52((B1(&q20)));
    LP0 q53;
    LB2 q54((B2(&q53, &q20)));
    LB2 q55((B2(&q20, &q54)));
    LB2 q56((B2(&q28, &q27)));
    LB2 q57((B2(&q28, &q27)));
    LB2 q58((B2(&q28, &q27)));
    LU1 q59((U1(&q21)));
    LB1 q60((B1(&q59)));
    LB0 q61;
    LS1 q62((S1(&q21)));
    LB2 q63((B2(&q61, &q62)));
    LS1 q64((S1(&q20)));
    LB1 q65((B1(&q64)));
    LB2 q66((B2(&q44, &q27)));
    LB5 q67((B5(&q45, &q51, &q58, &q66, &q48)));
    LU1 q68((U1(owner)));
    Lazy<void*, P2> q69((P2(&q68, &q20)));
    LB1 q70((B1(&q68)));
    B2 both(&q28, &q27);
    LB1 q71((B1(&both)));
    LB0 q72;
    LB3 q73((B3(&q70, &q71, &q72)));
    LB1 q74((B1(&q20)));
    LB3 q75((B3(&q48, &q44, &q74)));
    Lazy<Target, In1<Target > > q76((In1<Target >(owner)));
    typedef In3<bool, lambda_34357358_op_call > NeedList;
    Lazy<bool, NeedList> q77((NeedList(&q32, &q75, &q76)));
    Snapshot snapshot;
    if (q77.Get()) MultiActivateManager_CopyOutButtonDataArray(DAT_145a65b00, &snapshot);
    Lazy<ItemList, I1> q78((I1(&snapshot)));
    Lazy<ItemList, I1> q79((I1(&snapshot)));
    LU1 q80((U1(&q76)));
    Lazy<bool, ReadSetting> q81;
    typedef In4<bool, lambda_ea3ec669_op_call > Test1;
    Direct<bool, Test1> x1((Test1(&q81, &q77, &q80, &q79)));
    LB2 q82((B2(&q77, &q80)));
    Lazy<bool, B11> q83((B11(&q32, &q25, &q67, &q77, &q29, &q82, &q30, &q31, &q33, &q34, &q35)));
    Lazy<bool, B9> q84((B9(&q28, &q36, &q37, &q38, &q39, &q40, &q42, &q56, &q57)));
    Lazy<bool, B8> q85((B8(&q20, &q83, &q84, &q60, &q52, &q28, &q55, &q65)));
    B1 self(owner);
    Lazy<Opt<WideText>, In1<Opt<WideText> > > q86((In1<Opt<WideText> >(&self)));
    LB1 q87((B1(&q86)));
    Lazy<Flag3, F1> q88((F1(owner)));
    LB1 q89((B1(&q88)));
    typedef In10<bool, lambda_f9cf8c49_op_call > Shown;
    Lazy<bool, Shown> q90((Shown(&q4, &q3, &q41, &q89, &q24, &q77, &q67, &q73, &q85, &q87)));
    LS1 q91((S1(&q78)));
    LB1 q92((B1(&q91)));
    In7<bool > parts(&q50, &q26, &q20, &q63, &q62, &q65, &q64);
    B8 kindInputs(&q77, &q92, &q20, &q67, &q68, &q43, &q85, &q87);
    LU1 q93((U1(&kindInputs)));
    In6<bool > nameInputs(&q93, &q78, &q20, &q49, &parts, &q86);
    LS1 q94((S1(&nameInputs)));
    B11 actionInputs(&q77, &q92, &q78, &q91, &q67, &q20, &q44, &q68, &q69, &q85, &parts);
    LS1 q95((S1(&actionInputs)));
    B3 extraInputs(&q77, &q80, &q79);
    LS1 q96((S1(&extraInputs)));
    LP1 q97((P1(&q20)));
    LU1 q98((U1(&q97)));
    LB2 q99((B2(&q20, &q98)));
    typedef In2<bool, lambda_bda0d8e5_op_call > Test2;
    Direct<bool, Test2> x2((Test2(&q99, &q67)));
    LB1 q100((B1(&q20)));
    typedef In2<bool, lambda_5a1c4b39_op_call > Test3;
    Direct<bool, Test3> x3((Test3(&q100, &q93)));
    LB1 q101((B1(&q98)));
    LP1 q102((P1(&q97)));
    typedef In3<void*, lambda_3ca64c34_op_call > FormPick;
    Lazy<void*, FormPick> q103((FormPick(&q101, &q102, &q97)));
    LB2 q104((B2(&q20, &q95)));
    LB1 q105((B1(&q95)));
    KindPick kindPick(&q77, &q80);
    typedef In3<bool, lambda_ea7887a4_op_call > Test4;
    Direct<bool, Test4> x4((Test4(&q105, &q20, &q104)));
    Lazy<uint32_t, Via<uint32_t, KindPick> > q106((Via<uint32_t, KindPick>(&kindPick)));
    typedef In1<uint32_t, lambda_d183f9fc_op_call > OwnContext;
    Lazy<uint32_t, OwnContext> q107((OwnContext(owner)));
    if (q90.Get()) {
        Info info;
        info.name = BSTCachedCalculation_op_call(&q94)->c_str();
        info.action = BSTCachedCalculation_op_call_2(&q95)->c_str();
        info.extra = BSTCachedCalculation_op_call_3(&q96)->c_str();
        info.f0 = q81.Get();
        info.f1 = x1.fn();
        info.f2 = x2.fn();
        info.f3 = x3.fn();
        info.f4 = QTagged(BSTCachedCalculation_op_call_4(&q20)->p, q103);
        info.kind = q106.Get();
        typedef In2<bool, lambda_bb72c6e1_op_call > Test5;
        Direct<bool, Test5> x5((Test5(&q107, &q106)));
        bool swap = x5.fn();
        if (swap) {
            if (q107.Get() != 0x22) ControlMap_PopInputContext(DAT_1459da210, q107.Get());
            if (q106.Get() != 0x22) ControlMap_PushInputContext(DAT_1459da210, q106.Get());
        }
        owner->rolloverState.SetValue(info);
        BSTValueEventSource_SetValueIfDifferent(owner->flagSlot, &x4.Force());
        bool moved = BSTValueEventSource_SetValueIfDifferent_2(owner->handleSlot, &q19.Get());
        if (swap || moved) owner->title.Reset();
    } else {
        if (q107.Get() != 0x22) ControlMap_PopInputContext(DAT_1459da210, q107.Get());
        owner->title.Reset();
        BSTValueEventSource_ClearValueIfHasValue(&owner->rolloverState);
        BSTValueEventSource_ClearValueIfHasValue_2(owner->flagSlot);
        BSTValueEventSource_ClearValueIfHasValue_3(owner->handleSlot);
    }
    StatePick statePick(&q41, &q90, &q67, &q48, &q51, &q66);
    Once<uint32_t, Via<uint32_t, StatePick> > state((Via<uint32_t, StatePick>(&statePick)));
    BSTValueEventSource_SetValueIfDifferent_3(owner->kindSlot, &state.Force());
}
}   // namespace f4m_140ab6bc0

// @f4 0x140ab8380
// HUDRolloverModel::ShouldHandleEvent   hudrollovermodel.cpp:783
namespace f4m_140ab8390 {
class BSFixedString
{
public:
    explicit BSFixedString(const char* apText);
    ~BSFixedString();

    const char* pData;

    bool operator==(const BSFixedString& arOther) const
    {
        return pData == arOther.pData;
    }
};

namespace UserEvents
{
    const BSFixedString& QSecondaryActivate();
}

class InputEvent
{
public:
    virtual ~InputEvent();
    virtual bool IsIDEvent() const;
    virtual const BSFixedString& QUserEvent() const;
};

struct ShowRolloverParameters
{
    BSFixedString RolloverNoun;
    BSFixedString ActivateButtonText;
    BSFixedString ActivateButtonTextSecondary;
    bool ActivateButtonEnabled;
    bool SecondaryButtonEnabled;
    bool Holotape;
    bool Legendary;
    bool TaggedForSearch;
    int InputContextOverride;
};

template <class T>
class BSTOptional
{
public:
    union
    {
        double alignment;
        unsigned char AlignedBuffer[sizeof(T)];
    };
    bool hasValue;
};

class RolloverValueSource
{
public:
    virtual ~RolloverValueSource();
    BSTOptional<ShowRolloverParameters> OptionalValue;
    BSSpinLock DataLock;

    bool HasValue()
    {
        BSAutoLock<BSSpinLock> guard(DataLock);
        return OptionalValue.hasValue;
    }
};

class HUDRolloverModel
{
    uint8_t m_modelData[0x4f8];
    RolloverValueSource CurrentRolloverState;

    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
};

extern BSFixedString DAT_145a66330;
extern unsigned int DAT_145a66338;
extern "C" void QSpecialActivate_2_destroy_SpecialActivateStr();

namespace UserEvents
{
    inline const BSFixedString& QSpecialActivate()
    {
        if ((DAT_145a66338 & 1) == 0)
        {
            DAT_145a66338 |= 1;
            new (&DAT_145a66330) BSFixedString("SpecialActivate");
            atexit(QSpecialActivate_2_destroy_SpecialActivateStr);
        }
        return DAT_145a66330;
    }
}

// src: PC_PDB_2019 0x140ab8390
bool HUDRolloverModel::ShouldHandleEvent(const InputEvent* apEvent)
{
    return CurrentRolloverState.HasValue() &&
           (apEvent->QUserEvent() == UserEvents::QSpecialActivate() ||
            apEvent->QUserEvent() == UserEvents::QSecondaryActivate());
}
}   // namespace f4m_140ab8390

// @f4 0x140ab8c80
// <lambda_eb92ed9c8a3f88681567aad48c8c9731>::operator()   hudrollovermodel.cpp:218
namespace f4m_140ab8c90 {
// src: reasoned name. HUD rollover model (Game/Interface/HUD/HUDRolloverModel.cpp): the robot being built at a
// robot workbench, looked up once through BuildABot::QBuildRobot and then kept as a handle; returns a smart pointer
// to it (null when the handle no longer resolves).

class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21, 5>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;    // 00
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { Handle.iBits = 0; }

    Handle Handle;    // 00
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();

    T* m_pObject;    // 00
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, Manager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (BuildABot::QBuildRobot)
namespace BuildABot
{
    BSPointerHandle<TESObjectREFR> QBuildRobot();
}

// src: reasoned (an optional value: the value, then whether it is set)
template <class T>
class BSTOptional
{
public:
    BSTOptional& operator=(const T& arValue)
    {
        if (!bHasValue)
        {
            new (&Value) T(arValue);
            bHasValue = true;
        }
        else
            Value = arValue;
        return *this;
    }

    T Value;           // 00
    bool bHasValue;    // 04
};

class HUDRolloverBuildRobotGetter
{
public:
    NiPointer<TESObjectREFR> GetRobot() const;

    BSTOptional<BSPointerHandle<TESObjectREFR> >* pRobotHandle;    // 00
};

NiPointer<TESObjectREFR> HUDRolloverBuildRobotGetter::GetRobot() const
{
    BSTOptional<BSPointerHandle<TESObjectREFR> >& rHandle = *pRobotHandle;
    if (!rHandle.bHasValue)
    {
        BSPointerHandle<TESObjectREFR> hRobot = BuildABot::QBuildRobot();
        rHandle = hRobot;
    }
    NiPointer<TESObjectREFR> spRobot;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rHandle.Value, spRobot);
    return spRobot;
}
}   // namespace f4m_140ab8c90

// @f4 0x140ab9a00
// <lambda_a7aca2418be375bbf678a8f5ed5d5859>::operator()   hudrollovermodel.cpp:276
namespace f4m_140ab9a10 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct BSFixedStringCS {
    ~BSFixedStringCS();
    const char* data;
};

struct _SmallArr_140a8c770 {
    ~_SmallArr_140a8c770() { Clear_140a8c770(); }
    void Clear_140a8c770();
    uint8_t unk00[0x90];
};

// The value kept by the event source: its copy constructor is the shared CopyObject one (0x140a8c870's family).
struct CopyObject {
    CopyObject(const CopyObject& a_other);
    _SmallArr_140a8c770 items;          // +0x00
    BSFixedStringCS first;              // +0x90
    BSFixedString second;               // +0x98
    BSFixedStringCS third;              // +0xa0
    uint8_t unka8[0x10];
};

inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

struct Optional_140ab9a10 {
    Optional_140ab9a10(const Optional_140ab9a10& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&value) CopyObject(*reinterpret_cast<const CopyObject*>(&a_other.value));
            hasValue = true;
        }
    }
    ~Optional_140ab9a10()
    {
        if (hasValue) {
            reinterpret_cast<CopyObject*>(&value)->~CopyObject();
        }
    }

    __declspec(align(8)) uint8_t value[sizeof(CopyObject)];   // +0x00
    bool hasValue;                                            // +0xb8
};

struct Value_140ab9a10 {
    Optional_140ab9a10 optional;        // +0x00
    bool extra;                         // +0xc0
};

struct Source_140ab9a10 {
    Value_140ab9a10 GetValue()
    {
        BSAutoLock<BSSpinLock> guard(lock);
        return current;
    }

    uint64_t unk00;
    Value_140ab9a10 current;            // +0x08
    BSSpinLock lock;                    // +0xd0
};

struct Owner_140ab9a10 {
    uint8_t unk000[0x2c0];
    Source_140ab9a10 source;            // +0x2c0
};

struct Lambda_140ab9a10 {
    Owner_140ab9a10* owner;

    // <lambda>::operator() in the 2019 build's symbols: copies the source's current value out under its lock and says
    // whether it had one.
    bool lambda_a7aca241_op_call() const;
};

bool Lambda_140ab9a10::lambda_a7aca241_op_call() const
{
    return owner->source.GetValue().optional.hasValue;
}
}   // namespace f4m_140ab9a10

// @f4 0x140abb720
// <lambda_708fe2cb04c1897910716df1cab61b99>::operator()   hudrollovermodel.cpp:400
namespace f4m_140abb730 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

void BSSpinLock_Lock(__int64, int);

struct MyLock {
    void Lock() { BSSpinLock_Lock((__int64)this, 0); }
    unsigned int owningThread;
    volatile unsigned int lockCount;
};

struct Guard {
    MyLock* p;
    Guard(MyLock& l) : p(&l) { p->Lock(); }
    ~Guard() { if (p) ((BSSpinLock*)p)->Unlock(); }
};

void BSPointerHandleManagerInterface_GetSmartPointer(__int64, __int64);
void BSSpinLock_Lock(__int64, int);
int BSTValueEventSink_ClearEventData(__int64);
int BSFixedStringCS_ctor(__int64, __int64);
void BSFixedStringCS_dtor(__int64);
int BSFixedStringCS_op_assign(__int64, __int64);

__int64 lambda_708fe2cb_op_call(__int64 a0, __int64 a1)
{
    struct { __int64 q[6]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1025;
    __int64 v1027;
    unsigned int v1042;
    __int64 v1043;
    __int64 v1044;
    unsigned int v1058;
    __int64 v1059;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    unsigned int v1065;
    __int64 v_lh0;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1086;
    __int64 v1095;
    __int64 v1096;
    int v1101;
    __int64 v1122;
    __int64 v1123;
    __int64 v1136;
    unsigned int v1137;
    unsigned int v1139;
    __int64 v1140;
    __int64 v1154;
    __int64 v1172;
    __int64 t30;
    unsigned int t32;
    *(unsigned char*)((char*)((__int64)(a1)) + 8) = (unsigned char)((unsigned char)0);
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1007 = (__int64)((__int64)(a1));
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)(v1006 + (__int64)1072);
    {
        MyLock* lp1 = (MyLock*)v1009;
        Guard g1(*lp1);
        v1025 = (__int64)(*(__int64*)((char*)(v1008)));
        v1027 = (__int64)(v1025 + (__int64)1072);
        {
            MyLock* lp2 = (MyLock*)v1027;
        Guard g2(*lp2);
        *(unsigned char*)((char*)((__int64)&lframe) + 32) = (unsigned char)((unsigned char)0);
    if ((unsigned char)*(unsigned char*)((char*)(v1025) + 1056) != (unsigned char)0) {
        v1042 = (unsigned int)(*(int*)((char*)(v1025) + 1040));
        v1043 = (__int64)(v1025 + (__int64)1048);
        v1044 = (__int64)((__int64)&lframe + (__int64)24);
        *(int*)((char*)((__int64)&lframe) + 16) = (int)(v1042);
        BSFixedStringCS_ctor((__int64)(v1044), (__int64)(v1043));
        *(unsigned char*)((char*)((__int64)&lframe) + 32) = (unsigned char)((unsigned char)1);
    }
    v1058 = (unsigned int)(*(unsigned char*)((char*)(v1025) + 1064));
    v1059 = (unsigned int)((unsigned int)0);
    *(unsigned char*)((char*)((__int64)&lframe) + 40) = (unsigned char)((unsigned char)(v1058));
    }
    if ((unsigned char)*(unsigned char*)((char*)((__int64)&lframe) + 32) != (unsigned char)(v1059)) {
        v1062 = (__int64)((__int64)&lframe + (__int64)16);
        v1063 = (__int64)((__int64)&v_lh0);
        v1064 = (__int64)((__int64)&lframe);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1062);
        v1065 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 16));
        *(unsigned char*)((char*)((__int64)&lframe) + 4) = (unsigned char)((unsigned char)1);
        *(int*)((char*)((__int64)&lframe)) = (int)(v1065);
        v_lh0 = (__int64)(v1059);
        BSPointerHandleManagerInterface_GetSmartPointer((__int64)(v1064), (__int64)(v1063));
        v1079 = (__int64)(v_lh0);
        if (v1079 != (__int64)0) {
            v1080 = (__int64)(*(__int64*)((char*)(v1079)));
            v1081 = (__int64)(v1079);
            v1086 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1080) + 1120)))((__int64)(v1081));
            if (v1086 != (__int64)0) {
                v1095 = (__int64)((__int64)&lframe + (__int64)24);
                v1096 = (__int64)(v1007);
                if ((unsigned char)*(unsigned char*)((char*)(v1007) + 8) != (unsigned char)(v1059)) {
                    v1101 = (int)BSFixedStringCS_op_assign((__int64)(v1096), (__int64)(v1095));
                    goto L140abb84e;
                }
                v1101 = (int)BSFixedStringCS_ctor((__int64)(v1096), (__int64)(v1095));
                *(unsigned char*)((char*)(v1007) + 8) = (unsigned char)((unsigned char)1);
                goto L140abb84e;
            }
        }
        v1122 = (__int64)(*(__int64*)((char*)(v1008)));
        v1123 = (__int64)(v1122 + (__int64)1032);
        v1101 = (int)BSTValueEventSink_ClearEventData((__int64)(v1123));
        L140abb84e:;
        if (v1079 != (__int64)0) {
            v1136 = (__int64)(v1079 + (__int64)32);
            v1137 = (unsigned int)((int)(-1));
            t30 = (__int64)((__int64)&*(int*)((char*)(v1136) + 8));
            v1139 = (int)_InterlockedDecrement((long*)(t30));
            t32 = (unsigned int)(v1139 & (unsigned int)1023);
            if (t32 == (unsigned int)0) {
                v1140 = (__int64)(*(__int64*)((char*)(v1136)));
                ((vc0*)(v1136))->s1();
            }
        }
        if ((unsigned char)*(unsigned char*)((char*)((__int64)&lframe) + 32) != (unsigned char)(v1059)) {
            v1154 = (__int64)((__int64)&lframe + (__int64)24);
            BSFixedStringCS_dtor((__int64)(v1154));
            *(unsigned char*)((char*)((__int64)&lframe) + 32) = (unsigned char)((unsigned char)(v1059));
        }
    }
    }
    v1172 = (__int64)(v1007);
    return v1172;
}
}   // namespace f4m_140abb730

// @f4 0x140ac3160
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >   bstglobalevent.h:112
namespace f4m_140ac3170 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class InventoryUpdateEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >* DAT_145a66388;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<InventoryUpdateEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<InventoryUpdateEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66388 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140ac3170

// @f4 0x140ac3210
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >   bstglobalevent.h:112
namespace f4m_140ac3220 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerCommandTypeEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >* DAT_145a66348;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66348 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140ac3220

// @f4 0x140ac32c0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >   bstglobalevent.h:112
namespace f4m_140ac32d0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class QuickContainerStateRequiresUpdate;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >* DAT_145a66390;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66390 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140ac32d0

// @f4 0x140ac3370
// BSTGlobalEvent::EventSource<InventoryUpdateEvent>::EventSource<InventoryUpdateEvent>   bstglobalevent.h:112
namespace f4m_140ac3380 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class InventoryUpdateEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<InventoryUpdateEvent>* DAT_145a66380;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<InventoryUpdateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<InventoryUpdateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66380 = static_cast<BSTGlobalEvent::EventSource<InventoryUpdateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<InventoryUpdateEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140ac3380

// @f4 0x140ac34d0
// BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>::EventSource<PlayerCommandTypeEvent>   bstglobalevent.h:112
namespace f4m_140ac34e0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerCommandTypeEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>* DAT_145a66370;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<PlayerCommandTypeEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PlayerCommandTypeEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66370 = static_cast<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140ac34e0

// @f4 0x140ac6630
// BSTCachedCalculation<<lambda_17c8e1723a9269070a64809a12121241> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6640 {
// src: PC_PDB_2019 0x140ac6640

template <class T>
struct BSTOptional_140ac6640 {
    BSTOptional_140ac6640() : m_hasValue(false) {}
    BSTOptional_140ac6640(const BSTOptional_140ac6640& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140ac6640& operator=(const BSTOptional_140ac6640& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData_140ac6640 {
    EventData_140ac6640(const BSTOptional_140ac6640<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140ac6640<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource_140ac6640 {
    char m_unk00[0x460];
    BSTOptional_140ac6640<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData_140ac6640 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140ac6640 out(m_opt);
        out.m_dirty = m_dirty;
        
        return out;
    }
};

class EventSink_140ac6640 {
public:
    const BSTOptional_140ac6640<EventData_140ac6640>& GetEventData_140ac6640();

    BSTOptional_140ac6640<EventData_140ac6640> m_data;
    EventSource_140ac6640* m_source;
};

const BSTOptional_140ac6640<EventData_140ac6640>& EventSink_140ac6640::GetEventData_140ac6640() {
    if (!m_data.m_hasValue) {
        EventData_140ac6640 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140ac6640(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140ac6640

// @f4 0x140ac6a50
// BSTCachedCalculation<<lambda_28436c97b5ab63b376515d6ad73621ff> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6a60 {
// src: PC_PDB_2019 0x140ac6a60

template <class T>
struct BSTOptional_140ac6a60 {
    BSTOptional_140ac6a60() : m_hasValue(false) {}
    BSTOptional_140ac6a60(const BSTOptional_140ac6a60& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140ac6a60& operator=(const BSTOptional_140ac6a60& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData_140ac6a60 {
    EventData_140ac6a60(const BSTOptional_140ac6a60<uint8_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140ac6a60<uint8_t> m_opt;
    bool m_dirty;
};

struct EventSource_140ac6a60 {
    char m_unk00[0x480];
    BSTOptional_140ac6a60<uint8_t> m_opt;
    bool m_dirty;
    char m_pad[1];
    BSSpinLock m_lock;

    EventData_140ac6a60 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140ac6a60 out(m_opt);
        out.m_dirty = m_dirty;
        
        return out;
    }
};

class EventSink_140ac6a60 {
public:
    const BSTOptional_140ac6a60<EventData_140ac6a60>& GetEventData_140ac6a60();

    BSTOptional_140ac6a60<EventData_140ac6a60> m_data;
    EventSource_140ac6a60* m_source;
};

const BSTOptional_140ac6a60<EventData_140ac6a60>& EventSink_140ac6a60::GetEventData_140ac6a60() {
    if (!m_data.m_hasValue) {
        EventData_140ac6a60 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140ac6a60(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140ac6a60

// @f4 0x140ac6c00
// BSTCachedCalculation<<lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6c10 {
// ported from the verified sibling 0x140a9e1a0 (f4decomp maintainers starting_draft)

// src: PC_PDB_2019 0x140ac6c10 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and layout of the stand-in types)

// src: PDB 1.10.155 (class, virtual destructor): BSIntrusiveRefCounted base sits at 0x8 in this class
class IMultiActivateUser : public BSIntrusiveRefCounted
{
public:
    virtual ~IMultiActivateUser();
};

// src: PDB 1.10.155 (policy, Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->uiRefCount));
    }

    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->uiRefCount)) == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, constructors, destructor and assignment)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr)
    {
        if (pPtr)
            RefCountPolicy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCountPolicy<T>::Release(pPtr);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        T* pOldPtr = pPtr;
        if (arspOther.pPtr != pOldPtr)
        {
            if (arspOther.pPtr)
                RefCountPolicy<T>::Acquire(arspOther.pPtr);
            pPtr = arspOther.pPtr;
            if (pOldPtr)
                RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

class DynamicMemoryManagementPol;

// src: PDB 1.10.155 (class template, members, constructors, destructor, QString and assignment;
// Set is bound in the shared symbol map at 0x140044040)
template <class TChar, int TLength, class TPolicy>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const BSStringT& arString) : pString(0), sLen(0), sMaxLen(0) { Set(arString.QString(), 0); }
    ~BSStringT()
    {
        if (pString)
        {
            MemoryManager::Instance().Deallocate(pString, false);
            pString = 0;
        }
    }

    const TChar* QString() const { return pString ? pString : ""; }
    // Q14: in the original build BSStringT::Set's template body is visible and does not modify sibling locals
    __declspec(noalias) bool Set(const TChar* apString, unsigned __int64 auiLength);

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.QString(), 0);
        return *this;
    }

    TChar* pString;               // 00
    unsigned short sLen;          // 08
    unsigned short sMaxLen;       // 0a
};

// src: PDB 1.10.155 (small-array heap allocator core)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        else
            return Buffer.pExternal;
    }
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (buffer union and accessors)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char RawBuffer[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template over the allocator and BSTArrayBase)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

namespace MultiActivateManager
{
    // src: PDB 1.10.155 (enumeration and enumerators)
    enum BUTTON_INDEX
    {
        BTN_A = 0,
        BTN_B = 1,
        BTN_SECONDARYACTIVATE = 1,
        BTN_X = 2,
        BTN_Y = 3,
        BTN_COUNT = 4
    };

    // src: PDB 1.10.155 (struct and its members)
    struct ButtonInfo
    {
        BSStringT<char, -1, DynamicMemoryManagementPol> TextStr;                                  // 00
        BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount> spCallbackObj;     // 10
        BUTTON_INDEX eButtonIndex;                                                                // 18
        bool IsEnabled;                                                                           // 1c
    };
}

// src: PDB 1.10.155 (class template, buffer, flag and accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<double, sizeof(T)> AlignedBuffer; // 00
    bool hasValue;
};

template <class TFunctor> class BSTCachedCalculation_140ac6c10;

// Closure for the lambda in HUDRolloverModel.cpp capturing multiActivateButtonsA. src: reasoned (capture name)
// src: PDB 1.10.155 (lambda capture and call operator)
class lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b
{
public:
    MultiActivateManager::ButtonInfo operator()() const { return multiActivateButtonsA[MultiActivateManager::BTN_A]; }

    BSTSmallArray<MultiActivateManager::ButtonInfo, 4>& multiActivateButtonsA; // 00
};

// src: PC_PDB_2019 0x140ac6c10 (call operator); src: PDB 1.10.155 (template instance and functor member)
template <>
class BSTCachedCalculation_140ac6c10<lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b> : protected BSTOptional<MultiActivateManager::ButtonInfo>
{
public:
    MultiActivateManager::ButtonInfo& operator()();

    lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b Functor; // 28
};

// src: PC_PDB_2019 0x140ac6c10
MultiActivateManager::ButtonInfo& BSTCachedCalculation_140ac6c10<lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b>::operator()()
{
    if (!QHasValue()) SetValue(Functor());
    return QValue();
}
}   // namespace f4m_140ac6c10

// @f4 0x140ac76b0
// BSTCachedCalculation<<lambda_6888dd3e2be87519a06cd23fc0fc8440> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac76c0 {
// src: PC_PDB_2019 0x140ac76c0

template <class T>
struct BSTOptional_140ac76c0 {
    BSTOptional_140ac76c0() : m_hasValue(false) {}
    BSTOptional_140ac76c0(const BSTOptional_140ac76c0& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional_140ac76c0& operator=(const BSTOptional_140ac76c0& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData_140ac76c0 {
    EventData_140ac76c0(const BSTOptional_140ac76c0<uint8_t>& opt)
        : m_opt(opt) {}

    BSTOptional_140ac76c0<uint8_t> m_opt;
    bool m_dirty;
};

struct EventSource_140ac76c0 {
    char m_unk00[0x4d0];
    BSTOptional_140ac76c0<uint8_t> m_opt;
    bool m_dirty;
    char m_pad[1];
    BSSpinLock m_lock;

    EventData_140ac76c0 ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData_140ac76c0 out(m_opt);
        out.m_dirty = m_dirty;
        
        return out;
    }
};

class EventSink_140ac76c0 {
public:
    const BSTOptional_140ac76c0<EventData_140ac76c0>& GetEventData_140ac76c0();

    BSTOptional_140ac76c0<EventData_140ac76c0> m_data;
    EventSource_140ac76c0* m_source;
};

const BSTOptional_140ac76c0<EventData_140ac76c0>& EventSink_140ac76c0::GetEventData_140ac76c0() {
    if (!m_data.m_hasValue) {
        EventData_140ac76c0 tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData_140ac76c0(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace f4m_140ac76c0

// @f4 0x140ac7b00
// BSTCachedCalculation<<lambda_9752f469a9b2d5eac66e3c36816f3150> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7b10 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

// src: PC_PDB_2019 0x140ac7b10 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and layout of the stand-in types)

// src: PDB 1.10.155 (class, virtual destructor): BSIntrusiveRefCounted base sits at 0x8 in this class
class IMultiActivateUser : public BSIntrusiveRefCounted
{
public:
    virtual ~IMultiActivateUser();
};

// src: PDB 1.10.155 (policy, Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->uiRefCount));
    }

    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->uiRefCount)) == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, constructors, destructor and assignment)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr)
    {
        if (pPtr)
            RefCountPolicy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCountPolicy<T>::Release(pPtr);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        T* pOldPtr = pPtr;
        if (arspOther.pPtr != pOldPtr)
        {
            if (arspOther.pPtr)
                RefCountPolicy<T>::Acquire(arspOther.pPtr);
            pPtr = arspOther.pPtr;
            if (pOldPtr)
                RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

class DynamicMemoryManagementPol;

// src: PDB 1.10.155 (class template, members, constructors, destructor, QString and assignment;
// Set is bound in the shared symbol map at 0x140044040)
template <class TChar, int TLength, class TPolicy>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const BSStringT& arString) : pString(0), sLen(0), sMaxLen(0) { Set(arString.QString(), 0); }
    ~BSStringT()
    {
        if (pString)
        {
            MemoryManager::Instance().Deallocate(pString, false);
            pString = 0;
        }
    }

    const TChar* QString() const { return pString ? pString : ""; }
    // Q14: in the original build BSStringT::Set's template body is visible and does not modify sibling locals
    __declspec(noalias) bool Set(const TChar* apString, unsigned __int64 auiLength);

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.QString(), 0);
        return *this;
    }

    TChar* pString;               // 00
    unsigned short sLen;          // 08
    unsigned short sMaxLen;       // 0a
};

// src: PDB 1.10.155 (small-array heap allocator core)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        else
            return Buffer.pExternal;
    }
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (buffer union and accessors)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char RawBuffer[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template over the allocator and BSTArrayBase)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

namespace MultiActivateManager
{
    // src: PDB 1.10.155 (enumeration and enumerators)
    enum BUTTON_INDEX
    {
        BTN_A = 0,
        BTN_B = 1,
        BTN_SECONDARYACTIVATE = 1,
        BTN_X = 2,
        BTN_Y = 3,
        BTN_COUNT = 4
    };

    // src: PDB 1.10.155 (struct and its members)
    struct ButtonInfo
    {
        BSStringT<char, -1, DynamicMemoryManagementPol> TextStr;                                  // 00
        BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount> spCallbackObj;     // 10
        BUTTON_INDEX eButtonIndex;                                                                // 18
        bool IsEnabled;                                                                           // 1c
    };
}

// src: PDB 1.10.155 (class template, buffer, flag and accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<double, sizeof(T)> AlignedBuffer; // 00
    bool hasValue;
};

template <class TFunctor> class BSTCachedCalculation_140ac7b10;

// Closure for the lambda in HUDQuickContainerDataModel.cpp capturing multiActivateButtonsA.
// src: PDB 1.10.155 (lambda capture and call operator)
class lambda_02b2de47ee87a9e4f40fbd9985f7b425
{
public:
    MultiActivateManager::ButtonInfo operator()() const { return multiActivateButtonsA[MultiActivateManager::BTN_SECONDARYACTIVATE]; }

    BSTSmallArray<MultiActivateManager::ButtonInfo, 4>& multiActivateButtonsA; // 00
};

// src: PC_PDB_2019 0x140ac7b10 (call operator); src: PDB 1.10.155 (template instance and functor member)
template <>
class BSTCachedCalculation_140ac7b10<lambda_02b2de47ee87a9e4f40fbd9985f7b425> : protected BSTOptional<MultiActivateManager::ButtonInfo>
{
public:
    MultiActivateManager::ButtonInfo& operator()();

    lambda_02b2de47ee87a9e4f40fbd9985f7b425 Functor; // 28
};

// src: PC_PDB_2019 0x140ac7b10
MultiActivateManager::ButtonInfo& BSTCachedCalculation_140ac7b10<lambda_02b2de47ee87a9e4f40fbd9985f7b425>::operator()()
{
    if (!QHasValue()) SetValue(Functor());
    return QValue();
}
}   // namespace f4m_140ac7b10

// @f4 0x140ac8cc0
// BSTCachedCalculation<<lambda_eb92ed9c8a3f88681567aad48c8c9731> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8cd0 {
// src: PC_PDB_2019 0x140ac8cd0
// BSPointerHandleSmartPointer<TESObjectREFR>& BSTCachedCalculation<lambda>::operator()() (Game/Interface/HUD/
// HUDRolloverModel.cpp): on first use resolves the (itself cached) robot-being-built handle to a reference and keeps
// it. The lambda's own name cannot be spelled in source, so this instance is written as a plain member under its
// placeholder name.

// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;  // 08
};

// src: RTTI (TESObjectREFR; its BSHandleRefObject base sits at +0x20)
class TESObjectREFR
{
public:
    void* vtable;                  // 00
    void* formData[3];             // 08
    BSHandleRefObject handleRef;   // 20
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& rhs) throw() : handle(rhs.handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& rhs) throw() { handle = rhs.handle; return *this; }

    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: Gamebryo NiPointer<T> (for references released through the handle ref count)
template <class T>
class NiPointer
{
public:
    NiPointer() throw() : ptr(0) {}
    NiPointer(const NiPointer& rhs) throw() : ptr(rhs.ptr)
    {
        if (ptr)
            ptr->handleRef.IncRefCount();
        ptr = rhs.ptr;
    }
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }
    NiPointer& operator=(const NiPointer& rhs) throw()
    {
        T* old = ptr;
        if (old != rhs.ptr) {
            if (rhs.ptr)
                rhs.ptr->handleRef.IncRefCount();
            ptr = rhs.ptr;
            if (old)
                old->handleRef.DecRefCount();
        }
        return *this;
    }

    T* ptr;
};

typedef NiPointer<TESObjectREFR> ObjectRefPtr;

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T,HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut) throw();
};

// src: PC_PDB_2019 (BuildABot::QBuildRobot)
namespace BuildABot
{
    BSPointerHandle<TESObjectREFR> QBuildRobot() throw();
}

// src: PC_PDB_2019 (BSTOptional: a value plus a has-value flag)
template <class T>
class BSTOptional
{
public:
    bool HasValue() const { return bHasValue; }
    T& operator*() { return value; }
    __forceinline BSTOptional& operator=(const T& arValue)
    {
        if (bHasValue) {
            value = arValue;
        } else {
            new (&value) T(arValue);
            bHasValue = true;
        }
        return *this;
    }

    T value;
    bool bHasValue;
};

// src: PC_PDB_2019 (BSTCachedCalculation<F>: a value computed on first use)
template <class T, class F>
class BSTCachedCalculation
{
public:
    T& operator()()
    {
        if (!Cache.HasValue())
            Cache = Calculation();
        return *Cache;
    }

    BSTOptional<T> Cache;
    F Calculation;
};

// The inner lambda: the robot being built.
struct BuildRobotCalculation
{
    ObjectRefHandle operator()() const { return BuildABot::QBuildRobot(); }
};

typedef BSTCachedCalculation<ObjectRefHandle, BuildRobotCalculation> BuildRobotCache;

// The outer lambda: captures the cached handle and resolves it.
struct BuildRobotRefCalculation
{
    __forceinline ObjectRefPtr operator()() const throw()
    {
        ObjectRefHandle& hRef = (*pHandleCache)();
        ObjectRefPtr spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
        return spRef;
    }

    BuildRobotCache* pHandleCache;   // 00
};

class BuildRobotRefCache
{
public:
    ObjectRefPtr& BSTCachedCalculation_op_call_5() throw();

    BSTOptional<ObjectRefPtr> Cache;    // 00
    BuildRobotRefCalculation Calculation;   // 10
};

ObjectRefPtr& BuildRobotRefCache::BSTCachedCalculation_op_call_5() throw()
{
    if (!Cache.HasValue())
        Cache = Calculation();
    return *Cache;
}
}   // namespace f4m_140ac8cd0

// @f4 0x140ad35d0
// BSTValueEventSource<PlayerActivatePickRefEvent>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140ad35e0 {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class PlayerActivatePickRefEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<PlayerActivatePickRefEvent> {
    typedef uint32_t Type;  // BSPointerHandle<TESObjectREFR>: its 32-bit handle value  // src: reasoned
};

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    bool SetValueIfDifferent(const ValueType& value);
    // BSTValueEventSource<PlayerActivatePickRefEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_BroadcastEvent_2();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it when it differs from the one held; true when it did.  src: modding community (Buffout 4 PDB)
template <>
bool BSTValueEventSource<PlayerActivatePickRefEvent>::SetValueIfDifferent(const ValueType& value)
{
    BSAutoLock locker(dataLock);
    bool changed = !(optionalValue == value);
    if (changed) {
        optionalValue = value;
        BSTValueEventSource_BroadcastEvent_2();
    }
    return changed;
}
}   // namespace f4m_140ad35e0
