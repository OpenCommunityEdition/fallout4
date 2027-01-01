#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140a07e40
// BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>::EventSource<PlayerActiveEffectIconsEvent>   bstglobalevent.h:112
namespace f4m_140a07e50 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct PlayerActiveEffectIconsEvent;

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

extern BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>* DAT_145a60368;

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
    class EventSource<PlayerActiveEffectIconsEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PlayerActiveEffectIconsEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a60368 = static_cast<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a07e50

// @f4 0x140a07ef0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >   bstglobalevent.h:112
namespace f4m_140a07f00 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct PlayerActiveEffectIconsEvent;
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >* DAT_145a60360;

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
    class EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a60360 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a07f00

// @f4 0x140a08450
// BSTValueEventSink<PlayerActiveEffectIconsEvent>::~BSTValueEventSink<PlayerActiveEffectIconsEvent>   bstvalueevent.h:201
namespace f4m_140a08460 {
// src: RTTI
struct PlayerActiveEffectIconsEvent
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

// src: RTTI
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    virtual ~BSTValueEventSink();
    virtual int ProcessEvent(const Event& event, void* source);

    struct OptionalValue
    {
        ~OptionalValue()
        {
            if (hasValue)
                hasValue = false;
        }

        Event value;
        bool hasValue;
    };

    OptionalValue value;
};

struct ValueEventSourceStandIn
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t sinks;
};

extern ValueEventSourceStandIn* DAT_145a60368;
void BSTEventSource_UnregisterSink(void* sinks, void* sink);

// src: RTTI (vtable of BSTValueEventSink<PlayerActiveEffectIconsEvent>)
template <>
BSTValueEventSink<PlayerActiveEffectIconsEvent>::~BSTValueEventSink()
{
    if (DAT_145a60368)
        BSTEventSource_UnregisterSink(&DAT_145a60368->sinks, this);
}
}   // namespace f4m_140a08460

// @f4 0x140a086c0
// BSTOptional<PlayerActiveEffectIcons>::operator=   bstoptional.h:200
namespace f4m_140a086d0 {
// src: PC_PDB_2019 0x140a086d0

struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons(const PlayerActiveEffectIcons& arOther);
    PlayerActiveEffectIcons& operator=(const PlayerActiveEffectIcons& arOther);

    uint8_t unk00[0x20];
};

template <class T>
class BSTOptional {
public:
    BSTOptional& operator=(const BSTOptional& arRHS);

    union {
        uint8_t acStorage[sizeof(T)];
        uint64_t uiAlign;
    };
    bool bHasValue;

    T& Value() { return *reinterpret_cast<T*>(acStorage); }
    const T& Value() const { return *reinterpret_cast<const T*>(acStorage); }
};

// Copies the optional value: assigns over a present value, constructs into an empty one, or clears.
template <>
BSTOptional<PlayerActiveEffectIcons>& BSTOptional<PlayerActiveEffectIcons>::operator=(const BSTOptional& arRHS)
{
    if (&arRHS != this) {
        if (arRHS.bHasValue) {
            if (bHasValue) {
                Value() = arRHS.Value();
            } else {
                ::new (acStorage) PlayerActiveEffectIcons(arRHS.Value());
                bHasValue = true;
            }
        } else if (bHasValue) {
            bHasValue = false;
        }
    }
    return *this;
}
}   // namespace f4m_140a086d0

// @f4 0x140a09480
// BSTValueEventSink<PlayerActiveEffectIconsEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a09490 {
struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons(const PlayerActiveEffectIcons& rhs);
    PlayerActiveEffectIcons& operator=(const PlayerActiveEffectIcons& rhs);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
template <class T>
class BSTOptional {
public:
    BSTOptional& operator=(const BSTOptional& rhs) {
        if (&rhs != this) {
            if (rhs.bHasValue) {
                if (bHasValue) {
                    value = rhs.value;
                } else {
                    ::new (&value) T(rhs.value);
                    bHasValue = true;
                }
            } else if (bHasValue) {
                bHasValue = false;
            }
        }
        return *this;
    }
    T value;          // 00
    bool bHasValue;   // 20
};
struct PlayerActiveEffectIconsEvent {};
template <class Evt>
class BSTValueEventSink {
public:
    virtual ~BSTValueEventSink();
private:
    void OnEventReceived(const BSTOptional<PlayerActiveEffectIcons>& arRHS);
public:
    BSTOptional<PlayerActiveEffectIcons> optValue;   // 08
    bool bChanged;                                   // 30
    uint8_t unk31;
    uint16_t unk32;
    uint32_t unk34;
    BSSpinLock kLock;                                // 38
};

// src: PC_PDB_2019 0x140a09490
template <>
void BSTValueEventSink<PlayerActiveEffectIconsEvent>::OnEventReceived(const BSTOptional<PlayerActiveEffectIcons>& arRHS) {
    BSAutoLock<BSSpinLock> kLocker(kLock);
    optValue = arRHS;
    bChanged = true;
}
}   // namespace f4m_140a09490
