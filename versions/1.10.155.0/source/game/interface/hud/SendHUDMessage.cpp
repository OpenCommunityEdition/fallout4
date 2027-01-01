#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include "NiPoint3.h"

// @f4 0x140ae1fe0
// SendHUDMessage::PushHudMode   sendhudmessage.cpp:210
namespace f4m_140ae1ff0 {
// src: reasoned name. The global the request goes to.
struct HandleQueueGlobal;
extern HandleQueueGlobal HUDCRC32_HDT_SET_MODE;  // the queue

// src: reasoned name. A 64-bit handle.
struct QueuedHandle {
    uint64_t value;  // 00
};

const QueuedHandle* HUDMode_QInvalid();  // the empty handle
void GenerateHUDMessage(HandleQueueGlobal* queue, bool add, QueuedHandle* handle);  // queues the request

// src: reasoned name (one instance of a template). Queues an add request for the handle unless it is empty.
void SendHUDMessage_PushHudMode(QueuedHandle* handle)
{
    if (handle->value != HUDMode_QInvalid()->value) {
        GenerateHUDMessage(&HUDCRC32_HDT_SET_MODE, true, handle);
    }
}
}   // namespace f4m_140ae1ff0

// @f4 0x140ae2020
// SendHUDMessage::PopHudMode   sendhudmessage.cpp:217
namespace f4m_140ae2030 {
// src: reasoned name. The global the request goes to.
struct HandleQueueGlobal;
extern HandleQueueGlobal HUDCRC32_HDT_SET_MODE;  // the queue

// src: reasoned name. A 64-bit handle.
struct QueuedHandle {
    uint64_t value;  // 00
};

const QueuedHandle* HUDMode_QInvalid();  // the empty handle
void GenerateHUDMessage(HandleQueueGlobal* queue, bool add, QueuedHandle* handle);  // queues the request

// src: reasoned name (one instance of a template). Queues a remove request for the handle unless it is empty.
void SendHUDMessage_PopHudMode(QueuedHandle* handle)
{
    if (handle->value != HUDMode_QInvalid()->value) {
        GenerateHUDMessage(&HUDCRC32_HDT_SET_MODE, false, handle);
    }
}
}   // namespace f4m_140ae2030

// @f4 0x140ae2060
// SendHUDMessage::SetHUDMode   sendhudmessage.cpp:235
namespace f4m_140ae2070 {
extern "C" void* HUDMode_QInvalid();
extern "C" void GenerateHUDMessage(void* a, uint8_t b, void* c);
extern "C" char HUDCRC32_HDT_SET_MODE;

extern "C" void SendHUDMessage_SetHUDMode(void* self, uint8_t flag)
{
    void* p = HUDMode_QInvalid();
    void* v = *reinterpret_cast<void**>(p);
    if (*reinterpret_cast<void**>(self) != v) {
        GenerateHUDMessage(&HUDCRC32_HDT_SET_MODE, flag, self);
    }
}
}   // namespace f4m_140ae2070

// @f4 0x140ae20b0
// SendHUDMessage::OnPlayerReloaded   sendhudmessage.cpp:387
namespace f4m_140ae20c0 {
class PlayerWeaponReloadEvent
{
public:
    PlayerWeaponReloadEvent(bool abStarted, bool abSuccess) throw() : bStarted(abStarted), bSuccess(abSuccess) {}

    bool bStarted;
    bool bSuccess;
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

class BSTGlobalEvent
{
public:
    template <class Event>
    class EventSource
    {
    public:
        EventSource(void* owner) throw();
        static void* operator new(size_t, void* p) throw() { return p; }

        char pad[0x10];
        BSTEventSource<Event> source;       // 0x10
    };
};

typedef BSTGlobalEvent::EventSource<PlayerWeaponReloadEvent> ReloadSource_140ae20c0;

extern ReloadSource_140ae20c0* DAT_145a60570;
extern char DAT_145a606f0[];
extern char* DAT_1458cec18;

namespace SendHUDMessage
{
    void OnPlayerReloaded();
}

// src: PC_PDB_2019 0x140ae20c0
void SendHUDMessage::OnPlayerReloaded()
{
    PlayerWeaponReloadEvent kEvent(true, true);
    ReloadSource_140ae20c0* reg = DAT_145a60570;
    if (!reg)
    {
        reg = new (DAT_145a606f0) ReloadSource_140ae20c0(DAT_1458cec18 + 0x10);
        DAT_145a60570 = reg;
    }
    reg->source.Notify(kEvent);
}
}   // namespace f4m_140ae20c0

// @f4 0x140ae2100
// SendHUDMessage::OnPlayerSetWeaponState   sendhudmessage.cpp:392
namespace f4m_140ae2110 {
extern "C" void* pPlayer;
extern "C" void* DAT_145a60590;
extern "C" void* DAT_1458cec18;
extern "C" char DAT_145a608b0;
extern "C" void* BSTGlobalEvent_EventSource_ctor(void* a, void* b);
extern "C" void BSTEventSource_Notify(void* a, void* b);

struct Cls_140ae2110 {
    uint8_t unk00[0x134];
    uint32_t f134;
};

extern "C" void SendHUDMessage_OnPlayerSetWeaponState()
{
    Cls_140ae2110* p = static_cast<Cls_140ae2110*>(pPlayer);
    uint32_t v = (p->f134 >> 1) & 7;
    void* q = DAT_145a60590;
    struct {
        uint32_t value;
        uint8_t flag;
    } local;
    local.flag = 1;
    local.value = v;
    if (q == nullptr) {
        q = BSTGlobalEvent_EventSource_ctor(&DAT_145a608b0, (uint8_t*)DAT_1458cec18 + 0x10);
        DAT_145a60590 = q;
    }
    BSTEventSource_Notify((uint8_t*)q + 0x10, &local);
}
}   // namespace f4m_140ae2110

// @f4 0x140ae2170
// SendHUDMessage::AutoVanityMode   sendhudmessage.cpp:198
namespace f4m_140ae2180 {
extern uint8_t HUDCRC32_HDT_SET_MODE[];

void** HUDMode_QAutoVanity(); // current
void** HUDMode_QInvalid(); // previous
void   GenerateHUDMessage(void* manager, bool flag, void** current);

// Notifies the manager when the current value changed.
void SendHUDMessage_AutoVanityMode(bool flag)
{
    void** current = HUDMode_QAutoVanity();
    if (*current != *HUDMode_QInvalid())
    {
        GenerateHUDMessage(HUDCRC32_HDT_SET_MODE, flag, current);
    }
}
}   // namespace f4m_140ae2180

// @f4 0x140ae21c0
// SendHUDMessage::SendFlashMeterMessage   sendhudmessage.cpp:306
namespace f4m_140ae21d0 {
// src: reasoned name. The global the request goes to.
struct RequestQueueGlobal;
extern RequestQueueGlobal HUDCRC32_HDT_FLASH_METER;  // the queue

// src: reasoned name. An object with a 32-bit id at +0x14.
struct IdHolder14 {
    char unk00[0x14];
    uint32_t id;  // 14
};

void GenerateHUDMessage_2(RequestQueueGlobal* queue, bool add, void* extra, uint32_t id);  // queues the request

// src: reasoned name (a forwarder). Queues an add request for the holder's id.
void SendHUDMessage_SendFlashMeterMessage(IdHolder14* holder)
{
    GenerateHUDMessage_2(&HUDCRC32_HDT_FLASH_METER, true, 0, holder->id);
}
}   // namespace f4m_140ae21d0

// @f4 0x140ae21e0
// SendHUDMessage::DisplayQuestStarted   sendhudmessage.cpp:335
namespace f4m_140ae21f0 {
class BSFixedStringCS
{
public:
    void* data;
};

class TESQuest;
class HUDNotificationEvent;
class BSTGlobalEventEventSourceHUDNotificationEvent;
class BSTEventSourceHUDNotificationEvent;

extern "C" HUDNotificationEvent* HUDNotificationEvent_ctor(HUDNotificationEvent* event, const BSFixedString& name, TESQuest& quest);
extern "C" BSTGlobalEventEventSourceHUDNotificationEvent* BSTGlobalEvent_EventSource_ctor_2(BSTGlobalEventEventSourceHUDNotificationEvent* source, void* owner);
extern "C" void BSTEventSource_Notify_2(BSTEventSourceHUDNotificationEvent* source, const HUDNotificationEvent* event);
extern "C" void BSFixedString_dtor(BSFixedString* str);
extern "C" void BSFixedStringCS_dtor(BSFixedStringCS* str);

extern BSFixedString HUDCRC32_HDT_QUEST_ADDED;
extern BSTGlobalEventEventSourceHUDNotificationEvent DAT_145a64cc0;
extern void* DAT_1458cec18;
extern BSTGlobalEventEventSourceHUDNotificationEvent* DAT_145a64bf0;

class HUDNotificationEvent
{
public:
    BSFixedString name;
    BSFixedStringCS text;
    uint8_t pad18[0x2C];
    bool valid;
};

class SendHUDMessage
{
public:
    static void DisplayQuestStarted(TESQuest& arQuest);
};

// src: PC_PDB_2019 0x140ae21f0
void SendHUDMessage::DisplayQuestStarted(TESQuest& arQuest)
{
    HUDNotificationEvent event;
    HUDNotificationEvent* result = HUDNotificationEvent_ctor(&event, HUDCRC32_HDT_QUEST_ADDED, arQuest);
    if (!result->valid) {
        BSTGlobalEventEventSourceHUDNotificationEvent* source = DAT_145a64bf0;
        if (!source) {
            source = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a64cc0, static_cast<uint8_t*>(DAT_1458cec18) + 0x10);
            DAT_145a64bf0 = source;
        }
        BSTEventSource_Notify_2(reinterpret_cast<BSTEventSourceHUDNotificationEvent*>(reinterpret_cast<uint8_t*>(source) + 0x10), result);
    }
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(&event) + 0x38) = 0;
    BSFixedStringCS_dtor(reinterpret_cast<BSFixedStringCS*>(reinterpret_cast<uint8_t*>(&event) + 8));
    BSFixedString_dtor(&event.name);
}
}   // namespace f4m_140ae21f0

