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

// @f4 0x140a76ca0
// UsesBSGFXFunctionHandler::AddFunction<HUDPerkVaultBoy>   bsgfxfunctionhandler.h:116
#pragma push_macro("BSFixedStringCS_140a76cb0")
#pragma push_macro("BSGFxFunctionBase_140a76cb0")
#pragma push_macro("BSTFunction_140a76cb0")
#pragma push_macro("FunctionHandler_140a76cb0")
#pragma push_macro("HUDPerkVaultBoy_140a76cb0")
#pragma push_macro("MemoryManager_140a76cb0")
#pragma push_macro("Params_140a76cb0")
#pragma push_macro("UsesBSGFXFunctionHandler_140a76cb0")
#pragma push_macro("Value_140a76cb0")
namespace f4m_140a76cb0 {
// addr: 0x140a76cb0
// src: Fallout UsesBSGFXFunctionHandler AddFunction for HUDPerkVaultBoy (PC_PDB_2019 0x140a76cb0)

#define MemoryManager_140a76cb0 MemoryManager
#define Value_140a76cb0 Value
#define Params_140a76cb0 Params
#define FunctionHandler_140a76cb0 FunctionHandler
#define BSFixedStringCS_140a76cb0 BSFixedStringCS
#define BSGFxFunctionBase_140a76cb0 BSGFxFunctionBase
#define UsesBSGFXFunctionHandler_140a76cb0 UsesBSGFXFunctionHandler
#define HUDPerkVaultBoy_140a76cb0 HUDPerkVaultBoy
#define BSTFunction_140a76cb0 BSTFunction

class MemoryManager_140a76cb0
{
    friend class BSGFxFunctionBase_140a76cb0;
protected:
    static void UpdateInitState(char* aManager, unsigned int* aState);
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_140a76cb0 DAT_1438cc980;

namespace Scaleform
{
    namespace GFx
    {
        class Value_140a76cb0
        {
        public:
            char pad00[0x18];
        };

        class FunctionHandler_140a76cb0
        {
        public:
            struct Params_140a76cb0
            {
                char pad00[0x8];
            };
        };
    }
}

class BSFixedStringCS_140a76cb0
{
public:
    void* pData;
};

class UsesBSGFXFunctionHandler_140a76cb0;

class BSGFxFunctionBase_140a76cb0
{
public:
    BSGFxFunctionBase_140a76cb0(UsesBSGFXFunctionHandler_140a76cb0& arHandler, const BSFixedStringCS_140a76cb0& arName, const Scaleform::GFx::Value_140a76cb0& arValue);
    virtual ~BSGFxFunctionBase_140a76cb0();
    virtual void Call(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0& arParams);

    static void* operator new(unsigned __int64 auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_140a76cb0::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(auiSize, 0, false);
    }

    char pad08[0x18];
};

// One slot of the handler's function array (an owning pointer).
template <class T>
struct UniquePtr_140a76cb0
{
    T* pPtr;
};

class UsesBSGFXFunctionHandler_140a76cb0
{
public:
    template <class T>
    void UsesBSGFXFunctionHandler_AddFunction(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0&), const BSFixedStringCS_140a76cb0& arFuncName);

