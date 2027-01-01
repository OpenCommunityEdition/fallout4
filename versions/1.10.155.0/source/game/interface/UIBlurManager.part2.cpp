#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1412b8230
// UIBlurManager::UIBlurManager   uiblurmanager.cpp:20
namespace f4m_1412b8240 {
namespace DefaultObjectsReadyEvent {
struct Event;
}
struct BlurEvent;

// Receives events of one kind.  src: RTTI
template <class T>
class __declspec(novtable) BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual uint32_t ProcessEvent(const T& event, void* source) = 0;
};

class UIBlurManager;
extern UIBlurManager* DAT_145a73648;

// Makes the one instance of a class known.  src: RTTI
template <class T>
struct BSTSingletonSDM {
    BSTSingletonSDM() { DAT_145a73648 = static_cast<T*>(this); }

    uint8_t unk00;
};

// Where blur events are sent from; sinks are kept from +0x10 on.
struct BlurEventSource {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t sinks;
};

// The owner the blur event source is created for.
struct EventOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t allocator;
};

extern BlurEventSource* DAT_145adc510;
extern uint64_t DAT_145adc520;
extern EventOwner* DAT_1458cec18;

BlurEventSource* BSTGlobalEvent_EventSource_ctor(uint64_t* storage, uint64_t* allocator);
void BSTEventSource_RegisterSink(uint64_t* sinks, BSTEventSink<BlurEvent>* sink);
void DefaultObjectsReadyEvent_RegisterSink(BSTEventSink<DefaultObjectsReadyEvent::Event>* sink);

// The source of blur events, created on first use.
inline BlurEventSource* GetBlurEventSource()
{
    if (!DAT_145adc510) {
        DAT_145adc510 = BSTGlobalEvent_EventSource_ctor(&DAT_145adc520, &DAT_1458cec18->allocator);
    }
    return DAT_145adc510;
}

// Keeps track of how many things ask for the interface to be blurred.  src: RTTI
class UIBlurManager : public BSTSingletonSDM<UIBlurManager>,
                      public BSTEventSink<DefaultObjectsReadyEvent::Event>,
                      public BSTEventSink<BlurEvent> {
public:
    UIBlurManager();

    uint64_t unk18;
    uint32_t blurCount;
};

UIBlurManager::UIBlurManager() : blurCount(0)
{
    DefaultObjectsReadyEvent_RegisterSink(this);
    BSTEventSource_RegisterSink(&GetBlurEventSource()->sinks, this);
}
}   // namespace f4m_1412b8240

// @f4 0x1412b8880
// BSTGlobalEvent::EventSource<BlurEvent>::EventSource<BlurEvent>   bstglobalevent.h:112
namespace f4m_1412b8890 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink_2(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct BlurEvent;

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

extern BSTGlobalEvent::EventSource<BlurEvent>* DAT_145adc510;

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
    class EventSource<BlurEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BlurEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145adc510 = static_cast<BSTGlobalEvent::EventSource<BlurEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BlurEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink_2(manager, this);
}
}   // namespace f4m_1412b8890