// @f4 0x140ae2260
// SendHUDMessage::DisplayQuestFailed   sendhudmessage.cpp:343
namespace f4m_140ae2270 {
extern "C" void* HUDCRC32_HDT_QUEST_FAILED;
extern "C" void* DAT_145a64bf0;
extern "C" void* DAT_1458cec18;
extern "C" char DAT_145a64cc0;
extern "C" void* HUDNotificationEvent_ctor(void* self, void* a, void* b);
extern "C" void* BSTGlobalEvent_EventSource_ctor_2(void* self, void* a);
extern "C" void BSTEventSource_Notify_2(void* self, void* a);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);

extern "C" void SendHUDMessage_DisplayQuestFailed(void* a)
{
    uint8_t buf[0x38];
    void* r = HUDNotificationEvent_ctor(buf, &HUDCRC32_HDT_QUEST_FAILED, a);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r) + 0x3C) == 0) {
        void* p = DAT_145a64bf0;
        if (p == nullptr) {
            p = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a64cc0, reinterpret_cast<uint8_t*>(DAT_1458cec18) + 0x10);
            DAT_145a64bf0 = p;
        }
        BSTEventSource_Notify_2(reinterpret_cast<uint8_t*>(p) + 0x10, r);
    }
    buf[0x38] = 0;
    BSFixedStringCS_dtor(buf + 8);
    BSFixedString_dtor(buf);
}
}   // namespace f4m_140ae2270

// @f4 0x140ae22e0
// SendHUDMessage::DisplayQuestComplete   sendhudmessage.cpp:352
namespace f4m_140ae22f0 {
// The event record built on the stack by the constructor below (0x40 bytes).
// src: reasoned name
struct TempEvent {
    void* m_name;       // +0x00  interned string
    void* m_owner;      // +0x08  reference-counted string
    void* m_arg;        // +0x10
    void* m_field18;    // +0x18
    void* m_field20;    // +0x20
    uint32_t m_data[4]; // +0x28
    uint8_t m_enabled;  // +0x38
    uint8_t m_pad39[3];
    uint8_t m_ready;    // +0x3c
};

// Builds the event record at `self` and returns it.  src: reasoned name
extern "C" void* HUDNotificationEvent_ctor_2(void* self, void* a, const void* b);

// Lazily builds the global event source.  src: reasoned name
extern "C" void* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* manager);

// Adds the event to the source's pending list.  src: reasoned name
extern "C" void BSTEventSource_Notify_2(void* list, void* event);

// Destroys a reference-counted string.  src: reasoned name
extern "C" void BSFixedStringCS_dtor(void* string);

// Destroys an interned string.  src: reasoned name
extern "C" void BSFixedString_dtor(void* string);

// Cached global event source.  src: reasoned name
extern "C" void* DAT_145a64bf0;
// Static storage of the global event source.  src: reasoned name
extern "C" char DAT_145a64cc0[];
// The engine's event manager.  src: reasoned name
extern "C" char* DAT_1458cec18;

// Builds the event record and queues it on the global source unless the record
// says it is not ready.  src: reasoned name
void QueueEvent(void* a, const void* b)
{
    TempEvent event;
    TempEvent* ev = (TempEvent*)HUDNotificationEvent_ctor_2(&event, a, b);

    if (!ev->m_ready) {
        void* source = DAT_145a64bf0;
        if (source == NULL) {
            source = BSTGlobalEvent_EventSource_ctor_2(DAT_145a64cc0, DAT_1458cec18 + 0x10);
            DAT_145a64bf0 = source;
        }
        BSTEventSource_Notify_2((char*)source + 0x10, ev);
    }

    event.m_enabled = 0;
    BSFixedStringCS_dtor(&event.m_owner);
    BSFixedString_dtor(&event);
}
}   // namespace f4m_140ae22f0

// @f4 0x140ae2360
// SendHUDMessage::DisplayObjectiveStarted   sendhudmessage.cpp:360
namespace f4m_140ae2370 {
extern "C" void* HUDCRC32_HDT_OBJECTIVE_ADDED;
extern "C" void* DAT_145a64bf0;
extern "C" void* DAT_1458cec18;
extern "C" char DAT_145a64cc0;
extern "C" void* HUDNotificationEvent_ctor_3(void* self, void* a, void* b);
extern "C" void* BSTGlobalEvent_EventSource_ctor_2(void* self, void* a);
extern "C" void BSTEventSource_Notify_2(void* self, void* a);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);

extern "C" void SendHUDMessage_DisplayObjectiveStarted(void* a)
{
    uint8_t buf[0x38];
    void* r = HUDNotificationEvent_ctor_3(buf, &HUDCRC32_HDT_OBJECTIVE_ADDED, a);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r) + 0x3C) == 0) {
        void* p = DAT_145a64bf0;
        if (p == nullptr) {
            p = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a64cc0, reinterpret_cast<uint8_t*>(DAT_1458cec18) + 0x10);
            DAT_145a64bf0 = p;
        }
        BSTEventSource_Notify_2(reinterpret_cast<uint8_t*>(p) + 0x10, r);
    }
    buf[0x38] = 0;
    BSFixedStringCS_dtor(buf + 8);
    BSFixedString_dtor(buf);
}
}   // namespace f4m_140ae2370

// @f4 0x140ae23e0
// SendHUDMessage::DisplayObjectiveFailed   sendhudmessage.cpp:367
namespace f4m_140ae23f0 {
extern "C" void* HUDCRC32_HDT_OBJECTIVE_FAILED;
extern "C" void* DAT_145a64bf0;
extern "C" void* DAT_1458cec18;
extern "C" char DAT_145a64cc0;
extern "C" void* HUDNotificationEvent_ctor_3(void* self, void* a, void* b);
extern "C" void* BSTGlobalEvent_EventSource_ctor_2(void* self, void* a);
extern "C" void BSTEventSource_Notify_2(void* self, void* a);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);

