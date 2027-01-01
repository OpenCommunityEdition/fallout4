#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include <memory>
#include <intrin.h>
#include <type_traits>

// @f4 0x140ad5160
// HUDSubtitleText::HUDSubtitleText   hudsubtitletext.cpp:53
namespace f4m_140ad5170 {
namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *, void *);
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *mValue;
  unsigned __int64 DataAux;
  bool IsManaged(unsigned bit) const { return (Type >> bit) & 1; }
  ~Value() {
    if (IsManaged(6)) {
      pObjectInterface->ObjectRelease(this, mValue);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform
typedef Scaleform::GFx::Value FlashValue;
struct RawValue {
  void *object;
  unsigned type;
  void *value;
  unsigned __int64 dataAux;
};
class BSGFxObject {
public:
  RawValue value;
  char functionHandler[24];
  BSGFxObject(const FlashValue &);
  FlashValue GetElement(unsigned);
  unsigned GetArraySize() const;
  float GetMemberFloat(const char *) const;
  FlashValue GetMember(const char *) const;
};
struct HUDModeInitParams;
extern const HUDModeInitParams &nsHUDModes_QSubtitlesModesA();
class BSGFxDisplayObject : public BSGFxObject {
public:
  bool SetText(const char *);
  virtual ~BSGFxDisplayObject();
  char displayState[16];
};
struct ApplyColorUpdateEvent;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class BSGFxShaderFXTarget;
struct Targets {
  BSTArrayHeapAllocator shaderAllocator;
  BSTArrayBase shaderArray;
  void AddTarget(BSGFxShaderFXTarget *target) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&shaderAllocator);
    unsigned index = shaderArray.AddUninitialized(
        allocator, shaderAllocator.capacity, sizeof(target));
    new (static_cast<BSGFxShaderFXTarget **>(shaderAllocator.data) + index)
        BSGFxShaderFXTarget *(target);
  }
};
class BSGFxShaderFXTarget : public BSGFxDisplayObject,
                            public BSTEventSink<ApplyColorUpdateEvent> {
public:
  char ShaderFX[56];
  Targets targets;
  unsigned colors[2];
  BSGFxShaderFXTarget(const FlashValue &);
};
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
  char timerAndModes[56];
  float fFadePerSecond;
  char fadeState[12];
  HUDComponentBase(const FlashValue &, const char *, const HUDModeInitParams &);
};
class ShowingLongSubtitleEvent;
class ShowingWideSubtitleEvent;
class ShowingExperienceEvent;
template <class T> class BSTValueRequestEvent {};
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T>> {
public:
  bool value, engaged;
  struct EventLock : BSSpinLock {
    EventLock() {
      owningThread = 0;
      lockCount = 0;
    }
  } DataLock;
  BSTValueEventSource();
};
extern char *DAT_1458cec18;
extern char *DAT_145a60a40, *DAT_145a601c8;
extern char DAT_145a60ac0[], DAT_145a602b0[];
extern char *BSTGlobalEvent_EventSource_ctor(void *, void *);
extern char *BSTGlobalEvent_EventSource_ctor_2(void *, void *);
extern void BSTEventSource_RegisterSink(void *, void *), BSTValueEventSource_BroadcastEvent(void *);
extern void BSTEventSource_RegisterSink_2(void *, void *), BSTValueEventSource_BroadcastEvent_2(void *);
template <>
__forceinline BSTValueEventSource<
    ShowingLongSubtitleEvent>::BSTValueEventSource()
    : value(false), engaged(true) {

  if (!DAT_145a60a40)
    DAT_145a60a40 = BSTGlobalEvent_EventSource_ctor(DAT_145a60ac0, DAT_1458cec18 + 16);
  BSTEventSource_RegisterSink(DAT_145a60a40 + 16, this);
  BSTValueEventSource_BroadcastEvent(this);
}
template <>
__forceinline BSTValueEventSource<
    ShowingWideSubtitleEvent>::BSTValueEventSource()
    : value(false), engaged(true) {

  if (!DAT_145a601c8)
    DAT_145a601c8 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a602b0, DAT_1458cec18 + 16);
  BSTEventSource_RegisterSink_2(DAT_145a601c8 + 16, this);
  BSTValueEventSource_BroadcastEvent_2(this);
}

