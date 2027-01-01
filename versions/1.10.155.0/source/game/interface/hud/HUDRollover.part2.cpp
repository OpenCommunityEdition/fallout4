#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <type_traits>
#include <intrin.h>

// @f4 0x140ab14f0
// HUDRollover::HUDRollover   hudrollover.cpp:33
namespace f4m_140ab1500 {
namespace Scaleform {
namespace GFx {

class Movie;

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), pData(src.pData), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    uint64_t DataAux;

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    uint8_t pad40[0x10];
};

struct ApplyColorUpdateEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl {
    kContinue = 0,
};

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// The HUD modes a HUD part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// One part of the HUD.  src: PC_PDB_2019 (class name); size src: reasoned (the first member of each part at +0xF8)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // HUDComponentBase::HUDComponentBase  // src: PC_PDB_2019 0x140a22a70
    HUDComponentBase(const Scaleform::GFx::Value& value, const char* name, const HUDModeInitParams& params);

    uint8_t padB0[0x48];
};

// The HUD's button hints.  src: PC_PDB_2019 (class name); size src: reasoned (the next member at +0xD8)
class ButtonHintBar : public BSGFxShaderFXTarget {
public:
    // ButtonHintBar::ButtonHintBar  src: PC_PDB_2019 (bound name)
    ButtonHintBar(const Scaleform::GFx::Value& value);

    uint8_t padB0[0x28];
};

// One button hint.  src: PC_PDB_2019 (class name); size src: reasoned (0x98 between the hints)
class ButtonHintData {
public:
    // ButtonHintData::ButtonHintData  src: PC_PDB_2019 (bound name)
    ButtonHintData(const Scaleform::GFx::Value& value);

    uint8_t pad00[0x98];
};

// ButtonHintData::SetButtonFlashing  src: PC_PDB_2019 0x140b05110
void ButtonHintData_SetButtonVisible(ButtonHintData* hint, bool flashing);
// HUDComponentBase::DisableWidgetDisplay  src: PC_PDB_2019 0x140a22ce0
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase* component);
// nsHUDModes::QStealthMeterModesA  src: PC_PDB_2019 0x140a4fb10
const HUDModeInitParams& nsHUDModes_QActivatePromptModesA();

// Changes a display object's display info and writes it back when it goes out of scope.  src: PC_PDB_2019 (class
// name); size src: reasoned (the frame)
class BSGFxDisplayObjectScopedUpdate {
public:
    // src: PC_PDB_2019 (bound names)
    BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& object);
    ~BSGFxDisplayObjectScopedUpdate();
    void SetVisible(bool visible);

    uint8_t pad00[0x1d0];
};

// The rollover's event sinks.  src: PC_PDB_2019 (bound class names); sizes src: reasoned (the member offsets)
class BSTValueEventSink_HUDRolloverStateEvent {
public:
    BSTValueEventSink_HUDRolloverStateEvent();
    uint8_t pad00[0x48];
};
class BSTValueEventSink_HUDRolloverIsCrime {
public:
    BSTValueEventSink_HUDRolloverIsCrime();
    uint8_t pad00[0x18];
};
template <class Event>
class BSTValueEventSink {
public:
    BSTValueEventSink();
    uint8_t pad00[0x18];
};
class ControlsRemappedEvent;
class BSTValueEventSink_MultiActivateUseRolloverEvent {
public:
    BSTValueEventSink_MultiActivateUseRolloverEvent();
    uint8_t pad00[0x18];
};

// Movie clip names.  src: reasoned (strings in the executable)
extern const char DAT_142d19328[];  // "RolloverName_tf"
extern const char DAT_142d18688[];  // "ButtonHintBar_mc"
extern const char DAT_142d15518[];  // "LegendaryIcon_mc"
extern const char DAT_142d19338[];  // "TaggedForSearchIcon_mc"
extern const char DAT_142d19350[];  // "ActivateButton"
extern const char DAT_142d19360[];  // "PlayHolotapeButton"

// The HUD's name and buttons for what the crosshair is on.  src: PC_PDB_2019 (class name); layout src: reasoned
// (the constructor)
class HUDRollover : public HUDComponentBase {
public:
    HUDRollover(const Scaleform::GFx::Value& value, const char* name);
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

private:
    // HUDRollover::RefreshRolloverIconsFromMappings  src: PC_PDB_2019 (bound name)
    void RefreshRolloverIconsFromMappings();

public:
    BSGFxShaderFXTarget RolloverName_tf;             // +0F8
    ButtonHintBar ButtonHintbar_mc;                  // +1A8
    BSGFxShaderFXTarget LegendaryIcon_mc;            // +280
    BSGFxShaderFXTarget TaggedForSearchIcon_mc;      // +330
    ButtonHintData ActivateButton;                // +3E0
    ButtonHintData SecondaryButton;            // +478
    BSTValueEventSink_HUDRolloverStateEvent CurrentRolloverState;            // +510
    BSTValueEventSink_HUDRolloverIsCrime RolloverIsCrime;               // +558
    BSTValueEventSink<ControlsRemappedEvent> ControllerRemappedEvent;           // +570
    BSTValueEventSink_MultiActivateUseRolloverEvent MultiActivateUseRollover;  // +588
};