extern "C" void SendHUDMessage_DisplayObjectiveFailed(void* a)
{
    uint8_t buf[0x38];
    void* r = HUDNotificationEvent_ctor_3(buf, &HUDCRC32_HDT_OBJECTIVE_FAILED, a);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r) + 0x3C) == 0) {
        void* p = DAT_145a64bf0;
        if (p == nullptr) {
            p = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a64cc0, reinterpret_cast<uint8_t*>(DAT_1458cec18) + 0x10);
            DAT_145a64bf0 = p;
        }
        BSTEventSource_Notify_2(reinterpret_cast<uint8_t*>(p) + 0x10, r);
    }
    buf[0x38] = 0;
    BSFixedStringCS_dtor(buf + 8);
    BSFixedString_dtor(buf);
}
}   // namespace f4m_140ae23f0

// @f4 0x140ae2460
// SendHUDMessage::DisplayObjectiveComplete   sendhudmessage.cpp:374
namespace f4m_140ae2470 {
// The event record built on the stack by the constructor below (0x40 bytes).
// src: reasoned name
struct TempEvent {
    void* m_name;       // +0x00  interned string
    void* m_owner;      // +0x08  reference-counted string
    void* m_arg;        // +0x10
    void* m_field18;    // +0x18
    void* m_field20;    // +0x20
    uint32_t m_data[4]; // +0x28
    uint8_t m_enabled;  // +0x38
    uint8_t m_pad39[3];
    uint8_t m_ready;    // +0x3c
};

// The global event source that receives built events.  src: reasoned name
struct EventSource {
    uint8_t m_pad00[0x10];      // +0x00
    void* m_pPendingList;       // +0x10
};

// Builds the event record at `self` and returns it.  src: reasoned name
extern "C" void* HUDNotificationEvent_ctor_3(void* self, const void* a, void* b);

// Lazily builds the global event source.  src: reasoned name
extern "C" EventSource* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* manager);

// Adds the event to the source's pending list.  src: reasoned name
extern "C" void BSTEventSource_Notify_2(void* list, void* event);

// Destroys a reference-counted string.  src: reasoned name
extern "C" void BSFixedStringCS_dtor(void* string);

// Destroys an interned string.  src: reasoned name
extern "C" void BSFixedString_dtor(void* string);

// Cached global event source.  src: reasoned name
extern "C" EventSource* DAT_145a64bf0;
// Static storage of the global event source.  src: reasoned name
extern "C" char DAT_145a64cc0[];
// The engine's event manager.  src: reasoned name
extern "C" char* DAT_1458cec18;
// Name of the event this helper queues.  src: reasoned name
extern "C" char HUDCRC32_HDT_OBJECTIVE_COMPLETED[];

// Builds the event record and queues it on the global source unless the record
// says it is not ready.  src: reasoned name
void SendHUDMessage_DisplayObjectiveComplete(void* self)
{
    TempEvent event;
    TempEvent* ev = (TempEvent*)HUDNotificationEvent_ctor_3(&event, HUDCRC32_HDT_OBJECTIVE_COMPLETED, self);

    if (!ev->m_ready) {
        EventSource* source = DAT_145a64bf0;
        if (source == NULL) {
            source = BSTGlobalEvent_EventSource_ctor_2(DAT_145a64cc0, DAT_1458cec18 + 0x10);
            DAT_145a64bf0 = source;
        }
        BSTEventSource_Notify_2(&source->m_pPendingList, ev);
    }

    event.m_enabled = 0;
    BSFixedStringCS_dtor(&event.m_owner);
    BSFixedString_dtor(&event);
}
}   // namespace f4m_140ae2470

// @f4 0x140ae24e0
// SendHUDMessage::ShowDiscoveryNotification   sendhudmessage.cpp:382
namespace f4m_140ae24f0 {
extern "C" void* HUDNotificationEvent_ctor_4(void* out, void* a2, void* a3);
extern "C" void* BSTGlobalEvent_EventSource_ctor_2(void* self, void* a2);
extern "C" void BSTEventSource_Notify_2(void* self, void* a2);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_145a64bf0;
extern "C" void* DAT_1458cec18;
extern "C" uint8_t DAT_145a64cc0;

extern "C" void SendHUDMessage_ShowDiscoveryNotification(void* a1, void* a2)
{
    uint8_t buf[0x40];
    void* result = HUDNotificationEvent_ctor_4(buf, a1, a2);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x3C) == 0) {
        void* global = DAT_145a64bf0;
        if (global == nullptr) {
            global = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a64cc0, reinterpret_cast<uint8_t*>(DAT_1458cec18) + 0x10);
            DAT_145a64bf0 = global;
        }
        BSTEventSource_Notify_2(reinterpret_cast<uint8_t*>(global) + 0x10, result);
    }
    reinterpret_cast<uint8_t*>(buf)[0x38] = 0;
    BSFixedStringCS_dtor(buf + 8);
    BSFixedString_dtor(buf);
}
}   // namespace f4m_140ae24f0

// @f4 0x140ae2560
// SendHUDMessage::SetInsideMemoryHUDMode   sendhudmessage.cpp:280
namespace f4m_140ae2570 {
struct HUDMode;
HUDMode* HUDMode_QInsideMemory();
HUDMode* HUDMode_QInvalid();
void GenerateHUDMessage(void* aGlobal, bool aInsideMemory, HUDMode* aMode);

extern unsigned char HUDCRC32_HDT_SET_MODE;

struct HUDFlags {
    bool insideMemory : 1;
};
struct HUDState {
    char unk000[0xdfc];
    HUDFlags flags;
    void SetInsideMemory(bool a) { flags.insideMemory = a; }
};
extern HUDState* pPlayer;

namespace SendHUDMessage {
// src: PC_PDB_2019 0x140ae2570
void SetInsideMemoryHUDMode(bool aInsideMemory)
{
    pPlayer->SetInsideMemory(aInsideMemory);
    HUDMode* mode = HUDMode_QInsideMemory();
    HUDMode* invalid = HUDMode_QInvalid();
    if (*reinterpret_cast<void* const*>(mode) != *reinterpret_cast<void* const*>(invalid)) {
        GenerateHUDMessage(&HUDCRC32_HDT_SET_MODE, aInsideMemory, mode);
    }
}
}
}   // namespace f4m_140ae2570

// @f4 0x140ae25c0
// SendHUDMessage::SetCharGenHUDMode   sendhudmessage.cpp:288
namespace f4m_140ae25d0 {
extern "C" void* nsHUDModes_GetCharGenHUDMode(int index);
extern "C" void* HUDMode_QInvalid();
extern "C" void GenerateHUDMessage(void* a, bool b, void* c);
extern "C" void* pPlayer;
extern "C" uint8_t HUDCRC32_HDT_SET_MODE;

extern "C" void SendHUDMessage_SetCharGenHUDMode(int index)
{
    uint8_t* base = static_cast<uint8_t*>(pPlayer);
    *reinterpret_cast<int*>(base + 0xdf8) = index;

    void* p1 = nsHUDModes_GetCharGenHUDMode(1);
    void* q1 = HUDMode_QInvalid();
    if (*reinterpret_cast<void**>(p1) != *reinterpret_cast<void**>(q1)) {
        GenerateHUDMessage(&HUDCRC32_HDT_SET_MODE, index == 1, p1);
    }

    void* p2 = nsHUDModes_GetCharGenHUDMode(2);
    void* q2 = HUDMode_QInvalid();
    if (*reinterpret_cast<void**>(p2) != *reinterpret_cast<void**>(q2)) {
        GenerateHUDMessage(&HUDCRC32_HDT_SET_MODE, index == 2, p2);
    }

    void* p3 = nsHUDModes_GetCharGenHUDMode(3);
    void* q3 = HUDMode_QInvalid();
    if (*reinterpret_cast<void**>(p3) != *reinterpret_cast<void**>(q3)) {
        GenerateHUDMessage(&HUDCRC32_HDT_SET_MODE, index == 3, p3);
    }
}
}   // namespace f4m_140ae25d0

