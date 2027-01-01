#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <type_traits>
#include "Setting.h"
#include <stdint.h>

// @f4 0x140a49080
// HUDMessagesModel::ProcessEvent   hudmessagesmodel.cpp:189
namespace f4m_140a49090 {
// src: PC_PDB_2019 0x140a49090

enum BSEventNotifyControl {
    kBSEventNotifyContinue = 0,
    kBSEventNotifyStop = 1
};

class BSFixedString {
public:
    unsigned int QLength() const;
    ~BSFixedString();

    const char* data;
};

template <class T>
class BSTEventSource {};

struct ShowHUDMessageEvent {
    BSFixedString MessageText;
    BSFixedString SoundName;
    bool CanBeThrottled;
    bool IsWarningMessage;
    bool IsRadioMessage;
};

struct ThrottleMessageData {
    ThrottleMessageData(BSFixedString const& text);

    BSFixedString text;
    unsigned char rest[24];
};

struct BSTObjectArenaHeapAlloc {};

template <class T, class Alloc, unsigned int Capacity>
struct BSTObjectArena {
    unsigned int Add(T&& item);
    unsigned int Add(T const& item);

    unsigned char storage[56];
};

class HUDMessagesModel;

struct HUDModelView {
    unsigned char padding[0xb8];
    BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> ThrottleA;
    BSSpinLock ThrottleArenaLock;
    BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8> QueuedMessagesA;
    BSSpinLock QueuedMessagesLock;
};

class HUDMessagesModel {
    friend BSEventNotifyControl HUDMessagesModel_ProcessEvent(HUDModelView* pThis, ShowHUDMessageEvent const& arEvent, BSTEventSource<ShowHUDMessageEvent>* apSource);

    bool IsThrottled(BSFixedString const& text) const;
};

extern bool DAT_1437664c8;

BSEventNotifyControl HUDMessagesModel_ProcessEvent(HUDModelView* pThis, ShowHUDMessageEvent const& arEvent, BSTEventSource<ShowHUDMessageEvent>* apSource)
{
    BSEventNotifyControl result = kBSEventNotifyContinue;
    if (DAT_1437664c8 && arEvent.MessageText.QLength() != 0) {
        if (!(arEvent.CanBeThrottled && reinterpret_cast<HUDMessagesModel*>(reinterpret_cast<char*>(pThis) - 8)->IsThrottled(arEvent.MessageText))) {
            if (arEvent.CanBeThrottled) {
                BSAutoLock<BSSpinLock> lock(pThis->ThrottleArenaLock);
                pThis->ThrottleA.Add(ThrottleMessageData(arEvent.MessageText));
            }

            BSAutoLock<BSSpinLock> queueLock(pThis->QueuedMessagesLock);
            pThis->QueuedMessagesA.Add(arEvent);
        }
    }
    return result;
}
}   // namespace f4m_140a49090