class BSTValueEventSink_HUDSubtitleDisplayEvent {
public:
  char state[48];
  BSTValueEventSink_HUDSubtitleDisplayEvent();
};
extern unsigned GetDefaultFontSize(const BSGFxShaderFXTarget &);
class HUDSubtitleText : public HUDComponentBase {
public:
  BSGFxShaderFXTarget SpeakerName_tf, SubtitleText_tf;
  BSTValueEventSink_HUDSubtitleDisplayEvent SubtitleDisplayData;
  BSTValueEventSource<ShowingLongSubtitleEvent> ShowingLongSubtitle;
  BSTValueEventSource<ShowingWideSubtitleEvent> ShowingWideSubtitle;
  const unsigned OriginalFontSize;
  const float OriginalSubtitleWidth, OriginalSubtitleHeight, OriginalSubtitleX;
  bool LongSubtitle, WideSubtitle;
  HUDSubtitleText(const FlashValue &, const char *);
  virtual ~HUDSubtitleText();
};
// src: PC_PDB_2019 0x140ad5170
HUDSubtitleText::HUDSubtitleText(const FlashValue &arFlashObject,
                                 const char *apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes_QSubtitlesModesA()),
      SpeakerName_tf(GetMember("SpeakerName_tf")),
      SubtitleText_tf(GetMember("SubtitleText_tf")),
      OriginalFontSize(GetDefaultFontSize(SubtitleText_tf)),
      OriginalSubtitleWidth(SubtitleText_tf.GetMemberFloat("width")),
      OriginalSubtitleHeight(SubtitleText_tf.GetMemberFloat("height")),
      OriginalSubtitleX(SubtitleText_tf.GetMemberFloat("x")),
      LongSubtitle(false), WideSubtitle(false) {
  SpeakerName_tf.SetText(" ");
  SubtitleText_tf.SetText(" ");
  targets.AddTarget(&SpeakerName_tf);
  targets.AddTarget(&SubtitleText_tf);
}
}   // namespace f4m_140ad5170

// @f4 0x140ad5440
// HUDSubtitleText::UpdateDisplayObject   hudsubtitletext.cpp:62
namespace f4m_140ad5450 {
extern SettingT<INISettingCollection> uMidSubtitleFontSize;
extern SettingT<INISettingCollection> uMinSubtitleFontSize;
extern SettingT<INISettingCollection> fMaxSubtitleWidth;
extern const float DAT_142c4b1a0; // Half of the width increase, applied to the text origin.
extern const float DAT_142c4b7a8; // Maximum width increase per pass.

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& rhs);
    ~BSFixedStringCS();
    const char* QString() const;

private:
    const void* entry;
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* value, void* object);
        void ObjectRelease(Value* value, void* object);
    };

    Value(const Value& rhs)
        : objectInterface(0), type(rhs.type), data(rhs.data), auxiliary(rhs.auxiliary) {
        if (IsManagedValue()) {
            objectInterface = rhs.objectInterface;
            objectInterface->ObjectAddRef(this, data.object);
        }
    }

    ~Value() {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = 0;
        }
        type = 0;
    }

private:
    bool IsManagedValue() const { return (type & 0x40) != 0; }

    ObjectInterface* objectInterface;
    unsigned int type;
    union {
        void* object;
        double number;
    } data;
    uintptr_t auxiliary;
};
}
}

class BSGFxFunctionBase;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();
};