// @f4 0x140ae2680
// SendHUDMessage::SetPowerArmorMode   sendhudmessage.cpp:273
namespace f4m_140ae2690 {
extern "C" void* HUDMode_QPowerArmor();
extern "C" void* HUDMode_QInvalid();
extern "C" void GenerateHUDMessage(void* a, uint8_t b, void* c);
extern "C" void* HUDCRC32_HDT_SET_MODE;

extern "C" void SendHUDMessage_SetPowerArmorMode(uint8_t flag)
{
    void* rbx = HUDMode_QPowerArmor();
    void* rax = HUDMode_QInvalid();
    void* rdx = *reinterpret_cast<void**>(rax);
    if (*reinterpret_cast<void**>(rbx) != rdx) {
        GenerateHUDMessage(&HUDCRC32_HDT_SET_MODE, flag, rbx);
    }
}
}   // namespace f4m_140ae2690

// @f4 0x140ae26d0
// SendHUDMessage::ClearMessages   sendhudmessage.cpp:203
namespace f4m_140ae26e0 {
struct OwnerData_140ae26e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ManagedObject_140ae26e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct FlagState_140ae26e0 {
    bool flag;
};

extern ManagedObject_140ae26e0* DAT_145a61b68;
extern OwnerData_140ae26e0* DAT_1458cec18;
extern uint8_t DAT_145a61bc0;

ManagedObject_140ae26e0* BSTGlobalEvent_EventSource_ctor_3(const void* context, const void* data);
void BSTEventSource_Notify_3(const void* object, bool* flag);

void SendHUDMessage_ClearMessages()
{
    FlagState_140ae26e0 state = {};

    ManagedObject_140ae26e0* object = DAT_145a61b68;
    if (!object)
    {
        object = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a61bc0, &DAT_1458cec18->unk10);
        DAT_145a61b68 = object;
    }

    BSTEventSource_Notify_3(&object->unk10, &state.flag);
}
}   // namespace f4m_140ae26e0

// @f4 0x140ae2720
// SendHUDMessage::UpdateHUDOpacity   sendhudmessage.cpp:191
namespace f4m_140ae2730 {
extern unsigned char HUDCRC32_HDT_UPDATE_HUD_OPACITY[];
void GenerateHUDMessage_2(void*, int, int, int);

void SendHUDMessage_UpdateHUDOpacity()
{
    GenerateHUDMessage_2(HUDCRC32_HDT_UPDATE_HUD_OPACITY, 0, 0, 0);
}
}   // namespace f4m_140ae2730

// @f4 0x140ae2740
// HUDMenuUtils::InitializeMarkerDistances   sendhudmessage.cpp:266
namespace f4m_140ae2750 {
extern int DAT_143730358;
extern int DAT_143730340;
extern float HUDMarkerData_fMarkerRevealDistSqr;
extern float HUDMarkerData_fMarkerFullAlphaDistanceSqr;

void HUDMenuUtils_InitializeMarkerDistances()
{
    int a = DAT_143730358;
    a = a * a;
    HUDMarkerData_fMarkerRevealDistSqr = (float)a;
    int b = DAT_143730340;
    b = b * b;
    HUDMarkerData_fMarkerFullAlphaDistanceSqr = (float)b;
}
}   // namespace f4m_140ae2750

// @f4 0x140ae2780
// HUDMenuUtils::CacheWorldToScreenMatrix   sendhudmessage.cpp:246
namespace f4m_140ae2790 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

extern BSSpinLock HUDMenuUtils_slHUDCameraLock;
extern char HUDMenuUtils_CameraWorldToCam[0x40];
extern uint8_t HUDMenuUtils_bHaveCameraData;
extern uint32_t HUDMenuUtils_CameraPort;
extern uint32_t DAT_145a66b34;
extern uint32_t DAT_145a66b38;
extern uint32_t DAT_145a66b3c;

struct S_140ae2790 {
    uint64_t m_o00, m_o08, m_o10, m_o18, m_o20, m_o28, m_o30, m_o38;
    uint64_t m_o40, m_o48, m_o50, m_o58, m_o60, m_o68, m_o70, m_o78;
    uint64_t m_o80, m_o88, m_o90, m_o98, m_oa0, m_oa8, m_ob0, m_ob8;
    uint64_t m_oc0, m_oc8, m_od0, m_od8, m_oe0, m_oe8, m_of0, m_of8;
    uint64_t m_o100, m_o108, m_o110, m_o118;
    char m_o120[0x40];
    uint64_t m_o160, m_o168, m_o170, m_o178;
    uint32_t m_o180;
    uint32_t m_o184;
    uint32_t m_o188;
    uint32_t m_o18c;
    uint32_t m_o190;
};

void HUDMenuUtils_CacheWorldToScreenMatrix(S_140ae2790* a1) {
    if (!a1) {
        return;
    }
    HUDMenuUtils_slHUDCameraLock.Lock(0);
    memcpy_s(HUDMenuUtils_CameraWorldToCam, 0x40, a1->m_o120, 0x40);
    HUDMenuUtils_CameraPort = a1->m_o184;
    DAT_145a66b34 = a1->m_o188;
    DAT_145a66b38 = a1->m_o18c;
    DAT_145a66b3c = a1->m_o190;
    HUDMenuUtils_bHaveCameraData = 1;
    HUDMenuUtils_slHUDCameraLock.Unlock();
}
}   // namespace f4m_140ae2790

// @f4 0x140ae2830
// HUDMenuUtils::WorldPtToScreenPt3   sendhudmessage.cpp:257
namespace f4m_140ae2840 {
extern uint8_t HUDMenuUtils_bHaveCameraData;
extern BSSpinLock HUDMenuUtils_slHUDCameraLock;
extern uint8_t HUDMenuUtils_CameraWorldToCam;
extern uint8_t HUDMenuUtils_CameraPort;
extern float DAT_142c89518;

void NiCamera_WorldPtToScreenPt3(void* arg1, void* arg2, void* arg3, float* arg4, float* arg5, float* arg6, float arg7);

void HUDMenuUtils_WorldPtToScreenPt3(void* arg1, float* arg2)
{
    if (HUDMenuUtils_bHaveCameraData)
    {
        HUDMenuUtils_slHUDCameraLock.Lock(nullptr);
        NiCamera_WorldPtToScreenPt3(&HUDMenuUtils_CameraWorldToCam, &HUDMenuUtils_CameraPort, arg1, arg2, arg2 + 1, arg2 + 2, DAT_142c89518);
        HUDMenuUtils_slHUDCameraLock.Unlock();
    }
}
}   // namespace f4m_140ae2840

// @f4 0x140ae28f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ae2900 {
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
}   // namespace f4m_140ae2900

// @f4 0x140ae2940
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ae2950 {
// Control word of a model database entry. // src: PDB 1.10.155
struct ModelDBEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

extern unsigned __int64 DAT_1458cd0a0;

extern "C" void BSResource_EntryDBBase_ForceLoadEntry(void* aDatabase, ModelDBEntry* aEntry);

// Force-loads the model entry when its control word is in the pending state.
// src: PDB 1.10.155 (<lambda_4b8419320259b2f2cc53891aa22d910e>::operator())
char lambda_4b841932_op_call(void* aHandle, ModelDBEntry** aEntryPtr)
{
    (void)aHandle;
    ModelDBEntry* entry = *aEntryPtr;
    unsigned __int64 databasePtr = DAT_1458cd0a0;
    uint32_t state = entry->Ctrl & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry((void*)(databasePtr + 0x100), entry);
        (void)entry->Ctrl;
    }
    return 1;
}
}   // namespace f4m_140ae2950