// @f4 0x140a49410
// HUDMessagesModel::IsThrottled   hudmessagesmodel.cpp:166
namespace f4m_140a49420 {
namespace BSStringPool { struct Entry; }
class BSFixedString
{
public:
    BSStringPool::Entry* pData;
    bool operator==(const BSFixedString& rhs) const { return pData == rhs.pData; }
};

struct HUDInventoryChangeMessageEvent;
struct ClearHUDMessagesEvent;
struct HUDModeEvent;
struct ShowHUDMessageEvent
{
    BSFixedString messageText; // inferred from IsThrottled
    BSFixedString uiUnknown08; // meaning unknown
    bool uiUnknown10; // meaning unknown
    bool uiUnknown11; // meaning unknown
    bool uiUnknown12; // meaning unknown
};

template<class T> struct BSTEventSink { virtual ~BSTEventSink(); };
template<class T> struct BSTValueRequestEvent;
template<class T> struct BSTOptional { T value; bool hasValue; };
class HUDMessageDisplayDataEvent { public: typedef ShowHUDMessageEvent Value; };
class CanDisplayNextHUDMessage { public: typedef bool Value; };
class HUDQuestVaultBoySwfName { public: typedef BSFixedString Value; };
class HasHUDMessagesEvent { public: typedef bool Value; };
class ShowingFeaturedItemVaultBoyEvent { public: typedef bool Value; };

template<class E> struct BSTValueEventSource : BSTEventSink<BSTValueRequestEvent<E> >
{
    BSTOptional<typename E::Value> data;
    mutable BSSpinLock lock;
    bool HasValue() const
    {
        BSAutoLock<BSSpinLock> guard(lock);
        return data.hasValue;
    }
};

template<class E> struct BSTValueEventSink : BSTEventSink<E>
{
    BSTOptional<typename E::Value> data;
    bool changed;
    mutable BSSpinLock lock;
};

struct ThrottleMessageData
{
    BSFixedString messageText; // inferred from IsThrottled
    float uiUnknown08; // meaning unknown
    float uiUnknown0C; // meaning unknown
    bool uiUnknown10; // meaning unknown
};

namespace BSContainer { enum ForEachResult { Stop, Continue }; }
struct BSTObjectArenaHeapAlloc {};
template<class T, class Alloc, unsigned N> struct BSTObjectArena : Alloc
{
    struct Page
    {
        T entries[N]; // arena page holds N objects before its next-page link
        Page* next;
    };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;

    template<class F> BSContainer::ForEachResult ForEach(const F& visit) const
    {
        Page* page = pHead;
        const T* entry = reinterpret_cast<const T*>(pCurrHeadPos);
        const T* end = page->entries + N;
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (unsigned remaining = Size; remaining-- && result == BSContainer::Continue; )
        {
            result = visit(*entry++);
            if (entry >= end && (page = page->next))
            {
                entry = page->entries;
                end = entry + N;
            }
        }
        return result;
    }
};

class HUDMessagesModel : public BSTEventSink<HUDInventoryChangeMessageEvent>,
    public BSTEventSink<ShowHUDMessageEvent>, public BSTEventSink<ClearHUDMessagesEvent>,
    public BSTEventSink<HUDModeEvent>
{
    BSTValueEventSource<HUDMessageDisplayDataEvent> NextMessageData;
    BSTValueEventSink<CanDisplayNextHUDMessage> CanShowNextMessage;
    BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;
    BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
    BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> ThrottleA;
    mutable BSSpinLock ThrottleArenaLock;
    bool IsThrottled(const BSFixedString& arMessageText) const;
};

// src: PC_PDB_2019 0x140a49420
bool HUDMessagesModel::IsThrottled(const BSFixedString& arMessageText) const
{
    bool isThrottled = false;
    {
        BSAutoLock<BSSpinLock> guard(NextMessageData.lock);
        if (NextMessageData.HasValue())
            isThrottled = NextMessageData.data.value.messageText == arMessageText;
    }
    if (!isThrottled)
    {
        BSAutoLock<BSSpinLock> guard(ThrottleArenaLock);
        ThrottleA.ForEach([&](const ThrottleMessageData& item) {
            isThrottled = item.messageText == arMessageText;
            return isThrottled ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return isThrottled;
}
}   // namespace f4m_140a49420

// @f4 0x140a4a650
// BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>::EventSource<HUDInventoryChangeMessageEvent>   bstglobalevent.h:112
namespace f4m_140a4a660 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDInventoryChangeMessageEvent;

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

extern BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>* DAT_145a620d0;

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
    class EventSource<HUDInventoryChangeMessageEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDInventoryChangeMessageEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a620d0 = static_cast<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a4a660

// @f4 0x140a4a700
// BSTGlobalEvent::EventSource<ShowHUDMessageEvent>::EventSource<ShowHUDMessageEvent>   bstglobalevent.h:112
namespace f4m_140a4a710 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct ShowHUDMessageEvent;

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

extern BSTGlobalEvent::EventSource<ShowHUDMessageEvent>* DAT_145a620d8;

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
    class EventSource<ShowHUDMessageEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ShowHUDMessageEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a620d8 = static_cast<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ShowHUDMessageEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a4a710

// @f4 0x140a4ab20
// BSTObjectArena<ShowHUDMessageEvent,BSTObjectArenaHeapAlloc,8>::~BSTObjectArena<ShowHUDMessageEvent,BSTObjectArenaHeapAlloc,8>   bstobjectarena.h:149
namespace f4m_140a4ab30 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem_140a4ab30 {
    BSFixedString first;
    BSFixedString second;
    uint64_t payload[1];
};

struct QueuePage_140a4ab30 {
    QueueElem_140a4ab30 items[8];
    QueuePage_140a4ab30* next;
};

struct PagedQueue_140a4ab30 {
    QueuePage_140a4ab30* headPage;
    QueuePage_140a4ab30** tailNextPtr;
    QueuePage_140a4ab30* tailPage;
    QueuePage_140a4ab30* freePages;
    QueueElem_140a4ab30* writePtr;
    QueueElem_140a4ab30* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140a4ab30* queue, QueuePage_140a4ab30* page);

inline void PagedQueue_140a4ab30::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a4ab30* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy dual-BSFixedString paged queue entries and release all pages)
void DestroyPagedQueue_140a4ab30(PagedQueue_140a4ab30* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140a4ab30();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 8) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140a4ab30* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140a4ab30

// @f4 0x140a4ae60
// BSTValueEventSource<HUDMessageDisplayDataEvent>::~BSTValueEventSource<HUDMessageDisplayDataEvent>   bstvalueevent.h:343
namespace f4m_140a4ae70 {
// BSFixedString: a pooled engine string, one pointer wide (the game's own destructor is called).
class BSFixedString
{
public:
	~BSFixedString();

	const char* m_data;
};

// The value a HUD message source holds: two strings and a third field (layout from this destructor).
class HUDMessageDisplayDataEvent
{
public:
	BSFixedString m_text;
	BSFixedString m_title;
	void* m_unk10;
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
	~BSTOptional() { Reset(); }

	void Reset()
	{
		if (m_hasValue)
		{
			reinterpret_cast<T*>(m_storage)->~T();
			m_hasValue = false;
		}
	}

	__declspec(align(8)) char m_storage[sizeof(T)];
	bool m_hasValue;
};

// The global source of value requests; value event sources register with its sink list at +0x10.
struct ValueRequestEventSourceLayout
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

extern ValueRequestEventSourceLayout* DAT_145a61b98;

void BSTEventSource_UnregisterSink(void* a_sinks, void* a_sink);
void BSTValueEventSource_ClearValue(void* a_source);

// A value event source: answers value requests for T with the value it holds (the lock at +0x28).
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	void* m_lock;
};

// src: RTTI (the vtable ??_7?$BSTValueEventSource@VHUDMessageDisplayDataEvent@@@@6B@ this destructor installs)
// Unregisters from the global source of value requests, clears the held value through BSTValueEventSource_ClearValue, then the
// members and the base are destroyed.
template <>
BSTValueEventSource<HUDMessageDisplayDataEvent>::~BSTValueEventSource()
{
	if (DAT_145a61b98)
		BSTEventSource_UnregisterSink(&DAT_145a61b98->m_sinks, this);
	BSTValueEventSource_ClearValue(this);
}
}   // namespace f4m_140a4ae70

// @f4 0x140a4b660
// BSTObjectArena<ThrottleMessageData,BSTObjectArenaHeapAlloc,8>::Add   bstobjectarena.h:185
namespace f4m_140a4b670 {
// src: PC_PDB_2019 0x140a4b670
// BSTObjectArena<ThrottleMessageData>::Add (by rvalue): reserves a slot, constructs the element into it from the
// given one and returns the new element's index.


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);