class BSGFxObject : public Scaleform::GFx::Value {
public:
    BSGFxObject();
    BSGFxObject(const Scaleform::GFx::Value& value);
    bool Invoke(const char* name, Scaleform::GFx::Value* result);
    template <class T>
    void InvokeT(const char* name, T arg);
    int GetMemberInt(const char* name) const;
    void SetMemberString(const char* name, const char* value);
    void SetMemberUInt(const char* name, unsigned int value);
    void SetMemberFloat(const char* name, float value);

private:
    BSTArray<std::unique_ptr<BSGFxFunctionBase> > functions;
};

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();
    virtual void AppendShaderFXInfos();
    virtual void UpdateShaderFX();
    virtual void ResetShaderFX();
    bool SetText(const char* text);

    BSGFxObject object;

private:
    void* displayState;
    float width;
    float height;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject {
private:
    unsigned char shaderState[0x60];
};

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    virtual void UpdateDisplayObject();
    virtual void AdvanceDisplayObject();
    virtual void UpdateHUDColor();
    virtual bool Impl_IsVisible();
    virtual bool IsEnabledForHUDMode();
    void SetWidgetDisplayEnabled(bool enabled);

private:
    unsigned char widgetState[0x48];
};

struct HUDSubtitleDisplayData {
    BSFixedStringCS speaker;
    BSFixedStringCS subtitle;
};

class OptionalSubtitleData {
public:
    OptionalSubtitleData(const OptionalSubtitleData& rhs) : engaged(false) {
        if (rhs.engaged) {
            new (storage) HUDSubtitleDisplayData(rhs.Get());
            engaged = true;
        }
    }

    ~OptionalSubtitleData() { Reset(); }

    void Reset() {
        if (engaged) {
            Get().~HUDSubtitleDisplayData();
            engaged = false;
        }
    }

    bool HasValue() const { return engaged; }
    HUDSubtitleDisplayData& Get() { return *reinterpret_cast<HUDSubtitleDisplayData*>(storage); }
    const HUDSubtitleDisplayData& Get() const { return *reinterpret_cast<const HUDSubtitleDisplayData*>(storage); }

private:
    __declspec(align(8)) unsigned char storage[sizeof(HUDSubtitleDisplayData)];
    bool engaged;
};

class HUDSubtitleDisplayEvent {
public:
    typedef OptionalSubtitleData ValueType;
};

enum CopyEventDataAction {
    kClearDirty = 1,
    kClearValue = 2
};

template <class Event>
class BSTValueEventSink {
public:
    virtual ~BSTValueEventSink();

    struct BSTEventValueData {
        typename Event::ValueType value;
        bool dirty;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction action) {
        BSAutoLock<BSSpinLock> guard(lock);
        BSTEventValueData result(eventData);
        if (action & kClearDirty) {
            eventData.dirty = false;
        }
        if (action & kClearValue) {
            eventData.value.Reset();
        }
        return result;
    }

private:
    virtual void OnEvent();
    BSTEventValueData eventData;
    BSSpinLock lock;
};

class ShowingLongSubtitleEvent;
class ShowingWideSubtitleEvent;

struct SubtitleVisibility {
    bool value;
    bool engaged;

    bool AssignIfDifferent(const bool& rhs) {
        const bool hasValue = engaged;
        unsigned int equal;
        if (hasValue && value == rhs) {
            equal = 1;
        } else {
            equal = 0;
        }
        const bool changed = static_cast<unsigned char>(equal) == 0;
        if (changed) {
            value = rhs;
            if (!hasValue) {
                engaged = true;
            }
        }
        return changed;
    }
};

template <class Event>
class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();
    void BroadcastEvent();

    bool SetValueIfDifferent(bool& value) {
        BSAutoLock<BSSpinLock> guard(lock);
        const bool changed = current.AssignIfDifferent(value);
        if (changed) {
            BroadcastEvent();
        }
        return changed;
    }

private:
    virtual void OnValueRequested();
    SubtitleVisibility current;
    BSSpinLock lock;
};

class HUDSubtitleText : public HUDComponentBase {
protected:
    virtual void UpdateDisplayObject();

private:
    BSGFxShaderFXTarget speakerName;
    BSGFxShaderFXTarget subtitleText;
    BSTValueEventSink<HUDSubtitleDisplayEvent> displayEvent;
    BSTValueEventSource<ShowingLongSubtitleEvent> showingLong;
    BSTValueEventSource<ShowingWideSubtitleEvent> showingWide;
    unsigned int fontSize;
    float textWidth;
    float textHeight;
    float textX;
    bool isLong;
    bool isWide;
};