// @f4 0x140ae2990
// nsHUDNotifications::IsQuestNotification   sendhudmessage.cpp:474
namespace f4m_140ae29a0 {
struct FixedString {
    const char* text;
};

extern FixedString HUDCRC32_HDT_QUEST_ADDED;
extern FixedString HUDCRC32_HDT_QUEST_COMPLETED;
extern FixedString HUDCRC32_HDT_QUEST_FAILED;

bool nsHUDNotifications_IsQuestNotification(const FixedString& name)
{
    const char* text = name.text;
    return text == HUDCRC32_HDT_QUEST_ADDED.text ||
           text == HUDCRC32_HDT_QUEST_COMPLETED.text ||
           text == HUDCRC32_HDT_QUEST_FAILED.text;
}
}   // namespace f4m_140ae29a0

// @f4 0x140ae29c0
// nsHUDNotifications::IsObjectiveNotification   sendhudmessage.cpp:480
namespace f4m_140ae29d0 {
extern void* HUDCRC32_HDT_OBJECTIVE_ADDED;  // a wanted kind
extern void* HUDCRC32_HDT_OBJECTIVE_COMPLETED;  // a wanted kind
extern void* HUDCRC32_HDT_OBJECTIVE_FAILED;  // a wanted kind

// src: reasoned name. Whether the held kind is one of the three wanted kinds.
bool nsHUDNotifications_IsObjectiveNotification(void* const* kind)
{
    void* value = *kind;
    if (value == HUDCRC32_HDT_OBJECTIVE_ADDED || value == HUDCRC32_HDT_OBJECTIVE_COMPLETED || value == HUDCRC32_HDT_OBJECTIVE_FAILED) {
        return true;
    }
    return false;
}
}   // namespace f4m_140ae29d0

// @f4 0x140ae29f0
// nsHUDNotifications::IsLocationDiscoveredNotification   sendhudmessage.cpp:487
namespace f4m_140ae2a00 {
extern void *HUDCRC32_HDT_LOCATION_DISCOVERED;

bool nsHUDNotifications_IsLocationDiscoveredNotification(const void *object) {
  return *reinterpret_cast<void *const *>(object) == HUDCRC32_HDT_LOCATION_DISCOVERED;
}
}   // namespace f4m_140ae2a00

// @f4 0x140ae2a10
// SendHUDMessage::RefreshMeters   sendhudmessage.cpp:163
namespace f4m_140ae2a20 {
extern unsigned char HUDCRC32_HDT_REFRESH_METERS[];
void GenerateHUDMessage_2(void*, int, int, int);

void SendHUDMessage_RefreshMeters()
{
    GenerateHUDMessage_2(HUDCRC32_HDT_REFRESH_METERS, 0, 0, 0);
}
}   // namespace f4m_140ae2a20

// @f4 0x140ae2a30
// SendHUDMessage::ShowHitIndicator   sendhudmessage.cpp:185
namespace f4m_140ae2a40 {
extern unsigned char HUDCRC32_HDT_SHOW_HIT_MARKER[];
void GenerateHUDMessage_2(void*, int, int, int);

void SendHUDMessage_ShowHitIndicator()
{
    GenerateHUDMessage_2(HUDCRC32_HDT_SHOW_HIT_MARKER, 0, 0, 0);
}
}   // namespace f4m_140ae2a40

// @f4 0x140ae2a50
// SendHUDMessage::SetForceShowMeter   sendhudmessage.cpp:314
namespace f4m_140ae2a60 {
extern unsigned char HUDCRC32_HDT_SET_FORCE_SHOW_METER[];
void GenerateHUDMessage_2(void*, void*, int, int);

void SendHUDMessage_SetForceShowMeter(int apArg1, void* apArg2)
{
    GenerateHUDMessage_2(HUDCRC32_HDT_SET_FORCE_SHOW_METER, apArg2, 0, apArg1);
}
}   // namespace f4m_140ae2a60

// @f4 0x140ae2a70
// SendHUDMessage::ShowStealthMeter   sendhudmessage.cpp:404
namespace f4m_140ae2a80 {
extern char HUDCRC32_HDT_SHOW_STEALTH_METER[];
void GenerateHUDMessage_3(void*, unsigned int, unsigned __int64, float);

void SendHUDMessage_ShowStealthMeter(unsigned __int64 auiArg0, float afArg1, unsigned char auiArg2)
{
	GenerateHUDMessage_3(HUDCRC32_HDT_SHOW_STEALTH_METER, (unsigned char)auiArg2, auiArg0, afArg1);
}
}   // namespace f4m_140ae2a80

// @f4 0x140ae2a90
// SendHUDMessage::HideStealthMeter   sendhudmessage.cpp:409
namespace f4m_140ae2aa0 {
extern unsigned char HUDCRC32_HDT_HIDE_STEALTH_METER[];
void GenerateHUDMessage_2(void*, int, int, int);

void SendHUDMessage_HideStealthMeter()
{
    GenerateHUDMessage_2(HUDCRC32_HDT_HIDE_STEALTH_METER, 0, 0, 0);
}
}   // namespace f4m_140ae2aa0

// @f4 0x140ae2ab0
// SendHUDMessage::ShowLocationName   sendhudmessage.cpp:414
namespace f4m_140ae2ac0 {
class MessageQueue;

extern MessageQueue HUDCRC32_HDT_SHOW_LOCATION;  // the queue

void GenerateHUDMessage_2(MessageQueue* queue, bool flag, const char* text, void* extra);  // posts one message

// src: reasoned name. Posts a non-empty text to the queue.
void SendHUDMessage_ShowLocationName(const char* text)
{
    if (text && *text) {
        GenerateHUDMessage_2(&HUDCRC32_HDT_SHOW_LOCATION, true, text, 0);
    }
}
}   // namespace f4m_140ae2ac0

// @f4 0x140ae2ae0
// SendHUDMessage::ShowRadioMessage   sendhudmessage.cpp:467
namespace f4m_140ae2af0 {
extern "C" void* ShowHUDMessageEvent_ctor(void* self, void* a, uint32_t b, uint8_t c, uint8_t d, uint8_t e);
extern "C" void* BSTGlobalEvent_EventSource_ctor_4(void* self, void* a);
extern "C" void BSTEventSource_Notify_4(void* self, void* a);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_145a620d8;
extern "C" void* DAT_1458cec18;
extern "C" uint8_t DAT_145a62150;

extern "C" void SendHUDMessage_ShowRadioMessage(void* self)
{
    uint8_t buf[0x20];
    void* rbx = ShowHUDMessageEvent_ctor(buf, self, 0, 1, 0, 1);
    void* rax = DAT_145a620d8;
    if (rax == nullptr) {
        rax = BSTGlobalEvent_EventSource_ctor_4(&DAT_145a62150, reinterpret_cast<uint8_t*>(DAT_1458cec18) + 0x10);
        DAT_145a620d8 = rax;
    }
    BSTEventSource_Notify_4(reinterpret_cast<uint8_t*>(rax) + 0x10, rbx);
    BSFixedString_dtor(buf + 8);
    BSFixedString_dtor(buf);
}
}   // namespace f4m_140ae2af0