    const char* pData;
};

struct ThrottleMessageData
{
    BSFixedString message;
    unsigned int data[3];
};

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(T&& amValue);

private:
    void* Reserve();

    uint8_t unk00[0x30];
    unsigned int uiSize;
};

template <>
unsigned int BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::Add(ThrottleMessageData&& amValue)
{
    void* pSlot = Reserve();
    new (pSlot) ThrottleMessageData(static_cast<ThrottleMessageData&&>(amValue));
    return uiSize - 1;
}
}   // namespace f4m_140a4b670

// @f4 0x140a4b740
// BSTValueEventSource<HUDMessageDisplayDataEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a4b750 {
// src: symbol map (BSFixedString copy constructor and destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

// Message built from two strings and three flag bytes; the strings are live only when it was filled in.
struct Message_140a4b750 {
    Message_140a4b750() : valid(false) {}
    ~Message_140a4b750()
    {
        if (valid) {
            reinterpret_cast<BSFixedString*>(&second)->~BSFixedString();
            reinterpret_cast<BSFixedString*>(&first)->~BSFixedString();
        }
    }

    const char* first;
    const char* second;
    uint8_t flag0;
    uint8_t flag1;
    uint8_t flag2;
    uint32_t unk14;
    bool valid;
};

struct Object_140a4b750 {
    uint8_t unk00[0x10];
    uint8_t sink[8];
};