static inline Scaleform::GFx::Value GetTextFormat(BSGFxObject& text) {
    BSGFxObject format;
    text.Invoke("getTextFormat", &format);
    return format;
}

// src: PC_PDB_2019 0x140ad5450
void HUDSubtitleText::UpdateDisplayObject() {
    const auto event = displayEvent.CopyEventData(kClearDirty);
    const bool hasSubtitle = event.value.HasValue();

    if (event.dirty) {
        isLong = false;
        isWide = false;
        SetWidgetDisplayEnabled(hasSubtitle);
        if (hasSubtitle) {
            object.SetMemberString("VerticalAutoSize", "none");
            speakerName.SetText(event.value.Get().speaker.QString());
            subtitleText.SetText(event.value.Get().subtitle.QString());

            BSGFxObject& text = subtitleText.object;
            int maxScroll = text.GetMemberInt("maxScrollV");
            BSGFxObject format(GetTextFormat(text));
            format.SetMemberUInt("size", fontSize);
            text.InvokeT<Scaleform::GFx::Value>("setTextFormat", format);
            text.SetMemberFloat("width", textWidth);
            text.SetMemberFloat("height", textHeight);
            text.SetMemberFloat("x", textX);

            unsigned int size = fontSize;
            float width = textWidth;
            float x = textX;
            while (maxScroll > 1 && size > uMidSubtitleFontSize.uValue.u) {
                --size;
                format.SetMemberUInt("size", size);
                text.InvokeT<Scaleform::GFx::Value>("setTextFormat", format);
                maxScroll = text.GetMemberInt("maxScrollV");
            }
            if (maxScroll > 1) {
                const float centerShiftPerUnit = DAT_142c4b1a0;
                do {
                    const float maxWidth = fMaxSubtitleWidth.uValue.f;
                    if (width >= maxWidth) {
                        break;
                    }
                    const float availableWidth = maxWidth - width;
                    float addedWidth = DAT_142c4b7a8;
                    if (!(availableWidth > addedWidth)) {
                        addedWidth = availableWidth;
                    }
                    width += addedWidth;
                    x -= addedWidth * centerShiftPerUnit;
                    text.SetMemberFloat("width", width);
                    text.SetMemberFloat("x", x);
                    maxScroll = text.GetMemberInt("maxScrollV");
                } while (maxScroll > 1);

                while (maxScroll > 1 && size > uMinSubtitleFontSize.uValue.u) {
                    --size;
                    format.SetMemberUInt("size", size);
                    text.InvokeT<Scaleform::GFx::Value>("setTextFormat", format);
                    maxScroll = text.GetMemberInt("maxScrollV");
                }
            }

            isLong = text.GetMemberInt("numLines") > 2;
            isWide = width > textWidth;
            object.SetMemberString("VerticalAutoSize", "top");
        }
    }

    bool longVisible = isLong && IsEnabledForHUDMode();
    showingLong.SetValueIfDifferent(longVisible);
    bool wideVisible = isWide && IsEnabledForHUDMode();
    showingWide.SetValueIfDifferent(wideVisible);
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140ad5450

// @f4 0x140ad6130
// BSGFxObject::InvokeT<Scaleform::GFx::Value>   bsgfxobject.h:163
namespace f4m_140ad6140 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* val, void* pobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_ManagedBit = 0x40
    };

    union ValueUnion {
        void* pData;
        uint64_t uVal;
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

    bool IsManagedValue() const {
        return (Type & VT_ManagedBit) != 0;
    }

    Value(const Value& src)
        : pObjectInterface(0), Type(src.Type) {
        mValue = src.mValue;
        DataAux = src.DataAux;
        if (IsManagedValue()) {
            pObjectInterface = src.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }

    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }
};

} // namespace GFx
} // namespace Scaleform