// @f4 0x140ae2b60
// SendHUDMessage::ShowPerkVaultBoyOnHUD   sendhudmessage.cpp:425
namespace f4m_140ae2b70 {
struct BSFixedStringRep {
    void* pData;
};

struct HUDPerkVaultBoyData {
    BSFixedStringRep swfName;
    void* soundForm;
    uint8_t pad28;
    uint8_t pad28_hi;
    uint8_t pad2A;
};

extern void* DAT_145a65370;
extern void* DAT_1458cec18;
extern uint8_t DAT_145a653a0[];

extern "C" void BSFixedString_ctor(void* str);
extern "C" void BSFixedString_dtor(void* str);
extern "C" void* BSFixedString_op_assign(void* str, const void* other);
extern "C" void* BSTGlobalEvent_EventSource_ctor_5(void* owner, void* arg);
extern "C" void BSTEventSource_Notify_5(void* source, const void* data);

struct SendHUDMessage {
    // src: PC_PDB_2019 0x140ae2b70
    static void ShowPerkVaultBoyOnHUD(const BSFixedStringRep& arPerkVaultBoySwfName, const void* apSoundForm);
};

void SendHUDMessage::ShowPerkVaultBoyOnHUD(const BSFixedStringRep& arPerkVaultBoySwfName, const void* apSoundForm)
{
    HUDPerkVaultBoyData perkVBData;
    BSFixedString_ctor(&perkVBData.swfName);
    perkVBData.soundForm = nullptr;
    perkVBData.pad28 = 0x0; perkVBData.pad28_hi = 0x0;
    perkVBData.pad2A = 0;
    BSFixedString_op_assign(&perkVBData.swfName, &arPerkVaultBoySwfName);
    void* source = DAT_145a65370;
    perkVBData.soundForm = (void*)apSoundForm;
    if (source == nullptr) {
        source = BSTGlobalEvent_EventSource_ctor_5(DAT_145a653a0, (uint8_t*)DAT_1458cec18 + 0x10);
        DAT_145a65370 = source;
    }
    BSTEventSource_Notify_5((uint8_t*)source + 0x10, &perkVBData);
    BSFixedString_dtor(&perkVBData.swfName);
}
}   // namespace f4m_140ae2b70

// @f4 0x140ae2ce0
// SendHUDMessage::ShowFatigueWarningOnHUD   sendhudmessage.cpp:451
namespace f4m_140ae2cf0 {
// The lazily created singleton.  src: reasoned name
extern "C" void* DAT_145a61330;

// The creation context.  src: reasoned name
extern "C" void* DAT_1458cec18;

// The creation lock.  src: reasoned name
extern "C" char DAT_145a61340;

// Creates the singleton.  src: reasoned name
extern "C" void* BSTGlobalEvent_EventSource_ctor_6(void* a1, void* a2);

// Applies the value.  src: reasoned name
extern "C" void BSTEventSource_Notify_6(void* a1, void* a2);

// Applies the value to the singleton.
// src: reasoned name
struct Flags
{
    unsigned char a;
    unsigned char b;
};

void SendHUDMessage_ShowFatigueWarningOnHUD()
{
    void* p = DAT_145a61330;
    Flags f;
    f.a = 1;
    f.b = 1;
    if (p == NULL)
    {
        p = BSTGlobalEvent_EventSource_ctor_6(&DAT_145a61340, (char*)DAT_1458cec18 + 0x10);
        DAT_145a61330 = p;
    }
    BSTEventSource_Notify_6((char*)p + 0x10, &f);
}
}   // namespace f4m_140ae2cf0

// @f4 0x140ae2d30
// <lambda_1ebe2d6e7938bca4d32d596bb8698358>::operator()   bgsbasealias.h:166
namespace f4m_140ae2d40 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t lambda_1ebe2d6e_op_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::lambda_1ebe2d6e_op_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_140ae2d40

// @f4 0x140ae2d60
// <lambda_1ebe2d6e7938bca4d32d596bb8698358>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140ae2d70 {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t lambda_1ebe2d6e(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace f4m_140ae2d70

// @f4 0x140ae3230
// `anonymous namespace'::SendNotificationEvent   sendhudmessage.cpp:321
namespace f4m_140ae3240 {
struct Request {
    char prefix[0x3c];
    bool disabled;
};

struct Context {
    char prefix[0x10];
    char data;
};

extern Context* DAT_1458cec18;
extern Context* DAT_145a64bf0;
extern Context DAT_145a64cc0;

Context* BSTGlobalEvent_EventSource_ctor_2(Context* object, void* context);
void BSTEventSource_Notify_2(void* state, Request* request);

void SendNotificationEvent_f(Request* request)
{
    if (!request->disabled) {
        Context* context = DAT_145a64bf0;
        if (!context) {
            context = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a64cc0, &DAT_1458cec18->data);
            DAT_145a64bf0 = context;
        }
        BSTEventSource_Notify_2(&context->data, request);
    }
}
}   // namespace f4m_140ae3240

// @f4 0x140ae32a0
// <lambda_33594da9db7843baa1fd7380d3f0c2bf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ae32b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_33594da9_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ae32b0

// @f4 0x140ae3320
// <lambda_7b1e95c9ccaf23f2721655cc3f4a93de>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ae3330 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7b1e95c9_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ae3330

// @f4 0x140ae33b0
// <lambda_960bdbf7dca380cf82469f6f91b13e13>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ae33c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_960bdbf7_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ae33c0

// @f4 0x140ae3400
// <lambda_960bdbf7dca380cf82469f6f91b13e13>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ae3410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_960bdbf7(ManagedObject* const& object)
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
}   // namespace f4m_140ae3410

// @f4 0x140ae3480
// <lambda_ce000c7587864e7552bea579e623de52>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ae3490 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ce000c75_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ae3490

// @f4 0x140ae34a0
// <lambda_ce000c7587864e7552bea579e623de52>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ae34b0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_ce000c75(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140ae34b0

// @f4 0x140ae3600
// UIMessageDataFactory::CreateT<HUDData>   iuimessagedata.h:32
namespace f4m_140ae3610 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 HUDData_ctor(unsigned __int64);

Object* UIMessageDataFactory_CreateT(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x50, 0, false);
	if (r1)
	{
	unsigned __int64 r2 = HUDData_ctor(r1);
	apThis->u0 = r2;
	return apThis;
	}
	apThis->u0 = 0;
	return apThis;
}
}   // namespace f4m_140ae3610

// @f4 0x140ae3670
// BSTGlobalEvent::Notify<ClearHUDMessagesEvent>   bstglobalevent.h:86
namespace f4m_140ae3680 {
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

extern Owner* DAT_145a61b68;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61bc0;
Owner* BSTGlobalEvent_EventSource_ctor_3(Pool* pool, Part* part);
void BSTEventSource_Notify_3(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify(Item* item)
{
    if (!DAT_145a61b68)
        DAT_145a61b68 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a61bc0, &DAT_1458cec18->part);
    BSTEventSource_Notify_3(&DAT_145a61b68->part, item);
}
}   // namespace f4m_140ae3680

// @f4 0x140ae36c0
// BSTGlobalEvent::Notify<HUDNotificationEvent>   bstglobalevent.h:86
namespace f4m_140ae36d0 {
struct Manager140ae36d0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ae36d0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ae36d0* DAT_145a64bf0;
extern Source140ae36d0* DAT_1458cec18;
extern char DAT_145a64cc0[];
Manager140ae36d0* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* source);
void BSTEventSource_Notify_2(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_2(void* item)
{
    Manager140ae36d0* manager = DAT_145a64bf0;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_2(DAT_145a64cc0, DAT_1458cec18->data);
        DAT_145a64bf0 = manager;
    }
    BSTEventSource_Notify_2(manager->items, item);
}
}   // namespace f4m_140ae36d0

