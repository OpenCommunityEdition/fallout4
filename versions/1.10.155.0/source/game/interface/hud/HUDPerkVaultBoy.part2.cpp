#include "f4_common.h"
#include "BSSpinLock.h"
#include <type_traits>
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140a765f0
// HUDPerkVaultBoy::~HUDPerkVaultBoy   hudperkvaultboy.cpp:37
namespace f4m_140a76600 {
class BSFixedString {const char* data;public:~BSFixedString();};
class BGSSoundDescriptorForm;
struct HUDPerkVaultBoyData {
    BSFixedString SwfName;
    const BGSSoundDescriptorForm* pSoundForm;
    bool VATSCritAppliedAnim,VATSCritFilledAnim,DialogueSpeechChallengeAnim;
};
template<class T>class BSTOptional {
    typename std::aligned_storage<sizeof(T),__alignof(T)>::type storage;
    bool initialized;
public:
    ~BSTOptional() {if(initialized){reinterpret_cast<T*>(&storage)->~T();initialized=false;}}
};
template<class T>class BSTValueEvent {BSTOptional<T> OptionalValue;};
class HUDPerkVaultBoySwfDisplayEvent:public BSTValueEvent<HUDPerkVaultBoyData> {};
class ShowingPerkVaultBoyState:public BSTValueEvent<bool> {};
template<class T>class BSTEventSink {public:virtual ~BSTEventSink() {}};
template<class T>class BSTEventSource {public:void UnregisterSink(BSTEventSink<T>*);};
namespace BSTGlobalEvent {template<class T>class EventSource {unsigned char base[16];public:BSTEventSource<T> source;};}
extern BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>* DAT_145a65198;
template<class T>class BSTValueEventSink:public BSTEventSink<T> {
public:
    struct BSTEventValueData {BSTOptional<HUDPerkVaultBoyData> OptionalValue;bool EventReceived;} EventDataStruct;
    BSSpinLock DataLock;
    virtual ~BSTValueEventSink() {if(DAT_145a65198)DAT_145a65198->source.UnregisterSink(this);}
};
template<class T>class BSTValueEventSource {unsigned char storage[16];public:virtual ~BSTValueEventSource();};
struct ApplyColorUpdateEvent;
class BSGFxDisplayObject {unsigned char storage[72];public:virtual ~BSGFxDisplayObject();};
class BSGFxShaderFXTarget:public BSGFxDisplayObject,public BSTEventSink<ApplyColorUpdateEvent> {unsigned char storage[88];public:virtual ~BSGFxShaderFXTarget();};
class HUDComponentBase:public BSGFxShaderFXTarget {unsigned char storage[72];public:virtual ~HUDComponentBase();};
class HUDPerkVaultBoy:public HUDComponentBase {
    BSTValueEventSource<ShowingPerkVaultBoyState> HUDShowingVaultBoy;
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;
    bool QueueUnloadSwfAfterFadeOut;
public:virtual ~HUDPerkVaultBoy();
};
// src: PC_PDB_2019 0x140a76600
HUDPerkVaultBoy::~HUDPerkVaultBoy() {}
}   // namespace f4m_140a76600

// @f4 0x140a76690
// HUDPerkVaultBoy::UpdateDisplayObject   hudperkvaultboy.cpp:44
namespace f4m_140a766a0 {
// src: PC_PDB_2019 0x140a766a0

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    const char* QString() const;
    const char* pData;
};

class BGSSoundDescriptorForm;

namespace UIUtils
{
    void PlayMenuSound(const BGSSoundDescriptorForm* apSound, bool abForce);
}

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apValue, void* apData);
            };

            Value(const BSFixedString& arString) : pObjectInterface(0), uiType(6) { mValue.pString = arString.QString(); }
            ~Value()
            {
                if (static_cast<bool>((uiType >> 6) & 1))
                    pObjectInterface->ObjectRelease(this, mValue.pData);
            }

            ObjectInterface* pObjectInterface;   // +00
            unsigned int uiType;                 // +08
            union
            {
                const char* pString;
                void* pData;
            } mValue;                            // +10
            void* pDataAux;                      // +18
        };
    }
}