class UsesBSGFXFunctionHandler {
public:
    uint64_t reserved[3];
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    bool Invoke(const char* apMemberName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);

    template <typename T>
    void InvokeT(const char* apMemberName, T aArg0);
};

// src: PC_PDB_2019 0x140ad6140
template <>
void BSGFxObject::InvokeT<Scaleform::GFx::Value>(const char* apMemberName, Scaleform::GFx::Value aArg0) {
    Scaleform::GFx::Value pargsA[1] = { aArg0 };
    Invoke(apMemberName, 0, pargsA, 1);
}
}   // namespace f4m_140ad6140

// @f4 0x140ad6a60
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >   bstglobalevent.h:112
namespace f4m_140ad6a70 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink_3(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDSubtitleDisplayEvent;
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >* DAT_145a66960;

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
    class EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66960 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink_3(manager, this);
}
}   // namespace f4m_140ad6a70

// @f4 0x140ad6b10
// BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>::EventSource<HUDSubtitleDisplayEvent>   bstglobalevent.h:112
namespace f4m_140ad6b20 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink_3(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDSubtitleDisplayEvent;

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

extern BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>* DAT_145a66968;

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
    class EventSource<HUDSubtitleDisplayEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDSubtitleDisplayEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a66968 = static_cast<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink_3(manager, this);
}
}   // namespace f4m_140ad6b20

// @f4 0x140ad6f70
// BSTValueEventSink<HUDSubtitleDisplayEvent>::~BSTValueEventSink<HUDSubtitleDisplayEvent>   bstvalueevent.h:201
namespace f4m_140ad6f80 {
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
class HUDSubtitleDisplayEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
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

// The value of HUDSubtitleDisplayEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedStringCS)
struct HUDSubtitleDisplayData {
    BSFixedStringCS first;
    BSFixedStringCS second;
};
template <>
struct BSTValueEventValue<HUDSubtitleDisplayEvent> {
    typedef HUDSubtitleDisplayData Type;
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
    // BSTEventSource<HUDSubtitleDisplayEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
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

// The global source of HUDSubtitleDisplayEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>* DAT_145a66968;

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
BSTValueEventSink<HUDSubtitleDisplayEvent>::~BSTValueEventSink()
{
    if (DAT_145a66968) {
        DAT_145a66968->source.BSTEventSource_UnregisterSink(this);
    }
}
}   // namespace f4m_140ad6f80

// @f4 0x140ad71a0
// HUDSubtitleText::~HUDSubtitleText
namespace f4m_140ad71b0 {
class BSFixedStringCS { public: ~BSFixedStringCS(); const char* data; };
struct HUDSubtitleDisplayData { BSFixedStringCS SpeakerName,SubtitleText; };
class HUDSubtitleDisplayEvent;
class ShowingLongSubtitleEvent;
class ShowingWideSubtitleEvent;
template<class T> class BSTEventSink { public: virtual ~BSTEventSink() {} };
template<class T> class BSTEventSource { public: void UnregisterSink(BSTEventSink<T>*); };
template<class T> class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();
    unsigned char valueState[16];
};
struct SubtitleEventHub {
    uint64_t sourceState[2];
    BSTEventSource<HUDSubtitleDisplayEvent> source;
};
extern SubtitleEventHub* DAT_145a66968;
template<class T> struct __declspec(align(8)) OptionalSubtitleValue {
    unsigned char storage[sizeof(T)];
    bool initialized;
    ~OptionalSubtitleValue() {
        if(initialized) {
            reinterpret_cast<T*>(storage)->~T();
            initialized=false;
        }
    }
};
template<class T> class BSTValueEventSink : public BSTEventSink<T> {
public:
    virtual ~BSTValueEventSink() {
        if(DAT_145a66968) DAT_145a66968->source.UnregisterSink(this);
    }
    struct BSTEventValueData {
        OptionalSubtitleValue<HUDSubtitleDisplayData> OptionalValue;
        bool EventReceived;
    } EventDataStruct;
    BSSpinLock DataLock;
};
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
    unsigned char shaderState[168];
};
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    virtual ~HUDComponentBase();
    unsigned char componentState[72];
};
class __declspec(novtable) HUDSubtitleText : public HUDComponentBase {
public:
    virtual ~HUDSubtitleText();
    BSGFxShaderFXTarget SpeakerName_tf,SubtitleText_tf;
    BSTValueEventSink<HUDSubtitleDisplayEvent> SubtitleDisplayData;
    BSTValueEventSource<ShowingLongSubtitleEvent> ShowingLongSubtitle;
    BSTValueEventSource<ShowingWideSubtitleEvent> ShowingWideSubtitle;
    const unsigned int OriginalFontSize;
    const float OriginalSubtitleWidth,OriginalSubtitleHeight,OriginalSubtitleX;
    bool LongSubtitle,WideSubtitle;
};
// src: PC_PDB_2019 0x140ad71b0
HUDSubtitleText::~HUDSubtitleText() {}

}   // namespace f4m_140ad71b0