// @f4 0x140ae3710
// BSTGlobalEvent::Notify<HUDPerkVaultBoyData>   bstglobalevent.h:86
namespace f4m_140ae3720 {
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

extern Owner* DAT_145a65370;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a653a0;
Owner* BSTGlobalEvent_EventSource_ctor_5(Pool* pool, Part* part);
void BSTEventSource_Notify_5(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_3(Item* item)
{
    if (!DAT_145a65370)
        DAT_145a65370 = BSTGlobalEvent_EventSource_ctor_5(&DAT_145a653a0, &DAT_1458cec18->part);
    BSTEventSource_Notify_5(&DAT_145a65370->part, item);
}
}   // namespace f4m_140ae3720

// @f4 0x140ae3760
// BSTGlobalEvent::Notify<ShowHUDMessageEvent>   bstglobalevent.h:86
namespace f4m_140ae3770 {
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

extern Owner* DAT_145a620d8;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a62150;
Owner* BSTGlobalEvent_EventSource_ctor_4(Pool* pool, Part* part);
void BSTEventSource_Notify_4(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_4(Item* item)
{
    if (!DAT_145a620d8)
        DAT_145a620d8 = BSTGlobalEvent_EventSource_ctor_4(&DAT_145a62150, &DAT_1458cec18->part);
    BSTEventSource_Notify_4(&DAT_145a620d8->part, item);
}
}   // namespace f4m_140ae3770

// @f4 0x140ae37b0
// BSTGlobalEvent::Notify<DisplayFatigueWarningEvent>   bstglobalevent.h:86
namespace f4m_140ae37c0 {
struct Manager140ae37c0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ae37c0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ae37c0* DAT_145a61330;
extern Source140ae37c0* DAT_1458cec18;
extern char DAT_145a61340[];
Manager140ae37c0* BSTGlobalEvent_EventSource_ctor_6(void* storage, void* source);
void BSTEventSource_Notify_6(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_5(void* item)
{
    Manager140ae37c0* manager = DAT_145a61330;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_6(DAT_145a61340, DAT_1458cec18->data);
        DAT_145a61330 = manager;
    }
    BSTEventSource_Notify_6(manager->items, item);
}
}   // namespace f4m_140ae37c0

// @f4 0x140ae3800
// BSTGlobalEvent::Notify<PlayerSetWeaponStateEvent>   bstglobalevent.h:86
namespace f4m_140ae3810 {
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

extern Owner* DAT_145a60590;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a608b0;
Owner* BSTGlobalEvent_EventSource_ctor(Pool* pool, Part* part);
void BSTEventSource_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_6(Item* item)
{
    if (!DAT_145a60590)
        DAT_145a60590 = BSTGlobalEvent_EventSource_ctor(&DAT_145a608b0, &DAT_1458cec18->part);
    BSTEventSource_Notify(&DAT_145a60590->part, item);
}
}   // namespace f4m_140ae3810

// @f4 0x140ae3850
// BSTGlobalEvent::Notify<PlayerWeaponReloadEvent>   bstglobalevent.h:86
namespace f4m_140ae3860 {
struct Manager140ae3860 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ae3860 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ae3860* DAT_145a60570;
extern Source140ae3860* DAT_1458cec18;
extern char DAT_145a606f0[];
Manager140ae3860* BSTGlobalEvent_EventSource_ctor_7(void* storage, void* source);
void BSTEventSource_Notify_7(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_7(void* item)
{
    Manager140ae3860* manager = DAT_145a60570;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_7(DAT_145a606f0, DAT_1458cec18->data);
        DAT_145a60570 = manager;
    }
    BSTEventSource_Notify_7(manager->items, item);
}
}   // namespace f4m_140ae3860

// @f4 0x140ae3a30
// HUDData::HUDData   uimessagedata.h:69
namespace f4m_140ae3a40 {
extern "C" void UIMessage_ctor(void* self);
extern "C" void BSFixedString_ctor_2(void* self, int value);
extern "C" void BSFixedStringCS_ctor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void* DAT_142d1a078;
extern "C" void* DAT_142d1a098;

struct HUDData_140ae3a40 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint8_t unk24[0x4];
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3c;
    uint8_t unk3d[0x3];
    uint64_t unk40;
    uint32_t unk48;
};

extern "C" HUDData_140ae3a40* HUDData_ctor(HUDData_140ae3a40* self)
{
    UIMessage_ctor(self);
    self->vtable = &DAT_142d1a078;
    BSFixedString_ctor_2(&self->unk18, 0);
    self->vtable = &DAT_142d1a098;
    self->unk20 = 1;
    BSFixedStringCS_ctor(&self->unk28);
    BSFixedString_ctor(&self->unk30);
    self->unk38 = 0;
    self->unk40 = 0;
    self->unk3c = 0;
    self->unk48 = 0;
    return self;
}
}   // namespace f4m_140ae3a40

// @f4 0x140ae3a90
// HUDDataBase::HUDDataBase   uimessagedata.h:53
namespace f4m_140ae3aa0 {
// The base of every HUD data object.  src: RTTI (UIMessage)
class UIMessage {
public:
    void* m_vtable;   // +0x00
    char m_data[0x10];  // +0x08
};

// HUDDataBase vtable.  src: RTTI
extern "C" void* DAT_142d1a078[];

void UIMessage_ctor(void* self) throw();
void BSFixedString_ctor_2(void* self, const char* text) throw();

// A message that carries a HUD data base.  src: RTTI (HUDDataBase)
class HUDDataBase : public UIMessage {
public:
    HUDDataBase(int32_t type);
private:
    char m_name[0x08];  // +0x18  BSFixedString
    int32_t m_type;     // +0x20
};

HUDDataBase::HUDDataBase(int32_t type)
{
    UIMessage_ctor(this);
    *(void**)this = DAT_142d1a078;
    BSFixedString_ctor_2(m_name, 0);
    m_type = type;
}
}   // namespace f4m_140ae3aa0

// @f4 0x140ae3ad0
// HUDPerkVaultBoyData::HUDPerkVaultBoyData   hudevents.h:180
namespace f4m_140ae3ae0 {
// HUDPerkVaultBoyData::HUDPerkVaultBoyData — src: PC_PDB_2019 0x140ae3ae0
struct S24 {
    void* SwfName;
    void* pSoundForm;
    bool VATSCritAppliedAnim;
    bool VATSCritFilledAnim;
    bool DialogueSpeechChallengeAnim;
};
void BSFixedString_ctor(S24* object);
S24* HUDPerkVaultBoyData_ctor(S24* object) {
    BSFixedString_ctor(object);
    object->pSoundForm = 0;
    object->VATSCritAppliedAnim = false;
    object->VATSCritFilledAnim = false;
    S24* result = object;
    result->DialogueSpeechChallengeAnim = false;
    return result;
}
}   // namespace f4m_140ae3ae0

// @f4 0x140ae3c40
// HUDData::~HUDData   uimessagedata.h:70
namespace f4m_140ae3c50 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void UIMessage_dtor(void* self);
extern "C" void* DAT_142d1a098;
extern "C" void* DAT_142c9c110;

extern "C" void HUDData_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142d1a098;
    BSFixedString_dtor(p + 0x30);
    BSFixedStringCS_dtor(p + 0x28);
    BSFixedString_dtor(p + 0x18);
    *reinterpret_cast<void**>(p) = &DAT_142c9c110;
    UIMessage_dtor(p);
}
}   // namespace f4m_140ae3c50

// @f4 0x140ae3c90
// HUDDataBase::~HUDDataBase
namespace f4m_140ae3ca0 {
extern "C" {
    void BSFixedString_dtor(void* param);
    void UIMessage_dtor(void* param);
}

extern "C" {
    const void* DAT_142c9c110[];
}

void HUDDataBase_dtor(void* param) {
    BSFixedString_dtor((uint8_t*)param + 0x18);
    *(const void**)param = DAT_142c9c110;
    UIMessage_dtor(param);
}
}   // namespace f4m_140ae3ca0

// @f4 0x140ae3e80
// HUDData::`scalar deleting destructor'
namespace f4m_140ae3e90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned char m30; // +0x30
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c9c110[];
extern unsigned char DAT_142d1a098[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSFixedStringCS_dtor(void*);
void* UIMessage_dtor(void*);

void* HUDData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d1a098;
    BSFixedString_dtor(&apArg1->m30);
    BSFixedStringCS_dtor(&apArg1->m28);
    BSFixedString_dtor(&apArg1->m18);
    apArg1->m0 = DAT_142c9c110;
    UIMessage_dtor(apArg1);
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
}   // namespace f4m_140ae3e90

// @f4 0x140ae3f10
// HUDDataBase::`scalar deleting destructor'
namespace f4m_140ae3f20 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void UIMessage_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c9c110;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* HUDDataBase_scalar_deleting_destructor(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSFixedString_dtor(p + 0x18);
    *reinterpret_cast<void**>(p) = &DAT_142c9c110;
    UIMessage_dtor(p);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, p, false);
    }
    return p;
}
}   // namespace f4m_140ae3f20

