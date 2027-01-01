#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include "Setting.h"

// @f4 0x140aa7350
// HUDRadiationMeter::HUDRadiationMeter   hudradiationmeter.cpp:39
namespace f4m_140aa7360 {
class GFxObjectInterface;

class GFxValue {
public:
    GFxValue() throw() {}
    ~GFxValue() throw();
    GFxValue& Storage() throw() { return *this; }

private:
    GFxObjectInterface* interface;
    uint32_t type;
    bool IsManaged() const { return (type >> 6) & 1; }
    void* object;
};

void Value_ObjectInterface_ObjectRelease(GFxObjectInterface*, GFxValue*, void*) throw();

inline GFxValue::~GFxValue() throw() {
    if (IsManaged())
        Value_ObjectInterface_ObjectRelease(interface, this, object);
}

GFxValue* BSGFxObject_GetMember(GFxValue*, GFxValue&, const char*) throw();

class __declspec(novtable) BSGFxDisplayObject {
public:
    virtual void UpdateDisplay() = 0;
protected:
    GFxValue value;
    unsigned char displayState[0x30];
};

struct ApplyColorUpdateEvent;

template <class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual void ProcessEvent() = 0;
};

class BSGFxShaderFXTarget_FUN_1420f1770;

struct DisplayChildren {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(BSGFxShaderFXTarget_FUN_1420f1770* display) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(display));
        BSGFxShaderFXTarget_FUN_1420f1770** data =
            static_cast<BSGFxShaderFXTarget_FUN_1420f1770**>(allocator.data);
        BSGFxShaderFXTarget_FUN_1420f1770** slot = data + index;
        if (slot)
            *slot = display;
    }
};

class __declspec(novtable) BSGFxShaderFXTarget_FUN_1420f1770
    : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxShaderFXTarget_FUN_1420f1770(const GFxValue&) throw();

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    void* effectOwner;
};



typedef BSGFxShaderFXTarget_FUN_1420f1770 DisplayTarget;

class HUDMeterBase;

void* nsHUDModes_QRadiationMeterModesA(HUDMeterBase*) throw();
void HUDComponentBase_ctor(HUDMeterBase*, const GFxValue&, void*, void*) throw();

class __declspec(novtable) HUDMeterBase : public BSGFxDisplayObject,
                                        public BSTEventSink<ApplyColorUpdateEvent> {
public:
    HUDMeterBase(const GFxValue& parent, void* flags) throw() {
        void* initialization = nsHUDModes_QRadiationMeterModesA(this);
        HUDComponentBase_ctor(this, parent, flags, initialization);
    }

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    unsigned char meterState[0x50];
};

struct CurrentRadsDisplayMagnitude;
class ShowingWideSubtitleEvent;

template <class Event>
struct BSTValueEventSink {
    BSTValueEventSink() throw();
    void* sinkState; unsigned char state[0x18];
};

class HUDRadiationMeter;
void HUDComponentBase_SetDisplayWarningColor(HUDRadiationMeter*, bool);
void BSGFxDisplayObject_SetText(DisplayTarget*, const char*);
extern const char DAT_142c50118[], DAT_142d18e48[], DAT_142d18e58[], DAT_142d18e60[], DAT_142d18e6c[];

class HUDRadiationMeter : public HUDMeterBase { // src: named vtables
public:
    HUDRadiationMeter(const GFxValue& parent, void* flags);
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

private:
    DisplayTarget radiationValue;
    DisplayTarget radiationLabel;
    DisplayTarget radiationIcon;
    unsigned char valueState[0x10];
    void* currentValue;
    uint32_t displayState;
    BSTValueEventSink<CurrentRadsDisplayMagnitude> radiationEvents;
    BSTValueEventSink<ShowingWideSubtitleEvent> subtitleEvents;
};

HUDRadiationMeter::HUDRadiationMeter(const GFxValue& parent, void* flags)
    : HUDMeterBase(parent, flags),
      radiationValue(*BSGFxObject_GetMember(&value, GFxValue().Storage(), DAT_142d18e48)),
      radiationLabel(*BSGFxObject_GetMember(&value, GFxValue().Storage(), DAT_142d18e58)),
      radiationIcon(*BSGFxObject_GetMember(&value, GFxValue().Storage(), DAT_142d18e60)),
      currentValue(0), displayState(0) {
    HUDComponentBase_SetDisplayWarningColor(this, true);
    children.Add(&radiationValue);
    children.Add(&radiationLabel);
    children.Add(&radiationIcon);
    BSGFxDisplayObject_SetText(&radiationLabel, DAT_142d18e6c);
    BSGFxDisplayObject_SetText(&radiationValue, DAT_142c50118);
}
}   // namespace f4m_140aa7360

// @f4 0x140aa75b0
// HUDRadiationMeter::UpdateRadsCounter   hudradiationmeter.cpp:67
namespace f4m_140aa75c0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

template <class T>
struct BSTOptional {
    T m_value;
    bool m_hasValue;