    void PushFunction(BSGFxFunctionBase_140a76cb0* apFunction)
    {
        unsigned int capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        unsigned int index = base.AddUninitialized(functor, capacity, sizeof(UniquePtr_140a76cb0<BSGFxFunctionBase_140a76cb0>));
        if (index != 0xffffffff)
        {
            UniquePtr_140a76cb0<BSGFxFunctionBase_140a76cb0>* pSlot = (UniquePtr_140a76cb0<BSGFxFunctionBase_140a76cb0>*)allocator.data + index;
            if (pSlot)
                pSlot->pPtr = apFunction;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class HUDPerkVaultBoyBase_140a76cb0
{
public:
    virtual ~HUDPerkVaultBoyBase_140a76cb0();

    Scaleform::GFx::Value_140a76cb0 value;
    char pad20[0x8];
};

class HUDPerkVaultBoy_140a76cb0 : public HUDPerkVaultBoyBase_140a76cb0, public UsesBSGFXFunctionHandler_140a76cb0
{
};

template <class T>
class BSTFunction_140a76cb0 : public BSGFxFunctionBase_140a76cb0
{
public:
    typedef void (T::*MemberFunc)(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0&);

    BSTFunction_140a76cb0(T* apOwner, MemberFunc apFunc, const BSFixedStringCS_140a76cb0& arName)
        : BSGFxFunctionBase_140a76cb0(*apOwner, arName, apOwner->value)
    {
        pOwner = apOwner;
        pFunc = apFunc;
    }
    virtual ~BSTFunction_140a76cb0();
    virtual void Call(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0& arParams);

    MemberFunc pFunc;
    T* pOwner;
};

template <class T>
void UsesBSGFXFunctionHandler_140a76cb0::UsesBSGFXFunctionHandler_AddFunction(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0&), const BSFixedStringCS_140a76cb0& arFuncName)
{
    BSGFxFunctionBase_140a76cb0* pFunction = new BSTFunction_140a76cb0<T>(&arOwner, pMemberFunc, arFuncName);
    PushFunction(pFunction);
}

template void UsesBSGFXFunctionHandler_140a76cb0::UsesBSGFXFunctionHandler_AddFunction<HUDPerkVaultBoy_140a76cb0>(HUDPerkVaultBoy_140a76cb0&, void (HUDPerkVaultBoy_140a76cb0::*)(const Scaleform::GFx::FunctionHandler_140a76cb0::Params_140a76cb0&), const BSFixedStringCS_140a76cb0&);
}   // namespace f4m_140a76cb0
#pragma pop_macro("BSFixedStringCS_140a76cb0")
#pragma pop_macro("BSGFxFunctionBase_140a76cb0")
#pragma pop_macro("BSTFunction_140a76cb0")
#pragma pop_macro("FunctionHandler_140a76cb0")
#pragma pop_macro("HUDPerkVaultBoy_140a76cb0")
#pragma pop_macro("MemoryManager_140a76cb0")
#pragma pop_macro("Params_140a76cb0")
#pragma pop_macro("UsesBSGFXFunctionHandler_140a76cb0")
#pragma pop_macro("Value_140a76cb0")

// @f4 0x140a77d90
// BSTValueEventSource<ShowingPerkVaultBoyState>::BSTValueEventSource<ShowingPerkVaultBoyState>   bstvalueevent.h:332
namespace f4m_140a77da0 {
// The value this source holds: one byte (layout from this constructor).
class ShowingPerkVaultBoyState
{
public:
	unsigned char m_value;
};

template <class T>
class BSTValueRequestEvent
{
};

template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
	virtual int ProcessEvent(const Event* a_event, void* a_source);
};

// An optional value: storage for one T and a flag saying whether it holds one.
template <class T>
class BSTOptional
{
public:
	BSTOptional(const T& a_value) : m_hasValue(false)
	{
		new (m_storage) T(a_value);
		m_hasValue = true;
	}

	char m_storage[sizeof(T)];
	bool m_hasValue;
};

class BSReadWriteLock
{
public:
	BSReadWriteLock() : writerThread(0), lockCount(0) {}

	volatile long writerThread;
	volatile long lockCount;
};

struct ValueRequestEventSourceLayout_140a77da0
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

struct HeapLayout_140a77da0
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
};

extern ValueRequestEventSourceLayout_140a77da0* DAT_145a65190;
extern char DAT_145a651b0[];
extern HeapLayout_140a77da0* DAT_1458cec18;

ValueRequestEventSourceLayout_140a77da0* BSTGlobalEvent_EventSource_ctor(void* a_storage, void* a_heap);
void BSTEventSource_RegisterSink(void* a_sinks, void* a_sink);
void BSTValueEventSource_BroadcastEvent(void* a_source);

inline ValueRequestEventSourceLayout_140a77da0* GetRequestSource_140a77da0()
{
	if (!DAT_145a65190)
		DAT_145a65190 = BSTGlobalEvent_EventSource_ctor(DAT_145a651b0, &DAT_1458cec18->m_unk10);
	return DAT_145a65190;
}

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	BSTValueEventSource(const T& a_value);
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	BSReadWriteLock m_lock;
};

template <>
BSTValueEventSource<ShowingPerkVaultBoyState>::BSTValueEventSource(const ShowingPerkVaultBoyState& a_value) :
	m_value(a_value)
{
	BSTEventSource_RegisterSink(&GetRequestSource_140a77da0()->m_sinks, this);
	BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_140a77da0

// @f4 0x140a77e20
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >   bstglobalevent.h:112
namespace f4m_140a77e30 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink_2(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDPerkVaultBoySwfDisplayEvent;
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >* DAT_145a651a0;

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
    class EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a651a0 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink_2(manager, this);
}
}   // namespace f4m_140a77e30

// @f4 0x140a77ed0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >   bstglobalevent.h:112
namespace f4m_140a77ee0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink_2(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingPerkVaultBoyState;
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >* DAT_145a65190;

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
    class EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a65190 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink_2(manager, this);
}
}   // namespace f4m_140a77ee0

// @f4 0x140a77f80
// BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>::EventSource<HUDPerkVaultBoySwfDisplayEvent>   bstglobalevent.h:112
namespace f4m_140a77f90 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink_2(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class HUDPerkVaultBoySwfDisplayEvent;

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

extern BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>* DAT_145a65198;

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
    class EventSource<HUDPerkVaultBoySwfDisplayEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDPerkVaultBoySwfDisplayEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a65198 = static_cast<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink_2(manager, this);
}
}   // namespace f4m_140a77f90