// The object this function runs on.
struct Owner_140a4b750 {
    uint32_t unk00;
    uint32_t unk04;
    BSFixedString first;
    BSFixedString second;
    uint8_t flag0;
    uint8_t flag1;
    uint8_t flag2;
    uint8_t unk1b;
    uint32_t unk1c;
    bool enabled;
    uint8_t unk21[7];
    BSSpinLock lock;
};

void BSTEventSource_Notify(void* sink, Message_140a4b750* message);
Object_140a4b750* BSTGlobalEvent_EventSource_ctor(void* storage, void* context);

extern uint8_t DAT_145a61df0;
extern uint8_t* DAT_1458cec18;
extern Object_140a4b750* DAT_145a61b90;

void BSTValueEventSource_BroadcastEvent(Owner_140a4b750* self)
{
    BSSpinLock* held = &self->lock;
    held->Lock(0);

    if (self->enabled) {
        Message_140a4b750 message;
        new (reinterpret_cast<BSFixedString*>(&message.first)) BSFixedString(self->first);
        new (reinterpret_cast<BSFixedString*>(&message.second)) BSFixedString(self->second);
        message.flag0 = self->flag0;
        message.valid = true;
        message.flag1 = self->flag1;
        message.flag2 = self->flag2;
        Object_140a4b750* source = DAT_145a61b90;
        if (source == 0) {
            source = BSTGlobalEvent_EventSource_ctor(&DAT_145a61df0, DAT_1458cec18 + 0x10);
            DAT_145a61b90 = source;
        }
        BSTEventSource_Notify(source->sink, &message);
    } else {
        Message_140a4b750 message;
        Object_140a4b750* source = DAT_145a61b90;
        if (source == 0) {
            source = BSTGlobalEvent_EventSource_ctor(&DAT_145a61df0, DAT_1458cec18 + 0x10);
            DAT_145a61b90 = source;
        }
        BSTEventSource_Notify(source->sink, &message);
    }

    if (held != 0)
        held->Unlock();
}
}   // namespace f4m_140a4b750

// @f4 0x140a4b8e0
// BSTObjectArena<ShowHUDMessageEvent,BSTObjectArenaHeapAlloc,8>::Clear   bstobjectarena.h:367
namespace f4m_140a4b8f0 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem_140a4b8f0 {
    BSFixedString first;
    BSFixedString second;
    uint64_t payload[1];
};

struct QueuePage_140a4b8f0 {
    QueueElem_140a4b8f0 items[8];
    QueuePage_140a4b8f0* next;
};

struct PagedQueue_140a4b8f0 {
    QueuePage_140a4b8f0* headPage;
    QueuePage_140a4b8f0** tailNextPtr;
    QueuePage_140a4b8f0* tailPage;
    QueuePage_140a4b8f0* freePages;
    QueueElem_140a4b8f0* writePtr;
    QueueElem_140a4b8f0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140a4b8f0* queue, QueuePage_140a4b8f0* page);

inline void PagedQueue_140a4b8f0::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a4b8f0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear dual-BSFixedString paged queue entries and optionally release page pool)
void ClearPagedQueue_140a4b8f0(PagedQueue_140a4b8f0* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140a4b8f0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 8) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140a4b8f0* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140a4b8f0

// @f4 0x140a4bc20
// BSTValueEventSource<HUDMessageDisplayDataEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140a4bc30 {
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
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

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
class HUDMessageDisplayDataEvent;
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

// The value of HUDMessageDisplayDataEvent: two strings and 8 bytes of plain data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (two BSFixedString destroyed, 24 bytes before the flag)
struct ShowHUDMessageEvent {
    BSFixedString first;
    BSFixedString second;
    uint32_t pad10;
    uint32_t pad14;
};
template <>
struct BSTValueEventValue<HUDMessageDisplayDataEvent> {
    typedef ShowHUDMessageEvent Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValue();
    // BSTValueEventSource<HUDMessageDisplayDataEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces that there is none.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDMessageDisplayDataEvent>::ClearValue()
{
    BSAutoLock locker(dataLock);
    optionalValue.Reset();
    BSTValueEventSource_BroadcastEvent();
}
}   // namespace f4m_140a4bc30