class BSGFxObject
{
public:
    void* pMovieView;
    bool Invoke(const char* apName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);
    bool Invoke(const char* apName, Scaleform::GFx::Value* apResult);
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue) {
            new (cStorage) T(arOther.QValue());
            bHasValue = true;
        }
    }
    ~BSTOptional()
    {
        if (bHasValue)
            QValue().~T();
    }
    T& QValue() { return *reinterpret_cast<T*>(cStorage); }
    const T& QValue() const { return *reinterpret_cast<const T*>(cStorage); }
    union
    {
        char cStorage[sizeof(T)];
        void* pAlign;
    };
    bool bHasValue;
};

class HUDPerkVaultBoySwfDisplayEvent
{
public:
    BSFixedString sSwfName;                 // +00
    const BGSSoundDescriptorForm* pSound;   // +08
    bool bFlag10;                           // +10
    bool bFlag11;                           // +11
    bool bFlag12;                           // +12
};

class ShowingPerkVaultBoyState;

template <class Event>
class BSTValueEventSink
{
public:
    struct ValueState
    {
        BSTOptional<Event> kOptional;   // +00
        bool bChanged;                  // +20
    };
    virtual ~BSTValueEventSink();
    __forceinline ValueState QValueAndClearChanged()
    {
        BSAutoLock<BSSpinLock> kLock(kLock_);
        ValueState kResult(kState);
        kState.bChanged = false;
        return kResult;
    }
    ValueState kState;     // +08
    BSSpinLock kLock_;     // +30
};

template <class Event>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();
    __forceinline void SetValue(bool abValue)
    {
        BSAutoLock<BSSpinLock> kLock(kLock_);
        if (bHasValue) {
            bValue = abValue;
        }
        else {
            bValue = abValue;
            bHasValue = true;
        }
        BroadcastEvent();
    }
    void BroadcastEvent();
    bool bValue;           // +08
    bool bHasValue;        // +09
    BSSpinLock kLock_;     // +0C
};

class HUDComponentBase
{
public:
    virtual ~HUDComponentBase();
    virtual void UpdateDisplayObject();
    bool IsWidgetDisplayEnabled() const;

    BSGFxObject kUIObject;    // +08
    char pad10[0xec - 0x10];
    int iDisplayState;        // +EC
    char padF0[0xf8 - 0xf0];
};

void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* apComponent);   // HUDComponentBase::DisableWidgetDisplay

class HUDPerkVaultBoy : public HUDComponentBase
{
private:
    virtual void UpdateDisplayObject();

    BSTValueEventSource<ShowingPerkVaultBoyState> HUDShowingVaultBoy;      // +F8
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;       // +110
    bool QueueUnloadSwfAfterFadeOut;                                       // +148
};