// Builds the rollover's movie parts, hides the name and stops both buttons flashing.
// src: PC_PDB_2019 0x140ab1500
HUDRollover::HUDRollover(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes_QActivatePromptModesA()),
      RolloverName_tf(*GetChildElement(this, GFxValue(), DAT_142d19328)),
      ButtonHintbar_mc(*GetChildElement(this, GFxValue(), DAT_142d18688)),
      LegendaryIcon_mc(*GetChildElement(this, GFxValue(), DAT_142d15518)),
      TaggedForSearchIcon_mc(*GetChildElement(this, GFxValue(), DAT_142d19338)),
      ActivateButton(*GetChildElement(this, GFxValue(), DAT_142d19350)),
      SecondaryButton(*GetChildElement(this, GFxValue(), DAT_142d19360))
{
    BSGFxShaderFXTarget& nameText = RolloverName_tf;
    shaderFXObjects.Add(&nameText);
    shaderFXObjects.Add(&ButtonHintbar_mc);
    {
        BSGFxDisplayObjectScopedUpdate update(nameText);
        update.SetVisible(false);
    }
    ButtonHintData_SetButtonVisible(&ActivateButton, false);
    ButtonHintData_SetButtonVisible(&SecondaryButton, false);
    HUDComponentBase_DisableWidgetDisplay(this);
    RefreshRolloverIconsFromMappings();
}
}   // namespace f4m_140ab1500

// @f4 0x140ab1810
// HUDRollover::UpdateDisplayObject   hudrollover.cpp:145
namespace f4m_140ab1820 {
class BSFixedString {
public:
    ~BSFixedString();

private:
    const char* data;
};

class ShowRolloverParameters {
public:
    ShowRolloverParameters(const ShowRolloverParameters& other);

private:
    BSFixedString text;
    BSFixedString action;
    BSFixedString description;
    unsigned char displayOptions[0x10];
};

template <class T> class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}

    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            ::new (&storage) T(other.Get());
            hasValue = true;
        }
    }

    ~BSTOptional()
    {
        if (hasValue)
            Get().~T();
    }

    bool HasValue() const { return hasValue; }
    const T& Get() const { return *reinterpret_cast<const T*>(&storage); }

private:
    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool hasValue;
};

enum CopyEventDataAction { kKeepEvent = 0, kClearPending = 1, kClearValue = 2 };

class HUDRolloverStateEvent {
public:
    typedef ShowRolloverParameters ValueType;
};

class HUDRolloverIsCrime {
public:
    typedef bool ValueType;
};

class ControlsRemappedEvent {
public:
    typedef bool ValueType;
};

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<typename Event::ValueType> value;
        bool pending;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction action)
    {
        BSAutoLock<BSSpinLock> lock(eventLock);
        BSTEventValueData result = event;
        if (action & kClearPending)
            event.pending = false;
        return result;
    }

private:
    BSTEventValueData event;
    BSSpinLock eventLock;
};

class HUDComponentBase {
public:
    virtual void UpdateDisplayObject();

protected:
    void SetDisplayWarningColor(bool enabled);
};

class HUDRollover : public HUDComponentBase {
private:
    void UpdateDisplayObject() override;

    void ShowRollover(const ShowRolloverParameters& parameters);
    void HideRollover();
    void RefreshRolloverIconsFromMappings();

    unsigned char displayState[0x510 - sizeof(HUDComponentBase)];
    BSTValueEventSink<HUDRolloverStateEvent> rolloverEvent;
    BSTValueEventSink<HUDRolloverIsCrime> crimeEvent;
    BSTValueEventSink<ControlsRemappedEvent> remapEvent;
};