// @f4 0x140a4ca20
// BSTValueEventSource<HUDMessageDisplayDataEvent>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140a4ca30 {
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

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// A HUD message to show.  src: PC_PDB_2019 ShowHUDMessageEvent
struct ShowHUDMessageEvent {
    BSFixedString MessageText;
    BSFixedString SoundName;
    bool CanBeThrottled;
    bool IsWarningMessage;
    bool IsRadioMessage;
};

// An optional value in aligned storage.  src: PC_PDB_2019 BSTOptional<ShowHUDMessageEvent> (layout);
// f4decomp_symbols.json (BSTOptional::Create, BSTOptional::DestructValue)
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const T& aValue) : hasValue(false) { Create(aValue); }
    ~BSTOptional() { DestructValue(); }

    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }

private:
    void Create(const T& aValue)
    {
        new (&AlignedBuffer) T(aValue);
        hasValue = true;
    }
    void DestructValue()
    {
        if (hasValue) {
            Value().~T();
        }
    }

public:
    std::_Align_type<double, sizeof(T)> AlignedBuffer;
    bool hasValue;
};

// An event that carries an optional value.  src: PC_PDB_2019 BSTValueEvent<ShowHUDMessageEvent>
template <class T>
class BSTValueEvent {
public:
    BSTValueEvent() {}
    BSTValueEvent(const T& aValue) : OptionalValue(aValue) {}

    BSTOptional<T> OptionalValue;
};

// Sent to show a HUD message.  src: PC_PDB_2019 HUDMessageDisplayDataEvent
class HUDMessageDisplayDataEvent : public BSTValueEvent<ShowHUDMessageEvent> {
public:
    HUDMessageDisplayDataEvent() {}
    HUDMessageDisplayDataEvent(const ShowHUDMessageEvent& aValue) : BSTValueEvent<ShowHUDMessageEvent>(aValue) {}
};

// Asks a value event source to send its current value to one sink.  src: PC_PDB_2019 BSTValueRequestEvent
template <class T>
class BSTValueRequestEvent {
public:
    BSTEventSink<T>& rValueEventSink;
};

// The source of the current HUD message.  src: PC_PDB_2019 (BSTValueEventSource<HUDMessageDisplayDataEvent>)
class Unknown140a4ca30ValueEventSource : public BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> > {
public:
    // ProcessEvent.  src: PC_PDB_2019 0x140a4ca30
    BSEventNotifyControl BSTValueEventSource_ProcessEvent(const BSTValueRequestEvent<HUDMessageDisplayDataEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >*);

    BSTOptional<ShowHUDMessageEvent> OptionalValue;
    BSSpinLock DataLock;
};

// Sends the current value, or none, to the sink that asked for it.
// src: PC_PDB_2019 0x140a4ca30
BSEventNotifyControl Unknown140a4ca30ValueEventSource::BSTValueEventSource_ProcessEvent(const BSTValueRequestEvent<HUDMessageDisplayDataEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >*)
{
    BSAutoLock<BSSpinLock> guard(DataLock);
    BSTEventSink<HUDMessageDisplayDataEvent>& rSink = arEvent.rValueEventSink;
    if (OptionalValue.hasValue) {
        rSink.ProcessEvent(HUDMessageDisplayDataEvent(OptionalValue.Value()), nullptr);
    } else {
        rSink.ProcessEvent(HUDMessageDisplayDataEvent(), nullptr);
    }
    return BSEventNotify_Continue;
}
}   // namespace f4m_140a4ca30

// @f4 0x142a7aca0
// `dynamic initializer for 'bShowHUDMessages''   hudmessagesmodel.cpp:31
namespace f4m_142a7acb0 {
// src: PC_PDB_2019 0x142a7acb0: bShowHUDMessages. One definition, two functions: its dynamic initializer 0x142a7acb0 and its atexit
// destructor 0x142bc96a0.
SettingT<INISettingCollection> bShowHUDMessages("bShowHUDMessages:Interface", true);
}   // namespace f4m_142a7acb0

// @f4 0x142bc9690
// `dynamic atexit destructor for 'bShowHUDMessages''
namespace f4m_142bc96a0 {
// src: PC_PDB_2019 0x142a7acb0: bShowHUDMessages. One definition, two functions: its dynamic initializer 0x142a7acb0 and its atexit
// destructor 0x142bc96a0.
SettingT<INISettingCollection> bShowHUDMessages("bShowHUDMessages:Interface", true);
}   // namespace f4m_142bc96a0