// @f4 0x140ad7500
// BSTValueEventSink<HUDSubtitleDisplayEvent>::`scalar deleting destructor'
namespace f4m_140ad7510 {
// src: PC_PDB_2019 0x140ad7510
// Game/Interface/HUD/HUDSubtitleText.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* pString;
};

template <class T>
class BSTOptional
{
public:
    ~BSTOptional()
    {
        if (bHasValue)
        {
            reinterpret_cast<T*>(auiStorage)->~T();
            bHasValue = false;
        }
    }

    unsigned __int64 auiStorage[(sizeof(T) + 7) / 8];  // a T, constructed only while bHasValue is set
    bool bHasValue;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Layout from BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>'s constructor (0x140a6bd20).  src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* pSink);

    struct SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    };

    BSSpinLock kLock;
    SinkArray SinksA;
    SinkArray PendingRegisterA;
    SinkArray PendingUnregisterA;
    bool bNotifying;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Policy>
struct BSTSDMTraits
{
};

template <class Traits>
struct BSTSingletonSDMBase : public Traits
{
};

template <class T, class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy> >, public Policy
{
};

namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>,
                        public BSTSingletonSDM<EventSource<Event>, BSTSingletonSDMOpStaticBuffer<EventSource<Event> > >
    {
    public:
        static EventSource* GetInstance();

        BSTEventSource<Event> kSource;
    };

    template <class Event>
    inline void UnregisterSink(BSTEventSink<Event>* pSink)
    {
        if (EventSource<Event>* pSource = EventSource<Event>::GetInstance())
            pSource->kSource.UnregisterSink(pSink);
    }
}

// HUDSubtitleDisplayData (named by BSTValueEventSource<HUDSubtitleDisplayEvent>::SetValueIfDifferent, 0x1412b4b20):
// two case-sensitive strings, destroyed from this sink's destructor.  Member names are reasoned.
struct HUDSubtitleDisplayData
{
    BSFixedStringCS strSpeakerName;
    BSFixedStringCS strSubtitleText;
};

class HUDSubtitleDisplayEvent
{
public:
    typedef HUDSubtitleDisplayData ValueType;
};

// BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>'s singleton pointer
extern BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>* DAT_145a66968;

template <>
inline BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>* BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>::GetInstance()
{
    return DAT_145a66968;
}

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    struct BSTEventValueData
    {
        BSTOptional<typename Event::ValueType> optValue;
        bool bEventReceived;
    };

    virtual ~BSTValueEventSink() { BSTGlobalEvent::UnregisterSink<Event>(this); }

    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

// BSTValueEventSink<HUDSubtitleDisplayEvent>::`scalar deleting destructor'
void* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<HUDSubtitleDisplayEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSink<HUDSubtitleDisplayEvent>::~BSTValueEventSink();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140ad7510

// @f4 0x140ad7c50
// BSTValueEventSink<HUDSubtitleDisplayEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140ad7c60 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& a_other);
    ~BSFixedStringCS();

    void* data;
};