// src: PC_PDB_2019 0x140ab1820
void HUDRollover::UpdateDisplayObject()
{
    const auto rollover = rolloverEvent.CopyEventData(kClearPending);
    if (rollover.pending) {
        if (rollover.value.HasValue())
            ShowRollover(rollover.value.Get());
        else
            HideRollover();
    }

    const auto warning = crimeEvent.CopyEventData(kClearPending);
    if (warning.pending && warning.value.HasValue())
        SetDisplayWarningColor(warning.value.Get());

    const auto remap = remapEvent.CopyEventData(kClearPending);
    if (remap.pending)
        RefreshRolloverIconsFromMappings();

    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140ab1820

// @f4 0x140ab3220
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >   bstglobalevent.h:112
namespace f4m_140ab3230 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDRolloverStateEvent;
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >* DAT_145a660f8;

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
    class EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDRolloverStateEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a660f8 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140ab3230

// @f4 0x140ab32d0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >   bstglobalevent.h:112
namespace f4m_140ab32e0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class MultiActivateUseRolloverEvent;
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >* DAT_145a66108;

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
    class EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66108 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140ab32e0

// @f4 0x140ab3380
// BSTGlobalEvent::EventSource<HUDRolloverStateEvent>::EventSource<HUDRolloverStateEvent>   bstglobalevent.h:112
namespace f4m_140ab3390 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDRolloverStateEvent;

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

extern BSTGlobalEvent::EventSource<HUDRolloverStateEvent>* DAT_145a660f0;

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
    class EventSource<HUDRolloverStateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDRolloverStateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a660f0 = static_cast<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDRolloverStateEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140ab3390

// @f4 0x140ab3430
// BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>::EventSource<MultiActivateUseRolloverEvent>   bstglobalevent.h:112
namespace f4m_140ab3440 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class MultiActivateUseRolloverEvent;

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

extern BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>* DAT_145a66100;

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
    class EventSource<MultiActivateUseRolloverEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<MultiActivateUseRolloverEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66100 = static_cast<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140ab3440

// @f4 0x140ab3aa0
// BSTValueEventSink<HUDRolloverStateEvent>::~BSTValueEventSink<HUDRolloverStateEvent>   bstvalueevent.h:201
namespace f4m_140ab3ab0 {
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
    BSTOptional() : hasValue(false) {}
    ~BSTOptional() { Reset(); }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDRolloverStateEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_op_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_op_assign(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_op_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_op_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDRolloverStateEvent: three strings and 16 bytes of plain data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (three BSFixedString destroyed, 40 bytes before the flag)
struct ShowRolloverParameters {
    BSFixedString first;
    BSFixedString second;
    BSFixedString third;
    uint32_t pad18;
    uint32_t pad1C;
    uint32_t pad20;
    uint32_t pad24;
};
template <>
struct BSTValueEventValue<HUDRolloverStateEvent> {
    typedef ShowRolloverParameters Type;
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<HUDRolloverStateEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink(BSTEventSink<Event>* sink);
};

namespace BSTGlobalEvent {
// A global event source: an event source that goes away with the data model.  src: modding community (Buffout 4 PDB)
template <class Event>
class EventSource {
public:
    uint8_t pad00[0x10];
    BSTEventSource<Event> source;  // src: reasoned (+0x10)
};
}

// The global source of HUDRolloverStateEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<HUDRolloverStateEvent>* DAT_145a660f0;

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    ~BSTValueEventSink();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Stops listening to the global source; the held value goes with the object.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<HUDRolloverStateEvent>::~BSTValueEventSink()
{
    if (DAT_145a660f0) {
        DAT_145a660f0->source.BSTEventSource_UnregisterSink(this);
    }
}
}   // namespace f4m_140ab3ab0

// @f4 0x140ab47e0
// BSTValueEventSink<HUDRolloverStateEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140ab47f0 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();

    void* data;
};

namespace UserEvents {
enum INPUT_CONTEXT_ID { kInputContextNone = 0 };
}

class ShowRolloverParameters {
public:
    ShowRolloverParameters(const ShowRolloverParameters& a_other);

    BSFixedString RolloverNoun;
    BSFixedString ActivateButtonText;
    BSFixedString ActivateButtonTextSecondary;
    bool ActivateButtonEnabled;
    bool SecondaryButtonEnabled;
    bool Holotape;
    bool Legendary;
    bool TaggedForSearch;
    UserEvents::INPUT_CONTEXT_ID InputContextOverride;
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    void Reset()
    {
        if (hasValue) {
            Value().~T();
            hasValue = false;
        }
    }

    union {
        double alignment;
        char bytes[40];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x28
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class HUDRolloverStateEvent : public BSTValueEvent<ShowRolloverParameters> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<ShowRolloverParameters> OptionalValue;     // +0x00
        bool EventReceived;     // +0x30
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x40
};

// src: PC_PDB_2019 0x140ab47f0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<HUDRolloverStateEvent>::BSTEventValueData
BSTValueEventSink<HUDRolloverStateEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140ab47f0