void HUDPerkVaultBoy::UpdateDisplayObject()
{
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::ValueState currentVBEvent = CurrentPerkVB.QValueAndClearChanged();
    if (currentVBEvent.bChanged && currentVBEvent.kOptional.bHasValue && !currentVBEvent.kOptional.QValue().bFlag11 && !currentVBEvent.kOptional.QValue().bFlag10 && !currentVBEvent.kOptional.QValue().bFlag12) {
        {
            Scaleform::GFx::Value kArg(currentVBEvent.kOptional.QValue().sSwfName);
            kUIObject.Invoke("SWFLoad", 0, &kArg, 1);
        }
        UIUtils::PlayMenuSound(currentVBEvent.kOptional.QValue().pSound, true);
        HUDComponentBase_EnableWidgetDisplay(this);
        HUDShowingVaultBoy.SetValue(true);
        QueueUnloadSwfAfterFadeOut = false;
    }
    if (QueueUnloadSwfAfterFadeOut && iDisplayState == 1 && !IsWidgetDisplayEnabled()) {
        QueueUnloadSwfAfterFadeOut = false;
        kUIObject.Invoke("SWFUnload", 0);
        HUDShowingVaultBoy.SetValue(false);
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140a766a0

// @f4 0x140a768f0
// HUDPerkVaultBoy::onLastFrame   hudperkvaultboy.cpp:79
namespace f4m_140a76900 {
namespace Scaleform {
namespace GFx {
namespace FunctionHandler {
struct Params {
    void* pRetVal;
    void* pMovie;
    void* pThis;
    void* pArgsWithThisRef;
    void* pArgs;
    unsigned int ArgCount;
    void* pUserData;
};
} // namespace FunctionHandler
} // namespace GFx
} // namespace Scaleform

class BSFixedString {
public:
    BSFixedString() {}
    BSFixedString(const char* value);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString() {}

    const char* data;
};

struct FixedStringStorage {
    uint64_t raw;
};

struct GFxValueStub {
    uint64_t unk0;
    volatile uint32_t flags;
    uint32_t pad;
    const char* str;
};

struct VaultBoyEvent {
    FixedStringStorage swfName;
    uint64_t value;
    bool b1;
    bool b2;
    bool b3;
    bool padding[5];
    bool valid;
    bool pad1[7];
    bool b4;
    bool pad2[7];

    VaultBoyEvent() {}
};

class HUDPerkVaultBoy;

void HUDComponentBase_DisableWidgetDisplay(HUDPerkVaultBoy* self);
void BSFixedString_dtor(BSFixedString* self);

class HUDComponentBase {
public:
};

class HUDPerkVaultBoy : public HUDComponentBase {
    void onLastFrame(const Scaleform::GFx::FunctionHandler::Params& arParams);

    char pad0[0x118];
    VaultBoyEvent currentPerkVB;
    BSSpinLock spinLock;
    bool queueUnloadSwfAfterFadeOut;

    friend void f4m_140a76900::HUDComponentBase_DisableWidgetDisplay(HUDPerkVaultBoy* self);
};

// src: PC_PDB_2019 0x140a76900
void HUDPerkVaultBoy::onLastFrame(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    const GFxValueStub* arg = static_cast<const GFxValueStub*>(arParams.pArgs);
    const uint32_t shifted = arg->flags >> 6;
    const char* name;
    if (shifted & 1)
        name = *reinterpret_cast<const char* const*>(arg->str);
    else
        name = arg->str;
    FixedStringStorage swfName;
    new (&swfName.raw) BSFixedString(name);

    BSSpinLock* lockPtr = &spinLock;
    lockPtr->Lock();
    VaultBoyEvent* src = &currentPerkVB;
    VaultBoyEvent curPerkSwfEvent;
    curPerkSwfEvent.valid = false;
    if (src->valid)
    {
        new (&curPerkSwfEvent.swfName.raw) BSFixedString(*reinterpret_cast<BSFixedString*>(&src->swfName.raw));
        const uint64_t value = src->value;
        curPerkSwfEvent.valid = true;
        curPerkSwfEvent.value = value;
        curPerkSwfEvent.b1 = src->b1;
        curPerkSwfEvent.b2 = src->b2;
        curPerkSwfEvent.b3 = src->b3;
    }
    curPerkSwfEvent.b4 = src->b4;
    if (lockPtr)
        lockPtr->Unlock();

    if (curPerkSwfEvent.valid)
    {
        if (reinterpret_cast<BSFixedString*>(&curPerkSwfEvent.swfName.raw)->data == reinterpret_cast<BSFixedString*>(&swfName.raw)->data)
        {
            queueUnloadSwfAfterFadeOut = true;
            HUDComponentBase_DisableWidgetDisplay(this);
        }
    }
    if (curPerkSwfEvent.valid)
    {
        BSFixedString_dtor(reinterpret_cast<BSFixedString*>(&curPerkSwfEvent.swfName.raw));
        curPerkSwfEvent.valid = false;
    }
    BSFixedString_dtor(reinterpret_cast<BSFixedString*>(&swfName.raw));
}
}   // namespace f4m_140a76900

// @f4 0x140a79300
// BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a79310 {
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

class BGSSoundDescriptorForm;

struct HUDPerkVaultBoyData {
    BSFixedString SwfName;
    const BGSSoundDescriptorForm* pSoundForm;
    bool VATSCritAppliedAnim;
    bool VATSCritFilledAnim;
    bool DialogueSpeechChallengeAnim;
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
        char bytes[24];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x18
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class HUDPerkVaultBoySwfDisplayEvent : public BSTValueEvent<HUDPerkVaultBoyData> {};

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
        BSTOptional<HUDPerkVaultBoyData> OptionalValue;     // +0x00
        bool EventReceived;     // +0x20
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x30
};

// src: PC_PDB_2019 0x140a79310
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData
BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace f4m_140a79310