struct HUDSubtitleDisplayData {
    BSFixedStringCS SpeakerName;
    BSFixedStringCS SubtitleText;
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
        char bytes[16];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x10
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class HUDSubtitleDisplayEvent : public BSTValueEvent<HUDSubtitleDisplayData> {};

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
        BSTOptional<HUDSubtitleDisplayData> OptionalValue;     // +0x00
        bool EventReceived;     // +0x18
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x28
};

// src: PC_PDB_2019 0x140ad7c60
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<HUDSubtitleDisplayEvent>::BSTEventValueData
BSTValueEventSink<HUDSubtitleDisplayEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace f4m_140ad7c60

// @f4 0x140ad91d0
// BSTValueEventSource<ShowingLongSubtitleEvent>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140ad91e0 {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_BroadcastEvent(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_SetValueIfDifferent(LockedValue* object, const uint8_t* newValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *newValue);
    if (changed) {
        object->value = *newValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_BroadcastEvent(object);
    }
    return changed;
}
}   // namespace f4m_140ad91e0

// @f4 0x140ad9280
// BSTValueEventSource<ShowingWideSubtitleEvent>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_140ad9290 {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_BroadcastEvent_2(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_SetValueIfDifferent_2(LockedValue* object, const uint8_t* newValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *newValue);
    if (changed) {
        object->value = *newValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_BroadcastEvent_2(object);
    }
    return changed;
}
}   // namespace f4m_140ad9290

// @f4 0x142a81830
// `dynamic initializer for 'uMaxSubtitleFontSize''   hudsubtitletext.cpp:23
namespace f4m_142a81840 {
// src: PC_PDB_2019 0x142a81840: uMaxSubtitleFontSize. One definition, two functions: its dynamic initializer 0x142a81840 and its atexit
// destructor 0x142bcb1a0.
SettingT<INISettingCollection> uMaxSubtitleFontSize("uMaxSubtitleFontSize:Interface", 21u);
}   // namespace f4m_142a81840

// @f4 0x142a81890
// `dynamic initializer for 'uMidSubtitleFontSize''   hudsubtitletext.cpp:24
namespace f4m_142a818a0 {
// src: PC_PDB_2019 0x142a818a0: uMidSubtitleFontSize. One definition, two functions: its dynamic initializer 0x142a818a0 and its atexit
// destructor 0x142bcb1e0.
SettingT<INISettingCollection> uMidSubtitleFontSize("uMidSubtitleFontSize:Interface", 21u);
}   // namespace f4m_142a818a0

// @f4 0x142a818f0
// `dynamic initializer for 'uMinSubtitleFontSize''   hudsubtitletext.cpp:25
namespace f4m_142a81900 {
// src: PC_PDB_2019 0x142a81900: uMinSubtitleFontSize. One definition, two functions: its dynamic initializer 0x142a81900 and its atexit
// destructor 0x142bcb220.
SettingT<INISettingCollection> uMinSubtitleFontSize("uMinSubtitleFontSize:Interface", 12u);
}   // namespace f4m_142a81900

// @f4 0x142a81950
// `dynamic initializer for 'uSubtitleB''   hudsubtitletext.cpp:29
namespace f4m_142a81960 {
// src: PC_PDB_2019 0x142a81960: uSubtitleB. One definition, two functions: its dynamic initializer 0x142a81960 and its atexit
// destructor 0x142bcb260.
SettingT<INISettingCollection> uSubtitleB("uSubtitleB:Interface", 187u);
}   // namespace f4m_142a81960

// @f4 0x142a819b0
// `dynamic initializer for 'uSubtitleG''   hudsubtitletext.cpp:28
namespace f4m_142a819c0 {
// src: PC_PDB_2019 0x142a819c0: uSubtitleG. One definition, two functions: its dynamic initializer 0x142a819c0 and its atexit
// destructor 0x142bcb2a0.
SettingT<INISettingCollection> uSubtitleG("uSubtitleG:Interface", 187u);
}   // namespace f4m_142a819c0