// @f4 0x140ae3fa0
// BSTEventSource<ClearHUDMessagesEvent>::Notify   bstevent.h:207
namespace f4m_140ae3fb0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ae3fb0Functor {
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
        Unknown140ae3fb0Functor functor;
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

class UnknownEvent140ae3fb0;
class Unknown140ae3fb0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ae3fb0 {
public:
    virtual ~UnknownSink140ae3fb0();
    virtual int ProcessEvent(const UnknownEvent140ae3fb0* event, Unknown140ae3fb0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ae3fb0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ae3fb0*> sinks;
    BSTArray<UnknownSink140ae3fb0*> pendingRegisters;
    BSTArray<UnknownSink140ae3fb0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140ae3fb0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ae3fb0::BSTEventSource_Notify_3(const UnknownEvent140ae3fb0* event)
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
}   // namespace f4m_140ae3fb0

// @f4 0x140ae42a0
// BSTEventSource<HUDNotificationEvent>::Notify   bstevent.h:207
namespace f4m_140ae42b0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ae42b0Functor {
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
        Unknown140ae42b0Functor functor;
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

class UnknownEvent140ae42b0;
class Unknown140ae42b0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ae42b0 {
public:
    virtual ~UnknownSink140ae42b0();
    virtual int ProcessEvent(const UnknownEvent140ae42b0* event, Unknown140ae42b0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ae42b0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ae42b0*> sinks;
    BSTArray<UnknownSink140ae42b0*> pendingRegisters;
    BSTArray<UnknownSink140ae42b0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140ae42b0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ae42b0::BSTEventSource_Notify_2(const UnknownEvent140ae42b0* event)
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
}   // namespace f4m_140ae42b0

// @f4 0x140ae45a0
// BSTEventSource<HUDPerkVaultBoyData>::Notify   bstevent.h:207
namespace f4m_140ae45b0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ae45b0Functor {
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
        Unknown140ae45b0Functor functor;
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

class UnknownEvent140ae45b0;
class Unknown140ae45b0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ae45b0 {
public:
    virtual ~UnknownSink140ae45b0();
    virtual int ProcessEvent(const UnknownEvent140ae45b0* event, Unknown140ae45b0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ae45b0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ae45b0*> sinks;
    BSTArray<UnknownSink140ae45b0*> pendingRegisters;
    BSTArray<UnknownSink140ae45b0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_5(const UnknownEvent140ae45b0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ae45b0::BSTEventSource_Notify_5(const UnknownEvent140ae45b0* event)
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
}   // namespace f4m_140ae45b0

// @f4 0x140ae48a0
// BSTEventSource<ShowHUDMessageEvent>::Notify   bstevent.h:207
namespace f4m_140ae48b0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ae48b0Functor {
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
        Unknown140ae48b0Functor functor;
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

class UnknownEvent140ae48b0;
class Unknown140ae48b0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ae48b0 {
public:
    virtual ~UnknownSink140ae48b0();
    virtual int ProcessEvent(const UnknownEvent140ae48b0* event, Unknown140ae48b0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ae48b0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ae48b0*> sinks;
    BSTArray<UnknownSink140ae48b0*> pendingRegisters;
    BSTArray<UnknownSink140ae48b0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_4(const UnknownEvent140ae48b0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ae48b0::BSTEventSource_Notify_4(const UnknownEvent140ae48b0* event)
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
}   // namespace f4m_140ae48b0

// @f4 0x140ae4ba0
// BSTEventSource<DisplayFatigueWarningEvent>::Notify   bstevent.h:207
namespace f4m_140ae4bb0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ae4bb0Functor {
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
        Unknown140ae4bb0Functor functor;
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

class UnknownEvent140ae4bb0;
class Unknown140ae4bb0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ae4bb0 {
public:
    virtual ~UnknownSink140ae4bb0();
    virtual int ProcessEvent(const UnknownEvent140ae4bb0* event, Unknown140ae4bb0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ae4bb0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ae4bb0*> sinks;
    BSTArray<UnknownSink140ae4bb0*> pendingRegisters;
    BSTArray<UnknownSink140ae4bb0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_6(const UnknownEvent140ae4bb0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ae4bb0::BSTEventSource_Notify_6(const UnknownEvent140ae4bb0* event)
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
}   // namespace f4m_140ae4bb0

// @f4 0x140ae4ea0
// BSTEventSource<PlayerSetWeaponStateEvent>::Notify   bstevent.h:207
namespace f4m_140ae4eb0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ae4eb0Functor {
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
        Unknown140ae4eb0Functor functor;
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

class UnknownEvent140ae4eb0;
class Unknown140ae4eb0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ae4eb0 {
public:
    virtual ~UnknownSink140ae4eb0();
    virtual int ProcessEvent(const UnknownEvent140ae4eb0* event, Unknown140ae4eb0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ae4eb0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ae4eb0*> sinks;
    BSTArray<UnknownSink140ae4eb0*> pendingRegisters;
    BSTArray<UnknownSink140ae4eb0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140ae4eb0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ae4eb0::BSTEventSource_Notify(const UnknownEvent140ae4eb0* event)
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
}   // namespace f4m_140ae4eb0

// @f4 0x140ae51a0
// BSTEventSource<PlayerWeaponReloadEvent>::Notify   bstevent.h:207
namespace f4m_140ae51b0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ae51b0Functor {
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
        Unknown140ae51b0Functor functor;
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

class UnknownEvent140ae51b0;
class Unknown140ae51b0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ae51b0 {
public:
    virtual ~UnknownSink140ae51b0();
    virtual int ProcessEvent(const UnknownEvent140ae51b0* event, Unknown140ae51b0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ae51b0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ae51b0*> sinks;
    BSTArray<UnknownSink140ae51b0*> pendingRegisters;
    BSTArray<UnknownSink140ae51b0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_7(const UnknownEvent140ae51b0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ae51b0::BSTEventSource_Notify_7(const UnknownEvent140ae51b0* event)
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
}   // namespace f4m_140ae51b0

// @f4 0x142a81df0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a81e00 {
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
}   // namespace f4m_142a81e00

// @f4 0x142a81e20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a81e30 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a81e30

// @f4 0x142a81e30
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a81e40 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a81e40()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a81e40

// @f4 0x142a81e80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a81e90 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a81e90

// @f4 0x142a81e90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a81ea0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a81ea0

// @f4 0x142a81ea0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a81eb0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a81eb0

// @f4 0x142a81eb0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a81ec0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a81ec0

// @f4 0x142a81ed0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a81ee0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a81ee0

// @f4 0x142a81ef0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a81f00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a81f00

// @f4 0x142a81f00
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a81f10 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a81f10

// @f4 0x142a81f20
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a81f30 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a81f30

// @f4 0x142a81f40
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a81f50 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a81f50

// @f4 0x142a81f60
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a81f70 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a81f70

// @f4 0x142a81f80
// HUDMenuUtils::`dynamic initializer for 'slHUDCameraLock''   sendhudmessage.cpp:62
namespace f4m_142a81f90 {
extern uint32_t DAT_145a66b0c;

void HUDMenuUtils_init_slHUDCameraLock()
{
    DAT_145a66b0c = 0;
}
}   // namespace f4m_142a81f90

// @f4 0x142a81f90
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a81fa0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a66b24;
extern float DAT_145a66b28;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a66b24 = fBS2HkScaleSC_f;
    DAT_145a66b28 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a81fa0

// @f4 0x142a81fc0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a81fd0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a66b14;
extern float DAT_145a66b18;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a66b14 = fHk2BSScaleSC;
    DAT_145a66b18 = fHk2BSScaleSC;
}
}   // namespace f4m_142a81fd0

// @f4 0x142bcb4b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcb4c0 {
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
void DestroyNiPtrArray_142bcb4c0() {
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
}   // namespace f4m_142bcb4c0

// @f4 0x142bcb510
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcb520 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcb520

// @f4 0x142bcb520
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcb530 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcb530

// @f4 0x142bcb530
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcb540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcb540
