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

// @f4 0x142a81f80
// HUDMenuUtils::`dynamic initializer for 'slHUDCameraLock''   sendhudmessage.cpp:62
namespace f4m_142a81f90 {
extern uint32_t DAT_145a66b0c;

void HUDMenuUtils_init_slHUDCameraLock()
{
    DAT_145a66b0c = 0;
}
}   // namespace f4m_142a81f90