// @f4 0x142a81a10
// `dynamic initializer for 'uSubtitleR''   hudsubtitletext.cpp:27
namespace f4m_142a81a20 {
// src: PC_PDB_2019 0x142a81a20: uSubtitleR. One definition, two functions: its dynamic initializer 0x142a81a20 and its atexit
// destructor 0x142bcb2e0.
SettingT<INISettingCollection> uSubtitleR("uSubtitleR:Interface", 187u);
}   // namespace f4m_142a81a20

// @f4 0x142bcb150
// `dynamic atexit destructor for 'fMaxSubtitleWidth''
namespace f4m_142bcb160 {
// src: PC_PDB_2019 0x142a817d0: fMaxSubtitleWidth. One definition, two functions: its dynamic initializer 0x142a817d0 and its atexit
// destructor 0x142bcb160.
SettingT<INISettingCollection> fMaxSubtitleWidth("fMaxSubtitleWidth:Interface", 1000.0f);
}   // namespace f4m_142bcb160

// @f4 0x142bcb190
// `dynamic atexit destructor for 'uMaxSubtitleFontSize''
namespace f4m_142bcb1a0 {
// src: PC_PDB_2019 0x142a81840: uMaxSubtitleFontSize. One definition, two functions: its dynamic initializer 0x142a81840 and its atexit
// destructor 0x142bcb1a0.
SettingT<INISettingCollection> uMaxSubtitleFontSize("uMaxSubtitleFontSize:Interface", 21u);
}   // namespace f4m_142bcb1a0

// @f4 0x142bcb1d0
// `dynamic atexit destructor for 'uMidSubtitleFontSize''
namespace f4m_142bcb1e0 {
// src: PC_PDB_2019 0x142a818a0: uMidSubtitleFontSize. One definition, two functions: its dynamic initializer 0x142a818a0 and its atexit
// destructor 0x142bcb1e0.
SettingT<INISettingCollection> uMidSubtitleFontSize("uMidSubtitleFontSize:Interface", 21u);
}   // namespace f4m_142bcb1e0

// @f4 0x142bcb210
// `dynamic atexit destructor for 'uMinSubtitleFontSize''
namespace f4m_142bcb220 {
// src: PC_PDB_2019 0x142a81900: uMinSubtitleFontSize. One definition, two functions: its dynamic initializer 0x142a81900 and its atexit
// destructor 0x142bcb220.
SettingT<INISettingCollection> uMinSubtitleFontSize("uMinSubtitleFontSize:Interface", 12u);
}   // namespace f4m_142bcb220

// @f4 0x142bcb250
// `dynamic atexit destructor for 'uSubtitleB''
namespace f4m_142bcb260 {
// src: PC_PDB_2019 0x142a81960: uSubtitleB. One definition, two functions: its dynamic initializer 0x142a81960 and its atexit
// destructor 0x142bcb260.
SettingT<INISettingCollection> uSubtitleB("uSubtitleB:Interface", 187u);
}   // namespace f4m_142bcb260

// @f4 0x142bcb290
// `dynamic atexit destructor for 'uSubtitleG''
namespace f4m_142bcb2a0 {
// src: PC_PDB_2019 0x142a819c0: uSubtitleG. One definition, two functions: its dynamic initializer 0x142a819c0 and its atexit
// destructor 0x142bcb2a0.
SettingT<INISettingCollection> uSubtitleG("uSubtitleG:Interface", 187u);
}   // namespace f4m_142bcb2a0

// @f4 0x142bcb2d0
// `dynamic atexit destructor for 'uSubtitleR''
namespace f4m_142bcb2e0 {
// src: PC_PDB_2019 0x142a81a20: uSubtitleR. One definition, two functions: its dynamic initializer 0x142a81a20 and its atexit
// destructor 0x142bcb2e0.
SettingT<INISettingCollection> uSubtitleR("uSubtitleR:Interface", 187u);
}   // namespace f4m_142bcb2e0