    BSTOptional() : m_hasValue(false) {}
    BSTOptional(const BSTOptional& a_rhs) : m_hasValue(false) {
        if (a_rhs.m_hasValue) {
            m_value = a_rhs.m_value;
            m_hasValue = true;
        }
    }
    void Reset() {
        if (m_hasValue) {
            m_hasValue = false;
        }
    }
};

extern uint32_t DAT_143775cd8;
extern uint32_t DAT_143775cf0;
extern float DAT_142c553b0;

struct RadState {
    BSTOptional<float> rad;
    bool flag;
};

class HUDRadiationMeter {
public:
    uint64_t unk00[0xe8 / 8];
    float m_unkE8;
    uint32_t unkEC;
    uint64_t unkF0[(0x330 - 0xf0) / 8];
    BSTOptional<float> m_rad;
    bool m_flag;
    uint8_t unk339;
    uint8_t unk33a;
    uint8_t unk33b;
    BSSpinLock m_lock;

    void HUDComponentBase_EnableWidgetDisplay();
    void HUDComponentBase_DisableWidgetDisplay();
    void Update();

private:
    void OnDamagedByRadiation(float a_rad);

    RadState ReadAndClear() {
        LockGuard guard(&m_lock);
        RadState res;
        if (m_rad.m_hasValue) {
            res.rad.m_value = m_rad.m_value;
            res.rad.m_hasValue = true;
        }
        res.flag = m_flag;
        m_flag = false;
        m_rad.Reset();
        return res;
    }
};

void HUDRadiationMeter::Update() {
    RadState s = ReadAndClear();
    if (s.flag) {
        if (s.rad.m_hasValue) {
            if (s.rad.m_value > 0.0f) {
                m_unkE8 = DAT_142c553b0 / static_cast<float>(DAT_143775cd8);
                HUDComponentBase_EnableWidgetDisplay();
                OnDamagedByRadiation(s.rad.m_value);
            }
        } else {
            m_unkE8 = DAT_142c553b0 / static_cast<float>(DAT_143775cf0);
            HUDComponentBase_DisableWidgetDisplay();
        }
    }
}
}   // namespace f4m_140aa75c0

// @f4 0x140aa8340
// BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>::EventSource<CurrentRadsDisplayMagnitude>   bstglobalevent.h:112
namespace f4m_140aa8350 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct CurrentRadsDisplayMagnitude;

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

extern BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>* DAT_145a65ed8;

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
    class EventSource<CurrentRadsDisplayMagnitude> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<CurrentRadsDisplayMagnitude> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a65ed8 = static_cast<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140aa8350

// @f4 0x140aa83f0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >   bstglobalevent.h:112
namespace f4m_140aa8400 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct CurrentRadsDisplayMagnitude;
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >* DAT_145a65ed0;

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
    class EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a65ed0 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140aa8400

// @f4 0x142a80ed0
// `dynamic initializer for 'uRadCounterFadeInDurationMS''   hudradiationmeter.cpp:27
namespace f4m_142a80ee0 {
// src: PC_PDB_2019 0x142a80ee0: uRadCounterFadeInDurationMS. One definition, two functions: its dynamic initializer 0x142a80ee0 and its atexit
// destructor 0x142bcacc0.
SettingT<INISettingCollection> uRadCounterFadeInDurationMS("uRadCounterFadeInDurationMS:Interface", 100u);
}   // namespace f4m_142a80ee0

// @f4 0x142a80f30
// `dynamic initializer for 'uRadCounterFadeOutDurationMS''   hudradiationmeter.cpp:28
namespace f4m_142a80f40 {
// src: PC_PDB_2019 0x142a80f40: uRadCounterFadeOutDurationMS. One definition, two functions: its dynamic initializer 0x142a80f40 and its atexit
// destructor 0x142bcad00.
SettingT<INISettingCollection> uRadCounterFadeOutDurationMS("uRadCounterFadeOutDurationMS:Interface", 250u);
}   // namespace f4m_142a80f40

// @f4 0x142bcacb0
// `dynamic atexit destructor for 'uRadCounterFadeInDurationMS''
namespace f4m_142bcacc0 {
// src: PC_PDB_2019 0x142a80ee0: uRadCounterFadeInDurationMS. One definition, two functions: its dynamic initializer 0x142a80ee0 and its atexit
// destructor 0x142bcacc0.
SettingT<INISettingCollection> uRadCounterFadeInDurationMS("uRadCounterFadeInDurationMS:Interface", 100u);
}   // namespace f4m_142bcacc0

// @f4 0x142bcacf0
// `dynamic atexit destructor for 'uRadCounterFadeOutDurationMS''
namespace f4m_142bcad00 {
// src: PC_PDB_2019 0x142a80f40: uRadCounterFadeOutDurationMS. One definition, two functions: its dynamic initializer 0x142a80f40 and its atexit
// destructor 0x142bcad00.
SettingT<INISettingCollection> uRadCounterFadeOutDurationMS("uRadCounterFadeOutDurationMS:Interface", 250u);
}   // namespace f4m_142bcad00