// @f4 0x140a78030
// BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>::EventSource<ShowingPerkVaultBoyState>   bstglobalevent.h:112
namespace f4m_140a78040 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink_2(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ShowingPerkVaultBoyState;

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

extern BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>* DAT_145a651a8;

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
    class EventSource<ShowingPerkVaultBoyState> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ShowingPerkVaultBoyState> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a651a8 = static_cast<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>::EventSource(void* manager) {
    BSTEventSource_RegisterSink_2(manager, this);
}
}   // namespace f4m_140a78040

// @f4 0x140a780e0
// BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData::BSTEventValueData
namespace f4m_140a780f0 {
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
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (storage) T(other.GetValue());
            hasValue = true;
        }
    }

    ~BSTOptional()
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
class HUDPerkVaultBoySwfDisplayEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

// The value of HUDPerkVaultBoySwfDisplayEvent: a string, an 8-byte value and three bytes.  src: modding community
// (Buffout 4 PDB, name); layout src: reasoned (copied as a BSFixedString, a qword and three bytes)
struct HUDPerkVaultBoyData {
    BSFixedString name;
    uint64_t pad08;
    bool pad10;
    bool pad11;
    bool pad12;
};
template <>
struct BSTValueEventValue<HUDPerkVaultBoySwfDisplayEvent> {
    typedef HUDPerkVaultBoyData Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTEventValueData(BSTEventValueData& other);

        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    virtual ~BSTValueEventSink();


    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Copies the value (when there is one) and the received flag.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData::BSTEventValueData(BSTEventValueData& other)
    : optionalValue(other.optionalValue), eventReceived(other.eventReceived)
{
}
}   // namespace f4m_140a780f0

// @f4 0x140a78ae0
// BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a78af0 {
// src: PC_PDB_2019 0x140a78af0
// Game/Interface/HUD/HUDPerkVaultBoy.cpp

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

class BSFixedString
{
public:
    ~BSFixedString();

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

// The value type's layout is from BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData's copy
// constructor (0x140a780f0): a string, an 8-byte value and three bytes.  Its name and member names are placeholders (the real ones are not known).
class BGSPerk;

struct HUDPerkVaultBoySwfDisplayData
{
    BSFixedString strSwfName;
    BGSPerk* pPerk;
    bool bShow;
    bool bPlaySound;
    bool bAnimate;
};

class HUDPerkVaultBoySwfDisplayEvent
{
public:
    typedef HUDPerkVaultBoySwfDisplayData ValueType;
};

// BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>'s singleton pointer
extern BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>* DAT_145a65198;

template <>
inline BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>* BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>::GetInstance()
{
    return DAT_145a65198;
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

// BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::`scalar deleting destructor'
void* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::~BSTValueEventSink();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140a78af0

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

// @f4 0x140a793e0
// BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::CopyEventData   bstvalueevent.h:218
namespace f4m_140a793f0 {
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
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (storage) T(other.GetValue());
            hasValue = true;
        }
    }

    ~BSTOptional()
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
class HUDPerkVaultBoySwfDisplayEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

// The value of HUDPerkVaultBoySwfDisplayEvent: a string, an 8-byte value and three bytes.  src: modding community
// (Buffout 4 PDB, name); layout src: reasoned (copied as a BSFixedString, a qword and three bytes)
struct HUDPerkVaultBoyData {
    BSFixedString name;
    uint64_t pad08;
    bool pad10;
    bool pad11;
    bool pad12;
};
template <>
struct BSTValueEventValue<HUDPerkVaultBoySwfDisplayEvent> {
    typedef HUDPerkVaultBoyData Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    virtual ~BSTValueEventSink();

    BSTEventValueData CopyEventData();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// A copy of the event data, taken under the lock.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::CopyEventData()
{
    BSAutoLock locker(dataLock);
    return eventData;
}
}   // namespace f4m_140a793f0

// @f4 0x140a79490
// BSTOptional<HUDPerkVaultBoyData>::Create   bstoptional.h:348
namespace f4m_140a794a0 {
// The engine's fixed string.  src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(BSFixedString const& other);
    void* pData;
};

// The perk Vault-Boy data.  src: PC_PDB_2019
struct HUDPerkVaultBoyData
{
    BSFixedString SwfName;             // 0x00
    const void* pSoundForm;            // 0x08
    bool VATSCritAppliedAnim;          // 0x10
    bool VATSCritFilledAnim;           // 0x11
    bool DialogueSpeechChallengeAnim;  // 0x12
};

// The optional value.  src: reasoned
class BSTOptional
{
public:
    HUDPerkVaultBoyData m_value;   // 0x00 (24 bytes)
    bool hasValue;                 // 0x18

    void Create(HUDPerkVaultBoyData const& arValue);
};

// src: reasoned 0x140a794a0
void BSTOptional::Create(HUDPerkVaultBoyData const& arValue)
{
    if (this != NULL)
        new (&m_value) HUDPerkVaultBoyData(arValue);
    hasValue = true;
}
}   // namespace f4m_140a794a0
