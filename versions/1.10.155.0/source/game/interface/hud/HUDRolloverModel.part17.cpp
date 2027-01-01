#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <atomic>
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include <type_traits>
#include <string.h>
#include "BSTArray.h"
#include <utility>
#include "MemoryManager.h"
#include "Actor.h"

// @f4 0x140ab6690
// HUDRolloverModel::UpdateHUDModel   hudrollovermodel.cpp:107
namespace f4m_140ab66a0 {
void BSSpinLock_Lock(BSSpinLock*, uint32_t);
struct SpinGuard {
    BSSpinLock* lock;
    SpinGuard(BSSpinLock& value) : lock(&value) { BSSpinLock_Lock(lock, 0); }
    ~SpinGuard() {
        if (lock) {
            unsigned count = lock->lockCount;
            long* depth = (long*)&lock->lockCount;
            unsigned remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(depth, remaining, count);
            } else {
                _InterlockedDecrement(depth);
            }
        }
    }
};

template <size_t ValueSize, size_t Gap>
struct EventSlot {
    char value[ValueSize];
    bool changed;
    char state[Gap - 1];
    BSSpinLock lock;
    bool Consume() {
        SpinGuard guard(lock);
        bool previous = changed;
        changed = false;
        return previous;
    }
};

struct HUDRolloverModel {
    char base[0x20];
    char rolloverData[0x288];
    EventSlot<10, 2> pickRef;
    char pickState[0x378 - 0x2bc];
    EventSlot<16, 8> extraData;
    EventSlot<10, 2> hudReinitialized;
    char reinitializeState[4];
    EventSlot<0x48, 8> viewCaster;
    EventSlot<0x20, 8> autoLoadDoor;
    EventSlot<16, 4> commandType;
    char commandState[4];
    EventSlot<16, 4> multiActivate;
    char activateState[4];
    EventSlot<10, 2> companionMenu;
    char companionState[4];
    EventSlot<16, 4> inventory;
    char inventoryState[4];
    EventSlot<10, 2> quickContainer;
    char containerState[4];
    EventSlot<10, 2> suppressed;
    char suppressedState[4];
    EventSlot<10, 2> pipboyActive;
};

struct PipboyLightEvent { bool enabled, hasValue; };
struct GlobalEvents { char base[16]; char sources; };
struct LightSource { char base[16]; char listeners; };
struct PlayerCharacter;
extern PlayerCharacter* pPlayer_f;
extern GlobalEvents* DAT_1458cec18;
extern LightSource* DAT_145a66340;
extern LightSource DAT_145a663b0;
void HUDQuickContainerDataModel_UpdateHUDModel(void*);
void HUDRolloverModel_DoUpdateActivatePrompt(HUDRolloverModel*);
void SendHUDMessage_OnPlayerSetWeaponState();
bool PlayerCharacter_IsPipboyLightOn(PlayerCharacter*);
LightSource* BSTGlobalEvent_EventSource_ctor(LightSource*, void*);
void BSTEventSource_Notify(void*, const PipboyLightEvent&);

// src: HUDRolloverModel and its event sink RTTI, including the Pipboy light event source.
void UpdateRolloverChanges(HUDRolloverModel& hud) {
    bool pick = hud.pickRef.Consume();
    bool door = hud.autoLoadDoor.Consume();
    bool command = hud.commandType.Consume();
    bool view = hud.viewCaster.Consume();
    bool activate = hud.multiActivate.Consume();
    bool companion = hud.companionMenu.Consume();
    bool reinitialized = hud.hudReinitialized.Consume();
    bool inventory = hud.inventory.Consume();
    bool container = hud.quickContainer.Consume();
    bool suppress = hud.suppressed.Consume();
    bool pipboy = hud.pipboyActive.Consume();
    bool changed = pick || door || command || view || activate || companion || reinitialized ||
                   inventory || container || suppress || pipboy;
    if (changed)
        HUDQuickContainerDataModel_UpdateHUDModel(hud.rolloverData);
    bool extra = hud.extraData.Consume();
    if (changed || extra)
        HUDRolloverModel_DoUpdateActivatePrompt(&hud);
    if (reinitialized) {
        SendHUDMessage_OnPlayerSetWeaponState();
        PipboyLightEvent event = { PlayerCharacter_IsPipboyLightOn(pPlayer_f), true };
        if (!DAT_145a66340)
            DAT_145a66340 = BSTGlobalEvent_EventSource_ctor(&DAT_145a663b0, &DAT_1458cec18->sources);
        BSTEventSource_Notify(&DAT_145a66340->listeners, event);
    }
}
}   // namespace f4m_140ab66a0

// @f4 0x140ab6a90
// HUDRolloverModel::ProcessInputEventQueue   hudrollovermodel.cpp:771
namespace f4m_140ab6aa0 {
class InputEvent {
public:
    enum INPUT_EVENT_TYPE {
        kButton,
        kMouseMove,
        kCursorMove,
        kCharacter,
        kThumbstick,
        kDeviceConnect,
        kKinect
    };
    enum HANDLED_RESULT { kUnhandled, kContinueProcessing, kHandled };

    virtual ~InputEvent();

    int eDevice;
    int deviceID;
    INPUT_EVENT_TYPE eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    HANDLED_RESULT eHandled;
};

class ButtonEvent : public InputEvent {};
class MouseMoveEvent : public InputEvent {};
class CursorMoveEvent : public InputEvent {};
class CharacterEvent : public InputEvent {};
class ThumbstickEvent : public InputEvent {};
class DeviceConnectEvent : public InputEvent {};
class KinectEvent : public InputEvent {};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* event);
    virtual void OnKinectEvent(const KinectEvent* event);
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* event);
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);
    virtual void OnCursorMoveEvent(const CursorMoveEvent* event);
    virtual void OnMouseMoveEvent(const MouseMoveEvent* event);
    virtual void OnCharacterEvent(const CharacterEvent* event);
    virtual void OnButtonEvent(const ButtonEvent* event);

protected:
    void ProcessEvent(const InputEvent* event)
    {
        if (inputEventHandlingEnabled && event && event->eHandled != InputEvent::kHandled && ShouldHandleEvent(event)) {
            switch (event->eEventType) {
            case InputEvent::kButton:
                OnButtonEvent(static_cast<const ButtonEvent*>(event));
                break;
            case InputEvent::kCharacter:
                OnCharacterEvent(static_cast<const CharacterEvent*>(event));
                break;
            case InputEvent::kMouseMove:
                OnMouseMoveEvent(static_cast<const MouseMoveEvent*>(event));
                break;
            case InputEvent::kCursorMove:
                OnCursorMoveEvent(static_cast<const CursorMoveEvent*>(event));
                break;
            case InputEvent::kThumbstick:
                OnThumbstickEvent(static_cast<const ThumbstickEvent*>(event));
                break;
            case InputEvent::kDeviceConnect:
                OnDeviceConnectEvent(static_cast<const DeviceConnectEvent*>(event));
                break;
            case InputEvent::kKinect:
                OnKinectEvent(static_cast<const KinectEvent*>(event));
                break;
            }
        }
    }

private:
    bool inputEventHandlingEnabled;
};

struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl : int;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDQuickContainerDataModel {
public:
    void ProcessInputEventQueue(const InputEvent* apQueueHead);
};

class HUDRolloverModel : public BSTEventSink<TESCommandModeEnterEvent>,
                         public BSTEventSink<TESCommandModeExitEvent>,
                         public BSInputEventUser {
public:
    void ProcessInputEventQueue(const InputEvent* apQueueHead);

private:
    HUDQuickContainerDataModel QuickContainerModel;
};

// src: PC_PDB_2019 0x140ab6aa0
void HUDRolloverModel::ProcessInputEventQueue(const InputEvent* apQueueHead)
{
    QuickContainerModel.ProcessInputEventQueue(apQueueHead);
    for (const InputEvent* event = apQueueHead; event; event = event->pNext) {
        BSInputEventUser::ProcessEvent(event);
    }
}
}   // namespace f4m_140ab6aa0

// @f4 0x140ab8460
// HUDRolloverModel::HandleEvent   hudrollovermodel.cpp:790
namespace f4m_140ab8470 {
extern int DAT_145a66328;
extern int DAT_145a66338;
extern unsigned char DAT_145a66320[];
extern unsigned char DAT_145a66330[];
unsigned char HUDRolloverModel_TryToHandleButtonEvent(void*, void*, void*, int);
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void QSecondaryActivate_2_destroy_SecondaryActivateStr();
void QSpecialActivate_2_destroy_SpecialActivateStr();

void HUDRolloverModel_HandleEvent(void* apArg1, void* apArg2)
{
    if ((DAT_145a66338 & 1) == 0)
    {
        DAT_145a66338 = DAT_145a66338 | 1;
        BSFixedString_ctor(DAT_145a66330, "SpecialActivate");
        atexit_f(QSpecialActivate_2_destroy_SpecialActivateStr);
    }
    unsigned char result3 = HUDRolloverModel_TryToHandleButtonEvent((uint8_t*)apArg1 - 0x10, apArg2, DAT_145a66330, 0);
    if (result3 == 0)
    {
        if ((DAT_145a66328 & 1) == 0)
        {
            DAT_145a66328 = DAT_145a66328 | 1;
            BSFixedString_ctor(DAT_145a66320, "SecondaryActivate");
            atexit_f(QSecondaryActivate_2_destroy_SecondaryActivateStr);
        }
        HUDRolloverModel_TryToHandleButtonEvent((uint8_t*)apArg1 - 0x10, apArg2, DAT_145a66320, 1);
    }
}
}   // namespace f4m_140ab8470

// @f4 0x140ab8600
// HUDRolloverModel::ProcessEvent   hudrollovermodel.cpp:90
namespace f4m_140ab8610 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Sub_140ab8610 {
    uint8_t unk00[8];
    uint8_t flag8;
    uint8_t flag9;
    uint8_t unka[2];
    BSSpinLock lock;
};

struct Obj_140ab8610 {
    uint8_t unk00[0x4f8];
    Sub_140ab8610 sub;
};

extern "C" void BSTValueEventSource_BroadcastEvent(Sub_140ab8610* sub);

uint32_t HUDRolloverModel_ProcessEvent(Obj_140ab8610* self) {
    Sub_140ab8610* sub = &self->sub;
    LockGuard guard(&sub->lock);
    if (sub->flag9) {
        sub->flag8 = 1;
    } else {
        sub->flag8 = 1;
        sub->flag9 = 1;
    }
    BSTValueEventSource_BroadcastEvent(sub);
    return 0;
}
}   // namespace f4m_140ab8610

// @f4 0x140ab8680
// HUDRolloverModel::ProcessEvent   hudrollovermodel.cpp:96
namespace f4m_140ab8690 {
void BSSpinLock_Lock(BSSpinLock* lock, uint8_t flag);
void BSTValueEventSource_BroadcastEvent(void* object);

struct LockedState_140ab8690 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t flag08;
    uint8_t flag09;
    uint8_t unk0a;
    uint8_t unk0b;
    BSSpinLock lock;
};

struct Owner_140ab8690 {
    uint8_t unk000[0x4f0];
    LockedState_140ab8690 state;
};

int HUDRolloverModel_ProcessEvent_2(Owner_140ab8690* owner)
{
    LockedState_140ab8690* state = &owner->state;
    BSSpinLock* lock = &state->lock;

    BSSpinLock_Lock(lock, 0);

    if (state->flag09 != 0)
    {
        state->flag08 = 0;
    }
    else
    {
        state->flag08 = 0;
        state->flag09 = 1;
    }

    BSTValueEventSource_BroadcastEvent(state);

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return 0;
}
}   // namespace f4m_140ab8690

// @f4 0x140ab8710
// <lambda_6cb27cb80a77c1b69cf28bcf3a5f4c61>::operator()   aiprocess.h:1380
namespace f4m_140ab8720 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_6cb27cb8_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140ab8720

// @f4 0x140ab8740
// <lambda_830309658da3760328682ef88c5c4493>::operator()   aiprocess.h:1395
namespace f4m_140ab8750 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_83030965_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140ab8750

// @f4 0x140ab8760
// GetActivateText   hudrollovermodel.cpp:162
namespace f4m_140ab8770 {
extern "C" {
    void TESObjectREFR_GetActivateText(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
};

TargetObject* GetActivateText_f(TargetObject* self, void* param_rdx) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    TESObjectREFR_GetActivateText(param_rdx, self);
    return self;
}
}   // namespace f4m_140ab8770

// @f4 0x140ab8790
// EntryPoint_FilterActivation   hudrollovermodel.cpp:174
namespace f4m_140ab87a0 {
class TaskManager;
extern TaskManager* pPlayer_f;  // the object the event is sent to

void BGSEntryPoint_HandleEntryPoint(uint32_t event, TaskManager* target, void* subject, void* result);  // sends the event

// src: reasoned name. Asks for a float about the subject with event 0x4a (zero when unanswered).
float EntryPoint_FilterActivation_f(void* subject)
{
    float result = 0.0f;
    BGSEntryPoint_HandleEntryPoint(0x4a, pPlayer_f, subject, &result);
    return result;
}
}   // namespace f4m_140ab87a0

// @f4 0x140ab87d0
// EntryPoint_GetPerkActivateText   hudrollovermodel.cpp:187
namespace f4m_140ab87e0 {
class TaskManager;
extern TaskManager* pPlayer_f;  // the object the event is sent to

void BGSEntryPoint_HandleEntryPoint(uint32_t event, TaskManager* target, void* subject, void* result);  // sends the event

// src: reasoned name. What event 0x51 fills: a pointer and a word.
struct EventAnswer51 {
    void* object;    // 00
    uint32_t value;  // 08
};

// src: reasoned name (a getter returning a small struct). Asks for the answer about the subject with event 0x51.
EventAnswer51* EntryPoint_GetPerkActivateText_f(EventAnswer51* answer, void* subject)
{
    answer->object = 0;
    answer->value = 0;
    BGSEntryPoint_HandleEntryPoint(0x51, pPlayer_f, subject, answer);
    return answer;
}
}   // namespace f4m_140ab87e0

// @f4 0x140ab8820
// <lambda_59617e426cc06fa2410013e3392d5698>::operator()   hudrollovermodel.cpp:203
namespace f4m_140ab8830 {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x3b0.
struct ValueSource3B0 {
    char unk00[0x3b0];
    char value[1];  // 3b0
};

void BSTValueEventSink_CopyEventData(const void* value, CopiedValue* out);  // fills the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder3B0 {
    ValueSource3B0* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source's value and returns it.
CopiedValue* lambda_59617e42_op_call(const ValueSourceHolder3B0* holder, CopiedValue* out)
{
    BSTValueEventSink_CopyEventData(holder->source->value, out);
    return out;
}
}   // namespace f4m_140ab8830

// @f4 0x140ab8860
// <lambda_6888dd3e2be87519a06cd23fc0fc8440>::operator()   hudrollovermodel.cpp:204
namespace f4m_140ab8870 {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x4c8.
struct ValueSource4C8 {
    char unk00[0x4c8];
    char value[1];  // 4c8
};

void BSTValueEventSink_CopyEventData_2(const void* value, CopiedValue* out);  // fills the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder4C8 {
    ValueSource4C8* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source's value and returns it.
CopiedValue* lambda_6888dd3e_op_call(const ValueSourceHolder4C8* holder, CopiedValue* out)
{
    BSTValueEventSink_CopyEventData_2(holder->source->value, out);
    return out;
}
}   // namespace f4m_140ab8870

// @f4 0x140ab88a0
// <lambda_e9b5912bfaf07e2906df034070109dc4>::operator()   hudrollovermodel.cpp:205
namespace f4m_140ab88b0 {
void* __fastcall BSTCachedCalculation_op_call(void* a1);

bool __fastcall lambda_e9b5912b_op_call(void** a1) {
    void* pResult = BSTCachedCalculation_op_call(*a1);
    if (*(uint8_t*)((uint8_t*)pResult + 1) != 0) {
        void* pResult2 = BSTCachedCalculation_op_call(*a1);
        if (*(uint8_t*)pResult2 != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ab88b0

// @f4 0x140ab88e0
// <lambda_93f6bb602d78c5515970ab71c23b7e0a>::operator()   hudrollovermodel.cpp:206
namespace f4m_140ab88f0 {
class TestedGlobal;

extern TestedGlobal* DAT_1459d9dd0;  // the object tested

bool PipboyManager_QPipboyActive(TestedGlobal* object);  // the test

// src: reasoned name (one instance of a test template). True when the global object exists and passes 0x140c1ffd0.
bool lambda_93f6bb60_op_call()
{
    if (DAT_1459d9dd0 && PipboyManager_QPipboyActive(DAT_1459d9dd0)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140ab88f0

// @f4 0x140ab8910
// <lambda_93f6bb602d78c5515970ab71c23b7e0a>::<helper_func_cdecl>   hudrollovermodel.cpp:206
namespace f4m_140ab8920 {
class TestedGlobal;

extern TestedGlobal* DAT_1459d9dd0;  // the object tested

bool PipboyManager_QPipboyActive(TestedGlobal* object);  // the test

// src: reasoned name (one instance of a test template). True when the global object exists and passes 0x140c1ffd0.
bool lambda_93f6bb60()
{
    if (DAT_1459d9dd0 && PipboyManager_QPipboyActive(DAT_1459d9dd0)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140ab8920

// @f4 0x140ab8960
// <lambda_e27444fe702926fc867b8318c0f626cd>::operator()   hudrollovermodel.cpp:208
namespace f4m_140ab8970 {
struct Object;
struct Type1_0;
struct Localm58;
struct Type3_50;
struct Arg1;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	char pad24[0x24];
	unsigned char u48;
	char pad49[0x7];
	Type3_50* p50;
};

struct Localm58
{
	char pad00[0x50];
};

struct Member3b0_Type3_50
{
	char data[0x8];
};

struct Type3_50
{
	char pad00[0x3b0];
	Member3b0_Type3_50 k3b0;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
};

void BSTValueEventSink_CopyEventData(void*, void*);
void BSTOptional_SetValue(Type1_0*, void*);

Arg1* lambda_e27444fe_op_call(Object* apThis, Arg1* apArg1)
{
	Localm58 kLocalm58;
	Type1_0* v0 = apThis->p0;
	if (!v0->u48)
	{
	BSTValueEventSink_CopyEventData(&v0->p50->k3b0, &kLocalm58);
	BSTOptional_SetValue(v0, &kLocalm58);
	}
	apArg1->u0 = v0->u0;
	apArg1->u4 = v0->u4;
	apArg1->u8 = v0->u8;
	apArg1->uc = v0->uc;
	apArg1->u10 = v0->u10;
	apArg1->u18 = v0->u18;
	apArg1->u20 = v0->u20;
	return apArg1;
}
}   // namespace f4m_140ab8970

// @f4 0x140ab89f0
// <lambda_cd9435bfb2b1b40e0cae46a9548f8d41>::operator()   hudrollovermodel.cpp:209
namespace f4m_140ab8a00 {
class LookupGetterKey_140ab8a00;

// src: reasoned name. The record the lookup returns; the getter reads its 32-bit field at +0x0.
struct LookupGetterRecord_140ab8a00 {
    uint32_t field;  // 0
};

LookupGetterRecord_140ab8a00* BSTCachedCalculation_op_call_2(LookupGetterKey_140ab8a00* key);  // finds the record for the key

// src: reasoned name. The 32-bit value handed back.
struct LookupGetterValue_140ab8a00 {
    uint32_t value;
};

// src: reasoned name (the class exists only to make the target a member; one instance of a getter template).
class LookupGetter_140ab8a00 {
public:
    LookupGetterValue_140ab8a00 lambda_cd9435bf_op_call();

    LookupGetterKey_140ab8a00* key;  // 00
};

// Looks the key up and returns the record's field at +0x0.
LookupGetterValue_140ab8a00 LookupGetter_140ab8a00::lambda_cd9435bf_op_call()
{
    LookupGetterValue_140ab8a00 result;
    result.value = BSTCachedCalculation_op_call_2(key)->field;
    return result;
}
}   // namespace f4m_140ab8a00

// @f4 0x140ab8a30
// <lambda_f242fd3462805c6a3aff02b3489ea2e9>::operator()   hudrollovermodel.cpp:210
namespace f4m_140ab8a40 {
extern "C" void* BSTCachedCalculation_op_call_2(void* self);

struct Cls_140ab8a40 {
    void* unk00;
};

extern "C" uint32_t* lambda_f242fd34_op_call(Cls_140ab8a40* self, uint32_t* out)
{
    void* result = BSTCachedCalculation_op_call_2(self->unk00);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    uint32_t value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 8);
    *out = value;
    return out;
}
}   // namespace f4m_140ab8a40

// @f4 0x140ab8a70
// <lambda_bcc29f0dad97d4d6b511eb7bfe08c3f4>::operator()   hudrollovermodel.cpp:211
namespace f4m_140ab8a80 {
extern "C" void* BSTCachedCalculation_op_call_2(void* self);

struct Cls_140ab8a80 {
    void* unk00;
};

extern "C" uint32_t* lambda_bcc29f0d_op_call(Cls_140ab8a80* self, uint32_t* out)
{
    void* result = BSTCachedCalculation_op_call_2(self->unk00);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    uint32_t value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0xc);
    *out = value;
    return out;
}
}   // namespace f4m_140ab8a80

// @f4 0x140ab8ad0
// <lambda_176625ce11760e18ce3fa5e199ed0f7f>::operator()   hudrollovermodel.cpp:213
namespace f4m_140ab8ae0 {
void BuildABot_QBuildRobot(void*, void*);

void* lambda_176625ce_op_call(void* apArg1, void* apArg2)
{
    BuildABot_QBuildRobot(apArg2, apArg2);
    return apArg2;
}
}   // namespace f4m_140ab8ae0

// @f4 0x140ab8af0
// <lambda_176625ce11760e18ce3fa5e199ed0f7f>::<helper_func_cdecl>   hudrollovermodel.cpp:213
namespace f4m_140ab8b00 {
void BuildABot_QBuildRobot(void* apThis);

void* lambda_176625ce(void* apThis)
{
	BuildABot_QBuildRobot(apThis);
	return apThis;
}
}   // namespace f4m_140ab8b00

// @f4 0x140ab8b30
// <lambda_18a986feb6eb5025cc1ed63fc3b53274>::operator()   hudrollovermodel.cpp:215
namespace f4m_140ab8b40 {
extern "C" uint32_t* BSTCachedCalculation_op_call_2(void* self);
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void* out);

struct FUN_140ab8b40_Struct
{
    uint32_t unk00;
    uint8_t unk04;
    uint64_t unk08;
};

extern "C" void* lambda_18a986fe_op_call(FUN_140ab8b40_Struct** self, void* out)
{
    FUN_140ab8b40_Struct* obj = *self;
    if (obj->unk04 == 0) {
        uint32_t* val = BSTCachedCalculation_op_call_2((void*)obj->unk08);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        obj->unk00 = *val;
        if (obj->unk04 == 0) {
            obj->unk04 = 1;
        }
    }
    *(uint64_t*)out = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(obj, out);
    return out;
}
}   // namespace f4m_140ab8b40

// @f4 0x140ab8ba0
// <lambda_38c007ce113506c99389669d61cd6c44>::operator()   hudrollovermodel.cpp:216
namespace f4m_140ab8bb0 {
// Returns the reference behind a lazily cached handle: the first call fills the cache from the source's current
// target (BSTCachedCalculation_op_call_2, handle at +8), then the handle is resolved into a smart pointer (BSPointerHandleManagerInterface_GetSmartPointer, the
// handle manager's GetSmartPointer). Real names unknown.

struct TESObjectREFR;

// src: modding community (NiPointer<T>; only construction is needed here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: modding community (BSPointerHandle<T>)
struct ObjectRefHandle140ab8bb0
{
    uint32_t handle;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle140ab8bb0& handle, NiPointer<TESObjectREFR>& refr);   // GetSmartPointer

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    bool has_value() const { return hasValue; }
    T& value() { return storedValue; }

    BSTOptional& operator=(const T& newValue)
    {
        storedValue = newValue;
        if (!hasValue)
            hasValue = true;
        return *this;
    }

    T storedValue;   // 00
    bool hasValue;   // 04
};

struct Target140ab8bb0
{
    char unk00[0x08];
    ObjectRefHandle140ab8bb0 handle;   // 08
};

struct Source140ab8bb0;
Target140ab8bb0* BSTCachedCalculation_op_call_2(Source140ab8bb0* source);

struct Cache140ab8bb0
{
    BSTOptional<ObjectRefHandle140ab8bb0> handle;   // 00
    Source140ab8bb0* source;                        // 08
};

struct Getter140ab8bb0
{
    NiPointer<TESObjectREFR> GetReference() const;

    Cache140ab8bb0* cache;   // 00
};

NiPointer<TESObjectREFR> Getter140ab8bb0::GetReference() const
{
    Cache140ab8bb0* data = cache;
    if (!data->handle.has_value())
        data->handle = BSTCachedCalculation_op_call_2(data->source)->handle;
    NiPointer<TESObjectREFR> refr;
    BSPointerHandleManagerInterface_GetSmartPointer(data->handle.value(), refr);
    return refr;
}
}   // namespace f4m_140ab8bb0

// @f4 0x140ab8c10
// <lambda_ce70b2069907b90f274fb71f5dcdd1b7>::operator()   hudrollovermodel.cpp:217
namespace f4m_140ab8c20 {
// Returns the reference behind a lazily cached handle: the first call fills the cache from the source's current
// target (BSTCachedCalculation_op_call_2, handle at +0xc), then the handle is resolved into a smart pointer (BSPointerHandleManagerInterface_GetSmartPointer, the
// handle manager's GetSmartPointer). Real names unknown.

struct TESObjectREFR;

// src: modding community (NiPointer<T>; only construction is needed here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: modding community (BSPointerHandle<T>)
struct ObjectRefHandle140ab8c20
{
    uint32_t handle;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const ObjectRefHandle140ab8c20& handle, NiPointer<TESObjectREFR>& refr);   // GetSmartPointer

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    bool has_value() const { return hasValue; }
    T& value() { return storedValue; }

    BSTOptional& operator=(const T& newValue)
    {
        storedValue = newValue;
        if (!hasValue)
            hasValue = true;
        return *this;
    }

    T storedValue;   // 00
    bool hasValue;   // 04
};

struct Target140ab8c20
{
    char unk00[0x0c];
    ObjectRefHandle140ab8c20 handle;   // 0c
};

struct Source140ab8c20;
Target140ab8c20* BSTCachedCalculation_op_call_2(Source140ab8c20* source);

struct Cache140ab8c20
{
    BSTOptional<ObjectRefHandle140ab8c20> handle;   // 00
    Source140ab8c20* source;                        // 08
};

struct Getter140ab8c20
{
    NiPointer<TESObjectREFR> GetReference() const;

    Cache140ab8c20* cache;   // 00
};

NiPointer<TESObjectREFR> Getter140ab8c20::GetReference() const
{
    Cache140ab8c20* data = cache;
    if (!data->handle.has_value())
        data->handle = BSTCachedCalculation_op_call_2(data->source)->handle;
    NiPointer<TESObjectREFR> refr;
    BSPointerHandleManagerInterface_GetSmartPointer(data->handle.value(), refr);
    return refr;
}
}   // namespace f4m_140ab8c20

// @f4 0x140ab8d00
// <lambda_a41a3c1f29ce7ae774bdf96e669da0da>::operator()   hudrollovermodel.cpp:220
namespace f4m_140ab8d10 {
extern "C" void BSTValueEventSink_CopyEventData(void* self, void* out);
extern "C" void BSTOptional_SetValue(void* self, void* in);
extern "C" void* BSTCachedCalculation_op_call_3(void* self);

struct Obj_140ab8d10 {
    uint8_t unk00[0x38];
    uint8_t unk38;
    uint8_t unk39[0x0f];
    uint8_t unk48;
    uint8_t unk49[0x07];
    void* unk50;
};

struct Outer_140ab8d10 {
    Obj_140ab8d10* unk00;
    void* unk08;
};

extern "C" bool lambda_a41a3c1f_op_call(Outer_140ab8d10* self)
{
    Obj_140ab8d10* obj = self->unk00;
    if (obj->unk48 == 0) {
        uint8_t buf[0x50];
        BSTValueEventSink_CopyEventData(static_cast<uint8_t*>(obj->unk50) + 0x3b0, buf);
        BSTOptional_SetValue(obj, buf);
    }
    if (obj->unk38 != 0) {
        void* p = BSTCachedCalculation_op_call_3(self->unk08);
        if (*reinterpret_cast<void**>(p) != nullptr) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ab8d10

// @f4 0x140ab8da0
// <lambda_a39b685767f02cbb88b489d95e3651d8>::operator()   hudrollovermodel.cpp:221
namespace f4m_140ab8db0 {
extern "C" void BSTValueEventSink_CopyEventData(void* self, void* out);
extern "C" void BSTOptional_SetValue(void* self, void* in);
extern "C" void* BSTCachedCalculation_op_call_4(void* self);

struct Obj_140ab8d10 {
    uint8_t unk00[0x38];
    uint8_t unk38;
    uint8_t unk39[0x0f];
    uint8_t unk48;
    uint8_t unk49[0x07];
    void* unk50;
};

struct Outer_140ab8d10 {
    Obj_140ab8d10* unk00;
    void* unk08;
};

extern "C" bool lambda_a39b6857_op_call(Outer_140ab8d10* self)
{
    Obj_140ab8d10* obj = self->unk00;
    if (obj->unk48 == 0) {
        uint8_t buf[0x50];
        BSTValueEventSink_CopyEventData(static_cast<uint8_t*>(obj->unk50) + 0x3b0, buf);
        BSTOptional_SetValue(obj, buf);
    }
    if (obj->unk38 != 0) {
        void* p = BSTCachedCalculation_op_call_4(self->unk08);
        if (*reinterpret_cast<void**>(p) != nullptr) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ab8db0

// @f4 0x140ab8e40
// <lambda_51191e8569e336e5f4306e5e49cdd344>::operator()   hudrollovermodel.cpp:222
namespace f4m_140ab8e50 {
// lambda_51191e85_op_call
struct Buffer_140ab8e50 {
    char data[0x50];
};

struct Inner_140ab8e50 {
    char data[0x10];
};

struct Source_140ab8e50 {
    char pad[0x3b0];
    Inner_140ab8e50 inner;      // 0x3b0
};

struct Target_140ab8e50 {
    char pad0[0x38];
    bool ready;             // 0x38
    char pad1[0xf];
    bool filled;            // 0x48
    char pad2[7];
    Source_140ab8e50* source;   // 0x50
};

struct Context_140ab8e50 {
    Target_140ab8e50* target;   // 0x00
    void* lookup;               // 0x08
};

void BSTValueEventSink_CopyEventData(Inner_140ab8e50* src, Buffer_140ab8e50* out);
void BSTOptional_SetValue(Target_140ab8e50* target, Buffer_140ab8e50* in);
void** BSTCachedCalculation_op_call_5(void* lookup);

bool lambda_51191e85_op_call(Context_140ab8e50* ctx)
{
    Target_140ab8e50* t = ctx->target;
    if (!t->filled) {
        Buffer_140ab8e50 buf;
        BSTValueEventSink_CopyEventData(&t->source->inner, &buf);
        BSTOptional_SetValue(t, &buf);
    }
    if (t->ready) {
        void** r = BSTCachedCalculation_op_call_5(ctx->lookup);
        if (*r)
            return true;
    }
    return false;
}
}   // namespace f4m_140ab8e50

// @f4 0x140ab8ed0
// <lambda_1bd0bb56e375da7891e18a786d3f6939>::operator()   hudrollovermodel.cpp:223
namespace f4m_140ab8ee0 {
class LookupKey8EE0;
void** BSTCachedCalculation_op_call_6(LookupKey8EE0* key);  // the slot for the key

// src: reasoned name. Whether the held key's slot holds something.
bool lambda_1bd0bb56_op_call(LookupKey8EE0* const* holder)
{
    return *BSTCachedCalculation_op_call_6(*holder) != 0;
}
}   // namespace f4m_140ab8ee0

// @f4 0x140ab8f20
// <lambda_f68d42429c20b16d3229a2c9a1d74da6>::operator()   hudrollovermodel.cpp:226
namespace f4m_140ab8f30 {
// HUDRolloverModel.cpp: a [&] lambda choosing a rollover reference from three cached
// conditions, each paired with a cached handle taken from the view caster data.

extern int BSUntypedPointerHandle_hNull;   // the invalid handle value

template <class T>
struct BSTOptional
{
    T    kValue;
    bool bHasValue;

    void SetValue(const T& arValue)
    {
        if (bHasValue)
        {
            kValue = arValue;
        }
        else
        {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
    }

    void SetValue(T&& arValue)
    {
        if (bHasValue)
        {
            kValue = arValue;
        }
        else
        {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
    }
};

template <class F>
class BSTCachedCalculation
{
public:
    typedef typename F::result_type result_type;

    const result_type& operator()()
    {
        if (!kResult.bHasValue)
            kResult.SetValue(kCalculation());
        return kResult.kValue;
    }

    BSTOptional<result_type> kResult;
    F                        kCalculation;
};

struct ObjectRefHandle
{
    uint32_t uiHandle;

    ObjectRefHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}
    ObjectRefHandle(const ObjectRefHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& arRhs) { uiHandle = arRhs.uiHandle; return *this; }
};

struct ViewCasterData
{
    ObjectRefHandle hCaster;     // 00
    uint32_t        uiUnk04;     // 04
    ObjectRefHandle hTarget;     // 08
    ObjectRefHandle hActivate;   // 0C
    void*           pUnk10;      // 10
    void*           pUnk18;      // 18
    uint32_t        uiUnk20;     // 20
};

struct ViewCasterDataGetter;

template <>
class BSTCachedCalculation<ViewCasterDataGetter>
{
public:
    ViewCasterData& operator()();
};

bool lambda_a41a3c1f_op_call(const void* apCalculation);
bool lambda_a39b6857_op_call(const void* apCalculation);
bool lambda_51191e85_op_call(const void* apCalculation);

struct ConditionA { typedef bool result_type; void* pCapture; bool operator()() const { return lambda_a41a3c1f_op_call(this); } };
struct ConditionB { typedef bool result_type; void* pCapture; bool operator()() const { return lambda_a39b6857_op_call(this); } };
struct ConditionC { typedef bool result_type; void* pCapture; bool operator()() const { return lambda_51191e85_op_call(this); } };

struct CasterHandle
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hCaster; }
};

struct TargetHandle
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hTarget; }
};

struct ActivateHandle
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hActivate; }
};

struct RolloverRefLambda
{
    BSTCachedCalculation<ConditionA>*     pConditionA;   // 00
    BSTCachedCalculation<CasterHandle>*   pCaster;       // 08
    BSTCachedCalculation<ConditionB>*     pConditionB;   // 10
    BSTCachedCalculation<TargetHandle>*   pTarget;       // 18
    BSTCachedCalculation<ConditionC>*     pConditionC;   // 20
    BSTCachedCalculation<ActivateHandle>* pActivate;     // 28

    ObjectRefHandle lambda_f68d4242_op_call() const;
};

// src: PC_PDB_2019 0x140ab8f30
ObjectRefHandle RolloverRefLambda::lambda_f68d4242_op_call() const
{
    ObjectRefHandle hResult;
    if ((*pConditionA)())
        hResult = (*pCaster)();
    else if ((*pConditionB)())
        hResult = (*pTarget)();
    else if ((*pConditionC)())
        hResult = (*pActivate)();
    return hResult;
}
}   // namespace f4m_140ab8f30

// @f4 0x140ab9030
// <lambda_d0d58322d3b4799b11583f63f6222ee9>::operator()   hudrollovermodel.cpp:245
namespace f4m_140ab9040 {
class CopySource;
struct CopyResult;

void lambda_f68d4242_op_call(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* lambda_d0d58322_op_call(const CopySourceHolder* holder, CopyResult* out)
{
    lambda_f68d4242_op_call(holder->source, out);
    return out;
}
}   // namespace f4m_140ab9040

// @f4 0x140ab9060
// <lambda_074410dcc3ce31d6802da231c5da58b1>::operator()   hudrollovermodel.cpp:246
namespace f4m_140ab9070 {
struct Reference_140ab9070;

struct Handle_140ab9070 { uint32_t value; };
struct Source_140ab9070 { int pad; };
void lambda_f68d4242_op_call(Source_140ab9070* source, Handle_140ab9070* result);
void BSPointerHandleManagerInterface_GetSmartPointer(const Handle_140ab9070* handle, Reference_140ab9070** reference);
struct HandleCache_140ab9070
{
    Handle_140ab9070 handle;
    bool valid;
    Source_140ab9070* source;
};
struct HandleOwner_140ab9070
{
    HandleCache_140ab9070* cache;
    Reference_140ab9070** lambda_074410dc_op_call(Reference_140ab9070** out);
};
Reference_140ab9070** HandleOwner_140ab9070::lambda_074410dc_op_call(Reference_140ab9070** out)
{
    HandleCache_140ab9070* c = cache;
    if (!c->valid)
    {
        Handle_140ab9070 value;
        lambda_f68d4242_op_call(c->source, &value);
        Handle_140ab9070* h = &c->handle;
        if (c->valid)
            *h = value;
        else
        {
            *h = value;
            c->valid = true;
        }
    }
    *out = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&c->handle, out);
    return out;
}
}   // namespace f4m_140ab9070

// @f4 0x140ab90d0
// <lambda_d824e8eaf3e6dc37b66cac72444f98f9>::operator()   hudrollovermodel.cpp:248
namespace f4m_140ab90e0 {
struct Object;
struct Result0;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	unsigned __int64 u0;
};

Result0* BSTCachedCalculation_op_call_7(unsigned __int64);
void BGSObjectInstance_ctor(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 lambda_d824e8ea_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	Result0* r0 = BSTCachedCalculation_op_call_7(apThis->u0);
	BGSObjectInstance_ctor(auiArg1, r0->u0, 0);
	return auiArg1;
}
}   // namespace f4m_140ab90e0

// @f4 0x140ab9100
// <lambda_f2190dfdaf47eae9d8e000512f41ea59>::operator()   hudrollovermodel.cpp:252
namespace f4m_140ab9110 {
class TaskManager;
extern TaskManager* pPlayer_f;  // the manager

// src: reasoned name. What the getter returns: a record whose word at +0x258 is wanted.
struct GotRecord258 {
    char unk00[0x258];
    void* field;  // 258
};

GotRecord258* BSTSingletonImplicit_QInstance(void* source);  // the record for the source

// src: reasoned name. The evaluator at +0x58 of the manager (vtable slot 1 gives a value for a subject).
class SubjectEvaluator {
public:
    virtual void V00();
    virtual float Evaluate(void* subject);  // 08
};

// src: reasoned name. The view of the manager used here.
struct TaskManagerEvaluatorView {
    char unk00[0x58];
    SubjectEvaluator evaluator;  // 58
};

// src: reasoned name (one of a pair of copies). Whether the manager's evaluator gives a positive value for the
// source's record field.
bool lambda_f2190dfd_op_call(void* source)
{
    TaskManagerEvaluatorView* manager = (TaskManagerEvaluatorView*)pPlayer_f;
    void* field = BSTSingletonImplicit_QInstance(source)->field;
    return manager->evaluator.Evaluate(field) > 0.0f;
}
}   // namespace f4m_140ab9110

// @f4 0x140ab9140
// <lambda_f2190dfdaf47eae9d8e000512f41ea59>::<helper_func_cdecl>   hudrollovermodel.cpp:252
namespace f4m_140ab9150 {
class TaskManager;
extern TaskManager* pPlayer_f;  // the manager

// src: reasoned name. What the getter returns: a record whose word at +0x258 is wanted.
struct GotRecord258 {
    char unk00[0x258];
    void* field;  // 258
};

GotRecord258* BSTSingletonImplicit_QInstance(void* source);  // the record for the source

// src: reasoned name. The evaluator at +0x58 of the manager (vtable slot 1 gives a value for a subject).
class SubjectEvaluator {
public:
    virtual void V00();
    virtual float Evaluate(void* subject);  // 08
};

// src: reasoned name. The view of the manager used here.
struct TaskManagerEvaluatorView {
    char unk00[0x58];
    SubjectEvaluator evaluator;  // 58
};

// src: reasoned name (one of a pair of copies). Whether the manager's evaluator gives a positive value for the
// source's record field.
bool lambda_f2190dfd(void* source)
{
    TaskManagerEvaluatorView* manager = (TaskManagerEvaluatorView*)pPlayer_f;
    void* field = BSTSingletonImplicit_QInstance(source)->field;
    return manager->evaluator.Evaluate(field) > 0.0f;
}
}   // namespace f4m_140ab9150

// @f4 0x140ab91b0
// <lambda_b33565bc65c063963725105ffc53994e>::operator()   hudrollovermodel.cpp:253
namespace f4m_140ab91c0 {
// HUDRolloverModel.cpp: a [&] lambda over four cached calculations.

template <class T>
struct BSTOptional
{
    T    kValue;
    bool bHasValue;

    void SetValue(const T& arValue)
    {
        if (bHasValue)
        {
            kValue = arValue;
        }
        else
        {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
    }

    void SetValue(T&& arValue)
    {
        if (bHasValue)
        {
            kValue = arValue;
        }
        else
        {
            new (&kValue) T(arValue);
            bHasValue = true;
        }
    }
};

template <class F>
class BSTCachedCalculation
{
public:
    typedef typename F::result_type result_type;

    const result_type& operator()()
    {
        if (!kResult.bHasValue)
            kResult.SetValue(kCalculation());
        return kResult.kValue;
    }

    BSTOptional<result_type> kResult;
    F                        kCalculation;
};

struct ObjectRefHandle
{
    uint32_t uiHandle;

    ObjectRefHandle() {}
    ObjectRefHandle(const ObjectRefHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& arRhs) { uiHandle = arRhs.uiHandle; return *this; }

    bool operator==(const ObjectRefHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
};

struct ViewCasterData
{
    ObjectRefHandle hCaster;     // 00
    uint32_t        uiUnk04;     // 04
    ObjectRefHandle hTarget;     // 08
    uint32_t        uiUnk0C;     // 0C
    void*           pUnk10;      // 10
    void*           pUnk18;      // 18
    uint32_t        uiUnk20;     // 20
};

struct ViewCasterDataGetter;

template <>
class BSTCachedCalculation<ViewCasterDataGetter>
{
public:
    ViewCasterData& operator()();
};

bool lambda_a39b6857_op_call(const void* apCalculation);
struct RolloverRefLambda
{
    ObjectRefHandle lambda_f68d4242_op_call() const;
};
const bool& BSTCachedCalculation_op_call_8(void* apCachedCalculation);

struct ShowCalculation
{
    typedef bool result_type;
    void* pCapture;
    bool operator()() const { return lambda_a39b6857_op_call(this); }
};

struct RolloverRefCalculation
{
    typedef ObjectRefHandle result_type;
    const RolloverRefLambda* pLambda;
    ObjectRefHandle operator()() const { return pLambda->lambda_f68d4242_op_call(); }
};

struct ViewCasterTargetCalculation
{
    typedef ObjectRefHandle result_type;
    BSTCachedCalculation<ViewCasterDataGetter>* pViewCasterData;
    const ObjectRefHandle& operator()() const { return (*pViewCasterData)().hTarget; }
};

struct Closure_140ab91c0
{
    BSTCachedCalculation<ShowCalculation>*             pShow;        // 00
    BSTCachedCalculation<RolloverRefCalculation>*      pRolloverRef; // 08
    BSTCachedCalculation<ViewCasterTargetCalculation>* pViewTarget;  // 10
    void*                                              pCondition;   // 18
};

// src: PC_PDB_2019 0x140ab91c0
bool lambda_b33565bc_op_call(const Closure_140ab91c0* apClosure)
{
    return (*apClosure->pShow)() && (*apClosure->pRolloverRef)() == (*apClosure->pViewTarget)() && BSTCachedCalculation_op_call_8(apClosure->pCondition);
}
}   // namespace f4m_140ab91c0

// @f4 0x140ab9290
// <lambda_4fb85a08f9654f1b5e6f6ea5af460f37>::operator()   hudrollovermodel.cpp:254
namespace f4m_140ab92a0 {
struct Object2
{
    uint8_t m0;
    uint8_t m1;
    uint8_t pad2[0x6];
    void* m8;
};

struct Object3
{
    uint32_t m0;
    uint32_t m4;
    uint32_t m8;
    uint32_t mC;
};

struct Cache
{
    uint32_t value;
    uint8_t initialized;
    uint8_t pad5[0x3];
    void* context;
};

struct Object
{
    Object2* m0;
    Cache* m8;
    Cache* m10;
};

struct Scratch
{
    volatile uint32_t value;
};

unsigned char lambda_51191e85_op_call(void*);
Object3* BSTCachedCalculation_op_call_2(void*);
void* lambda_f68d4242_op_call(void*, void*);

bool lambda_4fb85a08_op_call(Object* apArg1)
{
    Object2* condition = apArg1->m0;
    if (condition->m1 == 0)
    {
        condition->m0 = lambda_51191e85_op_call((uint8_t*)condition + 8);
        if (condition->m1 == 0)
        {
            condition->m1 = 1;
        }
    }

    if (condition->m0 != 0)
    {
        Cache* viewCasterData = apArg1->m10;
        if (viewCasterData->initialized == 0)
        {
            Object3* result = BSTCachedCalculation_op_call_2(viewCasterData->context);
            std::atomic_signal_fence(std::memory_order_seq_cst);
            viewCasterData->value = result->mC;
            if (viewCasterData->initialized == 0)
            {
                viewCasterData->initialized = 1;
            }
        }

        Cache* otherData = apArg1->m8;
        if (otherData->initialized == 0)
        {
            Scratch scratch;
            lambda_f68d4242_op_call(otherData->context, const_cast<uint32_t*>(&scratch.value));
            otherData->value = scratch.value;
            if (otherData->initialized == 0)
            {
                otherData->initialized = 1;
            }
        }

        if (otherData->value == viewCasterData->value)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140ab92a0

// @f4 0x140ab9360
// <lambda_3aaf97cb33e5f7805682c7e747cff2ae>::operator()   hudrollovermodel.cpp:255
namespace f4m_140ab9370 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0;
    Object3* m8;
    Object6* m10;
    Object5* m18;
};

struct Object2
{
    unsigned char m0;
    unsigned char m1;
};

struct Object3
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    void* m8;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    int m0;
    unsigned char m4;
};

struct Object6
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Handle
{
    volatile int value;
};

unsigned char BuildABot_QEnabled(Object*);
void* BuildABot_QBuildRobot(void*);
void* lambda_f68d4242_op_call(void*, void*);
Object4* BSTCachedCalculation_op_call_6(void*);

bool lambda_3aaf97cb_op_call(Object* apArg1)
{
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        unsigned char result = BuildABot_QEnabled(apArg1);
        value->m0 = result;
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value3 = value;
    }
    void* value15 = value3;
    if (value3->m0 != 0)
    {
        Object3* value7 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3* value4 = apArg1->m8;
            Object4* result2 = (Object4*)BSTCachedCalculation_op_call_6(apArg1->m8->m8);
            value4->m0 = (result2->m0 != 0);
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value7 = value4;
        }
        void* value14 = value7;
        if (value7->m0 != 0)
        {
            Object5* value10 = apArg1->m18;
            if (apArg1->m18->m4 == 0)
            {
                Object5* value8 = apArg1->m18;
                Handle robotHandle;
                BuildABot_QBuildRobot(&robotHandle);
                int robotValue = robotHandle.value;
                (&value8->m0)[0] = robotValue;
                if (value8->m4 == 0)
                {
                    (&value8->m4)[0] = 1;
                }
                value10 = value8;
            }
            Object6* value13 = apArg1->m10;
            if (apArg1->m10->m4 == 0)
            {
                Object6* value11 = apArg1->m10;
                Handle componentHandle;
                lambda_f68d4242_op_call(apArg1->m10->m8, &componentHandle);
                int componentValue = componentHandle.value;
                (&value11->m0)[0] = componentValue;
                if (value11->m4 == 0)
                {
                    (&value11->m4)[0] = 1;
                }
                value13 = value11;
            }
            if (value13->m0 == value10->m0)
            {
                return true;
            }
            value14 = value13;
        }
        value15 = value14;
    }
    return false;
}
}   // namespace f4m_140ab9370

// @f4 0x140ab9460
// <lambda_f4087031aa2597e0d7c431c310137444>::operator()   hudrollovermodel.cpp:257
namespace f4m_140ab9470 {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

unsigned char lambda_b33565bc_op_call(void*);
unsigned char lambda_4fb85a08_op_call(void*);

unsigned char lambda_f4087031_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = lambda_b33565bc_op_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (!v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r1 = lambda_4fb85a08_op_call(&apThis->p8->k8);
	v1->u0 = (unsigned char)r1;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	if (!v1->u0)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_140ab9470

// @f4 0x140ab94f0
// <lambda_1ee2024255ac0b03dad68359438f6a67>::operator()   hudrollovermodel.cpp:259
namespace f4m_140ab9500 {
class ChainKey;
class ChainLink;
class ChainTarget;

ChainLink* BSTCachedCalculation_op_call_7(ChainKey* key);    // finds the link for the key
void* GetAsActor_f(ChainTarget* target);  // works on the link's target

// src: reasoned name. Holds a chain key.
struct ChainHolder {
    ChainKey* key;  // 00
};

// src: reasoned name. A link whose first field is its target.
class ChainLink {
public:
    ChainTarget* target;  // 00
};

// src: reasoned name (one instance of a forwarding template). Looks up the held key's link and forwards its target.
void* lambda_1ee20242_op_call(const ChainHolder* holder)
{
    return GetAsActor_f(BSTCachedCalculation_op_call_7(holder->key)->target);
}
}   // namespace f4m_140ab9500

// @f4 0x140ab9520
// <lambda_f1836b7b055ebbb1e533311ab360df81>::operator()   hudrollovermodel.cpp:260
namespace f4m_140ab9530 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_7(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_7(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool lambda_f1836b7b_op_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return GetCached(cache) != 0;
}
}   // namespace f4m_140ab9530

// @f4 0x140ab9600
// <lambda_33556d3a405f9d17a126cc759ac56830>::operator()   hudrollovermodel.cpp:263
namespace f4m_140ab9610 {
extern "C" void* BSTCachedCalculation_op_call_9(void* self);
extern "C" void* BSTCachedCalculation_op_call_7(void* self);
extern "C" void* GetAsActor_f(void* self);
extern "C" bool Actor_IsInCombatWithActor(void* self, void* arg);
extern "C" void* pPlayer_f;

struct Cls_140ab9610 {
    void* unk00;
    uint8_t unk08[8];
};

struct Cls_140ab9610_b {
    void* unk00;
    uint8_t unk08;
    uint8_t unk09[7];
    void* unk10;
};

extern "C" bool lambda_33556d3a_op_call(Cls_140ab9610* self)
{
    void* rax = BSTCachedCalculation_op_call_9(self->unk00);
    if (*reinterpret_cast<uint8_t*>(rax) != 0) {
        Cls_140ab9610_b* rbx = reinterpret_cast<Cls_140ab9610_b*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8));
        void* rdi = pPlayer_f;
        if (rbx->unk08 == 0) {
            void* r = BSTCachedCalculation_op_call_7(rbx->unk10);
            void* v = GetAsActor_f(*reinterpret_cast<void**>(r));
            rbx->unk00 = v;
            if (rbx->unk08 == 0) {
                rbx->unk08 = 1;
            }
        }
        bool al = Actor_IsInCombatWithActor(rbx->unk00, rdi);
        if (al) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ab9610

// @f4 0x140ab9780
// <lambda_9ea4cd3c323bb06fdd4496c222c89781>::operator()   hudrollovermodel.cpp:267
namespace f4m_140ab9790 {
class LookupKey;

// src: reasoned name. An object whose virtual at slot 0x31 (+0x188) is called.
class SlotObject49 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Invoke();  // slot 0x31
};

// src: reasoned name. What the lookup returns: a pointer to the object.
struct SlotObjectRef {
    SlotObject49* object;
};

SlotObjectRef* BSTCachedCalculation_op_call_7(LookupKey* key);  // finds the object for the key

// src: reasoned name. Holds a lookup key.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a forwarding template). Calls slot 0x31 of the held key's object.
void lambda_9ea4cd3c_op_call(const LookupHolder* holder)
{
    BSTCachedCalculation_op_call_7(holder->key)->object->Invoke();
}
}   // namespace f4m_140ab9790

// @f4 0x140ab9810
// <lambda_13823755bdac2b69984a66adfa5da3ba>::operator()   hudrollovermodel.cpp:270
namespace f4m_140ab9820 {
extern uint64_t GetAsActor_f(uint64_t);
extern uint64_t BSTCachedCalculation_op_call_7(uint64_t);

bool lambda_13823755_op_call(int64_t *argument1)
{
  uint64_t *value1;
  int64_t value2;

  argument1 = (int64_t *)*argument1;
  if ((char)argument1[1] == '\0') {
    value1 = (uint64_t *)BSTCachedCalculation_op_call_7((uint64_t)(argument1[2]));
    value2 = GetAsActor_f((uint64_t)(*value1));
    *argument1 = value2;
    if ((char)argument1[1] == '\0') {
      *(uint8_t *)(argument1 + 1) = 1;
    }
  }
  return ((*(uint32_t *)(*argument1 + 0x43c) >> 1) & 1) ? true : false;
}
}   // namespace f4m_140ab9820

// @f4 0x140ab9870
// <lambda_8d2ff1907acef6c71853c68ba97589ea>::operator()   hudrollovermodel.cpp:271
namespace f4m_140ab9880 {
extern uint64_t GetAsActor_f(uint64_t);
extern uint64_t BSTCachedCalculation_op_call_7(uint64_t);

class TESNPC;
struct Actor {
  TESNPC* GetNPC() const;
};

struct Holder {
  Actor* value;
  bool computed;
  void* calculation;
};

bool lambda_8d2ff190_op_call(Holder** argument1)
{
  Holder* holder = *argument1;
  if (!holder->computed) {
    uint64_t* result = (uint64_t*)BSTCachedCalculation_op_call_7((uint64_t)holder->calculation);
    Actor* actor = (Actor*)GetAsActor_f((uint64_t)*result);
    holder->value = actor;
    if (!holder->computed)
      holder->computed = true;
  }
  TESNPC* npc = holder->value->GetNPC();
  uint32_t flags = *(uint32_t*)((char*)npc + 0x70);
  return ((flags >> 0x17) & 1) ? true : false;
}
}   // namespace f4m_140ab9880

// @f4 0x140ab98d0
// <lambda_21324943509c95e79b844b4f5bcfc417>::operator()   hudrollovermodel.cpp:272
namespace f4m_140ab98e0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_7(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

struct PointerView_300 {
    char unk[0x300];
    void* pointer;  // 300
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_7(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool lambda_21324943_op_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return reinterpret_cast<PointerView_300*>(GetCached(cache))->pointer != 0;
}
}   // namespace f4m_140ab98e0

// @f4 0x140ab9930
// <lambda_7fab286b50ae587482c2cefc440108d6>::operator()   hudrollovermodel.cpp:273
namespace f4m_140ab9940 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_7(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

struct FlagsView_130 {
    char unk[0x130];
    uint32_t flags;  // 130
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_7(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool lambda_7fab286b_op_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0xc0000;
}
}   // namespace f4m_140ab9940

// @f4 0x140ab99a0
// <lambda_cdaa485ba958184098f74a5de7f5a979>::operator()   hudrollovermodel.cpp:274
namespace f4m_140ab99b0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_7(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

struct FlagsView_130 {
    char unk[0x130];
    uint32_t flags;  // 130
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_7(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool lambda_cdaa485b_op_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0;
}
}   // namespace f4m_140ab99b0

// @f4 0x140ab9b00
// <lambda_b156a8d19ac618e5d25765ee6d910239>::operator()   hudrollovermodel.cpp:278
namespace f4m_140ab9b10 {
class TaskLookupKey;
class TaskLookupValue;
class TaskManager;

extern TaskManager* pPlayer_f;  // the manager the call goes to

TaskLookupValue** BSTCachedCalculation_op_call_7(TaskLookupKey* key);  // the slot for the key
void PlayerCharacter_CanActivateAtADistance(TaskManager* manager, TaskLookupValue* value);  // the call

// src: reasoned name (one instance of a forwarding template). Looks the held key up and passes what its slot
// holds to 0x140eba720 on the manager.
void lambda_b156a8d1_op_call(TaskLookupKey** holder)
{
    PlayerCharacter_CanActivateAtADistance(pPlayer_f, *BSTCachedCalculation_op_call_7(*holder));
}
}   // namespace f4m_140ab9b10

// @f4 0x140ab9ba0
// <lambda_33a5734724971f180416d95cc5dcee55>::operator()   hudrollovermodel.cpp:281
namespace f4m_140ab9bb0 {
struct Object;
struct Result0;
struct Type2_8;
struct Result1;
struct Type4_10;

struct Object
{
	unsigned __int64 u0;
	Type2_8* p8;
	Type4_10* p10;
};

struct Result0
{
	unsigned char u0;
};

struct Type2_8
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
};

struct Result1
{
	unsigned __int64 u0;
};

struct Type4_10
{
	unsigned __int64 u0;
	unsigned char u8;
};

extern unsigned __int64 pPlayer_f;
Result0* BSTCachedCalculation_op_call_9(unsigned __int64);
Result1* BSTCachedCalculation_op_call_7(unsigned __int64);
unsigned __int64 GetAsActor_f(unsigned __int64);
unsigned __int64 PlayerCharacter_GetActorDoingPlayerCommand(unsigned __int64);

unsigned char lambda_33a57347_op_call(Object* apThis)
{
	Result0* r0 = BSTCachedCalculation_op_call_9(apThis->u0);
	if (r0->u0)
	{
	Type2_8* v0 = apThis->p8;
	if (!v0->u8)
	{
	Result1* r1 = BSTCachedCalculation_op_call_7(apThis->p8->u10);
	unsigned __int64 r2 = GetAsActor_f(r1->u0);
	v0->u0 = r2;
	if (!v0->u8)
	{
	v0->u8 = 1;
	}
	}
	Type4_10* v1 = apThis->p10;
	if (!v1->u8)
	{
	unsigned __int64 r3 = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_f);
	v1->u0 = r3;
	if (!v1->u8)
	{
	v1->u8 = 1;
	}
	}
	unsigned __int64 v2 = v1->u0;
	if (v0->u0 == v2)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140ab9bb0

// @f4 0x140ab9c50
// <lambda_6a9bf61a07403d15e32d451c0a13a74c>::operator()   hudrollovermodel.cpp:283
namespace f4m_140ab9c60 {
extern "C" void* BSTCachedCalculation_op_call_9(void* self);
extern "C" void* BSTCachedCalculation_op_call_7(void* self);
extern "C" void* GetAsActor_f(void* self);
extern "C" bool Actor_GetCanDoFavor(void* self, uint32_t flags);

struct Cls_140ab9c60 {
    void* unk00;
    uint8_t unk08[8];
};

struct Cls_140ab9c60_b {
    void* unk00;
    uint8_t unk08;
    uint8_t unk09[7];
    void* unk10;
};

extern "C" bool lambda_6a9bf61a_op_call(Cls_140ab9c60* self)
{
    void* p = BSTCachedCalculation_op_call_9(self->unk00);
    if (*reinterpret_cast<uint8_t*>(p) != 0) {
        Cls_140ab9c60_b* b = *reinterpret_cast<Cls_140ab9c60_b**>(reinterpret_cast<uint8_t*>(self) + 8);
        if (b->unk08 == 0) {
            void* q = BSTCachedCalculation_op_call_7(b->unk10);
            void* r = GetAsActor_f(*reinterpret_cast<void**>(q));
            b->unk00 = r;
            if (b->unk08 == 0) {
                b->unk08 = 1;
            }
        }
        if (Actor_GetCanDoFavor(b->unk00, 0)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ab9c60

// @f4 0x140ab9cd0
// <lambda_634c9550a80b7df4c9e753043c1806a7>::operator()   hudrollovermodel.cpp:284
namespace f4m_140ab9ce0 {
extern "C" void* PlayerCharacter_GetActorDoingPlayerCommand(void* self);
extern "C" void* pPlayer_f;

struct FUN_140ab9ce0_Inner {
    void* unk00;
    uint8_t unk08;
};

struct FUN_140ab9ce0_Outer {
    FUN_140ab9ce0_Inner* unk00;
};

extern "C" bool lambda_634c9550_op_call(FUN_140ab9ce0_Outer* self)
{
    FUN_140ab9ce0_Inner* inner = self->unk00;
    if (inner->unk08 == 0) {
        void* result = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_f);
        inner->unk00 = result;
        if (inner->unk08 == 0) {
            inner->unk08 = 1;
        }
    }
    void* obj = inner->unk00;
    uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x130);
    return (flags & 0x1E0000U) == 0xE0000U;
}
}   // namespace f4m_140ab9ce0

// @f4 0x140ab9d30
// <lambda_ccbb3670fadf61ea13622aeccd277e23>::operator()   hudrollovermodel.cpp:285
namespace f4m_140ab9d40 {
struct Settings_140ab9d40
{
    char pad00[0x43c];
    uint32_t flags;     // 0x43c

    bool IsX() const { return (flags >> 9) & 1; }
};

struct LazyPtr_140ab9d40
{
    Settings_140ab9d40* value;  // 0x00
    bool valid;                 // 0x08
};

extern void* pPlayer_f;
Settings_140ab9d40* PlayerCharacter_GetActorDoingPlayerCommand(void* arg) throw();

bool lambda_ccbb3670_op_call(LazyPtr_140ab9d40** self)
{
    LazyPtr_140ab9d40* lazy = *self;
    if (!lazy->valid)
    {
        Settings_140ab9d40* v = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_f);
        lazy->value = v;
        if (!lazy->valid)
            lazy->valid = true;
    }
    uint32_t f = lazy->value->flags; return (f >> 9) & 1 ? true : false;
}
}   // namespace f4m_140ab9d40

// @f4 0x140ab9da0
// <lambda_cbd5779dc508b30efb9b5e3d90f1c272>::operator()   hudrollovermodel.cpp:286
namespace f4m_140ab9db0 {
// An optional value.
template <class T>
struct Optional {
    Optional& operator=(const T& other) {
        value = other;
        if (!hasValue) {
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

struct ProcessLists;
struct PlayerCharacter;
extern ProcessLists* pPlayer_f;
PlayerCharacter* PlayerCharacter_GetActorDoingPlayerCommand(ProcessLists* lists);

struct LazyPlayer {
    PlayerCharacter* Get() {
        if (!cached.hasValue) {
            cached = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_f);
        }
        return cached.value;
    }

    Optional<PlayerCharacter*> cached;
};

struct ConditionA;
struct ConditionB;
bool* BSTCachedCalculation_op_call_10(ConditionA* condition);
bool* BSTCachedCalculation_op_call_11(ConditionB* condition);

struct PlayerCheck {
    bool lambda_cbd5779d_op_call();

    LazyPlayer* player;
    ConditionA* first;
    ConditionB* second;
};

// True when there is a player and either the first condition is off or the second is on.
bool PlayerCheck::lambda_cbd5779d_op_call() {
    if (player->Get()) {
        if (!*BSTCachedCalculation_op_call_10(first) || *BSTCachedCalculation_op_call_11(second)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ab9db0

// @f4 0x140ab9e30
// <lambda_61e1e61813bbef4fe386dacf94668759>::operator()   hudrollovermodel.cpp:287
namespace f4m_140ab9e40 {
extern "C" void* pPlayer_f;
extern "C" void* PlayerCharacter_GetActorDoingPlayerCommand(void* arg);
extern "C" void TESObjectREFR_GetDisplayFullName(void* arg);

struct FUN_140ab9e40_Struct {
    void* unk00;
    uint8_t unk08;
};

extern "C" void lambda_61e1e618_op_call(FUN_140ab9e40_Struct** self)
{
    FUN_140ab9e40_Struct* obj = *self;
    if (obj->unk08 == 0) {
        void* result = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_f);
        obj->unk00 = result;
        if (obj->unk08 == 0) {
            obj->unk08 = 1;
        }
    }
    TESObjectREFR_GetDisplayFullName(obj->unk00);
}
}   // namespace f4m_140ab9e40

// @f4 0x140ab9e90
// <lambda_b74c8fcc508ca4ea192195472335efb7>::operator()   hudrollovermodel.cpp:288
namespace f4m_140ab9ea0 {
struct Object;
struct Type1_0;
struct Result0;
class Type3_0;
struct Type4_8;

struct Object
{
	Type1_0* p0;
	Type4_8* p8;
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	unsigned __int64 u8;
};

struct Result0
{
	Type3_0* p0;
};

class Type3_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual unsigned char V49();
};

struct Member8_Type4_8
{
	char data[0x8];
};

struct Type4_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type4_8 k8;
};

Result0* BSTCachedCalculation_op_call_7(unsigned __int64);
unsigned char lambda_cbd5779d_op_call(void*);

unsigned char lambda_b74c8fcc_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	Result0* r0 = BSTCachedCalculation_op_call_7(v0->u8);
	unsigned char r1 = r0->p0->V49();
	v0->u0 = (unsigned char)r1;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type4_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r2 = lambda_cbd5779d_op_call(&apThis->p8->k8);
	v1->u0 = (unsigned char)r2;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	if (!v1->u0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140ab9ea0

// @f4 0x140ab9f20
// <lambda_46d9b811a0317e3fbecbfe2986656634>::operator()   hudrollovermodel.cpp:290
namespace f4m_140ab9f30 {
void BSTValueEventSink_CopyEventData(uint64_t, uint64_t);
void BSTOptional_SetValue(uint64_t, uint64_t);

uint8_t lambda_46d9b811_op_call(int64_t *argument1)



{

  int64_t value1;

  uint8_t value2 [80];

  

  value1 = *argument1;

  if (*(char *)(value1 + 0x48) == '\0') {

    BSTValueEventSink_CopyEventData((uint64_t)(*(int64_t *)(value1 + 0x50) + 0x3b0),(uint64_t)(value2));

    BSTOptional_SetValue((uint64_t)(value1),(uint64_t)(value2));

  }

  if (*(char *)(value1 + 0x38) != '\0') {

    value1 = *argument1;

    if (*(char *)(value1 + 0x48) == '\0') {

      BSTValueEventSink_CopyEventData((uint64_t)(*(int64_t *)(value1 + 0x50) + 0x3b0),(uint64_t)(value2));

      BSTOptional_SetValue((uint64_t)(value1),(uint64_t)(value2));

    }

    if (*(char *)(value1 + 0x28) != '\0') {

      return 1;

    }

  }

  return 0;

}
}   // namespace f4m_140ab9f30

// @f4 0x140ab9fd0
// <lambda_9bcf67cdf5b7ad4112686341d81d9312>::operator()   hudrollovermodel.cpp:291
namespace f4m_140ab9fe0 {
// Block whose word at 0x10 carries the flag in bit 23.
struct FlagBlock
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t word;  // 0x10
};

FlagBlock** BSTCachedCalculation_op_call_7(void* object);

// Tells whether the flag of the state found through the object's key is set.
bool lambda_9bcf67cd_op_call(void** object)
{
    FlagBlock* block = *BSTCachedCalculation_op_call_7(*object);
    if ((block->word >> 0x17) & 1)
        return true;
    return false;
}
}   // namespace f4m_140ab9fe0

// @f4 0x140aba110
// <lambda_803b14990a23ca92a2a5bba6fa0715c5>::operator()   hudrollovermodel.cpp:294
namespace f4m_140aba120 {
struct TESObjectREFR;
struct ExtraDataList;

// Extra data flag that hides the activation prompt.
enum ExtraFlag // src: PDB 1.10.155
{
    EXTRA_FLAG_BLOCK_ACTIVATE_TEXT = 8
};

// Cached value of a calculation over a reference pointer.
struct CachedRef // src: PDB 1.10.155 (NiPointer<TESObjectREFR>)
{
    TESObjectREFR *m_pObject; // 0x00
};

struct TESObjectREFR // src: CommonLibF4
{
    unsigned char m_pad000[0x100];
    ExtraDataList *spExtraList; // 0x100 (BSTSmartPointer<ExtraDataList>)
};

// Functor of the inner boolean calculation.
struct BoolFunctor // src: PDB 1.10.155
{
    void *m_pCalc;  // 0x00
    void *m_pOther; // 0x08
};

// Boolean calculation result with a lazy value.
struct BoolCalculation // src: PDB 1.10.155 (BSTCachedCalculation)
{
    bool m_bValue;    // 0x00
    bool m_bHasValue; // 0x01
    unsigned char m_pad002[6];
    BoolFunctor m_functor; // 0x08
};

// The cached-calculation functor this operator() belongs to.
struct OuterFunctor // src: PDB 1.10.155
{
    void *m_pCalc;             // 0x00
    BoolCalculation *m_pCache; // 0x08
};

extern CachedRef *BSTCachedCalculation_op_call_7(void *calculation);
extern bool ExtraDataList_GetExtraFlag(ExtraDataList *extraData, ExtraFlag flag);
extern bool lambda_3e3c1b40_op_call(BoolFunctor *functor);

// src: PDB 1.10.155 <lambda_803b14990a23ca92a2a5bba6fa0715c5>::operator()
bool lambda_803b1499_op_call(OuterFunctor *self)
{
    ExtraDataList *extraList = BSTCachedCalculation_op_call_7(self->m_pCalc)->m_pObject->spExtraList;
    if ( !ExtraDataList_GetExtraFlag(extraList, EXTRA_FLAG_BLOCK_ACTIVATE_TEXT) )
    {
        BoolCalculation *cache = self->m_pCache;
        if ( !cache->m_bHasValue )
        {
            bool value = lambda_3e3c1b40_op_call(&cache->m_functor);
            cache->m_bValue = value;
            if ( !cache->m_bHasValue )
                cache->m_bHasValue = true;
        }
        if ( !cache->m_bValue )
            return false;
    }
    return true;
}
}   // namespace f4m_140aba120

// @f4 0x140aba1a0
// <lambda_27307e644cef560395096094fcb202ea>::operator()   hudrollovermodel.cpp:297
namespace f4m_140aba1b0 {
extern "C" uint8_t* BSTCachedCalculation_op_call_9(void* self);
extern "C" void* BSTCachedCalculation_op_call_7(void* self);
extern "C" void* GetAsActor_f(void* self);

struct FUN_140aba1b0_Inner {
    void* unk00;
    uint8_t unk08;
    uint8_t unk09[7];
    void* unk10;
};

struct FUN_140aba1b0_Outer {
    void* unk00;
    FUN_140aba1b0_Inner* unk08;
};

extern "C" bool lambda_27307e64_op_call(FUN_140aba1b0_Outer* self)
{
    uint8_t* p = BSTCachedCalculation_op_call_9(self->unk00);
    if (*p != 0) {
        FUN_140aba1b0_Inner* inner = self->unk08;
        if (inner->unk08 == 0) {
            void* r = BSTCachedCalculation_op_call_7(inner->unk10);
            void* v = GetAsActor_f(*(void**)r);
            inner->unk00 = v;
            if (inner->unk08 == 0) {
                inner->unk08 = 1;
            }
        }
        uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(inner->unk00) + 0x130);
        flags &= 0x1e0000;
        if (flags == 0xe0000) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140aba1b0

// @f4 0x140aba230
// <lambda_54915b0cf400b281a72ec264f490fd67>::operator()   hudrollovermodel.cpp:298
namespace f4m_140aba240 {
// The object the cached value points at.  src: reasoned name
struct CachedValue
{
    char pad0[0x130];
    unsigned int m_uiField130;  // +0x130
};

// The lazy source the value is cached in.  src: reasoned name
struct CachedSource
{
    CachedValue* m_pValue;    // +0x00
    unsigned char m_bReady;   // +0x08
    char pad09[7];            // +0x09
    void* m_pOwner;           // +0x10
};

// The object the check runs on.  src: reasoned name
struct CheckOwner
{
    void* m_pField0;        // +0x00
    CachedSource* m_pSource;  // +0x08
};

void* BSTCachedCalculation_op_call_9(void* aSelf);
void** BSTCachedCalculation_op_call_7(void* aOwner);
CachedValue* GetAsActor_f(void* aItem);

// True when the owner is enabled and the cached value has the expected kind.
// src: reasoned name
bool lambda_54915b0c_op_call(CheckOwner* self)
{
    if (*(unsigned char*)BSTCachedCalculation_op_call_9(self->m_pField0) != 0)
    {
        CachedSource* source = self->m_pSource;
        if (!source->m_bReady)
        {
            source->m_pValue = GetAsActor_f(*BSTCachedCalculation_op_call_7(source->m_pOwner));
            if (!source->m_bReady)
                source->m_bReady = 1;
        }
        if ((source->m_pValue->m_uiField130 & 0x1E0000) == 0x100000)
            return true;
    }
    return false;
}
}   // namespace f4m_140aba240

// @f4 0x140aba2c0
// <lambda_0428deb98bd87901ae050e52d1688345>::operator()   hudrollovermodel.cpp:299
namespace f4m_140aba2d0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use (filled by 0x140ac8f00).
struct LazyBoolValue {
    bool value;    // 00
    bool present;  // 01
};

// src: reasoned name. A functor holding a lazy test and a lazily cached object.
struct LazyTestAndObject {
    void* test;             // 00
    HeldLazyCache* cache;   // 08
};

LazyBoolValue* BSTCachedCalculation_op_call_9(void* test);  // fills the lazy test on first use
CachedObject** BSTCachedCalculation_op_call_7(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

struct FlagsView_2d0 {
    char unk[0x2d0];
    uint32_t flags;  // 2d0
};

// Whether flag bit 26 is set.
inline bool HasFlag26(CachedObject* object)
{
    return (reinterpret_cast<FlagsView_2d0*>(object)->flags >> 26) & 1;
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_7(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template). True when the lazy test passes and the cached object
// passes the further test.
bool lambda_0428deb9_op_call(LazyTestAndObject* functor)
{
    if (BSTCachedCalculation_op_call_9(functor->test)->value && HasFlag26(GetCached(functor->cache))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140aba2d0

// @f4 0x140aba350
// <lambda_bca777f3c00622c7e7aaadeb627bd563>::operator()   hudrollovermodel.cpp:300
namespace f4m_140aba360 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use (filled by 0x140ac8f00).
struct LazyBoolValue {
    bool value;    // 00
    bool present;  // 01
};

// src: reasoned name. A functor holding a lazy test and a lazily cached object.
struct LazyTestAndObject {
    void* test;             // 00
    HeldLazyCache* cache;   // 08
};

LazyBoolValue* BSTCachedCalculation_op_call_9(void* test);  // fills the lazy test on first use
CachedObject** BSTCachedCalculation_op_call_7(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

struct FlagsView_43c {
    char unk[0x43c];
    uint32_t flags;  // 43c
};

// Whether flag bit 9 is set.
inline bool HasFlag9(CachedObject* object)
{
    return (reinterpret_cast<FlagsView_43c*>(object)->flags >> 9) & 1;
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_7(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template). True when the lazy test passes and the cached object
// passes the further test.
bool lambda_bca777f3_op_call(LazyTestAndObject* functor)
{
    if (BSTCachedCalculation_op_call_9(functor->test)->value && HasFlag9(GetCached(functor->cache))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140aba360

// @f4 0x140aba3e0
// <lambda_de2e78296680cee40c0ba07f7abfa906>::operator()   hudrollovermodel.cpp:301
namespace f4m_140aba3f0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use (filled by 0x140ac8f00).
struct LazyBoolValue {
    bool value;    // 00
    bool present;  // 01
};

// src: reasoned name. A functor holding a lazy test and a lazily cached object.
struct LazyTestAndObject {
    void* test;             // 00
    HeldLazyCache* cache;   // 08
};

LazyBoolValue* BSTCachedCalculation_op_call_9(void* test);  // fills the lazy test on first use
CachedObject** BSTCachedCalculation_op_call_7(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

bool ActorUtils_PlayerCanCommandHealTarget(CachedObject* object);  // the further test

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_7(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template). True when the lazy test passes and the cached object
// passes the further test.
bool lambda_de2e7829_op_call(LazyTestAndObject* functor)
{
    if (BSTCachedCalculation_op_call_9(functor->test)->value && ActorUtils_PlayerCanCommandHealTarget(GetCached(functor->cache))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140aba3f0

// @f4 0x140aba450
// <lambda_bcb0777f24ecc0da350bf59835cbf182>::operator()   hudrollovermodel.cpp:303
namespace f4m_140aba460 {
class TaskManager;
extern TaskManager* pPlayer_f;  // the object the event is sent to

void BGSEntryPoint_HandleEntryPoint(uint32_t event, TaskManager* target, void* subject, void* result);  // sends the event
void* BSTCachedCalculation_op_call_12(void* source);  // the subject for the source

// src: reasoned name. Holds the source.
struct SubjectSourceHolder {
    void* source;  // 00
};

// src: reasoned name. Asks for a float about the holder's subject with event 0x4a (zero when unanswered).
float lambda_bcb0777f_op_call(SubjectSourceHolder* holder)
{
    void* subject = BSTCachedCalculation_op_call_12(holder->source);
    float result = 0.0f;
    BGSEntryPoint_HandleEntryPoint(0x4a, pPlayer_f, subject, &result);
    return result;
}
}   // namespace f4m_140aba460

// @f4 0x140aba560
// <lambda_eb2c4bf419e6ce28e998930bc9af490e>::operator()   hudrollovermodel.cpp:307
namespace f4m_140aba570 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

extern unsigned __int64 pPlayer_f;
unsigned __int64 BSTCachedCalculation_op_call_12(unsigned __int64);
void BGSEntryPoint_HandleEntryPoint(unsigned int, unsigned __int64, unsigned __int64, Arg1*);

Arg1* lambda_eb2c4bf4_op_call(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u0;
	unsigned __int64 r0 = BSTCachedCalculation_op_call_12(v0);
	unsigned __int64 v1 = r0;
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	BGSEntryPoint_HandleEntryPoint(0x51, pPlayer_f, v1, apArg1);
	return apArg1;
}
}   // namespace f4m_140aba570

// @f4 0x140aba5c0
// <lambda_8c4b69ea8aadc09485387871fd40dc53>::operator()   hudrollovermodel.cpp:308
namespace f4m_140aba5d0 {
uint64_t BSTCachedCalculation_op_call_13(uint64_t);

uint8_t lambda_8c4b69ea_op_call(uint64_t *argument1)



{

  char *value1;

  int64_t value2;

  

  value1 = (char *)*argument1;

  if (value1[1] == '\0') {

    value1[0] = '\x01';

    value1[1] = '\x01';

  }

  if (*value1 != '\0') {

    value2 = BSTCachedCalculation_op_call_13((uint64_t)(argument1[1]));

    if (*(short *)(value2 + 8) != 0) {

      return static_cast<uint8_t>(1);

    }

  }

  return static_cast<uint8_t>(0);

}
}   // namespace f4m_140aba5d0

// @f4 0x140aba610
// <lambda_9c0f91c20604154d6f1721f87dfa16b4>::operator()   hudrollovermodel.cpp:310
namespace f4m_140aba620 {
struct Object;
struct Result0;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

Result0* BSTCachedCalculation_op_call_7(unsigned __int64);
void TESObjectREFR_GetActivateText(unsigned __int64, Arg1*);

Arg1* lambda_9c0f91c2_op_call(Object* apThis, Arg1* apArg1)
{
	Result0* r0 = BSTCachedCalculation_op_call_7(apThis->u0);
	unsigned __int64 v0 = r0->u0;
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	TESObjectREFR_GetActivateText(v0, apArg1);
	return apArg1;
}
}   // namespace f4m_140aba620

// @f4 0x140aba660
// <lambda_cb0ee6111ae68c35867d2fc05764dafd>::operator()   hudrollovermodel.cpp:311
namespace f4m_140aba670 {
class LookupKeyA670;
// src: reasoned name. What the lookup returns; its 16-bit value at +8 is tested.
struct LookupValueA670 {
    char unk00[8];
    uint16_t value;  // 08
};

LookupValueA670* BSTCachedCalculation_op_call_14(LookupKeyA670* key);  // finds the value for the key

// src: reasoned name. Whether the held key's value is not zero.
bool lambda_cb0ee611_op_call(LookupKeyA670* const* holder)
{
    return BSTCachedCalculation_op_call_14(*holder)->value != 0;
}
}   // namespace f4m_140aba670

// @f4 0x140aba6a0
// <lambda_b9f595b149132af044412d54a73e03d1>::operator()   hudrollovermodel.cpp:315
namespace f4m_140aba6b0 {
struct Object;
struct Type1_0;
struct Type2_8;
struct Result1;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Type2_8
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
};

struct Result1
{
	unsigned __int64 u0;
};

unsigned char lambda_33a57347_op_call(void*);
Result1* BSTCachedCalculation_op_call_7(unsigned __int64);
unsigned __int64 GetAsActor_f(unsigned __int64);
unsigned char ActorUtils_IsInRoboticsExpertCommandMode(unsigned __int64);

unsigned char lambda_b9f595b1_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = lambda_33a57347_op_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u8)
	{
	Result1* r1 = BSTCachedCalculation_op_call_7(v1->u10);
	unsigned __int64 r2 = GetAsActor_f(r1->u0);
	v1->u0 = r2;
	if (!v1->u8)
	{
	v1->u8 = 1;
	}
	}
	unsigned char r3 = ActorUtils_IsInRoboticsExpertCommandMode(v1->u0);
	if ((unsigned char)r3)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140aba6b0

// @f4 0x140aba760
// <lambda_ffd5fc989af2362490fe5078ce0c7b78>::operator()   hudrollovermodel.cpp:317
namespace f4m_140aba770 {
// src: PDB 1.10.155 0x140aba770 (function name)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps named by
// their offset)

class Actor;
class HandleManager;

// src: PDB 1.10.155 (class, the first base)
class TESObjectREFR : public TESForm
{
};

// src: PDB 1.10.155 0x140154ea0 (GetAsActor, the shared map has no name at this address)
Actor* GetAsActor_f(TESForm* apForm);

namespace ActorUtils
{
    // src: PC_PDB_2019 0x140ca55d0
    bool PlayerCanCommandHealTarget(const Actor& arActor);
}

// src: PDB 1.10.155 (class template, the buffer, the flag and the accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer; // 00
    bool hasValue;
};

template <class T, class TManager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the dereference and the conversion)
template <class T>
class BSPointerHandleSmartPointer
{
public:
    operator TESObjectREFR*() const { return pPtr; }

    TESObjectREFR* pPtr;
};

template <class TFunctor>
class BSTCachedCalculation;

class lambda_074410dcc3ce31d6802da231c5da58b1;
class lambda_1ee2024255ac0b03dad68359438f6a67;
class lambda_f1836b7b055ebbb1e533311ab360df81;
class lambda_59617e426cc06fa2410013e3392d5698;
class lambda_33a5734724971f180416d95cc5dcee55;
class lambda_40b589f9a58862e06d90d81d11324596;
class lambda_634c9550a80b7df4c9e753043c1806a7;
class lambda_ccbb3670fadf61ea13622aeccd277e23;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_074410dcc3ce31d6802da231c5da58b1
{
public:
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > operator()() const;

    BSTCachedCalculation<class lambda_d0d58322d3b4799b11583f63f6222ee9>& activatePickRefHandle; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member)
template <>
class BSTCachedCalculation<lambda_074410dcc3ce31d6802da231c5da58b1>
    : protected BSTOptional<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > >
{
public:
    // BSTCachedCalculation<lambda_074410dcc3ce31d6802da231c5da58b1>::operator() (src: PDB 1.10.155): the shared map
    // has no name at this address.
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& BSTCachedCalculation_op_call_7();

    lambda_074410dcc3ce31d6802da231c5da58b1 Functor; // 10
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_1ee2024255ac0b03dad68359438f6a67
{
public:
    Actor* operator()() const { return GetAsActor_f(spPickRef.BSTCachedCalculation_op_call_7()); }

    BSTCachedCalculation<lambda_074410dcc3ce31d6802da231c5da58b1>& spPickRef; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67> : protected BSTOptional<Actor*>
{
public:
    Actor*& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_1ee2024255ac0b03dad68359438f6a67 Functor; // 10
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_f1836b7b055ebbb1e533311ab360df81
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member)
template <>
class BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81> : protected BSTOptional<bool>
{
public:
    // BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81>::operator() (src: PDB 1.10.155): the shared map
    // has no name at this address.
    bool& BSTCachedCalculation_op_call_9();

    lambda_f1836b7b055ebbb1e533311ab360df81 Functor; // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_de2e78296680cee40c0ba07f7abfa906
{
public:
    bool operator()() const
    {
        return pickRefIsActor.BSTCachedCalculation_op_call_9() && ActorUtils::PlayerCanCommandHealTarget(*pickRefActor());
    }

    BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81>& pickRefIsActor; // 00
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;   // 08
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_de2e78296680cee40c0ba07f7abfa906> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_de2e78296680cee40c0ba07f7abfa906 Functor; // 08
};

// src: PDB 1.10.155 0x140ab9c60 (the shared map has no name at this address)
bool lambda_6a9bf61a_op_call(const class lambda_6a9bf61a07403d15e32d451c0a13a74c* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_6a9bf61a07403d15e32d451c0a13a74c
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_f1836b7b055ebbb1e533311ab360df81>& pickRefIsActor; // 00
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;   // 08
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_6a9bf61a07403d15e32d451c0a13a74c> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_6a9bf61a_op_call(&Functor));
        return this->QValue();
    }

    lambda_6a9bf61a07403d15e32d451c0a13a74c Functor; // 08
};

// src: PDB 1.10.155 0x140ab9f30 (the shared map has no name at this address)
bool lambda_46d9b811_op_call(const class lambda_46d9b811a0317e3fbecbfe2986656634* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's capture and its call operator)
class lambda_46d9b811a0317e3fbecbfe2986656634
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_59617e426cc06fa2410013e3392d5698>& viewCasterEvent; // 00
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_46d9b811_op_call(&Functor));
        return this->QValue();
    }

    lambda_46d9b811a0317e3fbecbfe2986656634 Functor; // 08
};

// src: PDB 1.10.155 0x140aba6b0 (the shared map has no name at this address)
bool lambda_b9f595b1_op_call(const class lambda_b9f595b149132af044412d54a73e03d1* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_b9f595b149132af044412d54a73e03d1
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_33a5734724971f180416d95cc5dcee55>& pickRefIsActorDoingPlayerCommand; // 00
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;                     // 08
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_b9f595b1_op_call(&Functor));
        return this->QValue();
    }

    lambda_b9f595b149132af044412d54a73e03d1 Functor; // 08
};

// src: PDB 1.10.155 0x140ab9db0 (the shared map has no name at this address)
bool lambda_cbd5779d_op_call(const class lambda_cbd5779dc508b30efb9b5e3d90f1c272* apClosure);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_cbd5779dc508b30efb9b5e3d90f1c272
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_40b589f9a58862e06d90d81d11324596>& pactorDoingPlayerCommand;              // 00
    BSTCachedCalculation<lambda_634c9550a80b7df4c9e753043c1806a7>& commandedActorIsEssentialDown;         // 08
    BSTCachedCalculation<lambda_ccbb3670fadf61ea13622aeccd277e23>& commandedActorCanEssentialDownSpeak; // 10
};

// src: PDB 1.10.155 (class template instance, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_cbd5779d_op_call(&Functor));
        return this->QValue();
    }

    lambda_cbd5779dc508b30efb9b5e3d90f1c272 Functor; // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda's captures and its call operator)
class lambda_ffd5fc989af2362490fe5078ce0c7b78
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_6a9bf61a07403d15e32d451c0a13a74c>& targetActorCanDoFavor;             // 00
    BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634>& playerShouldActivate;              // 08
    BSTCachedCalculation<lambda_de2e78296680cee40c0ba07f7abfa906>& targetActorNeedsStimpak;           // 10
    BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1>& inRoboticsExpertCommandMode;       // 18
    BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272>& hasActorDoingPlayerCommand;       // 20
};

// src: PDB 1.10.155 0x140aba770 (the lambda's call operator)
bool lambda_ffd5fc989af2362490fe5078ce0c7b78::operator()() const
{
    return targetActorCanDoFavor() || (playerShouldActivate() ? (targetActorNeedsStimpak() || inRoboticsExpertCommandMode()) : hasActorDoingPlayerCommand());
}
}   // namespace f4m_140aba770

// @f4 0x140aba8b0
// <lambda_6145f1eda885274318df2f335ddaa38b>::operator()   hudrollovermodel.cpp:318
namespace f4m_140aba8c0 {
// addr: 0x140aba8c0
// src: public symbols, PC_PDB_2019 0x140aba8c0
// HUDRolloverModel.cpp lambda: reads the cached value under the model's lock.

struct HUDRolloverModel_140aba8c0
{
    uint8_t pad000[0x440];
    uint32_t value;
    bool hasValue;
    uint8_t pad445[7];
    BSSpinLock lock;
};

struct Lambda_140aba8c0
{
    uint32_t lambda_6145f1ed_op_call();

    HUDRolloverModel_140aba8c0* self;
};

uint32_t Lambda_140aba8c0::lambda_6145f1ed_op_call()
{
    HUDRolloverModel_140aba8c0* model = self;
    uint32_t result[3];
    BSAutoLock<BSSpinLock> guard(model->lock);
    if (model->hasValue)
    {
        result[0] = model->value;
    }
    return result[0];
}
}   // namespace f4m_140aba8c0

// @f4 0x140aba950
// <lambda_0ce233d3bad50b74c99f40332cc593d6>::operator()   hudrollovermodel.cpp:319
namespace f4m_140aba960 {
int lambda_6145f1ed_op_call(void* src);
void** BSTCachedCalculation_op_call_7(void* p);
void UIUtils_GetHUDTextForCommandOnTarget(int a, void* b);

struct LazyInt_140aba960 {
    int value;
    bool valid;
    char pad[3];
    char src[8];

    int Get()
    {
        if (!valid) {
            int v = lambda_6145f1ed_op_call(src);
            value = v;
            if (!valid)
                valid = true;
        }
        return value;
    }
};

struct Holder_140aba960 {
    LazyInt_140aba960* lazy;
    void* other;
};

void lambda_0ce233d3_op_call(Holder_140aba960* self)
{
    void* b = *BSTCachedCalculation_op_call_7(self->other);
    UIUtils_GetHUDTextForCommandOnTarget(self->lazy->Get(), b);
}
}   // namespace f4m_140aba960

// @f4 0x140aba9c0
// <lambda_38a82a0ef9498c3b7431d859fae8c5a9>::operator()   hudrollovermodel.cpp:320
namespace f4m_140aba9d0 {
// A lazily filled character cached in a stream reader.  src: layout from the
// read pattern (value at +0, ready flag at +4, source pointer at +8).
struct CachedCharReader {
    int32_t value;
    bool ready;
    void* source;
};

struct CharReaderHolder {
    CachedCharReader* reader;
};

int lambda_6145f1ed_op_call(void** source);

bool lambda_38a82a0e_op_call(CharReaderHolder* holder)
{
    CachedCharReader* reader = holder->reader;
    if (!reader->ready)
    {
        reader->value = lambda_6145f1ed_op_call(&reader->source);
        if (!reader->ready)
            reader->ready = true;
    }
    if (reader->value == 0)
        goto fail;

    reader = holder->reader;
    if (!reader->ready)
    {
        reader->value = lambda_6145f1ed_op_call(&reader->source);
        if (!reader->ready)
            reader->ready = true;
    }
    if (reader->value == 13)
        goto fail;
    return true;

fail:
    return false;
}
}   // namespace f4m_140aba9d0

// @f4 0x140abaa60
// <lambda_8b438faee5213a593ea2ed1c4a5ecccb>::operator()   hudrollovermodel.cpp:325
namespace f4m_140abaa70 {
// addr: 0x140abaa70
// src: reasoned name, PC_PDB_2019 0x140abaa70 lambda in HUDRolloverModel

struct Process_140abaa70;

struct Form_140abaa70
{
    char pad00[0x32];
    unsigned short formType;  // 0x32
};

struct Topic_140abaa70
{
    char pad00[0x20];
    Form_140abaa70* owner;  // 0x20
    char pad28[0x1c];
    unsigned char flags;  // 0x44
};

struct Greeting_140abaa70
{
    char pad00[0x18];
    Topic_140abaa70* topic;  // 0x18
};

struct Actor_140abaa70
{
    char pad000[0x300];
    Process_140abaa70* currentProcess;  // 0x300
};

struct Lazy_140abaa70
{
    Actor_140abaa70* value;
    bool init;
    void* src;
};

struct Lambda_140abaa70
{
    void* first;
    Lazy_140abaa70* lazy;
};

extern bool* BSTCachedCalculation_op_call_9(void* p);
extern void** BSTCachedCalculation_op_call_7(void* p);
extern Actor_140abaa70* GetAsActor_f(void* p);
extern void* AIProcess_GetGreetingInfo(Process_140abaa70* p);  // AIProcess::GetGreetingInfo

bool lambda_8b438fae_op_call(Lambda_140abaa70* self)
{
    if (*BSTCachedCalculation_op_call_9(self->first))
    {
    Lazy_140abaa70* lazy = self->lazy;
    if (!lazy->init)
    {
        Actor_140abaa70* v = GetAsActor_f(*BSTCachedCalculation_op_call_7(lazy->src));
        if (lazy->init)
        {
            lazy->value = v;
        }
        else
        {
            lazy->value = v;
            lazy->init = true;
        }
    }
        Process_140abaa70* proc = lazy->value->currentProcess;
        if (proc)
        {
            Greeting_140abaa70* g = (Greeting_140abaa70*)AIProcess_GetGreetingInfo(proc);
            if (g && g->topic)
            {
                Topic_140abaa70* t = g->topic;
                if ((t->flags & 1) || (t->owner && t->owner->formType == 0x17))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140abaa70

// @f4 0x140abab80
// <lambda_d446bb1e501fc3edb675fd42c15d57eb>::operator()   hudrollovermodel.cpp:348
namespace f4m_140abab90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object4* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object5
{
    uint8_t pad0[0x4c];
    unsigned char m4c; // +0x4c
};

extern Object5* DAT_1458ceb30;
unsigned char lambda_38a82a0e_op_call(void*);
unsigned char lambda_8b438fae_op_call(void*);

bool lambda_d446bb1e_op_call(Object* apArg1)
{
    Object2* value2 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        value->m0 = lambda_38a82a0e_op_call(&apArg1->m0->m8);
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value2 = value;
    }
    void* value8 = value2;
    if (value2->m0 != 0)
    {
        Object3* value4 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3* value3 = apArg1->m8;
            value3->m0 = lambda_8b438fae_op_call(apArg1->m8->m8);
            if (value3->m1 == 0)
            {
                value3->m1 = 1;
            }
            value4 = value3;
        }
        if (value4->m0 == 0)
        {
            Object4* value7 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object4* value5 = apArg1->m10;
                apArg1->m10->m0 = DAT_1458ceb30->m4c;
                value5->m1 = 1;
                value7 = value5;
            }
            if (value7->m0 == 0)
            {
                return false;
            }
        }
        value8 = value4;
    }
    return true;
}
}   // namespace f4m_140abab90

// @f4 0x140abac30
// <lambda_5b6056a262a5c680b64bf6e4978d8f45>::operator()   hudrollovermodel.cpp:350
namespace f4m_140abac40 {
class TaskLookupKey;
class TaskLookupValue;
class TaskManager;

extern TaskManager* pPlayer_f;  // the manager the call goes to

TaskLookupValue** BSTCachedCalculation_op_call_7(TaskLookupKey* key);  // the slot for the key
void PlayerCharacter_CloseEnoughForPlayerToActivate(TaskManager* manager, TaskLookupValue* value);  // the call

// src: reasoned name (one instance of a forwarding template). Looks the held key up and passes what its slot
// holds to 0x140eb71f0 on the manager.
void lambda_5b6056a2_op_call(TaskLookupKey** holder)
{
    PlayerCharacter_CloseEnoughForPlayerToActivate(pPlayer_f, *BSTCachedCalculation_op_call_7(*holder));
}
}   // namespace f4m_140abac40

// @f4 0x140abac80
// <lambda_06ab170b73f3a4569c7d0a58ea7dbe8c>::operator()   hudrollovermodel.cpp:351
namespace f4m_140abac90 {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;
struct Result2;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
	Type3_10* p10;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

struct Type3_10
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	unsigned __int64 u8;
};

struct Result2
{
	unsigned __int64 u0;
};

extern unsigned __int64 pPlayer_f;
unsigned char lambda_cbd5779d_op_call(void*);
unsigned char lambda_33a57347_op_call(void*);
Result2* BSTCachedCalculation_op_call_7(unsigned __int64);
unsigned char PlayerCharacter_CloseEnoughForPlayerToActivate(unsigned __int64, unsigned __int64);

unsigned char lambda_06ab170b_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = lambda_cbd5779d_op_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r1 = lambda_33a57347_op_call(&apThis->p8->k8);
	v1->u0 = (unsigned char)r1;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	if (v1->u0)
	{
	Type3_10* v2 = apThis->p10;
	if (!v2->u1)
	{
	Result2* r2 = BSTCachedCalculation_op_call_7(apThis->p10->u8);
	unsigned char r3 = PlayerCharacter_CloseEnoughForPlayerToActivate(pPlayer_f, r2->u0);
	v2->u0 = (unsigned char)r3;
	if (!v2->u1)
	{
	v2->u1 = 1;
	}
	}
	if (v2->u0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140abac90

// @f4 0x140abad40
// <lambda_17c8e1723a9269070a64809a12121241>::operator()   hudrollovermodel.cpp:352
namespace f4m_140abad50 {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x458.
struct ValueSource458 {
    char unk00[0x458];
    char value[1];  // 458
};

void BSTValueEventSink_CopyEventData_3(const void* value, CopiedValue* out);  // fills the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder458 {
    ValueSource458* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source's value and returns it.
CopiedValue* lambda_17c8e172_op_call(const ValueSourceHolder458* holder, CopiedValue* out)
{
    BSTValueEventSink_CopyEventData_3(holder->source->value, out);
    return out;
}
}   // namespace f4m_140abad50

// @f4 0x140abad90
// <lambda_34357358392e405b1fc4c5107cadc693>::operator()   hudrollovermodel.cpp:353
namespace f4m_140abada0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object3
{
    uint8_t pad0[0xce8];
    int mce8; // +0xce8
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

extern Object3* pPlayer_f;
unsigned char lambda_06ab170b_op_call(void*, void*);
Object5* BSTCachedCalculation_op_call_15(void*);

bool lambda_34357358_op_call(Object* apArg1)
{
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        apArg1->m0->m0 = (pPlayer_f->mce8 == 1);
        value->m1 = 1;
        value3 = value;
    }
    if (value3->m0 == 0)
    {
        Object4* value5 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object4* value4 = apArg1->m8;
            value4->m0 = lambda_06ab170b_op_call(&apArg1->m8->m8, value3);
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value5 = value4;
        }
        if (value5->m0 == 0 && BSTCachedCalculation_op_call_15(apArg1->m10)->m4 != 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140abada0

// @f4 0x140abae30
// <lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b>::operator()   hudrollovermodel.cpp:360
namespace f4m_140abae40 {
extern const char DAT_142c4bb83[];

extern "C" bool BSStringT_Set(void* str, const char* text, size_t length) throw();

struct HUDRolloverNameEntry
{
    char* text;
    uint16_t length;
    uint16_t capacity;
    void* refCounted;
    uint32_t value18;
    uint8_t flag1c;

    HUDRolloverNameEntry(const HUDRolloverNameEntry& other) throw()
    {
        text = 0;
        length = 0;
        capacity = 0;
        const char* src = DAT_142c4bb83;
        if (other.text)
            src = other.text;
        BSStringT_Set(this, src, 0);
        refCounted = other.refCounted;
        if (other.refCounted)
            _InterlockedIncrement((long*)((uint8_t*)other.refCounted + 8));
        value18 = other.value18;
        flag1c = other.flag1c;
    }
};

struct HUDRolloverSource
{
    uint32_t flags;
    uint32_t unk04;
    HUDRolloverNameEntry inlineEntry;
};

struct HUDRolloverHolder
{
    HUDRolloverSource* source;
};

struct lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b
{
    HUDRolloverNameEntry operator()() const;
};

// src: PC_PDB_2019 0x140abae40
// src: PC_PDB_2019 0x140abae40
HUDRolloverNameEntry lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b::operator()() const
{
    HUDRolloverSource* source = ((HUDRolloverHolder*)this)->source;
    const HUDRolloverNameEntry* entry;
    if ((source->flags & 0x80000000u) != 0)
        entry = &source->inlineEntry;
    else
        entry = *(HUDRolloverNameEntry**)((uint8_t*)source + 8);
    return *entry;
}
}   // namespace f4m_140abae40

// @f4 0x140abaec0
// <lambda_9752f469a9b2d5eac66e3c36816f3150>::operator()   hudrollovermodel.cpp:361
namespace f4m_140abaed0 {
// Returns a copy of the info block (+0x20) of the first entry in the referenced small array (BSTSmallArray layout:
// top bit of the capacity word marks the inline buffer): its BSString text (set via BSStringT_Set, "" when empty),
// counted object, value and flag. Real names unknown.

extern const char DAT_142c4bb83[];   // ""

// src: modding community (BSStringT<char>)
struct BSString140abaed0
{
    BSString140abaed0(const BSString140abaed0& other) : data(0), length(0), capacity(0)
    {
        BSStringT_Set(other.data ? other.data : DAT_142c4bb83, 0);
    }
    void BSStringT_Set(const char* text, uint32_t length) throw();

    char* data;         // 00
    uint16_t length;    // 08
    uint16_t capacity;  // 0a
};

// src: Gamebryo (NiRefObject)
struct NiRefObject140abaed0
{
    void* vtable;                 // 00
    volatile long m_uiRefCount;   // 08
};

// src: Gamebryo (NiPointer<T> copy)
struct NiPointer140abaed0
{
    NiPointer140abaed0(const NiPointer140abaed0& other) : m_pObject(other.m_pObject)
    {
        if (other.m_pObject)
            _InterlockedIncrement(&other.m_pObject->m_uiRefCount);
    }

    NiRefObject140abaed0* m_pObject;
};

struct Info140abaed0
{
    BSString140abaed0 text;          // 00
    NiPointer140abaed0 object;       // 10
    uint32_t value;                  // 18
    bool flag;                       // 1c
};

struct Entry140abaed0
{
    char unk00[0x20];
    Info140abaed0 info;              // 20
};

struct EntrySmallArray140abaed0
{
    const Entry140abaed0& front() const
    {
        const Entry140abaed0* items = (capacity & 0x80000000) ? (const Entry140abaed0*)local : (const Entry140abaed0*)heap;
        return items[0];
    }

    uint32_t capacity;   // 00
    union
    {
        void* heap;      // 08
        char local[8];
    };
};

struct Owner140abaed0
{
    Info140abaed0 GetFirstInfo() const;

    EntrySmallArray140abaed0* entries;   // 00
};

Info140abaed0 Owner140abaed0::GetFirstInfo() const
{
    return entries->front().info;
}
}   // namespace f4m_140abaed0

// @f4 0x140abaf50
// <lambda_504b000d0cf4951e8612e09f1b67a40c>::operator()   hudrollovermodel.cpp:362
namespace f4m_140abaf60 {
class LookupKeyAF60;
uint32_t* BSTCachedCalculation_op_call_15(LookupKeyAF60* key);  // finds the value for the key

// src: reasoned name. Looks the held key up and returns the 32-bit value found.
uint32_t lambda_504b000d_op_call(LookupKeyAF60* const* holder)
{
    return *BSTCachedCalculation_op_call_15(*holder);
}
}   // namespace f4m_140abaf60

// @f4 0x140abafd0
// <lambda_cde4dfa078990b370dfae0a78ee74170>::operator()   hudrollovermodel.cpp:364
namespace f4m_140abafe0 {
extern "C" uint8_t BSInputEnableManager_UserEventEnabled(void* self, uint32_t value);
extern "C" void* DAT_1458d0780;

struct FUN_140abafe0_Struct {
    uint8_t unk00;
    uint8_t unk01;
};

extern "C" uint8_t lambda_cde4dfa0_op_call(FUN_140abafe0_Struct** self)
{
    FUN_140abafe0_Struct* obj = *self;
    if (obj->unk01 == 0) {
        uint8_t result = BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 0xC);
        obj->unk00 = result;
        if (obj->unk01 == 0) {
            obj->unk01 = 1;
            return result;
        }
    }
    return obj->unk00;
}
}   // namespace f4m_140abafe0

// @f4 0x140abb040
// <lambda_ea3ec6694dec976227db15d9208de618>::operator()   hudrollovermodel.cpp:365
namespace f4m_140abb050 {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;
struct Result2;
struct Result3;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
	Type3_10* p10;
	unsigned __int64 u18;
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

struct Type3_10
{
	unsigned int u0;
	unsigned char u4;
	char pad05[0x3];
	unsigned __int64 u8;
};

struct Result2
{
	unsigned int u0;
};

struct Result3
{
	char pad00[0x1c];
	unsigned char u1c;
};

extern unsigned __int64 DAT_1458d0780;
unsigned char BSInputEnableManager_UserEventEnabled(unsigned __int64, unsigned int);
unsigned char lambda_34357358_op_call(void*);
Result2* BSTCachedCalculation_op_call_15(unsigned __int64);
Result3* BSTCachedCalculation_op_call_16(unsigned __int64);

unsigned char lambda_ea3ec669_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 0xc);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r1 = lambda_34357358_op_call(&apThis->p8->k8);
	v1->u0 = (unsigned char)r1;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	if (v1->u0)
	{
	Type3_10* v2 = apThis->p10;
	if (!v2->u4)
	{
	Result2* r2 = BSTCachedCalculation_op_call_15(apThis->p10->u8);
	v2->u0 = r2->u0;
	if (!v2->u4)
	{
	v2->u4 = 1;
	}
	}
	if (v2->u0 == 1)
	{
	Result3* r3 = BSTCachedCalculation_op_call_16(apThis->u18);
	if (r3->u1c)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140abb050

// @f4 0x140abb120
// <lambda_e3d1ba53a9d64074add6ec78ca67f6ae>::operator()   hudrollovermodel.cpp:367
namespace f4m_140abb130 {
struct Object;
struct Type1_0;
struct Type2_8;
struct Result1;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Type2_8
{
	unsigned int u0;
	unsigned char u4;
	char pad05[0x3];
	unsigned __int64 u8;
};

struct Result1
{
	unsigned int u0;
};

unsigned char lambda_34357358_op_call(void*);
Result1* BSTCachedCalculation_op_call_15(unsigned __int64);

unsigned char lambda_e3d1ba53_op_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = lambda_34357358_op_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u4)
	{
	Result1* r1 = BSTCachedCalculation_op_call_15(apThis->p8->u8);
	v1->u0 = r1->u0;
	if (!v1->u4)
	{
	v1->u4 = 1;
	}
	}
	if (!v1->u0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140abb130

// @f4 0x140abb200
// <lambda_8d89925220ccc10ca911947e6c1a66f1>::operator()   hudrollovermodel.cpp:379
namespace f4m_140abb210 {
// generated by the f4d team's rule-based decompiler (v46), checked by kylechoidev; no PDB entry for this address, so the placeholder name stays

struct Object_140abb210;
struct Object2_140abb210;
struct Object3_140abb210;
struct Object4_140abb210;
struct Object5_140abb210;
struct Object6_140abb210;
struct Object7_140abb210;
struct Object8_140abb210;
struct Object9_140abb210;
struct Object10_140abb210;
struct Object11_140abb210;
struct Object12_140abb210;
struct Object13_140abb210;
struct Object14_140abb210;
struct Object15_140abb210;

struct Object_140abb210
{
    Object2_140abb210* m0; // +0x0
    Object4_140abb210* m8; // +0x8
    Object5_140abb210* m10; // +0x10
    Object6_140abb210* m18; // +0x18
    Object7_140abb210* m20; // +0x20
    Object8_140abb210* m28; // +0x28
    Object9_140abb210* m30; // +0x30
    Object10_140abb210* m38; // +0x38
    Object11_140abb210* m40; // +0x40
    Object12_140abb210* m48; // +0x48
    Object15_140abb210* m50; // +0x50
};

struct Object2_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object3_140abb210
{
    uint8_t pad0[0x134];
    int m134; // +0x134
    uint8_t pad138[0xbb0];
    int mce8; // +0xce8
};

struct Object4_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object5_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object6_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object7_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object8_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object9_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object10_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object11_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object12_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object13_140abb210
{
    Object14_140abb210* m0; // +0x0
};

struct Object14_140abb210
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual unsigned char vf49();
};

struct Object15_140abb210
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

extern Object3_140abb210* pPlayer_f;
extern void* DAT_1458d0780;
unsigned char Actor_IsOnMount(void*);
unsigned char PowerArmor_QActorInPowerArmor(void*);
unsigned char lambda_3aaf97cb_op_call(void*);
unsigned char lambda_33556d3a_op_call(void*);
unsigned char lambda_ffd5fc98_op_call(void*);
unsigned char lambda_34357358_op_call(void*);
unsigned char lambda_e3d1ba53_op_call(void*, void*);
Object13_140abb210* BSTCachedCalculation_op_call_7(void*);
unsigned char BSInputEnableManager_OtherEventEnabled(void*, int);

bool lambda_8d899252_op_call(Object_140abb210* apArg1)
{
    Object2_140abb210* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2_140abb210* value = apArg1->m0;
        apArg1->m0->m0 = (pPlayer_f->mce8 == 1);
        value->m1 = 1;
        value3 = value;
    }
    void* value48 = apArg1;
    if (value3->m0 == 0)
    {
        Object4_140abb210* value6 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object4_140abb210* value4 = apArg1->m8;
            unsigned char result = lambda_3aaf97cb_op_call(&apArg1->m8->m8);
            value4->m0 = result;
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value6 = value4;
        }
        void* value46 = apArg1;
        void* value47 = value6;
        if (value6->m0 == 0)
        {
            Object5_140abb210* value9 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object5_140abb210* value7 = apArg1->m10;
                unsigned char result2 = lambda_ffd5fc98_op_call(&apArg1->m10->m8);
                value7->m0 = result2;
                if (value7->m1 == 0)
                {
                    value7->m1 = 1;
                }
                value9 = value7;
            }
            void* value44 = apArg1;
            void* value45 = value9;
            if (value9->m0 == 0)
            {
                Object6_140abb210* value12 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object6_140abb210* value10 = apArg1->m18;
                    unsigned char result3 = lambda_34357358_op_call(&apArg1->m18->m8);
                    value10->m0 = result3;
                    if (value10->m1 == 0)
                    {
                        value10->m1 = 1;
                    }
                    value12 = value10;
                }
                void* value42 = apArg1;
                void* value43 = value12;
                if (value12->m0 == 0)
                {
                    Object7_140abb210* value16 = apArg1->m20;
                    if (apArg1->m20->m1 == 0)
                    {
                        Object7_140abb210* value13 = apArg1->m20;
                        apArg1->m20->m0 = ((((((unsigned int)pPlayer_f->m134 >> 0xe) & 0xf) - 6) & 0xfffffffd) == 0);
                        value13->m1 = 1;
                        value16 = value13;
                    }
                    void* value20 = value12;
                    if (value16->m0 != 0)
                    {
                        Object8_140abb210* value19 = apArg1->m28;
                        if (apArg1->m28->m1 == 0)
                        {
                            Object8_140abb210* value17 = apArg1->m28;
                            unsigned char result4 = lambda_e3d1ba53_op_call(&apArg1->m28->m8, value16);
                            value17->m0 = result4;
                            if (value17->m1 == 0)
                            {
                                value17->m1 = 1;
                            }
                            value19 = value17;
                        }
                        if (value19->m0 == 0)
                        {
                            return true;
                        }
                        value20 = value19;
                    }
                    Object9_140abb210* value23 = apArg1->m30;
                    if (apArg1->m30->m1 == 0)
                    {
                        Object9_140abb210* value21 = apArg1->m30;
                        unsigned char result5 = lambda_33556d3a_op_call(&apArg1->m30->m8);
                        value21->m0 = result5;
                        if (value21->m1 == 0)
                        {
                            value21->m1 = 1;
                        }
                        value23 = value21;
                    }
                    void* value40 = apArg1;
                    void* value41 = value23;
                    if (value23->m0 == 0)
                    {
                        Object10_140abb210* value26 = apArg1->m38;
                        if (apArg1->m38->m1 == 0)
                        {
                            Object10_140abb210* value24 = apArg1->m38;
                            unsigned char result6 = Actor_IsOnMount(pPlayer_f);
                            value24->m0 = result6;
                            if (value24->m1 == 0)
                            {
                                value24->m1 = 1;
                            }
                            value26 = value24;
                        }
                        void* value38 = apArg1;
                        void* value39 = value26;
                        if (value26->m0 == 0)
                        {
                            Object11_140abb210* value29 = apArg1->m40;
                            if (apArg1->m40->m1 == 0)
                            {
                                Object11_140abb210* value27 = apArg1->m40;
                                unsigned char result7 = PowerArmor_QActorInPowerArmor(pPlayer_f);
                                value27->m0 = result7;
                                if (value27->m1 == 0)
                                {
                                    value27->m1 = 1;
                                }
                                value29 = value27;
                            }
                            void* value34 = value29;
                            if (value29->m0 != 0)
                            {
                                Object12_140abb210* value33 = apArg1->m48;
                                if (apArg1->m48->m1 == 0)
                                {
                                    Object12_140abb210* value30 = apArg1->m48;
                                    Object13_140abb210* result8 = (Object13_140abb210*)BSTCachedCalculation_op_call_7(apArg1->m48->m8);
                                    unsigned char result9 = result8->m0->vf49();
                                    value30->m0 = result9;
                                    if (value30->m1 == 0)
                                    {
                                        value30->m1 = 1;
                                    }
                                    value33 = value30;
                                }
                                if (value33->m0 != 0)
                                {
                                    return true;
                                }
                                value34 = value33;
                            }
                            Object15_140abb210* value37 = apArg1->m50;
                            if (apArg1->m50->m1 == 0)
                            {
                                Object15_140abb210* value35 = apArg1->m50;
                                unsigned char result10 = BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, 2);
                                value35->m0 = result10;
                                if (value35->m1 == 0)
                                {
                                    value35->m1 = 1;
                                }
                                value37 = value35;
                            }
                            if (value37->m0 != 0)
                            {
                                return false;
                            }
                            value38 = value37;
                            value39 = value34;
                        }
                        value40 = value38;
                        value41 = value39;
                    }
                    value42 = value40;
                    value43 = value41;
                }
                value44 = value42;
                value45 = value43;
            }
            value46 = value44;
            value47 = value45;
        }
        value48 = value46;
    }
    return true;
}
}   // namespace f4m_140abb210

// @f4 0x140abb460
// <lambda_f36bc0b57b0f34e66cffe948de5f22ad>::operator()   hudrollovermodel.cpp:387
namespace f4m_140abb470 {
// A boolean worked out on first use and kept.  src: reasoned
template <class Source>
struct CachedFlag {
    void Set(bool newValue)
    {
        value = newValue;
        if (!known) {
            known = true;
        }
    }

    __forceinline const bool& Get()
    {
        if (!known) {
            Set(source.Compute());
        }
        return value;
    }

    bool value;
    bool known;
    Source source;
};

struct Item;
struct ItemList;
struct Checker;
struct FirstTest;
struct SecondTest;

extern ItemList* pPlayer_f;
Item** BSTCachedCalculation_op_call_7(void* holder);
bool PlayerCharacter_CanActivateAtADistance(ItemList* list, Item* item);
bool lambda_27307e64_op_call(FirstTest* test);
bool lambda_bca777f3_op_call(SecondTest* test);

// Checks whether the item held by the holder is in the list.  src: reasoned
struct ListedTest {
    bool Compute() { return PlayerCharacter_CanActivateAtADistance(pPlayer_f, *BSTCachedCalculation_op_call_7(holder)); }

    void* holder;
};

struct FirstTest {
    bool Compute() { return lambda_27307e64_op_call(this); }

    void* unknown00;
};

struct SecondTest {
    bool Compute() { return lambda_bca777f3_op_call(this); }

    void* unknown00;
};

const bool& BSTCachedCalculation_op_call_9(void* flag);
const bool& BSTCachedCalculation_op_call_17(void* flag);
const bool& BSTCachedCalculation_op_call_18(void* flag);
const bool& BSTCachedCalculation_op_call_19(void* flag);
const bool& BSTCachedCalculation_op_call_20(void* flag);
const bool& BSTCachedCalculation_op_call_21(void* flag);

// A set of conditions, each worked out once.  src: reasoned
struct Conditions {
    bool lambda_f36bc0b5_op_call();

    void* flag00;
    void* flag08;
    void* flag10;
    void* flag18;
    void* flag20;
    void* flag28;
    CachedFlag<ListedTest>* listed;
    CachedFlag<FirstTest>* first;
    CachedFlag<SecondTest>* second;
};

// Combines the conditions into one answer.
bool Conditions::lambda_f36bc0b5_op_call()
{
    return !BSTCachedCalculation_op_call_9(flag00) || BSTCachedCalculation_op_call_17(flag08) ||
           (!BSTCachedCalculation_op_call_18(flag10) && BSTCachedCalculation_op_call_19(flag18) && (BSTCachedCalculation_op_call_20(flag20) || BSTCachedCalculation_op_call_21(flag28))) ||
           listed->Get() || (first->Get() && second->Get());
}
}   // namespace f4m_140abb470

// @f4 0x140abb5c0
// <lambda_f869debaeec46f69b86f8ad22d64165d>::operator()   hudrollovermodel.cpp:397
namespace f4m_140abb5d0 {
uint64_t BSTCachedCalculation_op_call_7(uint64_t);
uint64_t lambda_8d899252_op_call(uint64_t);
uint64_t lambda_f36bc0b5_op_call(uint64_t);
uint64_t lambda_235c8588_op_call(uint64_t);
uint64_t BSTCachedCalculation_op_call_9(uint64_t);
uint64_t lambda_803b1499_op_call(uint64_t);
uint64_t BSTCachedCalculation_op_call_14(uint64_t);

uint8_t lambda_f869deba_op_call(uint64_t *argument1)

{
  uint8_t *destination1;
  char value2;
  int64_t *value3;
  char *destination4;
  int64_t value5;
  
  value3 = (int64_t *)BSTCachedCalculation_op_call_7((uint64_t)(*argument1));
  if (*value3 != 0) {
    destination4 = (char *)argument1[1];
    if (destination4[1] == '\0') {
      value2 = (char)(lambda_8d899252_op_call((uint64_t)(destination4 + 8)));
      *destination4 = value2;
      if (destination4[1] == '\0') {
        destination4[1] = '\x01';
      }
    }
    if (*destination4 == '\0') {
      destination4 = (char *)argument1[2];
      if (destination4[1] == '\0') {
        value2 = (char)(lambda_f36bc0b5_op_call((uint64_t)(destination4 + 8)));
        *destination4 = value2;
        if (destination4[1] == '\0') {
          destination4[1] = '\x01';
        }
      }
      if (*destination4 != '\0') {
        destination4 = (char *)argument1[3];
        if (destination4[1] == '\0') {
          value2 = (char)(lambda_235c8588_op_call((uint64_t)(destination4 + 8)));
          *destination4 = value2;
          if (destination4[1] == '\0') {
            destination4[1] = '\x01';
          }
        }
        if (*destination4 != '\0') {
          destination1 = (uint8_t *)argument1[4];
          if (destination1[1] == 0) {
            value3 = (int64_t *)BSTCachedCalculation_op_call_7((uint64_t)(*(uint64_t *)(destination1 + 8)));
            *destination1 = (uint8_t)(*(uint32_t *)(*value3 + 0x10) >> 0x17) & 1;
            if (destination1[1] == 0) {
              destination1[1] = 1;
            }
          }
          if ((*destination1 != 0) && (destination4 = (char *)BSTCachedCalculation_op_call_9((uint64_t)(argument1[5])), *destination4 == '\0')) {
            return static_cast<uint8_t>(0);
          }
          destination4 = (char *)argument1[6];
          if (destination4[1] == '\0') {
            value2 = (char)(lambda_803b1499_op_call((uint64_t)(destination4 + 8)));
            *destination4 = value2;
            if (destination4[1] == '\0') {
              destination4[1] = '\x01';
            }
          }
          if (*destination4 == '\0') {
            destination4 = (char *)argument1[7];
            if (destination4[1] == '\0') {
              value5 = BSTCachedCalculation_op_call_14((uint64_t)(*(uint64_t *)(destination4 + 8)));
              *destination4 = *(short *)(value5 + 8) != 0;
              if (destination4[1] == '\0') {
                destination4[1] = '\x01';
              }
            }
            if (*destination4 != '\0') {
              return static_cast<uint8_t>(1);
            }
          }
        }
      }
    }
  }
  return static_cast<uint8_t>(0);
}
}   // namespace f4m_140abb5d0

// @f4 0x140abb8d0
// <lambda_2a81b530447e43be6fa981cc334de840>::operator()   hudrollovermodel.cpp:428
namespace f4m_140abb8e0 {
class CopySource;
struct CopyResult;

void lambda_708fe2cb_op_call(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* lambda_2a81b530_op_call(const CopySourceHolder* holder, CopyResult* out)
{
    lambda_708fe2cb_op_call(holder->source, out);
    return out;
}
}   // namespace f4m_140abb8e0

// @f4 0x140abb900
// <lambda_4a847f2b1b62f6b42ea0048b4261237a>::operator()   hudrollovermodel.cpp:429
namespace f4m_140abb910 {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x8.
struct LookupRecord {
    char unk00[0x8];
    uint8_t value;  // 8
};

LookupRecord* BSTCachedCalculation_op_call_22(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x8 of the record found for
// the held key.
uint8_t lambda_4a847f2b_op_call(const LookupHolder* holder)
{
    return BSTCachedCalculation_op_call_22(holder->key)->value;
}
}   // namespace f4m_140abb910

// @f4 0x140abb930
// <lambda_28436c97b5ab63b376515d6ad73621ff>::operator()   hudrollovermodel.cpp:431
namespace f4m_140abb940 {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x478.
struct ValueSource478 {
    char unk00[0x478];
    char value[1];  // 478
};

void BSTValueEventSink_CopyEventData_4(const void* value, CopiedValue* out);  // fills the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder478 {
    ValueSource478* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source's value and returns it.
CopiedValue* lambda_28436c97_op_call(const ValueSourceHolder478* holder, CopiedValue* out)
{
    BSTValueEventSink_CopyEventData_4(holder->source->value, out);
    return out;
}
}   // namespace f4m_140abb940

// @f4 0x140abb970
// <lambda_5a817c840c9f9d8a8a0880b297b4e4ed>::operator()   hudrollovermodel.cpp:432
namespace f4m_140abb980 {
extern "C" uint8_t* BSTCachedCalculation_op_call_23(void* self);

extern "C" bool lambda_5a817c84_op_call(void** self)
{
    uint8_t* p = BSTCachedCalculation_op_call_23(*self);
    if (p[1] != 0) {
        uint8_t* q = BSTCachedCalculation_op_call_23(*self);
        if (q[0] != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140abb980

// @f4 0x140abba10
// <lambda_f9cf8c493007a86a599fa5a389cc1725>::operator()   hudrollovermodel.cpp:439
namespace f4m_140abba20 {
// src: PC_PDB_2019 0x140abba20

struct PipboyManager_140abba20
{
    uint8_t unk00;                       
};

extern PipboyManager_140abba20* DAT_1459d9dd0;

bool PipboyManager_QPipboyActive(PipboyManager_140abba20* manager);

struct EventData_140abba20
{
    uint8_t value;                       
    uint8_t initialized;                 
};

EventData_140abba20& BSTCachedCalculation_op_call(void* sink);
EventData_140abba20& BSTCachedCalculation_op_call_23(void* sink);

bool lambda_a7aca241_op_call(void* target);
bool lambda_4fb85a08_op_call(void* target);
bool lambda_34357358_op_call(void* target);
bool lambda_ffd5fc98_op_call(void* target);
bool lambda_d446bb1e_op_call(void* target);
bool lambda_f869deba_op_call(void* target);

struct QueryResult_140abba20
{
    uint64_t unk00;                      
    uint8_t flag;                        
};

QueryResult_140abba20* BSTCachedCalculation_op_call_22(void* sink);

struct LazyBool_140abba20
{
    uint8_t value;                       
    uint8_t computed;                    
    uint16_t unk02;                      
    uint32_t unk04;                      
    union
    {
        void* object;                    
        uint8_t storage;                 
    };
};

static inline void CompleteLazy_140abba20(LazyBool_140abba20* lazy, uint8_t value)
{
    lazy->value = value;
    if (!lazy->computed)
        lazy->computed = 1;
}

struct Conditions_140abba20
{
    LazyBool_140abba20* pipboy;          
    LazyBool_140abba20* eventA;          
    LazyBool_140abba20* conditionC;      
    LazyBool_140abba20* eventB;          
    LazyBool_140abba20* conditionE;      
    LazyBool_140abba20* conditionF;      
    LazyBool_140abba20* conditionG;      
    LazyBool_140abba20* conditionH;      
    LazyBool_140abba20* conditionI;      
    LazyBool_140abba20* conditionJ;      
};

bool lambda_f9cf8c49_op_call(Conditions_140abba20* conditions)
{
    LazyBool_140abba20* lazy = conditions->pipboy;
    if (!lazy->computed)
    {
        PipboyManager_140abba20* manager = DAT_1459d9dd0;
        uint8_t value = manager != 0 && PipboyManager_QPipboyActive(manager);
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->eventA;
    if (!lazy->computed)
    {
        uint8_t value = BSTCachedCalculation_op_call(lazy->object).initialized &&
                        BSTCachedCalculation_op_call(lazy->object).value != 0;
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->conditionC;
    if (!lazy->computed)
    {
        uint8_t value = lambda_a7aca241_op_call(&lazy->storage);
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->eventB;
    if (!lazy->computed)
    {
        uint8_t value = BSTCachedCalculation_op_call_23(lazy->object).initialized &&
                        BSTCachedCalculation_op_call_23(lazy->object).value != 0;
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->conditionE;
    if (!lazy->computed)
    {
        uint8_t value = lambda_4fb85a08_op_call(&lazy->storage);
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
        goto exit_false;

    lazy = conditions->conditionF;
    if (!lazy->computed)
    {
        uint8_t value = lambda_34357358_op_call(&lazy->storage);
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
        goto exit_true;

    lazy = conditions->conditionG;
    if (!lazy->computed)
    {
        uint8_t value = lambda_ffd5fc98_op_call(&lazy->storage);
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
    {
        lazy = conditions->conditionH;
        if (!lazy->computed)
        {
            uint8_t value = lambda_d446bb1e_op_call(&lazy->storage);
            CompleteLazy_140abba20(lazy, value);
        }
        if (!lazy->value)
            goto exit_true;
    }

    lazy = conditions->conditionI;
    if (!lazy->computed)
    {
        uint8_t value = lambda_f869deba_op_call(&lazy->storage);
        CompleteLazy_140abba20(lazy, value);
    }
    if (lazy->value)
        goto exit_true;

    lazy = conditions->conditionJ;
    if (!lazy->computed)
    {
        uint8_t value = BSTCachedCalculation_op_call_22(lazy->object)->flag;
        CompleteLazy_140abba20(lazy, value);
    }
    if (!lazy->value)
        goto exit_false;
    goto exit_true;
exit_true:
    return true;
exit_false:
    return false;
}
}   // namespace f4m_140abba20

// @f4 0x140abbc20
// <lambda_98a736aebfb36c54043e15929df2e8a7>::operator()   hudrollovermodel.cpp:441
namespace f4m_140abbc30 {
struct StringHolder_140abbc30 {
    void* data;
    uint32_t length;
};

extern char DAT_142c4bb83[];

void* BSTCachedCalculation_op_call_24(void* source);
void BSStringT_Set(StringHolder_140abbc30* result, const char* text, unsigned int flags);

StringHolder_140abbc30* lambda_98a736ae_op_call(void** source, StringHolder_140abbc30* result)
{
    void* resolved = BSTCachedCalculation_op_call_24(*source);
    result->data = 0;
    result->length = 0;
    const char* text = DAT_142c4bb83;
    void* candidate = *(void**)resolved;
    if (candidate != 0)
        text = (const char*)candidate;
    BSStringT_Set(result, text, 0);
    return result;
}
}   // namespace f4m_140abbc30

// @f4 0x140abbc80
// <lambda_9e6a14c7fc5a7f0a61323b9d2336356f>::operator()   hudrollovermodel.cpp:442
namespace f4m_140abbc90 {
extern "C" {
    void* BSTCachedCalculation_op_call_25(void* p);
}

struct CachedResult {
    const char* m_text;       // +0x00
    unsigned short m_len;     // +0x08
};

struct Lambda {
    void* m_calc;             // +0x00
};

// src: PC_PDB_2019 0x140abbc90
bool lambda_9e6a14c7_op_call(Lambda* self)
{
    CachedResult* r = (CachedResult*)BSTCachedCalculation_op_call_25(self->m_calc);
    size_t found = (size_t)-1;
    unsigned int n = (unsigned int)((r->m_len == 0xffffu) ? strlen(r->m_text) : r->m_len);
    size_t i = n;
    --i;
    while (i < (size_t)-1 && found == (size_t)-1) {
        const char* s = r->m_text ? r->m_text : "";
        if (s[i] == '\n') found = i;
        --i;
    }
    return found != (size_t)-1;
}
}   // namespace f4m_140abbc90

// @f4 0x140abbe80
// <lambda_b5fa502623b3fc2c6fdd19d9b5a412f6>::operator()   hudrollovermodel.cpp:477
namespace f4m_140abbe90 {
struct CachedBool
{
    bool value;
    bool initialized;
    unsigned char padding[6];
    void* calculation;
};

struct CachedInteger
{
    unsigned int value;
    bool initialized;
    unsigned char padding[3];
    __int64 calculation;
};

struct CachedActor
{
    void* value;
    bool initialized;
    unsigned char padding[7];
};

struct CachedOutput
{
    void* value;
    bool hasValue;
};

extern "C"
{
    extern unsigned __int64 pPlayer_f;
    bool __fastcall lambda_34357358_op_call(void* calculation);
    bool __fastcall lambda_9e6a14c7_op_call(void* calculation);
    bool __fastcall lambda_ffd5fc98_op_call(void* calculation);
    __int64 __fastcall lambda_6145f1ed_op_call(__int64* calculation);
    bool __fastcall lambda_f869deba_op_call(void* calculation);
    CachedActor* __fastcall BSTCachedCalculation_op_call_7(void* calculation);
    CachedOutput* __fastcall BSTCachedCalculation_op_call_22(__int64 calculation);
    __int64 __fastcall PlayerCharacter_GetActorDoingPlayerCommand(unsigned __int64 actor);
}

struct lambda_b5fa502623b3fc2c6fdd19d9b5a412f6
{
    CachedBool* firstCheck;
    CachedBool* secondCheck;
    void* cachedObject;
    CachedBool* thirdCheck;
    CachedInteger* stateCheck;
    CachedActor* actorCheck;
    CachedBool* fourthCheck;
    CachedBool* finalCheck;

    __int64 operator()();
};

// src: PC_PDB_2019 0x140abbe90
__int64 lambda_b5fa502623b3fc2c6fdd19d9b5a412f6::operator()()
{
    unsigned int result = 0;
    CachedBool* cached = firstCheck;
    if (!cached->initialized)
    {
        cached->value = lambda_34357358_op_call(&cached->calculation);
        if (!cached->initialized)
            cached->initialized = true;
    }

    if (cached->value)
    {
        cached = secondCheck;
        if (!cached->initialized)
        {
            cached->value = lambda_9e6a14c7_op_call(&cached->calculation);
            if (!cached->initialized)
                cached->initialized = true;
        }
        if (cached->value)
            result = 1;
        else if (BSTCachedCalculation_op_call_7(cachedObject)->value != nullptr)
            result = 2;
    }
    else
    {
        cached = thirdCheck;
        if (!cached->initialized)
        {
            cached->value = lambda_ffd5fc98_op_call(&cached->calculation);
            if (!cached->initialized)
                cached->initialized = true;
        }

        if (cached->value)
        {
            CachedInteger* cachedInt = stateCheck;
            if (!cachedInt->initialized)
            {
                cachedInt->value = static_cast<unsigned int>(lambda_6145f1ed_op_call(&cachedInt->calculation));
                if (!cachedInt->initialized)
                    cachedInt->initialized = true;
            }
            if (cachedInt->value != 9)
            {
                CachedActor* cachedActor = actorCheck;
                if (!cachedActor->initialized)
                {
                    cachedActor->value = reinterpret_cast<void*>(PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_f));
                    if (!cachedActor->initialized)
                        cachedActor->initialized = true;
                }
                if (cachedActor->value)
                    result = 3;
                else if (BSTCachedCalculation_op_call_7(cachedObject)->value != nullptr)
                    result = 2;
            }
        }
        else
        {
            cached = fourthCheck;
            if (!cached->initialized)
            {
                cached->value = lambda_f869deba_op_call(&cached->calculation);
                if (!cached->initialized)
                    cached->initialized = true;
            }
            if (cached->value)
                result = 4;
            else
            {
                cached = finalCheck;
                if (!cached->initialized)
                {
                    cached->value = BSTCachedCalculation_op_call_22(reinterpret_cast<__int64>(cached->calculation))->hasValue;
                    if (!cached->initialized)
                        cached->initialized = true;
                }
                if (cached->value)
                    result = 5;
            }
        }
    }
    return result;
}
}   // namespace f4m_140abbe90

// @f4 0x140abc070
// <lambda_0dc22272bd36d6dd2f4162685e80cb2f>::operator()   hudrollovermodel.cpp:520
namespace f4m_140abc080 {
class DynamicMemoryManagementPol;
template<class C, int N, class Policy> class BSStringT {
public:
    BSStringT& operator+=(const C*);
    C* pString;
    unsigned short sLen, sMaxLen;
};
namespace detail { template<class C, int B> class BSFixedString { public: const C* data; }; }
const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, 1>&);
class TESObjectREFR { public: const char* GetDisplayFullName(); };
struct CachedCategory { unsigned int value; bool valid; void* calculation; };
struct HUDNameContext { CachedCategory* category; void* first; void* second; void* third; void* fourth; void* fifth; };
unsigned int lambda_b5fa5026_op_call(void*);
const char* lambda_58e7e61a_op_call(void*);
TESObjectREFR** BSTCachedCalculation_op_call_7(void*);
const detail::BSFixedString<char, 1>* BSTCachedCalculation_op_call_22(void*);
const char** BSTCachedCalculation_op_call_24(void*);
const char** BSTCachedCalculation_op_call_26(void*);
extern const char DAT_142c4bb83[];
extern const char DAT_142c55330[];

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
BSString* lambda_0dc22272_op_call(HUDNameContext* context, BSString* result)
{
    result->pString = 0;
    result->sLen = 0;
    result->sMaxLen = 0;
    CachedCategory* category = context->category;
    if (!category->valid) {
        category->value = lambda_b5fa5026_op_call(category->calculation);
        if (!category->valid) category->valid = true;
    }
    char buffer[512];
    switch (category->value) {
    case 1: {
        char* remainder = 0;
        const char* value = *BSTCachedCalculation_op_call_24(context->first);
        strcpy_s(buffer, sizeof(buffer), value ? value : DAT_142c4bb83);
        *result += strtok_s(buffer, DAT_142c55330, &remainder);
        break;
    }
    case 2:
        *result += (*BSTCachedCalculation_op_call_7(context->second))->GetDisplayFullName();
        break;
    case 3:
        *result += *BSTCachedCalculation_op_call_26(context->third);
        break;
    case 4: {
        char* remainder = 0;
        strcpy_s(buffer, sizeof(buffer), lambda_58e7e61a_op_call(context->fourth));
        *result += strtok_s(buffer, DAT_142c55330, &remainder);
        break;
    }
    case 5:
        *result += GetTextAfterLocalizationId_1401b2e10(*BSTCachedCalculation_op_call_22(context->fifth));
        break;
    }
    return result;
}
}   // namespace f4m_140abc080

// @f4 0x140abc1b0
// <lambda_c1fd63a3bd72a224e9bf0ca88a84b9a7>::operator()   hudrollovermodel.cpp:566
namespace f4m_140abc1c0 {
class CopySource;
struct CopyResult;

void lambda_0dc22272_op_call(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* lambda_c1fd63a3_op_call(const CopySourceHolder* holder, CopyResult* out)
{
    lambda_0dc22272_op_call(holder->source, out);
    return out;
}
}   // namespace f4m_140abc1c0

// @f4 0x140abc230
// <lambda_0e508ef3fdd7cef66777ab99c6027184>::operator()   hudrollovermodel.cpp:569
namespace f4m_140abc240 {
namespace {

struct LazyValue {
    uint8_t value;
    uint8_t initialized;
    uint16_t pad0;
    uint32_t pad1;
    uint64_t data;
};

struct RolloverQuery {
    LazyValue* label;       // 0x00
    LazyValue* secondary;   // 0x08
    void* activateInfo;     // 0x10
    void* displayInfo;      // 0x18
    LazyValue* target;      // 0x20
    void* objectInfo;       // 0x28
    LazyValue* commandFlag; // 0x30
    void* commandInfo;      // 0x38
    void* prefixInfo;       // 0x40
    LazyValue* note;        // 0x48
    void* noteInfo;         // 0x50
};

struct OutputString {
    char* text;
    uint32_t length;
};

template <uint8_t (*Compute)(uint64_t*)>
bool Resolve(LazyValue* field)
{
    if (!field->initialized) {
        field->value = Compute(&field->data);
        if (!field->initialized)
            field->initialized = 1;
    }
    return field->value != 0;
}

} // namespace

extern "C" {
extern const char DAT_142c4bb83[];
extern const char DAT_142c55330[];
extern const char DAT_142c7cb48[];

uint8_t lambda_34357358_op_call(uint64_t*);
uint8_t lambda_9e6a14c7_op_call(uint64_t*);
uint8_t lambda_ffd5fc98_op_call(uint64_t*);
uint8_t lambda_33a57347_op_call(uint64_t*);
uint8_t lambda_f869deba_op_call(uint64_t*);
void* BSTCachedCalculation_op_call_24(void*);
void* BSTCachedCalculation_op_call_25(void*);
void** BSTCachedCalculation_op_call_7(void*);
uint32_t* BSTCachedCalculation_op_call_27(void*);
const char** BSTCachedCalculation_op_call_28(void*);
const char* lambda_58e7e61a_op_call(void*);
const char* TESObjectREFR_GetDisplayFullName(void*);
void BSStringT_op_add(OutputString*, const char*);
int BSStringT_SPrintF(OutputString*, const char*, const char*, const char*);
}

OutputString* lambda_0e508ef3_op_call(RolloverQuery* query, OutputString* output) // src: PC_PDB_2019 0x140abc240
{
    output->text = nullptr;
    output->length = 0;

    char ptemp[0x200];
    const char* text = nullptr;
    char* pstrtokRemainder;

    if (Resolve<lambda_34357358_op_call>(query->label)) {
        if (Resolve<lambda_9e6a14c7_op_call>(query->secondary)) {
            pstrtokRemainder = nullptr;
            const char** info = static_cast<const char**>(BSTCachedCalculation_op_call_24(query->activateInfo));
            text = *info ? *info : DAT_142c4bb83;
            strcpy_s(ptemp, 0x200, text);
            strtok_s(ptemp, DAT_142c55330, &pstrtokRemainder);
            text = pstrtokRemainder;
        } else {
            const char** info = static_cast<const char**>(BSTCachedCalculation_op_call_25(query->displayInfo));
            text = *info ? *info : DAT_142c4bb83;
        }
    } else if (Resolve<lambda_ffd5fc98_op_call>(query->target)) {
        if (*BSTCachedCalculation_op_call_7(query->objectInfo) == nullptr) {
            text = *BSTCachedCalculation_op_call_28(query->prefixInfo);
        } else if (Resolve<lambda_33a57347_op_call>(query->commandFlag)
                   || *BSTCachedCalculation_op_call_27(query->commandInfo) == 1
                   || *BSTCachedCalculation_op_call_27(query->commandInfo) == 3) {
            text = *BSTCachedCalculation_op_call_28(query->prefixInfo);
        } else {
            void* object = *BSTCachedCalculation_op_call_7(query->objectInfo);
            const char** prefix = BSTCachedCalculation_op_call_28(query->prefixInfo);
            const char* name = TESObjectREFR_GetDisplayFullName(object);
            BSStringT_SPrintF(output, DAT_142c7cb48, *prefix, name);
            return output;
        }
    } else if (Resolve<lambda_f869deba_op_call>(query->note)) {
        pstrtokRemainder = nullptr;
        text = lambda_58e7e61a_op_call(query->noteInfo);
        strcpy_s(ptemp, 0x200, text);
        strtok_s(ptemp, DAT_142c55330, &pstrtokRemainder);
        text = pstrtokRemainder;
    } else {
        return output;
    }

    BSStringT_op_add(output, text);
    return output;
}
}   // namespace f4m_140abc240

// @f4 0x140abc450
// <lambda_de86d76b8ff0355338ee0a4b61c351d9>::operator()   hudrollovermodel.cpp:608
namespace f4m_140abc460 {
class CopySource;
struct CopyResult;

void lambda_0e508ef3_op_call(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* lambda_de86d76b_op_call(const CopySourceHolder* holder, CopyResult* out)
{
    lambda_0e508ef3_op_call(holder->source, out);
    return out;
}
}   // namespace f4m_140abc460

// @f4 0x140abc490
// <lambda_f9dbb486bc53a18c497eae700cc7edd4>::operator()   hudrollovermodel.cpp:611
namespace f4m_140abc4a0 {
uint64_t BSTCachedCalculation_op_call_16(uint64_t);
uint64_t BSStringT_op_add(uint64_t, uint64_t);
uint64_t BSTCachedCalculation_op_call_15(uint64_t);
uint64_t lambda_34357358_op_call(uint64_t);

extern unsigned char DAT_142c4bb83[];

struct ObservedLayout2 {
    uint64_t field0;
    uint32_t field8;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint64_t field10;
};

uint64_t lambda_f9dbb486_op_call(const ObservedLayout1* typed1, ObservedLayout2* typed2)
{
    typed2->field0 = static_cast<uint64_t>(0);
    typed2->field8 = 0;
    const uint64_t value291 = typed1->field0;
    const uint8_t value321 = *reinterpret_cast<const uint8_t*>(value291 + 0x1);
    if (!(value321 != static_cast<uint8_t>(0))) {
        const uint64_t callResult411 = lambda_34357358_op_call(value291 + 0x8);
        const uint8_t value461 = *reinterpret_cast<const uint8_t*>(value291 + 0x1);
        *reinterpret_cast<uint8_t*>(value291) = static_cast<uint8_t>(callResult411);
        if (!(value461 != 0)) {
            *reinterpret_cast<uint8_t*>(value291 + 0x1) = 1;
        }
    }
    const uint8_t value581 = *reinterpret_cast<const uint8_t*>(value291);
    if (!(value581 == 0)) {
        const uint64_t value631 = typed1->field8;
        const uint8_t value671 = *reinterpret_cast<const uint8_t*>(value631 + 0x4);
        if (!(value671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value631 + 0x8);
            const uint64_t callResult771 = BSTCachedCalculation_op_call_15(value731);
            const uint8_t value821 = *reinterpret_cast<const uint8_t*>(value631 + 0x4);
            const uint32_t value861 = *reinterpret_cast<const uint32_t*>(callResult771);
            *reinterpret_cast<uint32_t*>(value631) = value861;
            if (!(value821 != 0)) {
                *reinterpret_cast<uint8_t*>(value631 + 0x4) = 1;
            }
        }
        const uint32_t value961 = *reinterpret_cast<const uint32_t*>(value631);
        if (!(value961 != 1)) {
            const uint64_t value1011 = typed1->field10;
            const uint64_t callResult1051 = BSTCachedCalculation_op_call_16(value1011);
            const uint64_t value1171 = *reinterpret_cast<const uint64_t*>(callResult1051);
            BSStringT_op_add(reinterpret_cast<uintptr_t>(typed2), (value1171 != 0) ? value1171 : reinterpret_cast<uintptr_t>(DAT_142c4bb83));
        }
    }
    return reinterpret_cast<uintptr_t>(typed2);
}
}   // namespace f4m_140abc4a0

// @f4 0x140abc540
// <lambda_ec15795b15d4c5f84ad88931dfa5f437>::operator()   hudrollovermodel.cpp:619
namespace f4m_140abc550 {
class CopySource;
struct CopyResult;

void lambda_f9dbb486_op_call(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* lambda_ec15795b_op_call(const CopySourceHolder* holder, CopyResult* out)
{
    lambda_f9dbb486_op_call(holder->source, out);
    return out;
}
}   // namespace f4m_140abc550

// @f4 0x140abc570
// <lambda_47efb7d6108b8b7260bb0daf39fbe5b7>::operator()   hudrollovermodel.cpp:622
namespace f4m_140abc580 {
// Leaf of the world-location accessor: follows the stored handle through the
// cache lookup and returns the value carried by the resolved record.
// lambda_47efb7d6_op_call  (provenance: no bound symbol; address-named)

// Resolved record: payload of interest sits at offset 0xe0.
struct ResolvedRecord {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    uint64_t value;  // offset 0xe0
};

struct CachedHandle {
    ResolvedRecord* record;  // offset 0
};

struct Holder {
    CachedHandle* handle;  // offset 0
};

extern "C" CachedHandle* BSTCachedCalculation_op_call_7(CachedHandle* handle);

uint64_t lambda_47efb7d6_op_call(Holder* self) {
    CachedHandle* handle = BSTCachedCalculation_op_call_7(self->handle);
    return handle->record->value;
}
}   // namespace f4m_140abc580

// @f4 0x140abc5b0
// <lambda_5adeb36882fbe3c3868ff596f746cb25>::operator()   hudrollovermodel.cpp:623
namespace f4m_140abc5c0 {
uint64_t BSTCachedCalculation_op_call_7(uint64_t);

uint32_t lambda_5adeb368_op_call(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value91 = *reinterpret_cast<const uint8_t*>(value61 + 0x8);
    if (!(value91 != 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61 + 0x10);
        const uint64_t callResult191 = BSTCachedCalculation_op_call_7(value151);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value61 + 0x8);
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(callResult191);
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value281 + 0xe0);
        *reinterpret_cast<uint64_t*>(value61) = value311;
        if (!(value241 != 0)) {
            *reinterpret_cast<uint8_t*>(value61 + 0x8) = 1;
        }
    }
    const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value61);
    const uint8_t value501 = *reinterpret_cast<const uint8_t*>(value471 + 0x1a);
    return static_cast<uint32_t>(value501);
}
}   // namespace f4m_140abc5c0

// @f4 0x140abc620
// <lambda_693ba1a72c077376bb4d79ba20fd6109>::operator()   hudrollovermodel.cpp:624
namespace f4m_140abc630 {
class LookupKey;
class StateKey;

// src: reasoned name. What the first lookup returns: a pointer that is null when nothing is there.
struct PresenceRef {
    void* object;
};

PresenceRef* BSTCachedCalculation_op_call_7(LookupKey* key);  // finds the object for the key
uint32_t* BSTCachedCalculation_op_call_29(StateKey* key);      // the state for the key

// src: reasoned name. Holds an object key and a state key.
struct StateQuery {
    LookupKey* object;  // 00
    StateKey* state;    // 08
};

// src: reasoned name. Whether the object exists and its state is 0x32.
bool lambda_693ba1a7_op_call(const StateQuery* query)
{
    return BSTCachedCalculation_op_call_7(query->object)->object && *BSTCachedCalculation_op_call_29(query->state) == 0x32;
}
}   // namespace f4m_140abc630

// @f4 0x140abc680
// <lambda_bda0d8e55fea561367ddbfd65363851c>::operator()   hudrollovermodel.cpp:625
namespace f4m_140abc690 {
uint64_t BSTCachedCalculation_op_call_7(uint64_t);
uint64_t BSTCachedCalculation_op_call_29(uint64_t);
uint64_t lambda_ffd5fc98_op_call(uint64_t);

uint8_t lambda_bda0d8e5_op_call(uint64_t *argument1)

{
  char *destination1;
  int64_t *destination2;
  int *value3;
  char value4;
  
  destination1 = (char *)*argument1;
  if (destination1[1] != '\0') goto done;
  destination2 = (int64_t *)BSTCachedCalculation_op_call_7((uint64_t)(*(uint64_t *)(destination1 + 8)));
  if (*destination2 == 0) {
finish:
    value4 = '\0';
  }
  else {
    value3 = (int *)BSTCachedCalculation_op_call_29((uint64_t)(*(uint64_t *)(destination1 + 0x10)));
    if (*value3 != 0x32) goto finish;
    value4 = '\x01';
  }
  *destination1 = value4;
  if (destination1[1] == '\0') {
    destination1[1] = '\x01';
  }
done:
  if (*destination1 != '\0') {
    destination1 = (char *)argument1[1];
    if (destination1[1] == '\0') {
      value4 = (char)(lambda_ffd5fc98_op_call((uint64_t)(destination1 + 8)));
      *destination1 = value4;
      if (destination1[1] == '\0') {
        destination1[1] = '\x01';
      }
    }
    if (*destination1 == '\0') {
      return 1;
    }
  }
  return 0;
}
}   // namespace f4m_140abc690

// @f4 0x140abc720
// <lambda_18519540cdf3c147467f240bc883a41e>::operator()   hudrollovermodel.cpp:627
namespace f4m_140abc730 {
uint64_t BSTCachedCalculation_op_call_7(uint64_t);
uint64_t ExtraDataList_GetLegendaryMod(uint64_t);

uint8_t lambda_18519540_op_call(uint64_t *argument1)



{

  int64_t *value1;

  int64_t value2;

  

  value1 = (int64_t *)BSTCachedCalculation_op_call_7((uint64_t)(*argument1));

  if (*value1 != 0) {

    value1 = (int64_t *)BSTCachedCalculation_op_call_7((uint64_t)(*argument1));

    value2 = ExtraDataList_GetLegendaryMod((uint64_t)(*(uint64_t *)(*value1 + 0x100)));

    if (value2 != 0) {

      return 1;

    }

  }

  return 0;

}
}   // namespace f4m_140abc730

// @f4 0x140abc790
// <lambda_5a1c4b39161c13a5e6fed010c4eb3efa>::operator()   hudrollovermodel.cpp:628
namespace f4m_140abc7a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object5* m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object5
{
    int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    void* m8; // +0x8
};

void* ExtraDataList_GetLegendaryMod(void*);
int lambda_b5fa5026_op_call(void*);
Object3* BSTCachedCalculation_op_call_7(void*);

bool lambda_5a1c4b39_op_call(Object* apArg1)
{
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        unsigned char value2;
        if (BSTCachedCalculation_op_call_7(apArg1->m0->m8)->m0 != 0 && ExtraDataList_GetLegendaryMod(BSTCachedCalculation_op_call_7(value->m8)->m0->m100) != 0)
        {
            value2 = 1;
        }
        else
        {
            value2 = 0;
        }
        value->m0 = value2;
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value3 = value;
    }
    void* value6 = value3;
    if (value3->m0 != 0)
    {
        Object5* value5 = apArg1->m8;
        if (apArg1->m8->m4 == 0)
        {
            Object5* value4 = apArg1->m8;
            value4->m0 = lambda_b5fa5026_op_call(apArg1->m8->m8);
            if (value4->m4 == 0)
            {
                value4->m4 = 1;
            }
            value5 = value4;
        }
        if (value5->m0 != 3)
        {
            return true;
        }
        value6 = value5;
    }
    return false;
}
}   // namespace f4m_140abc7a0

// @f4 0x140abc840
// <lambda_6e5246ae3ae38247823ec8de73f3259e>::operator()   hudrollovermodel.cpp:631
namespace f4m_140abc850 {
// The object reached through the outer pointer holds a pointer to a record whose
// leading integer is examined here.
struct Abc850Record {
    int type;
};

struct Abc850Source {};

struct Abc850Outer {
    Abc850Source* source;
};

Abc850Record* BSTCachedCalculation_op_call_29(Abc850Source* source);

bool lambda_6e5246ae_op_call(Abc850Outer* outer) {
    return BSTCachedCalculation_op_call_29(outer->source)->type == 0x29;
}
}   // namespace f4m_140abc850

// @f4 0x140abc870
// <lambda_983ee647b4fcecb7ce5cf878f989b4b0>::operator()   hudrollovermodel.cpp:632
namespace f4m_140abc880 {
uint64_t BSTCachedCalculation_op_call_7(uint64_t);

uint64_t lambda_983ee647_op_call(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value91 = *reinterpret_cast<const uint8_t*>(value61 + 0x8);
    if (!(value91 != 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61 + 0x10);
        const uint64_t callResult191 = BSTCachedCalculation_op_call_7(value151);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value61 + 0x8);
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(callResult191);
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value281 + 0xe0);
        *reinterpret_cast<uint64_t*>(value61) = value311;
        if (!(value241 != 0)) {
            *reinterpret_cast<uint8_t*>(value61 + 0x8) = 1;
        }
    }
    const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value61);
    if ((value471 == 0) || !((*reinterpret_cast<const uint8_t*>(value471 + 0x1a)) == 0x29)) {
        return static_cast<uint64_t>(0);
    } else {
        return value471;
    }
}
}   // namespace f4m_140abc880

// @f4 0x140abc8e0
// <lambda_3ca64c347744104d1dc5ed0fb0a4b1fc>::operator()   hudrollovermodel.cpp:633
namespace f4m_140abc8f0 {
uint64_t BSTCachedCalculation_op_call_7(uint64_t);
uint64_t BSTCachedCalculation_op_call_29(uint64_t);
uint64_t BSTCachedCalculation_op_call_30(uint64_t);

uint64_t lambda_3ca64c34_op_call(uint64_t *a1)
{
    char *v1;
    struct { uint64_t *v; } w_v2;
    int *v3;
    int64_t *v4;

    v1 = (char *)*a1;
    if (v1[1] == '\0') {
        v3 = (int *)BSTCachedCalculation_op_call_29(*(uint64_t *)(v1 + 8));
        *v1 = *v3 == 0x29;
        if (v1[1] == '\0') {
            v1[1] = '\x01';
        }
    }
    if (*v1 != '\0') {
        v4 = (int64_t *)BSTCachedCalculation_op_call_30(a1[1]);
        return *(uint64_t *)(*v4 + 0x158);
    }
    w_v2.v = (uint64_t *)a1[2];
    if (*(char *)(w_v2.v + 1) == '\0') {
        v4 = (int64_t *)BSTCachedCalculation_op_call_7(w_v2.v[2]);
        *w_v2.v = *(uint64_t *)(*v4 + 0xe0);
        if (*(char *)(w_v2.v + 1) == '\0') {
            *(uint8_t *)(w_v2.v + 1) = 1;
        }
    }
    return *w_v2.v;
}
}   // namespace f4m_140abc8f0

// @f4 0x140abc9a0
// <lambda_54868a8e7383fcd992c8ddfd53af2687>::operator()   hudrollovermodel.cpp:635
namespace f4m_140abc9b0 {
extern uint64_t DAT_145a5fc90;
uint64_t BSTCachedCalculation_op_call_7(uint64_t);
uint64_t lambda_3ca64c34_op_call(uint64_t);
uint64_t FavoritesManager_DoesItemProvideComponentForFavoritedItem(uint64_t, uint64_t);

uint8_t lambda_54868a8e_op_call(uint64_t *argument1)

{
  uint64_t *destination1;
  int64_t *value2;
  uint64_t value3;
  char value4;
  
  value2 = (int64_t *)BSTCachedCalculation_op_call_7((uint64_t)(*argument1));
  if (*value2 != 0) {
    destination1 = (uint64_t *)argument1[1];
    if (*(char *)(destination1 + 1) == '\0') {
      value3 = lambda_3ca64c34_op_call((uint64_t)(destination1 + 2));
      *destination1 = value3;
      if (*(char *)(destination1 + 1) == '\0') {
        *(uint8_t *)(destination1 + 1) = 1;
      }
    }
    value4 = (char)(FavoritesManager_DoesItemProvideComponentForFavoritedItem((uint64_t)(DAT_145a5fc90),(uint64_t)(*destination1)));
    if (value4 != '\0') {
      return 1;
    }
  }
  return 0;
}
}   // namespace f4m_140abc9b0

// @f4 0x140abca20
// <lambda_6153a36288bcbe2d7dd816bbcfd31b3a>::operator()   hudrollovermodel.cpp:638
namespace f4m_140abca30 {
typedef uint64_t code_t(...);

extern uint64_t DAT_14372fcf8;
int64_t * BSTCachedCalculation_op_call_7(int64_t *a1);
int64_t * BSTCachedCalculation_op_call_31(int64_t *a1);

bool lambda_6153a362_op_call(uint64_t *a1)
{
  char *pc1;
  uint8_t *_Str2;
  uint64_t *pu3;
  int64_t l4;
  int64_t *pl5;
  char *_Str1;
  bool b6;

  pu3 = (uint64_t *)BSTCachedCalculation_op_call_7((int64_t *)(*a1));
  l4 = (**(code_t **)(*(int64_t *)*pu3 + 0x5b0))(*pu3);
  if (l4 != 0) {
    _Str2 = (uint8_t *)(DAT_14372fcf8);
    pl5 = (int64_t *)BSTCachedCalculation_op_call_31((int64_t *)(a1[1]));
    pc1 = (char *)*pl5;
    _Str1 = "";
    if (pc1 != (char *)0x0) {
      _Str1 = pc1;
    }
    b6 = false;
    if (_Str2 != (uint8_t *)0x0) {
      if (_stricmp(_Str1, (const char *)_Str2) == 0) {
        b6 = true;
      }
    } else if (pc1 == (char *)0x0) {
      b6 = true;
    }
    if (b6) {
      return true;
    }
  }
  return false;
}
}   // namespace f4m_140abca30

// @f4 0x140abcab0
// <lambda_2d8a3232d0bbe803f81288fa858702bc>::operator()   hudrollovermodel.cpp:640
namespace f4m_140abcac0 {
extern "C" const char* DAT_14372f5a8;
extern "C" const char DAT_142c4bb83[];

struct StrWrap {
    const char* str;

    int Compare(const char* other) const {
        const char* s = str ? str : DAT_142c4bb83;
        if (other) {
            return _stricmp(s, other);
        }
        return (str != 0) ? 1 : 0;
    }
};

extern "C" const StrWrap* BSTCachedCalculation_op_call_31(void* obj);

struct Holder {
    void* obj;
};

extern "C" bool lambda_2d8a3232_op_call(const Holder* self) {
    const char* target = DAT_14372f5a8;
    const StrWrap* w = BSTCachedCalculation_op_call_31(self->obj);
    return w->Compare(target) == 0;
}
}   // namespace f4m_140abcac0

// @f4 0x140abcb40
// <lambda_ea7887a4a5a5b7f81780546e0fc515d0>::operator()   hudrollovermodel.cpp:641
namespace f4m_140abcb50 {
struct Sub_140abcb50 { char pad[8]; };
struct Item_140abcb50 { char pad[8]; };

bool lambda_2d8a3232_op_call(void* sub);
bool lambda_6153a362_op_call(void* sub);
Item_140abcb50** BSTCachedCalculation_op_call_7(void* owner);
bool TESObjectREFR_IsCrimeToActivate(Item_140abcb50* item);

struct Lazy_140abcb50 {
    bool value;
    bool valid;
    char pad[6];
    Sub_140abcb50 sub;
};

struct Owner_140abcb50 {
    Lazy_140abcb50* condA;
    void* owner;
    Lazy_140abcb50* condB;

    bool lambda_ea7887a4_op_call();
};

bool Owner_140abcb50::lambda_ea7887a4_op_call() {
    Lazy_140abcb50* a = condA;
    if (!a->valid) {
        bool v = lambda_2d8a3232_op_call(&a->sub);
        a->value = v;
        if (!a->valid) a->valid = true;
    }
    if (!a->value) {
        if (*BSTCachedCalculation_op_call_7(owner) != 0) {
            Lazy_140abcb50* b = condB;
            if (!b->valid) {
                bool v = lambda_6153a362_op_call(&b->sub);
                b->value = v;
                if (!b->valid) b->valid = true;
            }
            if (!b->value && TESObjectREFR_IsCrimeToActivate(*BSTCachedCalculation_op_call_7(owner))) return true;
        }
        return false;
    }
    return true;
}
}   // namespace f4m_140abcb50

// @f4 0x140abcbf0
// <lambda_ab4b45d371640960ec1d59d72b8bed64>::operator()   hudrollovermodel.cpp:643
namespace f4m_140abcc00 {
int BSFixedString_QLength(void* p);

// Holds the spin lock for its scope.
struct BSAutoLock_140abcc00
{
    explicit BSAutoLock_140abcc00(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_140abcc00() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Data_140abcc00
{
    char pad0[0x528];
    char member[0x540 - 0x528];     // 0x528
    bool ready;                     // 0x540
    char pad1[0x548 - 0x541];
    BSSpinLock lock;                // 0x548
};

struct Holder_140abcc00
{
    Data_140abcc00* data;

    bool lambda_ab4b45d3_op_call();
};

bool Holder_140abcc00::lambda_ab4b45d3_op_call()
{
    Data_140abcc00* d = data;
    bool ready;
    {
        BSAutoLock_140abcc00 guard(&d->lock);
        ready = d->ready;
    }
    return ready && BSFixedString_QLength(data->member);
}
}   // namespace f4m_140abcc00

// @f4 0x140abcca0
// <lambda_c5c594b1cecb2f35524b8df30a477342>::operator()   hudrollovermodel.cpp:646
namespace f4m_140abccb0 {
// Resolves the value held in the first lazily-initialized slot.
bool lambda_34357358_op_call(void* sub);
// Resolves the integer held in the second lazily-initialized slot.
int* BSTCachedCalculation_op_call_15(void* sub);

// Sub-object whose address is handed to the first resolver.
struct SubA {
    char unk00;
};

// A byte-sized cached value with a one-shot guard, sub-object at offset 8.
struct CacheA {
    bool value;        // 0x0
    bool initialized;  // 0x1
    int unk04;         // 0x4
    SubA sub;          // 0x8
};

// A 32-bit cached value with a one-shot guard, resolver pointer at offset 8.
struct CacheB {
    int value;         // 0x0
    bool initialized;  // 0x4
    void* sub;         // 0x8
};

// Owner holding the two lazily-initialized slots.
struct Owner {
    CacheA* first;   // 0x0
    CacheB* second;  // 0x8
};

int lambda_c5c594b1_op_call(Owner* self) {
    CacheA* a = self->first;
    if (!a->initialized) {
        a->value = lambda_34357358_op_call(&a->sub);
        if (!a->initialized)
            a->initialized = true;
    }
    if (a->value) {
        CacheB* b = self->second;
        if (!b->initialized) {
            b->value = *BSTCachedCalculation_op_call_15(b->sub);
            if (!b->initialized)
                b->initialized = true;
        }
        switch (b->value) {
        case 0:
            return 0x1a;
        case 1:
            return 0x1b;
        }
    }
    return 0x22;
}
}   // namespace f4m_140abccb0

// @f4 0x140abcd60
// <lambda_d183f9fceabe6d1130e00e793f294d3b>::operator()   hudrollovermodel.cpp:664
namespace f4m_140abcd70 {
// addr: 0x140abcd70
// src: public symbols, PC_PDB_2019 0x140abcd70

struct LockedFlag_140abcd70
{
    bool IsSet()
    {
        BSAutoLock<BSSpinLock> guard(lock);
        return value;
    }

    bool value;
    uint8_t pad01[7];
    BSSpinLock lock;
};

struct HUDRolloverModel_140abcd70
{
    uint8_t pad000[0x538];
    uint32_t value;
    uint8_t pad53C[4];
    LockedFlag_140abcd70 valid;
};

struct Lambda_140abcd70
{
    uint32_t lambda_d183f9fc_op_call();

    HUDRolloverModel_140abcd70* self;
};

uint32_t Lambda_140abcd70::lambda_d183f9fc_op_call()
{
    if (self->valid.IsSet())
    {
        return self->value;
    }
    return 0x22;
}
}   // namespace f4m_140abcd70

// @f4 0x140abce10
// <lambda_bb72c6e1fe0f1443b9bb903d69141079>::operator()   hudrollovermodel.cpp:679
namespace f4m_140abce20 {
extern "C" int lambda_d183f9fc_op_call(void* self);
extern "C" int lambda_c5c594b1_op_call(void* self);

struct Cls_140abce20 {
    void* unk00;
    void* unk08;
};

struct Node_140abce20 {
    int value;
    uint8_t valid;
    uint8_t unk_field_1[3];
    void* unk08;
};

extern "C" bool lambda_bb72c6e1_op_call(Cls_140abce20* self)
{
    Node_140abce20* a = static_cast<Node_140abce20*>(self->unk00);
    if (a->valid == 0) {
        int r = lambda_d183f9fc_op_call(&a->unk08);
        a->value = r;
        if (a->valid == 0) {
            a->valid = 1;
        }
    }
    Node_140abce20* b = static_cast<Node_140abce20*>(self->unk08);
    if (b->valid == 0) {
        int r = lambda_c5c594b1_op_call(b->unk08);
        b->value = r;
        if (b->valid == 0) {
            b->valid = 1;
        }
    }
    return a->value != b->value;
}
}   // namespace f4m_140abce20

// @f4 0x140abceb0
// <lambda_8022aa1ecef21b90f81b2e7ef14cf80a>::operator()   hudrollovermodel.cpp:715
namespace f4m_140abcec0 {
enum CrosshairMode
{
    INVALID = 0,
    HOLSTERED = 1,
    MELEE = 2,
    HAND_TO_HAND = 3,
    GUN = 4,
    ADS_NO_SCOPE = 5,
    ADS = 6,
    COMMAND = 7,
    ACTIVATE = 8
};

template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;
    bool hasValue;
};

template <class TFunctor>
class BSTCachedCalculation;

class HUDRolloverModel;
class lambda_93f6bb602d78c5515970ab71c23b7e0a;
class lambda_e9b5912bfaf07e2906df034070109dc4;
class lambda_5a817c840c9f9d8a8a0880b297b4e4ed;
class lambda_4fb85a08f9654f1b5e6f6ea5af460f37;
class lambda_34357358392e405b1fc4c5107cadc693;
class lambda_d446bb1e501fc3edb675fd42c15d57eb;
class lambda_f869debaeec46f69b86f8ad22d64165d;
class lambda_4a847f2b1b62f6b42ea0048b4261237a;
class lambda_ffd5fc989af2362490fe5078ce0c7b78;
class lambda_cbd5779dc508b30efb9b5e3d90f1c272;
class lambda_46d9b811a0317e3fbecbfe2986656634;
class lambda_b9f595b149132af044412d54a73e03d1;
class lambda_40b589f9a58862e06d90d81d11324596;
class lambda_634c9550a80b7df4c9e753043c1806a7;
class lambda_ccbb3670fadf61ea13622aeccd277e23;
class lambda_59617e426cc06fa2410013e3392d5698;
class lambda_33a5734724971f180416d95cc5dcee55;
class lambda_1ee2024255ac0b03dad68359438f6a67;
class lambda_6a9bf61a07403d15e32d451c0a13a74c;
class lambda_de2e78296680cee40c0ba07f7abfa906;

bool lambda_a7aca241_op_call(const class lambda_a7aca2418be375bbf678a8f5ed5d5859* apClosure);

class lambda_a7aca2418be375bbf678a8f5ed5d5859
{
public:
    bool operator()() const;
    HUDRolloverModel* __this;
};

template <>
class BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_a7aca241_op_call(&Functor));
        return this->QValue();
    }
    lambda_a7aca2418be375bbf678a8f5ed5d5859 Functor;
};

bool lambda_f9cf8c49_op_call(const class lambda_f9cf8c493007a86a599fa5a389cc1725* apClosure);

class lambda_f9cf8c493007a86a599fa5a389cc1725
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_93f6bb602d78c5515970ab71c23b7e0a>& pipboyActive;
    BSTCachedCalculation<lambda_e9b5912bfaf07e2906df034070109dc4>& rolloverSuppressed;
    BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859>& pickRefIsQuickContainer;
    BSTCachedCalculation<lambda_5a817c840c9f9d8a8a0880b297b4e4ed>& showingCompanionMenu;
    BSTCachedCalculation<lambda_4fb85a08f9654f1b5e6f6ea5af460f37>& dialogueRefUsed;
    BSTCachedCalculation<lambda_34357358392e405b1fc4c5107cadc693>& useMultiActivateButtons;
    BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78>& useCommandText;
    BSTCachedCalculation<lambda_d446bb1e501fc3edb675fd42c15d57eb>& suppressCommandText;
    BSTCachedCalculation<lambda_f869debaeec46f69b86f8ad22d64165d>& useActivateText;
    BSTCachedCalculation<lambda_4a847f2b1b62f6b42ea0048b4261237a>& useAutoLoadDoorText;
};

template <>
class BSTCachedCalculation<lambda_f9cf8c493007a86a599fa5a389cc1725> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_f9cf8c49_op_call(&Functor));
        return this->QValue();
    }
    lambda_f9cf8c493007a86a599fa5a389cc1725 Functor;
};

class lambda_ffd5fc989af2362490fe5078ce0c7b78
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_6a9bf61a07403d15e32d451c0a13a74c>& targetActorCanDoFavor;
    BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634>& playerShouldActivate;
    BSTCachedCalculation<lambda_de2e78296680cee40c0ba07f7abfa906>& targetActorNeedsStimpak;
    BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1>& inRoboticsExpertCommandMode;
    BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272>& hasActorDoingPlayerCommand;
};

template <>
class BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }
    lambda_ffd5fc989af2362490fe5078ce0c7b78 Functor;
};

bool lambda_cbd5779d_op_call(const lambda_cbd5779dc508b30efb9b5e3d90f1c272* apClosure);

class lambda_cbd5779dc508b30efb9b5e3d90f1c272
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_40b589f9a58862e06d90d81d11324596>& pactorDoingPlayerCommand;
    BSTCachedCalculation<lambda_634c9550a80b7df4c9e753043c1806a7>& commandedActorIsEssentialDown;
    BSTCachedCalculation<lambda_ccbb3670fadf61ea13622aeccd277e23>& commandedActorCanEssentialDownSpeak;
};

template <>
class BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_cbd5779d_op_call(&Functor));
        return this->QValue();
    }
    lambda_cbd5779dc508b30efb9b5e3d90f1c272 Functor;
};

bool lambda_46d9b811_op_call(const lambda_46d9b811a0317e3fbecbfe2986656634* apClosure);

class lambda_46d9b811a0317e3fbecbfe2986656634
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_59617e426cc06fa2410013e3392d5698>& viewCasterEvent;
};

template <>
class BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_46d9b811_op_call(&Functor));
        return this->QValue();
    }
    lambda_46d9b811a0317e3fbecbfe2986656634 Functor;
};

bool lambda_b9f595b1_op_call(const lambda_b9f595b149132af044412d54a73e03d1* apClosure);

class lambda_b9f595b149132af044412d54a73e03d1
{
public:
    bool operator()() const;
    BSTCachedCalculation<lambda_33a5734724971f180416d95cc5dcee55>& pickRefIsActorDoingPlayerCommand;
    BSTCachedCalculation<lambda_1ee2024255ac0b03dad68359438f6a67>& pickRefActor;
};

template <>
class BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(lambda_b9f595b1_op_call(&Functor));
        return this->QValue();
    }
    lambda_b9f595b149132af044412d54a73e03d1 Functor;
};

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0) delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }
    T* pPtr;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
    uint8_t unknown00C[0x4];
};

class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

class BGSEquipIndex
{
public:
    BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}
    unsigned int QIndex() const { return uiIndex; }
private:
    unsigned int uiIndex;
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* QObject() const { return static_cast<T*>(pObject); }
    const typename T::InstanceData* QInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(spInstanceData.pPtr);
    }
};

class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        bool GetFlags(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }
        uint8_t unknown010[0x100];
        unsigned int uiFlags;
        uint8_t unknown114[0x23];
        char eType;
    };
    uint8_t unknown068[0x130];
    InstanceData WeaponData;
};

enum WEAPON_STATE
{
    WEAPON_SHEATHED = 0,
    WEAPON_WANT_TO_DRAW = 1,
    WEAPON_DRAWING = 2,
    WEAPON_DRAWN = 3,
    WEAPON_WANT_TO_SHEATH = 4,
    WEAPON_SHEATHING = 5,
    WEAPON_STATE_COUNT = 6
};

enum GUN_STATE
{
    GUN_STATE_NONE = 0,
    GUN_STATE_RELAXED = 1,
    GUN_STATE_DOWN = 2,
    GUN_STATE_ALERT = 3,
    GUN_STATE_RELOADING = 4,
    GUN_STATE_READY = 5,
    GUN_STATE_SIGHTED = 6,
    GUN_STATE_FIRING = 7,
    GUN_STATE_FIRING_SIGHTED = 8,
    GUN_STATE_COUNT = 9
};

class ActorState
{
public:
    WEAPON_STATE GetWeaponState() const { return WEAPON_STATE(nWeaponState); }
    GUN_STATE QGunState() const { return GUN_STATE(nGunState); }

    uint8_t unknown000[0x8];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
    unsigned int : 10;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint8_t unknown008[0x10];
};

class TESObjectREFR : public TESForm
{
public:
    uint8_t unknown020[0xf0];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

class PlayerCharacter : public Actor
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* m_pObject;
};

extern NiPointer<PlayerCharacter> pPlayer;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;

class lambda_8022aa1ecef21b90f81b2e7ef14cf80a
{
public:
    CrosshairMode operator()() const;

    BSTCachedCalculation<lambda_a7aca2418be375bbf678a8f5ed5d5859>& pickRefIsQuickContainer;
    BSTCachedCalculation<lambda_f9cf8c493007a86a599fa5a389cc1725>& showRollover;
    BSTCachedCalculation<lambda_ffd5fc989af2362490fe5078ce0c7b78>& useCommandText;
    BSTCachedCalculation<lambda_cbd5779dc508b30efb9b5e3d90f1c272>& hasActorDoingPlayerCommand;
    BSTCachedCalculation<lambda_46d9b811a0317e3fbecbfe2986656634>& playerShouldActivate;
    BSTCachedCalculation<lambda_b9f595b149132af044412d54a73e03d1>& inRoboticsExpertCommandMode;
};

// src: PC_PDB_2019 0x140abcec0
CrosshairMode lambda_8022aa1ecef21b90f81b2e7ef14cf80a::operator()() const
{
    CrosshairMode mode = ACTIVATE;
    if (pickRefIsQuickContainer())
    {
        mode = ACTIVATE;
    }
    else if (showRollover())
    {
        if (useCommandText() && hasActorDoingPlayerCommand() && (!playerShouldActivate() || inRoboticsExpertCommandMode()))
        {
            mode = COMMAND;
        }
        else
        {
            mode = ACTIVATE;
        }
    }
    else
    {
        BGSObjectInstanceT<TESObjectWEAP> weaponInstance = pPlayer->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        const WEAPON_STATE state = pPlayer->GetWeaponState();
        // Q14: Bind the base pointer after the first state read so VC11
        // reloads the packed state only on the ranged crosshair path.
        const ActorState* playerState = pPlayer.m_pObject;
        if (state != WEAPON_WANT_TO_DRAW && state != WEAPON_DRAWING && state != WEAPON_DRAWN)
        {
            mode = HOLSTERED;
        }
        else
        {
            TESObjectWEAP* pWeapon = weaponInstance.QObject();
            if (!pWeapon)
            {
                mode = HAND_TO_HAND;
            }
            else if (static_cast<unsigned int>(pWeapon->WeaponData.eType + 1) <= 7)
            {
                mode = MELEE;
            }
            else
            {
                const bool sighted = playerState->QGunState() == GUN_STATE_SIGHTED ||
                                     playerState->QGunState() == GUN_STATE_FIRING_SIGHTED;
                if (sighted)
                {
                    const TESObjectWEAP::InstanceData* pInstanceData = weaponInstance.QInstanceData();
                    mode = (pInstanceData ? pInstanceData->GetFlags(0x200000)
                                          : pWeapon->WeaponData.GetFlags(0x200000)) ? ADS : ADS_NO_SCOPE;
                }
                else
                {
                    mode = GUN;
                }
            }
        }
    }
    return mode;
}
}   // namespace f4m_140abcec0

// @f4 0x140abd100
// <lambda_03c7709e21dbc71c3857d7edd4b2f56d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140abd110 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_03c7709e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140abd110

// @f4 0x140abd180
// <lambda_92b9080932b8d543b3d638b514abb869>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140abd190 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_92b90809_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140abd190

// @f4 0x140abd390
// <lambda_e5a74b3b89564b4192e5edbea19bb6e6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140abd3a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e5a74b3b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140abd3a0

// @f4 0x140abd3e0
// <lambda_e5a74b3b89564b4192e5edbea19bb6e6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140abd3f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e5a74b3b(ManagedObject* const& object)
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
}   // namespace f4m_140abd3f0

// @f4 0x140abd460
// <lambda_1c45716913d148e7581eebb5d4e01447>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140abd470 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1c457169_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140abd470

// @f4 0x140abd480
// <lambda_1c45716913d148e7581eebb5d4e01447>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140abd490 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_1c457169(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140abd490

// @f4 0x140abd560
// <lambda_662011aa02f9be4b5c8d4bdb9e322ffa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140abd570 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_662011aa_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140abd570

// @f4 0x140abd580
// <lambda_662011aa02f9be4b5c8d4bdb9e322ffa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140abd590 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_662011aa(void* object) {
    BSResource_EntryDB_Force_2(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_140abd590

// @f4 0x140abd640
// <lambda_19554d227703470cfaf0bce9fb36f69b>::operator()   aiprocess.h:1441
namespace f4m_140abd650 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_19554d22_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140abd650

// @f4 0x140abd680
// <lambda_43fc41bf83f2b3fef054700649956238>::operator()   aiprocess.h:1453
namespace f4m_140abd690 {
void BSTArray_Add_2(void *object);

int lambda_43fc41bf_op_call(void *object) {
  void *first = *reinterpret_cast<void **>(object);
  void *second = *reinterpret_cast<void **>(first);
  BSTArray_Add_2(second);
  return 1;
}
}   // namespace f4m_140abd690

// @f4 0x140abd6c0
// <lambda_1410aff35a42e0cbce6a7d4724714eb4>::operator()   aiprocess.h:1441
namespace f4m_140abd6d0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_1410aff3_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140abd6d0

// @f4 0x140abe9b0
// Find<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> >   bstarrayalg.h:197
namespace f4m_140abe9c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_15(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abe9c0

// @f4 0x140abea00
// Find<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *>   bstarrayalg.h:220
namespace f4m_140abea10 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_16(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abea10

// @f4 0x140abea50
// Find<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEv   bstarrayalg.h:197
namespace f4m_140abea60 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_17(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abea60

// @f4 0x140abeaa0
// Find<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *>   bstarrayalg.h:220
namespace f4m_140abeab0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_18(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abeab0

// @f4 0x140abeaf0
// Find<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,BSTEventSink<BSTValueRequestEve   bstarrayalg.h:197
namespace f4m_140abeb00 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_19(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abeb00

// @f4 0x140abeb40
// Find<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *>   bstarrayalg.h:220
namespace f4m_140abeb50 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_20(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abeb50

// @f4 0x140abeb90
// Find<BSTEventSink<InventoryUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<InventoryUpdateEvent> *,BSTEventSink<InventoryUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<InventoryUpdateEvent> *>   bstarrayalg.h:197
namespace f4m_140abeba0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_21(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abeba0

// @f4 0x140abebe0
// Find<BSTEventSink<InventoryUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<InventoryUpdateEvent> *>   bstarrayalg.h:220
namespace f4m_140abebf0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_22(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abebf0

// @f4 0x140abecd0
// Find<BSTEventSink<PlayerCommandTypeEvent> *,ArrayEqualFunctor<BSTEventSink<PlayerCommandTypeEvent> *,BSTEventSink<PlayerCommandTypeEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PlayerCommandTypeEvent>    bstarrayalg.h:197
namespace f4m_140abece0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_25(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abece0

// @f4 0x140abed20
// Find<BSTEventSink<PlayerCommandTypeEvent> *,BSTArrayHeapAllocator,BSTEventSink<PlayerCommandTypeEvent> *>   bstarrayalg.h:220
namespace f4m_140abed30 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_26(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140abed30

// @f4 0x140abeee0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140abeef0 {
extern unsigned char DAT_145a667a0[];
extern void* DAT_145a66388;
void* BSTGlobalEvent_EventSource_ctor_9(void*, void*);

void BSTSingletonSDM_InitSDM_8(void* apArg1)
{
    if (DAT_145a66388 == 0)
    {
        DAT_145a66388 = BSTGlobalEvent_EventSource_ctor_9(DAT_145a667a0, apArg1);
    }
}
}   // namespace f4m_140abeef0

// @f4 0x140abef10
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140abef20 {
extern unsigned char DAT_145a66420[];
extern void* DAT_145a66348;
void* BSTGlobalEvent_EventSource_ctor_10(void*, void*);

void BSTSingletonSDM_InitSDM_9(void* apArg1)
{
    if (DAT_145a66348 == 0)
    {
        DAT_145a66348 = BSTGlobalEvent_EventSource_ctor_10(DAT_145a66420, apArg1);
    }
}
}   // namespace f4m_140abef20

// @f4 0x140abef40
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140abef50 {
extern unsigned char DAT_145a66810[];
extern void* DAT_145a66390;
void* BSTGlobalEvent_EventSource_ctor_11(void*, void*);

void BSTSingletonSDM_InitSDM_10(void* apArg1)
{
    if (DAT_145a66390 == 0)
    {
        DAT_145a66390 = BSTGlobalEvent_EventSource_ctor_11(DAT_145a66810, apArg1);
    }
}
}   // namespace f4m_140abef50

// @f4 0x140abef70
// BSTSingletonSDM<BSTGlobalEvent::EventSource<InventoryUpdateEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140abef80 {
extern unsigned char DAT_145a66730[];
extern void* DAT_145a66380;
void* BSTGlobalEvent_EventSource_ctor_12(void*, void*);

void BSTSingletonSDM_InitSDM_11(void* apArg1)
{
    if (DAT_145a66380 == 0)
    {
        DAT_145a66380 = BSTGlobalEvent_EventSource_ctor_12(DAT_145a66730, apArg1);
    }
}
}   // namespace f4m_140abef80

// @f4 0x140abefd0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140abefe0 {
extern unsigned char DAT_145a66650[];
extern void* DAT_145a66370;
void* BSTGlobalEvent_EventSource_ctor_13(void*, void*);

void BSTSingletonSDM_InitSDM_13(void* apArg1)
{
    if (DAT_145a66370 == 0)
    {
        DAT_145a66370 = BSTGlobalEvent_EventSource_ctor_13(DAT_145a66650, apArg1);
    }
}
}   // namespace f4m_140abefe0

// @f4 0x140abf150
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdate   bstsingleton.h:111
namespace f4m_140abf160 {
extern unsigned char DAT_145a667a0[];
extern void* DAT_145a66388;
void* BSTGlobalEvent_EventSource_ctor_9(void*, void*);

void BSTSingletonSDMBase_InitSDM_8(void* apArg1)
{
    if (DAT_145a66388 == 0)
    {
        DAT_145a66388 = BSTGlobalEvent_EventSource_ctor_9(DAT_145a667a0, apArg1);
    }
}
}   // namespace f4m_140abf160

// @f4 0x140abf180
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommand   bstsingleton.h:111
namespace f4m_140abf190 {
extern unsigned char DAT_145a66420[];
extern void* DAT_145a66348;
void* BSTGlobalEvent_EventSource_ctor_10(void*, void*);

void BSTSingletonSDMBase_InitSDM_9(void* apArg1)
{
    if (DAT_145a66348 == 0)
    {
        DAT_145a66348 = BSTGlobalEvent_EventSource_ctor_10(DAT_145a66420, apArg1);
    }
}
}   // namespace f4m_140abf190

// @f4 0x140abf1b0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<Qu   bstsingleton.h:111
namespace f4m_140abf1c0 {
extern unsigned char DAT_145a66810[];
extern void* DAT_145a66390;
void* BSTGlobalEvent_EventSource_ctor_11(void*, void*);

void BSTSingletonSDMBase_InitSDM_10(void* apArg1)
{
    if (DAT_145a66390 == 0)
    {
        DAT_145a66390 = BSTGlobalEvent_EventSource_ctor_11(DAT_145a66810, apArg1);
    }
}
}   // namespace f4m_140abf1c0

// @f4 0x140abf1e0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<InventoryUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<InventoryUpdateEvent> > > >::InitSDM<BSTGlobalEvent::KillSD   bstsingleton.h:111
namespace f4m_140abf1f0 {
extern unsigned char DAT_145a66730[];
extern void* DAT_145a66380;
void* BSTGlobalEvent_EventSource_ctor_12(void*, void*);

void BSTSingletonSDMBase_InitSDM_11(void* apArg1)
{
    if (DAT_145a66380 == 0)
    {
        DAT_145a66380 = BSTGlobalEvent_EventSource_ctor_12(DAT_145a66730, apArg1);
    }
}
}   // namespace f4m_140abf1f0

// @f4 0x140abf240
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent> > > >::InitSDM<BSTGlobalEvent::Ki   bstsingleton.h:111
namespace f4m_140abf250 {
extern unsigned char DAT_145a66650[];
extern void* DAT_145a66370;
void* BSTGlobalEvent_EventSource_ctor_13(void*, void*);

void BSTSingletonSDMBase_InitSDM_13(void* apArg1)
{
    if (DAT_145a66370 == 0)
    {
        DAT_145a66370 = BSTGlobalEvent_EventSource_ctor_13(DAT_145a66650, apArg1);
    }
}
}   // namespace f4m_140abf250

// @f4 0x140abf7b0
// IsInArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,BSTEventSink<BSTValueRequestEvent<InventoryUpdateEve   bstarrayalg.h:305
namespace f4m_140abf7c0 {
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventInventoryUpdateEvent* a, const BSTEventSinkBSTValueRequestEventInventoryUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray& array, BSTEventSinkBSTValueRequestEventInventoryUpdateEvent*& key, BSTEventSinkBSTValueRequestEventInventoryUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventInventoryUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140abf7c0

// @f4 0x140abf810
// IsInArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *>   bstarrayalg.h:310
namespace f4m_140abf820 {
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray& array, BSTEventSinkBSTValueRequestEventInventoryUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventInventoryUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140abf820

// @f4 0x140abf870
// IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,BSTEventSink<BSTValueRequestEvent<PlayerCommandT   bstarrayalg.h:305
namespace f4m_140abf880 {
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent* a, const BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray& array, BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent*& key, BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140abf880

// @f4 0x140abf8d0
// IsInArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *>   bstarrayalg.h:310
namespace f4m_140abf8e0 {
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray& array, BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140abf8e0

// @f4 0x140abf930
// IsInArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,BSTEventSink<BSTValueReque   bstarrayalg.h:305
namespace f4m_140abf940 {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdateEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate* a, const BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray& array, BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate*& key, BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140abf940

// @f4 0x140abf990
// IsInArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *>   bstarrayalg.h:310
namespace f4m_140abf9a0 {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray& array, BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140abf9a0

// @f4 0x140abf9f0
// IsInArray<BSTEventSink<InventoryUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<InventoryUpdateEvent> *,BSTEventSink<InventoryUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<InventoryUpdateEvent> *>   bstarrayalg.h:305
namespace f4m_140abfa00 {
struct BSTEventSinkInventoryUpdateEvent;  // BSTEventSink<InventoryUpdateEvent>

// BSTArray<BSTEventSink<InventoryUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryUpdateEvent>*, BSTEventSink<InventoryUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryUpdateEvent* a, const BSTEventSinkInventoryUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkInventoryUpdateEventPtrArray& array, BSTEventSinkInventoryUpdateEvent*& key, BSTEventSinkInventoryUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkInventoryUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140abfa00

// @f4 0x140abfa50
// IsInArray<BSTEventSink<InventoryUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<InventoryUpdateEvent> *>   bstarrayalg.h:310
namespace f4m_140abfa60 {
struct BSTEventSinkInventoryUpdateEvent;  // BSTEventSink<InventoryUpdateEvent>

// BSTArray<BSTEventSink<InventoryUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkInventoryUpdateEventPtrArray& array, BSTEventSinkInventoryUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140abfa60

// @f4 0x140abfb70
// IsInArray<BSTEventSink<PlayerCommandTypeEvent> *,ArrayEqualFunctor<BSTEventSink<PlayerCommandTypeEvent> *,BSTEventSink<PlayerCommandTypeEvent> *>,BSTArrayHeapAllocator,BSTEventSink<PlayerCommandTypeEv   bstarrayalg.h:305
namespace f4m_140abfb80 {
struct BSTEventSinkPlayerCommandTypeEvent;  // BSTEventSink<PlayerCommandTypeEvent>

// BSTArray<BSTEventSink<PlayerCommandTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PlayerCommandTypeEvent>*, BSTEventSink<PlayerCommandTypeEvent>*>: tells whether two items are the same.
struct BSTEventSinkPlayerCommandTypeEventEqualFunctor {
    bool operator()(const BSTEventSinkPlayerCommandTypeEvent* a, const BSTEventSinkPlayerCommandTypeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPlayerCommandTypeEventPtrArray& array, BSTEventSinkPlayerCommandTypeEvent*& key, BSTEventSinkPlayerCommandTypeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPlayerCommandTypeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140abfb80

// @f4 0x140abfbd0
// IsInArray<BSTEventSink<PlayerCommandTypeEvent> *,BSTArrayHeapAllocator,BSTEventSink<PlayerCommandTypeEvent> *>   bstarrayalg.h:310
namespace f4m_140abfbe0 {
struct BSTEventSinkPlayerCommandTypeEvent;  // BSTEventSink<PlayerCommandTypeEvent>

// BSTArray<BSTEventSink<PlayerCommandTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPlayerCommandTypeEventPtrArray& array, BSTEventSinkPlayerCommandTypeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPlayerCommandTypeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140abfbe0

// @f4 0x140abfe10
// BSTGlobalEvent::Notify<BSTValueRequestEvent<InventoryUpdateEvent> >   bstglobalevent.h:86
namespace f4m_140abfe20 {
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

extern Owner* DAT_145a66388;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a667a0;
Owner* BSTGlobalEvent_EventSource_ctor_9(Pool* pool, Part* part);
void BSTEventSource_Notify_8(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_7(Item* item)
{
    if (!DAT_145a66388)
        DAT_145a66388 = BSTGlobalEvent_EventSource_ctor_9(&DAT_145a667a0, &DAT_1458cec18->part);
    BSTEventSource_Notify_8(&DAT_145a66388->part, item);
}
}   // namespace f4m_140abfe20

// @f4 0x140abfe60
// BSTGlobalEvent::Notify<BSTValueRequestEvent<PlayerCommandTypeEvent> >   bstglobalevent.h:86
namespace f4m_140abfe70 {
struct Manager140abfe70 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140abfe70 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140abfe70* DAT_145a66348;
extern Source140abfe70* DAT_1458cec18;
extern char DAT_145a66420[];
Manager140abfe70* BSTGlobalEvent_EventSource_ctor_10(void* storage, void* source);
void BSTEventSource_Notify_9(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_8(void* item)
{
    Manager140abfe70* manager = DAT_145a66348;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_10(DAT_145a66420, DAT_1458cec18->data);
        DAT_145a66348 = manager;
    }
    BSTEventSource_Notify_9(manager->items, item);
}
}   // namespace f4m_140abfe70

// @f4 0x140abfeb0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >   bstglobalevent.h:86
namespace f4m_140abfec0 {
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

extern Owner* DAT_145a66390;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a66810;
Owner* BSTGlobalEvent_EventSource_ctor_11(Pool* pool, Part* part);
void BSTEventSource_Notify_10(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_9(Item* item)
{
    if (!DAT_145a66390)
        DAT_145a66390 = BSTGlobalEvent_EventSource_ctor_11(&DAT_145a66810, &DAT_1458cec18->part);
    BSTEventSource_Notify_10(&DAT_145a66390->part, item);
}
}   // namespace f4m_140abfec0

// @f4 0x140abff00
// BSTGlobalEvent::Notify<BSTValueRequestEvent<RolloverSuppressedEvent> >   bstglobalevent.h:86
namespace f4m_140abff10 {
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

extern Owner* DAT_145a65b18;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65c30;
Owner* BSTGlobalEvent_EventSource_ctor_15(Pool* pool, Part* part);
void BSTEventSource_Notify_11(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_10(Item* item)
{
    if (!DAT_145a65b18)
        DAT_145a65b18 = BSTGlobalEvent_EventSource_ctor_15(&DAT_145a65c30, &DAT_1458cec18->part);
    BSTEventSource_Notify_11(&DAT_145a65b18->part, item);
}
}   // namespace f4m_140abff10

// @f4 0x140ac0360
// BSTGlobalEvent::RegisterSink<InventoryUpdateEvent>   bstglobalevent.h:58
namespace f4m_140ac0370 {
struct Manager140ac0370 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140ac0370 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140ac0370* DAT_145a66380;
extern Source140ac0370* DAT_1458cec18;
extern char DAT_145a66730[];
Manager140ac0370* BSTGlobalEvent_EventSource_ctor_12(void* storage, void* source);
void BSTEventSource_RegisterSink_2(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_2(void* item)
{
    Manager140ac0370* manager = DAT_145a66380;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_12(DAT_145a66730, DAT_1458cec18->data);
        DAT_145a66380 = manager;
    }
    BSTEventSource_RegisterSink_2(manager->items, item);
}
}   // namespace f4m_140ac0370

// @f4 0x140ac0820
// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ac0830 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_8(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ac0830

// @f4 0x140ac0840
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ac0850 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_9(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ac0850

// @f4 0x140ac0860
// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,BSTArrayHeap   bstarray.inl:43
namespace f4m_140ac0870 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_10(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ac0870

// @f4 0x140ac0880
// BSTArray<BSTEventSink<InventoryUpdateEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<InventoryUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ac0890 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_11(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ac0890

// @f4 0x140ac08c0
// BSTArray<BSTEventSink<PlayerCommandTypeEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PlayerCommandTypeEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ac08d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_13(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ac08d0

// @f4 0x140ac19b0
// BSTEventSource<BSTValueRequestEvent<InventoryUpdateEvent> >::BSTEventSource<BSTValueRequestEvent<InventoryUpdateEvent> >   bstevent.h:126
namespace f4m_140ac19c0 {
// BSTEventSource_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_140ac19c0 {
    Array_140ac19c0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array_140ac19c0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_140ac19c0 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_140ac19c0 {
    Object_140ac19c0* BSTEventSource_ctor();

    Lock_140ac19c0  lock;    // 00
    Array_140ac19c0 first;   // 08
    Array_140ac19c0 second;  // 20
    Array_140ac19c0 third;   // 38
    bool            flag;    // 50
};

Object_140ac19c0* Object_140ac19c0::BSTEventSource_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_140ac19c0::Array_140ac19c0();
    second.Array_140ac19c0::Array_140ac19c0();
    third.Array_140ac19c0::Array_140ac19c0();
    flag = false;
    return this;
}
}   // namespace f4m_140ac19c0

// @f4 0x140ac1a20
// BSTEventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >::BSTEventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >   bstevent.h:126
namespace f4m_140ac1a30 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AC1A30 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC1A30();
};

// Starts unlocked with empty lists.
LockedLists140AC1A30::LockedLists140AC1A30() : flag(false)
{
}
}   // namespace f4m_140ac1a30

// @f4 0x140ac1a90
// BSTEventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >::BSTEventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >   bstevent.h:126
namespace f4m_140ac1aa0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AC1AA0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC1AA0();
};

// Starts unlocked with empty lists.
LockedLists140AC1AA0::LockedLists140AC1AA0() : flag(false)
{
}
}   // namespace f4m_140ac1aa0

// @f4 0x140ac1b00
// BSTEventSource<InventoryUpdateEvent>::BSTEventSource<InventoryUpdateEvent>   bstevent.h:126
namespace f4m_140ac1b10 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AC1B10 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC1B10();
};

// Starts unlocked with empty lists.
LockedLists140AC1B10::LockedLists140AC1B10() : flag(false)
{
}
}   // namespace f4m_140ac1b10

// @f4 0x140ac1be0
// BSTEventSource<PlayerCommandTypeEvent>::BSTEventSource<PlayerCommandTypeEvent>   bstevent.h:126
namespace f4m_140ac1bf0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AC1BF0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC1BF0();
};

// Starts unlocked with empty lists.
LockedLists140AC1BF0::LockedLists140AC1BF0() : flag(false)
{
}
}   // namespace f4m_140ac1bf0

// @f4 0x140ac2720
// BSTValueEventSink<InventoryUpdateEvent>::BSTValueEventSink<InventoryUpdateEvent>   bstvalueevent.h:192
namespace f4m_140ac2730 {
// vtable of BSTValueEventSink<InventoryUpdateEvent> (src: RTTI)
extern const void* const DAT_142d19728[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140ac2730 {
    const void* const* vtable;
    SinkVtableSlot140ac2730() : vtable(DAT_142d19728) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140ac2730 {
    bool value;
    SinkFlag140ac2730() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140ac2730 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140ac2730() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<InventoryUpdateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_InventoryUpdateEvent {
public: // members
    BSTValueEventSink_InventoryUpdateEvent();

    SinkVtableSlot140ac2730 vtable;
    uint8_t value[4];
    SinkFlag140ac2730 hasValue;
    uint8_t pad0d[3];
    SinkFlag140ac2730 pending;
    uint8_t pad11[3];
    SinkLock140ac2730 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a66380;
extern char* DAT_145a66388;
extern uint8_t DAT_145a66730[];
extern uint8_t DAT_145a667a0[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_12(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_9(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink_2(void* source, BSTValueEventSink_InventoryUpdateEvent* sink);
void BSTEventSource_Notify_8(void* source, BSTValueEventSink_InventoryUpdateEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<InventoryUpdateEvent> (registers with the value event source)
BSTValueEventSink_InventoryUpdateEvent::BSTValueEventSink_InventoryUpdateEvent()
{
    char* source = DAT_145a66380;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_12(DAT_145a66730, DAT_1458cec18 + 0x10);
        DAT_145a66380 = source;
    }
    BSTEventSource_RegisterSink_2(source + 0x10, this);
    BSTValueEventSink_InventoryUpdateEvent* self = this;
    char* requests = DAT_145a66388;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_9(DAT_145a667a0, DAT_1458cec18 + 0x10);
        DAT_145a66388 = requests;
    }
    BSTEventSource_Notify_8(requests + 0x10, &self);
}
}   // namespace f4m_140ac2730

// @f4 0x140ac27d0
// BSTValueEventSink<PlayerCommandTypeEvent>::BSTValueEventSink<PlayerCommandTypeEvent>   bstvalueevent.h:192
namespace f4m_140ac27e0 {
// Value event PlayerCommandTypeEvent.  src: RTTI
class PlayerCommandTypeEvent {
public:
    int value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    bool requested;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a66370;
extern GlobalEventSourceHolder* DAT_145a66348;
extern char DAT_145a66650[];
extern char DAT_145a66420[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_13(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_10(void* buffer, void* manager);
void BSTEventSource_RegisterSink_6(void* source, BSTEventSink<PlayerCommandTypeEvent>* sink);
void BSTEventSource_Notify_9(void* source, BSTValueRequestEvent<PlayerCommandTypeEvent>* event);

template <>
BSTValueEventSink<PlayerCommandTypeEvent>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = DAT_145a66370;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_13(DAT_145a66650, DAT_1458cec18 + 0x10);
        DAT_145a66370 = holder;
    }
    BSTEventSource_RegisterSink_6(holder->source, this);

    BSTValueRequestEvent<PlayerCommandTypeEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a66348;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_10(DAT_145a66420, DAT_1458cec18 + 0x10);
        DAT_145a66348 = requestHolder;
    }
    BSTEventSource_Notify_9(requestHolder->source, &request);
}
}   // namespace f4m_140ac27e0

// @f4 0x140ac2880
// BSTValueEventSink<QuickContainerStateRequiresUpdate>::BSTValueEventSink<QuickContainerStateRequiresUpdate>   bstvalueevent.h:192
namespace f4m_140ac2890 {
// Value event QuickContainerStateRequiresUpdate.  src: RTTI
class QuickContainerStateRequiresUpdate {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65b10;
extern GlobalEventSourceHolder* DAT_145a66390;
extern char DAT_145a65bc0[];
extern char DAT_145a66810[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_22(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_11(void* buffer, void* manager);
void BSTEventSource_RegisterSink_7(void* source, BSTEventSink<QuickContainerStateRequiresUpdate>* sink);
void BSTEventSource_Notify_10(void* source, BSTValueRequestEvent<QuickContainerStateRequiresUpdate>* event);

template <>
BSTValueEventSink<QuickContainerStateRequiresUpdate>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a65b10;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_22(DAT_145a65bc0, DAT_1458cec18 + 0x10);
        DAT_145a65b10 = holder;
    }
    BSTEventSource_RegisterSink_7(holder->source, this);

    BSTValueRequestEvent<QuickContainerStateRequiresUpdate> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a66390;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_11(DAT_145a66810, DAT_1458cec18 + 0x10);
        DAT_145a66390 = requestHolder;
    }
    BSTEventSource_Notify_10(requestHolder->source, &request);
}
}   // namespace f4m_140ac2890

// @f4 0x140ac2930
// BSTValueEventSink<RolloverSuppressedEvent>::BSTValueEventSink<RolloverSuppressedEvent>   bstvalueevent.h:192
namespace f4m_140ac2940 {
// Value event RolloverSuppressedEvent.  src: RTTI
class RolloverSuppressedEvent {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65b38;
extern GlobalEventSourceHolder* DAT_145a65b18;
extern char DAT_145a65df0[];
extern char DAT_145a65c30[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_23(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_15(void* buffer, void* manager);
void BSTEventSource_RegisterSink_8(void* source, BSTEventSink<RolloverSuppressedEvent>* sink);
void BSTEventSource_Notify_11(void* source, BSTValueRequestEvent<RolloverSuppressedEvent>* event);

template <>
BSTValueEventSink<RolloverSuppressedEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a65b38;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_23(DAT_145a65df0, DAT_1458cec18 + 0x10);
        DAT_145a65b38 = holder;
    }
    BSTEventSource_RegisterSink_8(holder->source, this);

    BSTValueRequestEvent<RolloverSuppressedEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65b18;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_15(DAT_145a65c30, DAT_1458cec18 + 0x10);
        DAT_145a65b18 = requestHolder;
    }
    BSTEventSource_Notify_11(requestHolder->source, &request);
}
}   // namespace f4m_140ac2940

// @f4 0x140ac3790
// ShowRolloverParameters::ShowRolloverParameters
namespace f4m_140ac37a0 {
// src: reasoned name. A record of three parts.
struct ThreePartRecord_0_8_10 {
    void* part0;  // 0
    void* part8;  // 8
    void* part10;  // 10
};

void BSFixedString_ctor_2(void* part);  // constructs one part

// src: reasoned name (one instance of a constructor, written out as a free function). Constructs the three parts and returns the record.
ThreePartRecord_0_8_10* ShowRolloverParameters_ctor_2(ThreePartRecord_0_8_10* record)
{
    BSFixedString_ctor_2(&record->part0);
    BSFixedString_ctor_2(&record->part8);
    BSFixedString_ctor_2(&record->part10);
    return record;
}
}   // namespace f4m_140ac37a0

// @f4 0x140ac3980
// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140ac3990 {
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_8();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray::BSTArray_dtor_8()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140ac3990

// @f4 0x140ac39c0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140ac39d0 {
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_9();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray::BSTArray_dtor_9()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140ac39d0

// @f4 0x140ac3a00
// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,BSTArrayHea   bstarray.inl:155
namespace f4m_140ac3a10 {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray::BSTArray_dtor_10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140ac3a10

// @f4 0x140ac3a40
// BSTArray<BSTEventSink<InventoryUpdateEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<InventoryUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140ac3a50 {
struct BSTEventSinkInventoryUpdateEvent;  // BSTEventSink<InventoryUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_11();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryUpdateEventPtrArray::BSTArray_dtor_11()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140ac3a50

// @f4 0x140ac3ac0
// BSTArray<BSTEventSink<PlayerCommandTypeEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PlayerCommandTypeEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140ac3ad0 {
struct BSTEventSinkPlayerCommandTypeEvent;  // BSTEventSink<PlayerCommandTypeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerCommandTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_13();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerCommandTypeEventPtrArray::BSTArray_dtor_13()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140ac3ad0

// @f4 0x140ac3ce0
// BSTCachedCalculation<<lambda_074410dcc3ce31d6802da231c5da58b1> >::~BSTCachedCalculation<<lambda_074410dcc3ce31d6802da231c5da58b1> >
namespace f4m_140ac3cf0 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_dtor(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140ac3cf0

// @f4 0x140ac3d80
// BSTCachedCalculation<<lambda_18a986feb6eb5025cc1ed63fc3b53274> >::~BSTCachedCalculation<<lambda_18a986feb6eb5025cc1ed63fc3b53274> >
namespace f4m_140ac3d90 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_dtor_2(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140ac3d90

// @f4 0x140ac3e50
// BSTCachedCalculation<<lambda_2a81b530447e43be6fa981cc334de840> >::~BSTCachedCalculation<<lambda_2a81b530447e43be6fa981cc334de840> >
namespace f4m_140ac3e60 {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint8_t field_00[8];
    uint8_t flag_08;
    uint8_t field_09[7];
    uint8_t flag_10;
};

void BSTCachedCalculation_dtor_3(TargetObject* self) {
    if (self->flag_10 != 0) {
        if (self->flag_08 != 0) {
            BSFixedStringCS_dtor(self);
            self->flag_08 = 0;
        }
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140ac3e60

// @f4 0x140ac3e80
// BSTCachedCalculation<<lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b> >::~BSTCachedCalculation<<lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b> >
namespace f4m_140ac3e90 {
extern "C" {
    void MultiActivateManager_ButtonInfo_dtor(void* param);
}

void BSTCachedCalculation_dtor_4(void* param) {
    if (((uint8_t*)param)[0x20] != 0) {
        MultiActivateManager_ButtonInfo_dtor(param);
        ((uint8_t*)param)[0x20] = 0;
    }
}
}   // namespace f4m_140ac3e90

// @f4 0x140ac3f10
// BSTCachedCalculation<<lambda_38c007ce113506c99389669d61cd6c44> >::~BSTCachedCalculation<<lambda_38c007ce113506c99389669d61cd6c44> >
namespace f4m_140ac3f20 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_dtor_5(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140ac3f20

// @f4 0x140ac4190
// BSTCachedCalculation<<lambda_9752f469a9b2d5eac66e3c36816f3150> >::~BSTCachedCalculation<<lambda_9752f469a9b2d5eac66e3c36816f3150> >
namespace f4m_140ac41a0 {
// src: reasoned name. An object holding a resource that is released once, tracked by a flag at +0x20.
class HeldResource {
public:
    void MultiActivateManager_ButtonInfo_dtor();  // releases the resource
    void BSTCachedCalculation_dtor_6();

    char unk00[0x20];
    bool held;  // 20
};

// Releases the resource if it is held and clears the flag.
void HeldResource::BSTCachedCalculation_dtor_6()
{
    if (held) {
        MultiActivateManager_ButtonInfo_dtor();
        held = false;
    }
}
}   // namespace f4m_140ac41a0

// @f4 0x140ac4380
// BSTCachedCalculation<<lambda_ce70b2069907b90f274fb71f5dcdd1b7> >::~BSTCachedCalculation<<lambda_ce70b2069907b90f274fb71f5dcdd1b7> >
namespace f4m_140ac4390 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_dtor_7(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140ac4390

// @f4 0x140ac4400
// BSTCachedCalculation<<lambda_d824e8eaf3e6dc37b66cac72444f98f9> >::~BSTCachedCalculation<<lambda_d824e8eaf3e6dc37b66cac72444f98f9> >
namespace f4m_140ac4410 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: reasoned name. An optional intrusively counted pointer at +8 with its flag at +0x10.
struct OptionalIntrusivePtrF10 {
    char unk00[8];
    IntrusiveCountedObject* object;  // 08
    bool present;                    // 10
};

// src: reasoned name (one instance of an optional reset template). Drops the counted reference when one is held
// (deleting the object at zero) and clears the flag.
void BSTCachedCalculation_dtor_8(OptionalIntrusivePtrF10* optional)
{
    if (optional->present) {
        IntrusiveCountedObject* object = optional->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
        optional->present = false;
    }
}
}   // namespace f4m_140ac4410

// @f4 0x140ac44d0
// BSTCachedCalculation<<lambda_eb92ed9c8a3f88681567aad48c8c9731> >::~BSTCachedCalculation<<lambda_eb92ed9c8a3f88681567aad48c8c9731> >
namespace f4m_140ac44e0 {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_dtor_9(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace f4m_140ac44e0

// @f4 0x140ac4b20
// BSTEventSource<BSTValueRequestEvent<InventoryUpdateEvent> >::~BSTEventSource<BSTValueRequestEvent<InventoryUpdateEvent> >
namespace f4m_140ac4b30 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_8(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140ac4b30

// @f4 0x140ac4bc0
// BSTEventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >::~BSTEventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >
namespace f4m_140ac4bd0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_9(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140ac4bd0

// @f4 0x140ac4c60
// BSTEventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >::~BSTEventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >
namespace f4m_140ac4c70 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_10(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140ac4c70

// @f4 0x140ac4d00
// BSTEventSource<InventoryUpdateEvent>::~BSTEventSource<InventoryUpdateEvent>
namespace f4m_140ac4d10 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_11(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140ac4d10

// @f4 0x140ac4e40
// BSTEventSource<PlayerCommandTypeEvent>::~BSTEventSource<PlayerCommandTypeEvent>
namespace f4m_140ac4e50 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_13(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140ac4e50

// @f4 0x140ac5490
// BSTValueEventSink<InventoryUpdateEvent>::~BSTValueEventSink<InventoryUpdateEvent>   bstvalueevent.h:201
namespace f4m_140ac54a0 {
// BSTValueEventSink<InventoryUpdateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_InventoryUpdateEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<InventoryUpdateEvent> and of its base BSTEventSink<InventoryUpdateEvent> (src: RTTI)
extern const void* const DAT_142d19728[];
extern const void* const DAT_142d19710[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a66380;
// BSTEventSource<InventoryUpdateEvent>::UnregisterSink
void BSTEventSource_UnregisterSink_5(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<InventoryUpdateEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_InventoryUpdateEvent(BSTValueEventSink_InventoryUpdateEvent* sink)
{
    sink->vtable = DAT_142d19728;
    if (DAT_145a66380) {
        BSTEventSource_UnregisterSink_5(DAT_145a66380 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d19710;
}
}   // namespace f4m_140ac54a0

// @f4 0x140ac54e0
// BSTValueEventSink<PlayerCommandTypeEvent>::~BSTValueEventSink<PlayerCommandTypeEvent>   bstvalueevent.h:201
namespace f4m_140ac54f0 {
// BSTValueEventSink<PlayerCommandTypeEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PlayerCommandTypeEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PlayerCommandTypeEvent> and of its base BSTEventSink<PlayerCommandTypeEvent> (src: RTTI)
extern const void* const DAT_142d196c8[];
extern const void* const DAT_142d196b0[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a66370;
// BSTEventSource<PlayerCommandTypeEvent>::UnregisterSink
void BSTEventSource_UnregisterSink_6(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PlayerCommandTypeEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PlayerCommandTypeEvent(BSTValueEventSink_PlayerCommandTypeEvent* sink)
{
    sink->vtable = DAT_142d196c8;
    if (DAT_145a66370) {
        BSTEventSource_UnregisterSink_6(DAT_145a66370 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d196b0;
}
}   // namespace f4m_140ac54f0

// @f4 0x140ac5530
// BSTValueEventSink<QuickContainerStateRequiresUpdate>::~BSTValueEventSink<QuickContainerStateRequiresUpdate>   bstvalueevent.h:201
namespace f4m_140ac5540 {
// BSTValueEventSink<QuickContainerStateRequiresUpdate>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_QuickContainerStateRequiresUpdate {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<QuickContainerStateRequiresUpdate> and of its base BSTEventSink<QuickContainerStateRequiresUpdate> (src: RTTI)
extern const void* const DAT_142d19758[];
extern const void* const DAT_142d19740[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a65b10;
// BSTEventSource<QuickContainerStateRequiresUpdate>::UnregisterSink
void BSTEventSource_UnregisterSink_7(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<QuickContainerStateRequiresUpdate> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_QuickContainerStateRequiresUpdate(BSTValueEventSink_QuickContainerStateRequiresUpdate* sink)
{
    sink->vtable = DAT_142d19758;
    if (DAT_145a65b10) {
        BSTEventSource_UnregisterSink_7(DAT_145a65b10 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d19740;
}
}   // namespace f4m_140ac5540

// @f4 0x140ac5580
// BSTValueEventSink<RolloverSuppressedEvent>::~BSTValueEventSink<RolloverSuppressedEvent>   bstvalueevent.h:201
namespace f4m_140ac5590 {
// BSTValueEventSink<RolloverSuppressedEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_RolloverSuppressedEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<RolloverSuppressedEvent> and of its base BSTEventSink<RolloverSuppressedEvent> (src: RTTI)
extern const void* const DAT_142d19788[];
extern const void* const DAT_142d19770[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a65b38;
// BSTEventSource<RolloverSuppressedEvent>::UnregisterSink
void BSTEventSource_UnregisterSink_8(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<RolloverSuppressedEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_RolloverSuppressedEvent(BSTValueEventSink_RolloverSuppressedEvent* sink)
{
    sink->vtable = DAT_142d19788;
    if (DAT_145a65b38) {
        BSTEventSource_UnregisterSink_8(DAT_145a65b38 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d19770;
}
}   // namespace f4m_140ac5590

// @f4 0x140ac59e0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >::~EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >
namespace f4m_140ac59f0 {
struct RegisteredObject140ac59f0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_8(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66388;

void BSTGlobalEvent_EventSource_dtor_8(RegisteredObject140ac59f0* self)
{
    BSTEventSource_dtor_8(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66388 = nullptr;
}
}   // namespace f4m_140ac59f0

// @f4 0x140ac5a10
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >::~EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >
namespace f4m_140ac5a20 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>  // src: PDB 1.10.155
struct EventSourcePlayerCommand
{
    const void* vftable;         // 0x00  BSTEventSink<KillSDMEvent> vftable
    char singletonPad[8];        // 0x08  BSTSingletonSDM empty base
    char eventSourceBase[8];     // 0x10  BSTEventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>
};

// BSTGlobalEvent::EventSource<...>::vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c4b900[];
// QInstancePtr::pinstanceS  // src: PDB 1.10.155
extern unsigned __int64 DAT_145a66348;

// BSTEventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >::~BSTEventSource  // src: PDB 1.10.155
void BSTEventSource_dtor_9(void* aThis);

// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>::~EventSource  // src: PDB 1.10.155
void BSTGlobalEvent_EventSource_dtor_9(EventSourcePlayerCommand* this_)
{
    BSTEventSource_dtor_9(&this_->eventSourceBase);
    this_->vftable = (const void*)DAT_142c4b900;
    DAT_145a66348 = 0;
}
}   // namespace f4m_140ac5a20

// @f4 0x140ac5a40
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >::~EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >
namespace f4m_140ac5a50 {
struct RegisteredObject140ac5a50 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_10(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66390;

void BSTGlobalEvent_EventSource_dtor_10(RegisteredObject140ac5a50* self)
{
    BSTEventSource_dtor_10(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66390 = nullptr;
}
}   // namespace f4m_140ac5a50

// @f4 0x140ac5a70
// BSTGlobalEvent::EventSource<InventoryUpdateEvent>::~EventSource<InventoryUpdateEvent>
namespace f4m_140ac5a80 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a66380;

struct EventSource140ac5a80 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_11();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_11(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140ac5a80::BSTGlobalEvent_EventSource_dtor_11()
{
    BSTEventSource_dtor_11(source);
    vftable = DAT_142c4b900;
    DAT_145a66380 = NULL;
}
}   // namespace f4m_140ac5a80

// @f4 0x140ac5ad0
// BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>::~EventSource<PlayerCommandTypeEvent>
namespace f4m_140ac5ae0 {
struct RegisteredObject140ac5ae0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_13(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66370;

void BSTGlobalEvent_EventSource_dtor_13(RegisteredObject140ac5ae0* self)
{
    BSTEventSource_dtor_13(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66370 = nullptr;
}
}   // namespace f4m_140ac5ae0

// @f4 0x140ac63d0
// BSTCachedCalculation<<lambda_06ab170b73f3a4569c7d0a58ea7dbe8c> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac63e0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_32();
};

uint8_t lambda_06ab170b_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_32()
{
    if (!ready) {
        value = lambda_06ab170b_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac63e0

// @f4 0x140ac6410
// BSTCachedCalculation<<lambda_074410dcc3ce31d6802da231c5da58b1> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6420 {
// addr: 0x140a9e540
// src: reasoned from disassembly; PC_PDB_2019 0x140a9e540 (cached calculation call operator)

struct BSHandleRefObject_140a9e540 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_140a9e540 {
    char pad00[0x20];
    BSHandleRefObject_140a9e540 handleRef;
};

struct NiPointer_140a9e540 {
    TESObjectREFR_140a9e540* m_pObject;
};

struct CachedHandle_140a9e540 {
    uint32_t value;
    bool valid;
    void* source;
};

struct CachedCalc_140a9e540 {
    NiPointer_140a9e540 result;
    bool initialized;
    CachedHandle_140a9e540* cache;
};

uint32_t lambda_f68d4242_op_call(void* source, uint32_t* out) throw();
bool BSPointerHandleManagerInterface_GetSmartPointer(CachedHandle_140a9e540* handle, NiPointer_140a9e540& out) throw();

CachedCalc_140a9e540* BSTCachedCalculation_op_call_7(CachedCalc_140a9e540* self)
{
    if (!self->initialized) {
        CachedHandle_140a9e540* c = self->cache;
        if (!c->valid) {
            uint32_t v;
            lambda_f68d4242_op_call(c->source, &v);
            uint8_t* raw = reinterpret_cast<uint8_t*>(c);
            if (!raw[4]) {
                c->value = v;
                raw[4] = 1;
            } else {
                c->value = v;
            }
        }
        NiPointer_140a9e540 np;
        np.m_pObject = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(c, np);
        if (self->initialized) {
            TESObjectREFR_140a9e540* old = self->result.m_pObject;
            if (old != np.m_pObject) {
                if (np.m_pObject)
                    _InterlockedIncrement(&np.m_pObject->handleRef.m_uiRefCount);
                self->result.m_pObject = np.m_pObject;
                if (old) {
                    BSHandleRefObject_140a9e540* r = &old->handleRef;
                    if ((_InterlockedDecrement(&r->m_uiRefCount) & 0x3ff) == 0)
                        r->DeleteThis();
                }
            }
        } else {
            self->result.m_pObject = np.m_pObject;
            if (np.m_pObject)
                _InterlockedIncrement(&np.m_pObject->handleRef.m_uiRefCount);
            self->result.m_pObject = np.m_pObject;
            self->initialized = true;
        }
        if (np.m_pObject) {
            BSHandleRefObject_140a9e540* r = &np.m_pObject->handleRef;
            if ((_InterlockedDecrement(&r->m_uiRefCount) & 0x3ff) == 0)
                r->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140ac6420

// @f4 0x140ac6500
// BSTCachedCalculation<<lambda_0ce233d3bad50b74c99f40332cc593d6> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6510 {
extern "C" void* BSTCachedCalculation_op_call_7(void* source);
extern "C" int32_t lambda_6145f1ed_op_call(void* global);
extern "C" void* UIUtils_GetHUDTextForCommandOnTarget(uint32_t value, void* source);

struct LazyCache
{
    uint32_t m_uValue;   // 0x00
    uint8_t m_bReady;    // 0x04
    uint8_t m_auGap05[3];
    void* m_pGlobal;     // 0x08
};

struct SourcePayload
{
    void* m_pField0;  // 0x00
};

struct CachedTarget
{
    void* m_pField0;       // 0x00
    uint8_t m_bReady;      // 0x08
    uint8_t m_auGap09[7];
    LazyCache* m_pCache;   // 0x10
    void* m_pSource;       // 0x18
};

CachedTarget* BSTCachedCalculation_op_call_28(CachedTarget* self)
{
    CachedTarget* result;
    if (self->m_bReady)
    {
        result = self;
    }
    else
    {
        SourcePayload* payload = (SourcePayload*)BSTCachedCalculation_op_call_7(self->m_pSource);
        void* source = payload->m_pField0;
        LazyCache* cache = self->m_pCache;
        if (!cache->m_bReady)
        {
            cache->m_uValue = lambda_6145f1ed_op_call(&cache->m_pGlobal);
            if (!cache->m_bReady)
                cache->m_bReady = 1;
        }
        self->m_pField0 = UIUtils_GetHUDTextForCommandOnTarget(cache->m_uValue, source);
        if (!self->m_bReady)
            self->m_bReady = 1;
        result = self;
    }
    return result;
}
}   // namespace f4m_140ac6510

// @f4 0x140ac6580
// BSTCachedCalculation<<lambda_13823755bdac2b69984a66adfa5da3ba> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6590 {
// src: RTTI
struct FlagSource
{
    char pad0[0x43C];
    unsigned int m_uiFlags;  // +0x43C
};

struct CachedSource
{
    FlagSource* m_pValue;    // +0x00
    unsigned char m_bReady;  // +0x08
    char pad09[7];           // +0x09
    void* m_pOwner;          // +0x10
};

struct CachedFlag
{
    unsigned char m_bValue;  // +0x00
    unsigned char m_bReady;  // +0x01
    char pad02[6];           // +0x02
    CachedSource* m_pSource; // +0x08
};

void** BSTCachedCalculation_op_call_7(void* owner);
FlagSource* GetAsActor_f(void* item);

CachedFlag* BSTCachedCalculation_op_call_17(CachedFlag* self)
{
    if (!self->m_bReady)
    {
        CachedSource* source = self->m_pSource;
        if (!source->m_bReady)
        {
            source->m_pValue = GetAsActor_f(*BSTCachedCalculation_op_call_7(source->m_pOwner));
            if (!source->m_bReady)
                source->m_bReady = 1;
        }
        self->m_bValue = (unsigned char)((source->m_pValue->m_uiFlags >> 1) & 1);
        if (!self->m_bReady)
            self->m_bReady = 1;
    }
    return self;
}
}   // namespace f4m_140ac6590

// @f4 0x140ac65f0
// BSTCachedCalculation<<lambda_176625ce11760e18ce3fa5e199ed0f7f> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6600 {
// src: PC_PDB_2019 0x140ac6600
// ---------------------------------------------------------------------------
// Types used by this function (stand-ins at their real sizes and offsets).
// ---------------------------------------------------------------------------

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
public:
    uint32_t m_Handle;      // 00
};

class TESObjectREFR;

template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle& operator=(BSPointerHandle const& rhs)
    {
        m_Handle = rhs.m_Handle;
        return *this;
    }

    H m_Handle;             // 00
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

namespace BuildABot
{
    RefHandle QBuildRobot();
}

// A cached calculation: the value is produced on first use and kept afterwards.
struct CachedRefHandle
{
    RefHandle m_Value;      // 00
    bool m_bValid;          // 04

    RefHandle& BSTCachedCalculation_op_call_33();
};

RefHandle& CachedRefHandle::BSTCachedCalculation_op_call_33()
{
    if (!m_bValid) {
        RefHandle value = BuildABot::QBuildRobot();
        // Re-check the flag: the call may already have filled the cache.
        if (m_bValid)
            m_Value = value;
        else {
            m_Value = value;
            m_bValid = true;
        }
    }
    return m_Value;
}
}   // namespace f4m_140ac6600

// @f4 0x140ac6730
// BSTCachedCalculation<<lambda_18519540cdf3c147467f240bc883a41e> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6740 {
template <class T>
struct Optional
{
	void Assign(const T& a_value)
	{
		if (has) {
			value = a_value;
		} else {
			new (&value) T(a_value);
			has = true;
		}
	}

	T    value;
	bool has;
};

void* FindEntryInType35Collection(void* a_collection);

struct CollectionOwner
{
	uint8_t unk000[0x100];
	void*   collection;  // 100
};

struct OwnerSource
{
	CollectionOwner** BSTCachedCalculation_op_call_7();
};

struct LazyHasEntry
{
	const bool& BSTCachedCalculation_op_call_34();

	Optional<bool> cache;   // 00
	uint8_t        pad02[6];
	OwnerSource*   source;  // 08
};

const bool& LazyHasEntry::BSTCachedCalculation_op_call_34()
{
	if (!cache.has)
		cache.Assign(*source->BSTCachedCalculation_op_call_7() && FindEntryInType35Collection((*source->BSTCachedCalculation_op_call_7())->collection));
	return cache.value;
}
}   // namespace f4m_140ac6740

// @f4 0x140ac6790
// BSTCachedCalculation<<lambda_18a986feb6eb5025cc1ed63fc3b53274> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac67a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object5* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    Object2* m10;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    int m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
Object3* BSTCachedCalculation_op_call_2(void*);

Object* BSTCachedCalculation_op_call_3(Object* apArg1)
{
    Object4* tmp;
    void* value4;
    Object2* value;
    Object3* result;
    void* result2;
    Object5* value7;
    void* value6;
    Object6* sub;
    long result3;
    void* result4;
    int value14;
    Object7* sub2;
    long result5;
    void* result6;
    if (apArg1->m8 == 0)
    {
        value4 = apArg1->m10;
        if (apArg1->m10->m4 == 0)
        {
            value = apArg1->m10;
            result = (Object3*)BSTCachedCalculation_op_call_2(apArg1->m10->m8);
            if (value->m4 != 0)
            {
                value->m0 = result->m0;
            }
            else
            {
                value->m0 = result->m0;
                value->m4 = 1;
            }
            value4 = value;
        }
        tmp = 0;
        result2 = BSPointerHandleManagerInterface_GetSmartPointer(value4, &tmp);
        if (apArg1->m8 != 0)
        {
            if ((void*)apArg1->m0 == (void*)tmp)
            {
                goto L_b4;
            }
            value7 = apArg1->m0;
            if (tmp != 0)
            {
                value6 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value7 = (Object5*)value6;
            }
            apArg1->m0 = (Object5*)tmp;
            if (value7 == 0)
            {
                goto L_b4;
            }
            sub = (Object6*)&value7->m20;
            result3 = _InterlockedDecrement((long*)&sub->m8);
            if (((result3) & 0x3ff) == 0)
            {
                result4 = sub->vf1();
            }
        }
        else
        {
            apArg1->m0 = (Object5*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object5*)tmp;
            apArg1->m8 = 1;
        }
        L_b4: ;
        value14 = -1;
        if (tmp != 0)
        {
            sub2 = (Object7*)&tmp->m20;
            result5 = _InterlockedDecrement((long*)&sub2->m8);
            if (((result5) & 0x3ff) == 0)
            {
                result6 = sub2->vf1();
            }
            value14 = result5;
        }
    }
    return apArg1;
}
}   // namespace f4m_140ac67a0

// @f4 0x140ac68a0
// BSTCachedCalculation<<lambda_1bd0bb56e375da7891e18a786d3f6939> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac68b0 {
class LazySource;
void* const* BSTCachedCalculation_op_call_6(LazySource* source);  // the slot for the source

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b_src {
    bool value;  // 00
    bool present;  // 1
    char unk2[0x6];
    LazySource* source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b_src* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b_src* BSTCachedCalculation_op_call_35(LazyFlag_1_b_src* cache)
{
    if (!cache->present) {
        AssignCached(cache, *BSTCachedCalculation_op_call_6(cache->source) != 0);
    }
    return cache;
}
}   // namespace f4m_140ac68b0

// @f4 0x140ac68e0
// BSTCachedCalculation<<lambda_1ee2024255ac0b03dad68359438f6a67> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac68f0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct CachedLookup_140ac68f0 {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_op_call_7(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);   // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedLookup_140ac68f0* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the value up the first time and returns the
// cache.
CachedLookup_140ac68f0* BSTCachedCalculation_op_call_36(CachedLookup_140ac68f0* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_7(cache->source)));
    }
    return cache;
}
}   // namespace f4m_140ac68f0

// @f4 0x140ac6920
// BSTCachedCalculation<<lambda_21324943509c95e79b844b4f5bcfc417> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6930 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_op_call_7(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

struct PointerView_300 {
    char unk[0x300];
    void* pointer;  // 300
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_7(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_op_call_19(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, reinterpret_cast<PointerView_300*>(GetCached(cache))->pointer != 0);
    }
    return test;
}
}   // namespace f4m_140ac6930

// @f4 0x140ac6990
// BSTCachedCalculation<<lambda_22dacf5f3a731139886935437ddc2fc6> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac69a0 {
extern "C" uint8_t lambda_8b438fae_op_call(void* self);

struct FUN_140ac69a0_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    void* unk08;
};

extern "C" FUN_140ac69a0_Struct* BSTCachedCalculation_op_call_37(FUN_140ac69a0_Struct* self)
{
    if (self->unk01 == 0) {
        uint8_t result = lambda_8b438fae_op_call(self->unk08);
        self->unk00 = result;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac69a0

// @f4 0x140ac69d0
// BSTCachedCalculation<<lambda_235c8588e98ac3f321f3233fe122a442> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac69e0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_38();
};

uint8_t lambda_235c8588_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_38()
{
    if (!ready) {
        value = lambda_235c8588_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac69e0

// @f4 0x140ac6a10
// BSTCachedCalculation<<lambda_27307e644cef560395096094fcb202ea> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6a20 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_39();
};

uint8_t lambda_27307e64_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_39()
{
    if (!ready) {
        value = lambda_27307e64_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac6a20

// @f4 0x140ac6b50
// BSTCachedCalculation<<lambda_2a81b530447e43be6fa981cc334de840> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6b60 {
extern "C" void lambda_708fe2cb_op_call(void* source, void* result);
extern "C" void BSFixedStringCS_ctor(void* self, void* other);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedStringCS_op_assign(void* self, void* other);

// The value produced by the resolver.  src: reasoned name
struct ResolvedValue
{
    void* m_pObject;   // 0x00
    bool m_bEngaged;   // 0x08
    uint8_t m_auGap09[7];
};

// The cached optional value.  src: reasoned name
struct Optional
{
    void* m_pObject;      // 0x00
    bool m_bEngaged;      // 0x08
    uint8_t m_auGap09[7];
    bool m_bResolved;     // 0x10
    uint8_t m_auGap11[7];
    void* m_pSource;      // 0x18

    Optional& operator=(const ResolvedValue& other)
    {
        if ((const void*)&other == (const void*)this)
            return *this;

        if (other.m_bEngaged)
        {
            if (m_bEngaged)
            {
                BSFixedStringCS_op_assign(this, (void*)&other);
            }
            else
            {
                BSFixedStringCS_ctor(this, (void*)&other);
                m_bEngaged = true;
            }
        }
        else if (m_bEngaged)
        {
            BSFixedStringCS_dtor(this);
            m_bEngaged = false;
        }

        return *this;
    }
};

// src: reasoned name — resolves the optional once.
Optional* BSTCachedCalculation_op_call_22(Optional* self)
{
    if (self->m_bResolved)
        return self;

    ResolvedValue value;
    lambda_708fe2cb_op_call(self->m_pSource, &value);

    if (self->m_bResolved)
    {
        *self = value;
    }
    else
    {
        self->m_bEngaged = false;
        if (value.m_bEngaged)
        {
            BSFixedStringCS_ctor(self, &value);
            self->m_bEngaged = true;
        }
        self->m_bResolved = true;
    }

    if (value.m_bEngaged)
        BSFixedStringCS_dtor(&value);

    return self;
}
}   // namespace f4m_140ac6b60

// @f4 0x140ac6db0
// BSTCachedCalculation<<lambda_2d8a3232d0bbe803f81288fa858702bc> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6dc0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_40();
};

uint8_t lambda_2d8a3232_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_40()
{
    if (!ready) {
        value = lambda_2d8a3232_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac6dc0

// @f4 0x140ac6df0
// BSTCachedCalculation<<lambda_2f719b881adc3272896de6903ae379d3> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6e00 {
class LazyWordSource;

uint32_t lambda_c5c594b1_op_call(LazyWordSource* source);  // computes the value from the source

// src: reasoned name. A 32-bit value computed on first use from the source held at +8.
struct LazySourcedWord {
    uint32_t value;           // 00
    bool present;             // 04
    char unk05[3];
    LazyWordSource* source;   // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazySourcedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazySourcedWord* BSTCachedCalculation_op_call_41(LazySourcedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_c5c594b1_op_call(cache->source));
    }
    return cache;
}
}   // namespace f4m_140ac6e00

// @f4 0x140ac6e30
// BSTCachedCalculation<<lambda_33556d3a405f9d17a126cc759ac56830> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6e40 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_42();
};

uint8_t lambda_33556d3a_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_42()
{
    if (!ready) {
        value = lambda_33556d3a_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac6e40

// @f4 0x140ac6e70
// BSTCachedCalculation<<lambda_33a5734724971f180416d95cc5dcee55> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6e80 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_43();
};

uint8_t lambda_33a57347_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_43()
{
    if (!ready) {
        value = lambda_33a57347_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac6e80

// @f4 0x140ac6eb0
// BSTCachedCalculation<<lambda_34357358392e405b1fc4c5107cadc693> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6ec0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_44();
};

uint8_t lambda_34357358_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_44()
{
    if (!ready) {
        value = lambda_34357358_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac6ec0

// @f4 0x140ac6ef0
// BSTCachedCalculation<<lambda_37e35637c996d9808a4167152b8b1c8f> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6f00 {
// The lazy-init worker; lives in another unit.
unsigned int lambda_b5fa5026_op_call(void* source);

// An entry with a lazily computed value and its initialized flag.
struct TheType {
    unsigned int field00;       // +0x00
    bool field04;               // +0x04
    void* field08;              // +0x08

    TheType* BSTCachedCalculation_op_call_45();
};

// Computes the value on first use (the worker may recursively set the flag), stores it,
// marks the entry initialized unless the recursive path already did, and returns the entry.
TheType* TheType::BSTCachedCalculation_op_call_45() {
    if (field04 == 0) {
        field00 = lambda_b5fa5026_op_call(field08);
        if (field04 == 0) {
            field04 = 1;
        }
    }
    return this;
}
}   // namespace f4m_140ac6f00

// @f4 0x140ac6f30
// BSTCachedCalculation<<lambda_38a82a0ef9498c3b7431d859fae8c5a9> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6f40 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_46();
};

uint8_t lambda_38a82a0e_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_46()
{
    if (!ready) {
        value = lambda_38a82a0e_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac6f40

// @f4 0x140ac6f70
// BSTCachedCalculation<<lambda_38c007ce113506c99389669d61cd6c44> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac6f80 {
struct Lookup_140ac6f80
{
    uint32_t dummy08;
    uint32_t pad04;
    int id;
};

struct Source_140ac6f80
{
    int cachedValue;            // 0x00
    bool cachedValid;           // 0x04
    char pad05[3];
    void* provider;             // 0x08
    const int& Get();
    void Assign(const int& v) { if (cachedValid) cachedValue = v; else { cachedValue = v; cachedValid = true; } }
};

struct Releasable_140ac6f80
{
    virtual void v0();
    virtual void Destroy();
    long refs;                      // 0x08
};

struct Resolved_140ac6f80
{
    char pad00[0x20];
    Releasable_140ac6f80 owner;     // 0x20
};

struct Cache_140ac6f80
{
    Resolved_140ac6f80* value;  // 0x00
    bool valid;                 // 0x08
    char pad09[7];
    Source_140ac6f80* source;   // 0x10
};

Lookup_140ac6f80* BSTCachedCalculation_op_call_2(void* provider);
void BSPointerHandleManagerInterface_GetSmartPointer(const int& id, Resolved_140ac6f80** result);
inline const int& Source_140ac6f80::Get()
{
    if (!cachedValid)
        Assign(BSTCachedCalculation_op_call_2(provider)->id);
    return cachedValue;
}

static inline void Release_140ac6f80(Resolved_140ac6f80* p)
{
    Releasable_140ac6f80* r = &p->owner;
    if (((_InterlockedExchangeAdd((long*)&r->refs, -1) - 1) & 0x3ff) == 0)
        r->Destroy();
}

Cache_140ac6f80* BSTCachedCalculation_op_call_4(Cache_140ac6f80* self)
{
    if (!self->valid)
    {
        Source_140ac6f80* source = self->source;
        const int& id = source->Get();
        Resolved_140ac6f80* result = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(id, &result);
        Resolved_140ac6f80* newValue = result;
        if (self->valid)
        {
            Resolved_140ac6f80* old = self->value;
            if (old != newValue)
            {
                if (newValue)
                {
                    _InterlockedIncrement((long*)&newValue->owner.refs);
                    newValue = result;
                }
                self->value = newValue;
                if (old)
                    Release_140ac6f80(old);
            }
        }
        else
        {
            self->value = newValue;
            if (newValue)
            {
                _InterlockedIncrement((long*)&newValue->owner.refs);
                newValue = result;
            }
            self->value = newValue;
            self->valid = true;
        }
        if (result)
            Release_140ac6f80(result);
    }
    return self;
}
}   // namespace f4m_140ac6f80

// @f4 0x140ac7060
// BSTCachedCalculation<<lambda_3aaf97cb33e5f7805682c7e747cff2ae> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7070 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_47();
};

uint8_t lambda_3aaf97cb_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_47()
{
    if (!ready) {
        value = lambda_3aaf97cb_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7070

// @f4 0x140ac70a0
// BSTCachedCalculation<<lambda_3ca64c347744104d1dc5ed0fb0a4b1fc> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac70b0 {
class LazySource;

void* lambda_3ca64c34_op_call(void* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_ptr_8_addr10 {
    void* value;  // 00
    bool present;  // 8
    char unk9[0x7];
    char key[8];  // 10
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_ptr_8_addr10* cache, void* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_ptr_8_addr10* BSTCachedCalculation_op_call_48(LazyValue_ptr_8_addr10* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_3ca64c34_op_call(cache->key));
    }
    return cache;
}
}   // namespace f4m_140ac70b0

// @f4 0x140ac70e0
// BSTCachedCalculation<<lambda_3e3c1b40f4889abd1319cced6052d502> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac70f0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_49();
};

uint8_t lambda_3e3c1b40_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_49()
{
    if (!ready) {
        value = lambda_3e3c1b40_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac70f0

// @f4 0x140ac7120
// BSTCachedCalculation<<lambda_40b589f9a58862e06d90d81d11324596> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7130 {
class LazyGlobalSource;

extern LazyGlobalSource* pPlayer_f;  // the object the value comes from

void* PlayerCharacter_GetActorDoingPlayerCommand(LazyGlobalSource* source);  // computes the value

// src: reasoned name. A value computed once from the global source, and whether it has been.
struct LazyGlobalValue_ptr_8 {
    void* value;  // 00
    bool present;  // 8
};

// Stores the value, constructing it when the cache was empty (an optional-style assignment).
inline void AssignCached(LazyGlobalValue_ptr_8* cache, void* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyGlobalValue_ptr_8* BSTCachedCalculation_op_call_50(LazyGlobalValue_ptr_8* cache)
{
    if (!cache->present) {
        AssignCached(cache, PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_f));
    }
    return cache;
}
}   // namespace f4m_140ac7130

// @f4 0x140ac7160
// BSTCachedCalculation<<lambda_46d9b811a0317e3fbecbfe2986656634> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7170 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_51();
};

uint8_t lambda_46d9b811_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_51()
{
    if (!ready) {
        value = lambda_46d9b811_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7170

// @f4 0x140ac71a0
// BSTCachedCalculation<<lambda_47efb7d6108b8b7260bb0daf39fbe5b7> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac71b0 {
uint64_t BSTCachedCalculation_op_call_7(uint64_t);

uint64_t BSTCachedCalculation_op_call_52(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t callResult1 = BSTCachedCalculation_op_call_7(value2);
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(callResult1);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0xe0);
        *reinterpret_cast<uint64_t*>(arg1) = value6;
        if (!(value4 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
            return arg1;
        }
        return arg1;
    }
    return arg1;
}
}   // namespace f4m_140ac71b0

// @f4 0x140ac71f0
// BSTCachedCalculation<<lambda_4a847f2b1b62f6b42ea0048b4261237a> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7200 {
// src: reasoned name. The record the lookup returns; its byte at +0x8 is cached.
struct CachedByteSourceRecord8 {
    char unk00[0x8];
    uint8_t value;   // 8
};

class CachedByteKey;

CachedByteSourceRecord8* BSTCachedCalculation_op_call_22(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_op_call_53(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_op_call_22(cache->key)->value);
    }
    return cache;
}
}   // namespace f4m_140ac7200

// @f4 0x140ac7230
// BSTCachedCalculation<<lambda_4fb85a08f9654f1b5e6f6ea5af460f37> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7240 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_54();
};

uint8_t lambda_4fb85a08_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_54()
{
    if (!ready) {
        value = lambda_4fb85a08_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7240

// @f4 0x140ac7270
// BSTCachedCalculation<<lambda_504b000d0cf4951e8612e09f1b67a40c> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7280 {
class LazySource;

uint32_t* BSTCachedCalculation_op_call_15(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_u32_4_ptr8 {
    uint32_t value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_u32_4_ptr8* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_u32_4_ptr8* BSTCachedCalculation_op_call_55(LazyValue_u32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, *BSTCachedCalculation_op_call_15(cache->source));
    }
    return cache;
}
}   // namespace f4m_140ac7280

// @f4 0x140ac72b0
// BSTCachedCalculation<<lambda_51191e8569e336e5f4306e5e49cdd344> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac72c0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_56();
};

uint8_t lambda_51191e85_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_56()
{
    if (!ready) {
        value = lambda_51191e85_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac72c0

// @f4 0x140ac72f0
// BSTCachedCalculation<<lambda_54868a8e7383fcd992c8ddfd53af2687> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7300 {
// An optional value.
template <class T>
struct Optional {
    Optional& operator=(const T& other) {
        value = other;
        if (!hasValue) {
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

struct HandleSource;
void* lambda_3ca64c34_op_call(HandleSource* source);

struct LazyHandle {
    void* Get() {
        if (!cached.hasValue) {
            cached = lambda_3ca64c34_op_call(reinterpret_cast<HandleSource*>(source));
        }
        return cached.value;
    }

    Optional<void*> cached;
    uint8_t source[8];
};

struct OwnerInfo;
struct ActorManager;
void** BSTCachedCalculation_op_call_7(OwnerInfo* owner);
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(ActorManager* manager, void* handle);
extern ActorManager* DAT_145a5fc90;

struct LazyActiveCheck {
    LazyActiveCheck& BSTCachedCalculation_op_call_57();

    Optional<bool> result;
    OwnerInfo* owner;
    LazyHandle* handle;
};

// Computes once whether the owner's handle refers to an active actor.
LazyActiveCheck& LazyActiveCheck::BSTCachedCalculation_op_call_57() {
    if (!result.hasValue) {
        bool active;
        if (*BSTCachedCalculation_op_call_7(owner) && FavoritesManager_DoesItemProvideComponentForFavoritedItem(DAT_145a5fc90, handle->Get())) {
            active = true;
        } else {
            active = false;
        }
        result = active;
    }
    return *this;
}
}   // namespace f4m_140ac7300

// @f4 0x140ac7370
// BSTCachedCalculation<<lambda_5593aea5e12a9f3f87ddb9e5dc591e00> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7380 {
uint8_t BuildABot_QEnabled();  // computes the value

// src: reasoned name. A lazily computed byte: the value and whether it is set.
struct LazyByte {
    uint8_t value;  // 00
    bool isSet;     // 01
};

// src: reasoned name. Computes the value the first time.
LazyByte* BSTCachedCalculation_op_call_58(LazyByte* lazy)
{
    if (!lazy->isSet) {
        uint8_t value = BuildABot_QEnabled();
        lazy->value = value;
        if (!lazy->isSet) {
            lazy->isSet = true;
        }
    }
    return lazy;
}
}   // namespace f4m_140ac7380

// @f4 0x140ac73b0
// BSTCachedCalculation<<lambda_59617e426cc06fa2410013e3392d5698> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac73c0 {
extern "C" void BSTValueEventSink_CopyEventData(void* self, void* out);
extern "C" void BSTOptional_SetValue(void* self, void* in);

struct Cls_140ac73c0 {
    uint8_t unk00[0x48];
    uint8_t flag48;
    uint8_t unk49[0x7];
    void* ptr50;
};

extern "C" Cls_140ac73c0* BSTCachedCalculation_op_call_59(Cls_140ac73c0* self)
{
    if (self->flag48 == 0) {
        uint8_t buf[0x50];
        BSTValueEventSink_CopyEventData(static_cast<uint8_t*>(self->ptr50) + 0x3B0, buf);
        BSTOptional_SetValue(self, buf);
    }
    return self;
}
}   // namespace f4m_140ac73c0

// @f4 0x140ac73f0
// BSTCachedCalculation<<lambda_5a1c4b39161c13a5e6fed010c4eb3efa> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7400 {
struct Source_140ac7400 { char pad[8]; };

bool lambda_5a1c4b39_op_call(Source_140ac7400* source);

struct Lazy_140ac7400
{
    Lazy_140ac7400* BSTCachedCalculation_op_call_60();

    bool value;             // 0x00
    bool initialized;       // 0x01
    char pad02[6];
    Source_140ac7400 source;    // 0x08
};

Lazy_140ac7400* Lazy_140ac7400::BSTCachedCalculation_op_call_60()
{
    if (!initialized)
    {
        value = lambda_5a1c4b39_op_call(&source);
        if (!initialized)
            initialized = true;
    }
    return this;
}
}   // namespace f4m_140ac7400

// @f4 0x140ac7430
// BSTCachedCalculation<<lambda_5a817c840c9f9d8a8a0880b297b4e4ed> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7440 {
struct CachedValue_140ac7440
{
    uint8_t value;
    uint8_t valid;
};

struct CalculationCache_140ac7440
{
    bool value;
    uint8_t initialized;
    uint8_t pad02[0x6];
    void* source;
};

extern "C" CachedValue_140ac7440* BSTCachedCalculation_op_call_23(void* source);

// src: PC_PDB_2019 0x140ac7440
bool& BSTCachedCalculation_lambda_5a817c840c9f9d8a8a0880b297b4e4ed_operator(CalculationCache_140ac7440* obj)
{
    if (obj->initialized == 0)
    {
        bool result;
        if (BSTCachedCalculation_op_call_23(obj->source)->valid != 0 && BSTCachedCalculation_op_call_23(obj->source)->value != 0)
            result = true;
        else
            result = false;
        obj->value = result;
        if (obj->initialized == 0)
            obj->initialized = 1;
    }
    return obj->value;
}
}   // namespace f4m_140ac7440

// @f4 0x140ac7480
// BSTCachedCalculation<<lambda_5adeb36882fbe3c3868ff596f746cb25> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7490 {
extern "C" void* BSTCachedCalculation_op_call_7(void* self);

struct Cls_140ac7490 {
    uint32_t value;
    uint8_t valid;
    uint8_t unk_field_1[3];
    void* inner;
};

struct Inner_140ac7490 {
    void* ptr;
    uint8_t flag;
    uint8_t unk_field_2[7];
    void* owner;
};

extern "C" Cls_140ac7490* BSTCachedCalculation_op_call_29(Cls_140ac7490* self)
{
    if (self->valid == 0) {
        Inner_140ac7490* inner = static_cast<Inner_140ac7490*>(self->inner);
        if (inner->flag == 0) {
            void* r = BSTCachedCalculation_op_call_7(inner->owner);
            void* v = *static_cast<void**>(r);
            inner->ptr = *reinterpret_cast<void**>(static_cast<uint8_t*>(v) + 0xe0);
            if (inner->flag == 0) {
                inner->flag = 1;
            }
        }
        uint8_t* p = static_cast<uint8_t*>(inner->ptr);
        self->value = p[0x1a];
        if (self->valid == 0) {
            self->valid = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac7490

// @f4 0x140ac74f0
// BSTCachedCalculation<<lambda_5b6056a262a5c680b64bf6e4978d8f45> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7500 {
extern "C" void* BSTCachedCalculation_op_call_7(void* self);
extern "C" bool PlayerCharacter_CloseEnoughForPlayerToActivate(void* self, void* key);
extern "C" void* pPlayer_f;

struct FUN_140ac7500_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    void* unk08;
};

extern "C" FUN_140ac7500_Struct* BSTCachedCalculation_op_call_61(FUN_140ac7500_Struct* self)
{
    if (self->unk01 == 0) {
        void* obj = BSTCachedCalculation_op_call_7(self->unk08);
        bool result = PlayerCharacter_CloseEnoughForPlayerToActivate(pPlayer_f, *reinterpret_cast<void**>(obj));
        self->unk00 = static_cast<uint8_t>(result);
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac7500

// @f4 0x140ac7540
// BSTCachedCalculation<<lambda_6145f1eda885274318df2f335ddaa38b> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7550 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t lambda_6145f1ed_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedWord* BSTCachedCalculation_op_call_27(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_6145f1ed_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140ac7550

// @f4 0x140ac7580
// BSTCachedCalculation<<lambda_6153a36288bcbe2d7dd816bbcfd31b3a> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7590 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_62();
};

uint8_t lambda_6153a362_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_62()
{
    if (!ready) {
        value = lambda_6153a362_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7590

// @f4 0x140ac75c0
// BSTCachedCalculation<<lambda_61e1e61813bbef4fe386dacf94668759> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac75d0 {
uint64_t TESObjectREFR_GetDisplayFullName(uint64_t);
uint64_t PlayerCharacter_GetActorDoingPlayerCommand(uint64_t);

extern uint64_t pPlayer_f;

uint64_t BSTCachedCalculation_op_call_26(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
    if (!(value61 != 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value201 + 0x8);
        if (!(value241 != 0)) {
            const uint64_t value301 = pPlayer_f;
            const uint64_t callResult371 = PlayerCharacter_GetActorDoingPlayerCommand(value301);
            const uint8_t value421 = *reinterpret_cast<const uint8_t*>(value201 + 0x8);
            *reinterpret_cast<uint64_t*>(value201) = callResult371;
            if (!(value421 != 0)) {
                *reinterpret_cast<uint8_t*>(value201 + 0x8) = 1;
            }
        }
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value201);
        const uint64_t callResult581 = TESObjectREFR_GetDisplayFullName(value551);
        const uint8_t value631 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1) = callResult581;
        if (!(value631 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
        }
    }
    return arg1;
}
}   // namespace f4m_140ac75d0

// @f4 0x140ac7630
// BSTCachedCalculation<<lambda_634c9550a80b7df4c9e753043c1806a7> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7640 {
class LazyGlobalSource;
extern LazyGlobalSource* pPlayer_f;  // the object the value comes from

void* PlayerCharacter_GetActorDoingPlayerCommand(LazyGlobalSource* owner);  // computes the value

// src: reasoned name. A pointer computed on first use from the global owner.
struct GlobalLazyCache {
    void* value;          // 00
    bool present;         // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(GlobalLazyCache* cache, void* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the global-sourced cache on first use and returns its value.
inline void* GetCached(GlobalLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_f));
    }
    return cache->value;
}

// src: reasoned name. The flags word the test reads.
struct FlagsView_130 {
    char unk[0x130];
    uint32_t flags;  // 130
};

// src: reasoned name. A bool computed on first use from the inner cache held at +8.
struct LazyTestOver_G {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    GlobalLazyCache* inner;        // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyTestOver_G* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Tests the global-sourced object's kind bits the first
// time and returns the cache.
LazyTestOver_G* BSTCachedCalculation_op_call_10(LazyTestOver_G* test)
{
    if (!test->present) {
        GlobalLazyCache* cache = test->inner;
        AssignCached(test, (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0xe0000);
    }
    return test;
}
}   // namespace f4m_140ac7640

// @f4 0x140ac77b0
// BSTCachedCalculation<<lambda_693ba1a72c077376bb4d79ba20fd6109> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac77c0 {
// src: reasoned
struct Cached_140ac77c0 {
    bool value;
    bool computed;
    uint8_t pad[6];
    void* pFirst;
    void* pSecond;
};
void** BSTCachedCalculation_op_call_7(void* p);
int32_t* BSTCachedCalculation_op_call_29(void* p);
bool& BSTCachedCalculation_op_call_63(Cached_140ac77c0* self)
{
    if (!self->computed) {
        bool result;
        if (*BSTCachedCalculation_op_call_7(self->pFirst) != 0 && *BSTCachedCalculation_op_call_29(self->pSecond) == 0x32)
            result = true;
        else
            result = false;
        self->value = result;
        if (!self->computed)
            self->computed = true;
    }
    return self->value;
}
}   // namespace f4m_140ac77c0

// @f4 0x140ac7800
// BSTCachedCalculation<<lambda_6a9bf61a07403d15e32d451c0a13a74c> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7810 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_64();
};

uint8_t lambda_6a9bf61a_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_64()
{
    if (!ready) {
        value = lambda_6a9bf61a_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7810

// @f4 0x140ac7840
// BSTCachedCalculation<<lambda_6e5246ae3ae38247823ec8de73f3259e> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7850 {
extern "C" void* BSTCachedCalculation_op_call_29(void* self);

struct FUN_140ac7850_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    void* unk08;
};

extern "C" FUN_140ac7850_Struct* BSTCachedCalculation_op_call_65(FUN_140ac7850_Struct* self)
{
    if (self->unk01 == 0) {
        void* result = BSTCachedCalculation_op_call_29(self->unk08);
        self->unk00 = (*reinterpret_cast<uint32_t*>(result) == 0x29) ? 1 : 0;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac7850

// @f4 0x140ac78a0
// BSTCachedCalculation<<lambda_7fab286b50ae587482c2cefc440108d6> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac78b0 {
struct FUN_140ac78b0_Form {
    uint8_t base[0x130];
    uint32_t flags;
};

struct FUN_140ac78b0_Source;

struct FUN_140ac78b0_Cache {
    FUN_140ac78b0_Form* form;
    uint8_t hasForm;
    uint8_t pad[7];
    FUN_140ac78b0_Source* source;
};

struct FUN_140ac78b0_Lazy {
    uint8_t value;
    uint8_t hasValue;
    uint8_t pad[6];
    FUN_140ac78b0_Cache* cache;
};

FUN_140ac78b0_Form** BSTCachedCalculation_op_call_7(FUN_140ac78b0_Source* source);
FUN_140ac78b0_Form* GetAsActor_f(FUN_140ac78b0_Form* form);

// Evaluates the lazily cached flag test (form flags masked equal to 0xc0000) once and returns the holder.
FUN_140ac78b0_Lazy* BSTCachedCalculation_op_call_20(FUN_140ac78b0_Lazy* lazy)
{
    if (!lazy->hasValue) {
        FUN_140ac78b0_Cache* cache = lazy->cache;
        if (!cache->hasForm) {
            cache->form = GetAsActor_f(*BSTCachedCalculation_op_call_7(cache->source));
            if (!cache->hasForm) {
                cache->hasForm = 1;
            }
        }
        lazy->value = (cache->form->flags & 0x1e0000) == 0xc0000;
        if (!lazy->hasValue) {
            lazy->hasValue = 1;
        }
    }
    return lazy;
}
}   // namespace f4m_140ac78b0

// @f4 0x140ac7920
// BSTCachedCalculation<<lambda_803b14990a23ca92a2a5bba6fa0715c5> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7930 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_66();
};

uint8_t lambda_803b1499_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_66()
{
    if (!ready) {
        value = lambda_803b1499_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7930

// @f4 0x140ac7960
// BSTCachedCalculation<<lambda_8611c9d5493478c08567a4d971a04a9b> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7970 {
class LazyWordSource;

uint32_t lambda_8022aa1e_op_call(LazyWordSource* source);  // computes the value from the source

// src: reasoned name. A 32-bit value computed on first use from the source held at +8.
struct LazySourcedWord {
    uint32_t value;           // 00
    bool present;             // 04
    char unk05[3];
    LazyWordSource* source;   // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazySourcedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazySourcedWord* BSTCachedCalculation_op_call_67(LazySourcedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_8022aa1e_op_call(cache->source));
    }
    return cache;
}
}   // namespace f4m_140ac7970

// @f4 0x140ac79a0
// BSTCachedCalculation<<lambda_8c4b69ea8aadc09485387871fd40dc53> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac79b0 {
// src: PC_PDB_2019 (BSTCachedCalculation: computes a value on first use and keeps it)
// src: PC_PDB_2019 (BSTOptional: a value plus a has-value flag)
template <class T>
class BSTOptional
{
public:
    bool HasValue() const { return bHasValue; }
    T& operator*() { return value; }
    BSTOptional& operator=(const T& arValue)
    {
        if (!bHasValue)
        {
            new (&value) T(arValue);
            bHasValue = true;
        }
        else
        {
            value = arValue;
        }
        return *this;
    }

    T value;          // 00
    bool bHasValue;   // 01
};

template <class F>
class BSTCachedCalculation
{
public:
    bool& operator()()
    {
        if (!Cache.HasValue())
            Cache = Calculation();
        return *Cache;
    }

    BSTOptional<bool> Cache;  // 00
    F Calculation;            // 08
};

struct AlwaysTrueCalculation
{
    bool operator()() const { return true; }
};

struct RolloverData
{
    char unk00[8];
    unsigned short usCount;  // 08
};

// BSTCachedCalculation<lambda>::operator() of the cached rollover data (the original's lambda type can't be named)
class RolloverDataCache
{
public:
    RolloverData& BSTCachedCalculation_op_call_13();
};

// Reasoned: the rollover is shown when the first cached check holds and the cached data has entries.
struct ShowRolloverCalculation
{
    bool operator()() const
    {
        return (*pFirstCheck)() && pData->BSTCachedCalculation_op_call_13().usCount != 0;
    }

    BSTCachedCalculation<AlwaysTrueCalculation>* pFirstCheck;  // 00
    RolloverDataCache* pData;                                  // 08
};

// src: PC_PDB_2019 0x140ac79b0 (BSTCachedCalculation<lambda>::operator(); the lambda is written as a named functor)
template class BSTCachedCalculation<ShowRolloverCalculation>;
}   // namespace f4m_140ac79b0

// @f4 0x140ac7a00
// BSTCachedCalculation<<lambda_8d2ff1907acef6c71853c68ba97589ea> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7a10 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_op_call_7(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

struct FlagsView_70 {
    char unk[0x70];
    uint32_t flags;  // 70
};

FlagsView_70* Actor_GetNPC(CachedObject* object);  // the record for the object

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_7(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_op_call_18(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, ((Actor_GetNPC(GetCached(cache))->flags >> 23) & 1) != 0);
    }
    return test;
}
}   // namespace f4m_140ac7a10

// @f4 0x140ac7a70
// BSTCachedCalculation<<lambda_8d89925220ccc10ca911947e6c1a66f1> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7a80 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_68();
};

uint8_t lambda_8d899252_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_68()
{
    if (!ready) {
        value = lambda_8d899252_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7a80

// @f4 0x140ac7ab0
// BSTCachedCalculation<<lambda_93f6bb602d78c5515970ab71c23b7e0a> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7ac0 {
extern "C" void* DAT_1459d9dd0;
extern "C" bool PipboyManager_QPipboyActive(void* self);

struct FUN_140ac7ac0_Struct {
    uint8_t unk00;
    uint8_t unk01;
};

extern "C" FUN_140ac7ac0_Struct* BSTCachedCalculation_op_call_69(FUN_140ac7ac0_Struct* self)
{
    if (self->unk01 == 0) {
        uint8_t result;
        void* obj = DAT_1459d9dd0;
        if (obj != nullptr && PipboyManager_QPipboyActive(obj)) {
            result = 1;
        } else {
            result = 0;
        }
        self->unk00 = result;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac7ac0

// @f4 0x140ac7cb0
// BSTCachedCalculation<<lambda_983ee647b4fcecb7ce5cf878f989b4b0> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7cc0 {
struct Object;
struct Type1_10;
struct Result0;
struct Type3_0;
struct Type4_0;

struct Object
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
	Type1_10* p10;
};

struct Type1_10
{
	Type4_0* p0;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
};

struct Result0
{
	Type3_0* p0;
};

struct Type3_0
{
	char pad00[0xe0];
	unsigned __int64 ue0;
};

struct Type4_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

Result0* BSTCachedCalculation_op_call_7(unsigned __int64);

Object* BSTCachedCalculation_op_call_30(Object* apThis)
{
	if (!apThis->u8)
	{
	Type1_10* v0 = (Type1_10*)apThis->p10;
	if (!v0->u8)
	{
	Result0* r0 = BSTCachedCalculation_op_call_7(v0->u10);
	v0->p0 = (Type4_0*)r0->p0->ue0;
	if (!v0->u8)
	{
	v0->u8 = 1;
	}
	}
	Type4_0* v1 = (Type4_0*)v0->p0;
	Type4_0* v2;
	v2 = (Type4_0*)v1;
	if (!v1 || v1->u1a != 0x29)
	{
	v2 = 0;
	}
	apThis->u0 = (unsigned __int64)v2;
	if (apThis->u8)
	{
	return apThis;
	}
	apThis->u8 = 1;
	return apThis;
	}
	return apThis;
}
}   // namespace f4m_140ac7cc0

// @f4 0x140ac7d30
// BSTCachedCalculation<<lambda_98a736aebfb36c54043e15929df2e8a7> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7d40 {
struct Object
{
    void* m0;
    unsigned short m8;
    unsigned short ma;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0x7];
    void* m18;
};

struct Object2
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    unsigned short m8;
    unsigned short ma;
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1438cc980[];
extern "C" void BSStringT_Set(void*, void*, int);
extern "C" Object2* BSTCachedCalculation_op_call_24(void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);
extern "C" void MemoryManager_UpdateInitState(void*, void*);

Object* BSTCachedCalculation_op_call_25(Object* apArg1)
{
    if (apArg1->m10 == 0)
    {
        Object2* __restrict result = BSTCachedCalculation_op_call_24(apArg1->m18);
        StackObj20 tmp;
        (&tmp.m0)[0] = 0;
        tmp.m8 = 0;
        tmp.ma = 0;
        void* value = result->m0;
        void* name = DAT_142c4bb83;
        if (value != 0)
        {
            name = value;
        }
        BSStringT_Set(&tmp, name, 0);
        if (apArg1->m10 != 0)
        {
            void* old = apArg1->m0;
            (&apArg1->m0)[0] = tmp.m0;
            unsigned short a = tmp.m8;
            unsigned short b = tmp.ma;
            (&apArg1->m8)[0] = a;
            (&apArg1->ma)[0] = b;
            if (old != 0)
            {
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(DAT_1438cc980, old, 0);
            }
        }
        else
        {
            unsigned short a = tmp.m8;
            unsigned short b = tmp.ma;
            (&apArg1->m8)[0] = a;
            (&apArg1->ma)[0] = b;
            (&apArg1->m0)[0] = tmp.m0;
            apArg1->m10 = 1;
        }
    }
    return apArg1;
}
}   // namespace f4m_140ac7d40

// @f4 0x140ac7e10
// BSTCachedCalculation<<lambda_9bcf67cdf5b7ad4112686341d81d9312> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7e20 {
class LazySource;

// src: reasoned name. The object found through the slot: its flags word at +0x10.
struct SlotFlags {
    char unk00[0x10];
    uint32_t flags;  // 10
};

SlotFlags** BSTCachedCalculation_op_call_7(LazySource* source);  // the slot for the source

// src: reasoned name. A bool computed on first use from the source held at +8.
struct LazySlotBit {
    bool value;           // 00
    bool present;         // 01
    char unk02[6];
    LazySource* source;   // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazySlotBit* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads bit 23 of the found object's flags the first
// time and returns the cache.
LazySlotBit* BSTCachedCalculation_op_call_70(LazySlotBit* cache)
{
    if (!cache->present) {
        AssignCached(cache, ((*BSTCachedCalculation_op_call_7(cache->source))->flags >> 23) & 1);
    }
    return cache;
}
}   // namespace f4m_140ac7e20

// @f4 0x140ac7e60
// BSTCachedCalculation<<lambda_9c0f91c20604154d6f1721f87dfa16b4> >::operator()   bstcachedcalculation.h:54
#pragma push_macro("BSStringT_140ac7e70")
#pragma push_macro("MemoryManager_140ac7e70")
#pragma push_macro("TESObjectREFR_140ac7e70")
namespace f4m_140ac7e70 {
// addr: 0x140ac7e70
// src: public symbol PC_PDB_2019 0x140ac7e70, cached activate text calculation

class DynamicMemoryManagementPol;

#define BSStringT_140ac7e70 BSStringT
template <class CharT, int MaxSize, class Alloc>
class BSStringT_140ac7e70 {
public:
    CharT* data;
    unsigned short len;
    unsigned short cap;
};

typedef BSStringT_140ac7e70<char, -1, DynamicMemoryManagementPol> Str_140ac7e70;

struct Calc_140ac7e70;

#define MemoryManager_140ac7e70 MemoryManager
class MemoryManager_140ac7e70 {
    friend struct Calc_140ac7e70;
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void Deallocate(void* a_mem, bool a_aligned);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_140ac7e70 DAT_1438cc980;

template <class T>
inline void Swap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

struct Ref_140ac7e70 {
    char pad[8];
};
Ref_140ac7e70** BSTCachedCalculation_op_call_7(void* a_source);

#define TESObjectREFR_140ac7e70 TESObjectREFR
class TESObjectREFR_140ac7e70 {
public:
    bool GetActivateText(Str_140ac7e70& a_out);
};

struct Calc_140ac7e70 {
    Str_140ac7e70 value;
    bool cached;
    void* source;

    Str_140ac7e70& BSTCachedCalculation_op_call_14();
};

Str_140ac7e70& Calc_140ac7e70::BSTCachedCalculation_op_call_14()
{
    if (!cached) {
        TESObjectREFR_140ac7e70* ref = (TESObjectREFR_140ac7e70*)*BSTCachedCalculation_op_call_7(source);
        Str_140ac7e70 tmp;
        tmp.data = 0;
        tmp.len = 0;
        tmp.cap = 0;
        ref->GetActivateText(tmp);
        if (cached) {
            Swap(tmp.data, value.data);
            Swap(tmp.len, value.len);
            Swap(tmp.cap, value.cap);
            char* old = tmp.data;
            if (old) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager_140ac7e70::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        } else {
            value.len = tmp.len;
            value.cap = tmp.cap;
            Str_140ac7e70* p = &value;
            p->data = tmp.data;
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140ac7e70
#pragma pop_macro("BSStringT_140ac7e70")
#pragma pop_macro("MemoryManager_140ac7e70")
#pragma pop_macro("TESObjectREFR_140ac7e70")

// @f4 0x140ac7f50
// BSTCachedCalculation<<lambda_9e6a14c7fc5a7f0a61323b9d2336356f> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7f60 {
struct TextSource;
struct TextPredicate
{
    TextSource* source;
};

struct OptionalBool
{
    bool value;
    bool initialized;

    void Assign(bool result)
    {
        if (initialized)
            value = result;
        else
        {
            value = result;
            initialized = true;
        }
    }
};

struct CachedTextCheck
{
    OptionalBool cached;
    TextPredicate predicate;

    const OptionalBool& BSTCachedCalculation_op_call_71();
};

bool lambda_9e6a14c7_op_call(TextPredicate* predicate);

const OptionalBool& CachedTextCheck::BSTCachedCalculation_op_call_71()
{
    OptionalBool& result = cached;
    if (!result.initialized)
        result.Assign(lambda_9e6a14c7_op_call(&predicate));
    return result;
}
}   // namespace f4m_140ac7f60

// @f4 0x140ac7f90
// BSTCachedCalculation<<lambda_9ea4cd3c323bb06fdd4496c222c89781> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7fa0 {
extern "C" void* BSTCachedCalculation_op_call_7(void* self);

struct Cls_140ac7fa0 {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t unk02[6];
    void* ptr08;
};

extern "C" Cls_140ac7fa0* BSTCachedCalculation_op_call_72(Cls_140ac7fa0* self)
{
    if (self->flag1 == 0) {
        void* p = BSTCachedCalculation_op_call_7(self->ptr08);
        void* obj = *static_cast<void**>(p);
        void** vtbl = *static_cast<void***>(obj);
        typedef uint8_t (*Fn)(void*);
        uint8_t result = reinterpret_cast<Fn>(vtbl[0x188 / 8])(obj);
        self->flag0 = result;
        if (self->flag1 == 0) {
            self->flag1 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac7fa0

// @f4 0x140ac7fe0
// BSTCachedCalculation<<lambda_a39b685767f02cbb88b489d95e3651d8> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac7ff0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_73();
};

uint8_t lambda_a39b6857_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_73()
{
    if (!ready) {
        value = lambda_a39b6857_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac7ff0

// @f4 0x140ac8020
// BSTCachedCalculation<<lambda_a41a3c1f29ce7ae774bdf96e669da0da> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8030 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_74();
};

uint8_t lambda_a41a3c1f_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_74()
{
    if (!ready) {
        value = lambda_a41a3c1f_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8030

// @f4 0x140ac8060
// BSTCachedCalculation<<lambda_a7aca2418be375bbf678a8f5ed5d5859> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8070 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_75();
};

uint8_t lambda_a7aca241_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_75()
{
    if (!ready) {
        value = lambda_a7aca241_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8070

// @f4 0x140ac80a0
// BSTCachedCalculation<<lambda_b156a8d19ac618e5d25765ee6d910239> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac80b0 {
extern "C" void* BSTCachedCalculation_op_call_7(void* self);
extern "C" bool PlayerCharacter_CanActivateAtADistance(void* self, void* key);
extern "C" void* pPlayer_f;

struct FUN_140ac7500_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    void* unk08;
};

extern "C" FUN_140ac7500_Struct* BSTCachedCalculation_op_call_76(FUN_140ac7500_Struct* self)
{
    if (self->unk01 == 0) {
        void* obj = BSTCachedCalculation_op_call_7(self->unk08);
        bool result = PlayerCharacter_CanActivateAtADistance(pPlayer_f, *reinterpret_cast<void**>(obj));
        self->unk00 = static_cast<uint8_t>(result);
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac80b0

// @f4 0x140ac8120
// BSTCachedCalculation<<lambda_b33565bc65c063963725105ffc53994e> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8130 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_77();
};

uint8_t lambda_b33565bc_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_77()
{
    if (!ready) {
        value = lambda_b33565bc_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8130

// @f4 0x140ac8160
// BSTCachedCalculation<<lambda_b74c8fcc508ca4ea192195472335efb7> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8170 {
// _lambda_b74c8fcc508ca4ea192195472335efb7_: computes the value (its type has no name in C++).
struct Calculationb74c8fcc508ca4ea192195472335efb7 {
    void* owner;  // the captured object

    // _lambda_b74c8fcc508ca4ea192195472335efb7_::operator()  // src: modding community (Buffout 4 PDB)
    bool lambda_b74c8fcc_op_call();
};

// BSTCachedCalculation<_lambda_b74c8fcc508ca4ea192195472335efb7_>: a value computed on first use.
struct CachedCalculationb74c8fcc508ca4ea192195472335efb7 {
    bool value;
    bool cached;
    Calculationb74c8fcc508ca4ea192195472335efb7 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_op_call_78();
};

// Computes the value the first time and returns it.
bool& CachedCalculationb74c8fcc508ca4ea192195472335efb7::BSTCachedCalculation_op_call_78()
{
    if (!cached) {
        value = calculation.lambda_b74c8fcc_op_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140ac8170

// @f4 0x140ac81a0
// BSTCachedCalculation<<lambda_b9f595b149132af044412d54a73e03d1> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac81b0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_79();
};

uint8_t lambda_b9f595b1_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_79()
{
    if (!ready) {
        value = lambda_b9f595b1_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac81b0

// @f4 0x140ac81e0
// BSTCachedCalculation<<lambda_bb72c6e1fe0f1443b9bb903d69141079> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac81f0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_80();
};

uint8_t lambda_bb72c6e1_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_80()
{
    if (!ready) {
        value = lambda_bb72c6e1_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac81f0

// @f4 0x140ac8220
// BSTCachedCalculation<<lambda_bca777f3c00622c7e7aaadeb627bd563> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8230 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_81();
};

uint8_t lambda_bca777f3_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_81()
{
    if (!ready) {
        value = lambda_bca777f3_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8230

// @f4 0x140ac8260
// BSTCachedCalculation<<lambda_bcb0777f24ecc0da350bf59835cbf182> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8270 {
struct Object;
struct Local8;

struct Object
{
	float f0;
	unsigned char u4;
	char pad05[0x3];
	unsigned __int64 u8;
};

struct Local8
{
	float f0;
	char pad04[0x4];
};

extern unsigned __int64 pPlayer_f;
unsigned __int64 BSTCachedCalculation_op_call_12(unsigned __int64);
void BGSEntryPoint_HandleEntryPoint(unsigned int, unsigned __int64, unsigned __int64, void*);

Object* BSTCachedCalculation_op_call_82(Object* apThis)
{
	Local8 kLocal8;
	if (!apThis->u4)
	{
	unsigned __int64 r0 = BSTCachedCalculation_op_call_12(apThis->u8);
	unsigned __int64 v0 = pPlayer_f;
	kLocal8.f0 = 0.0f;
	BGSEntryPoint_HandleEntryPoint(0x4a, v0, r0, &kLocal8);
	float v1 = kLocal8.f0;
	apThis->f0 = v1;
	if (apThis->u4)
	{
	return apThis;
	}
	apThis->u4 = 1;
	return apThis;
	}
	return apThis;
}
}   // namespace f4m_140ac8270

// @f4 0x140ac82c0
// BSTCachedCalculation<<lambda_bcc29f0dad97d4d6b511eb7bfe08c3f4> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac82d0 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0xc.
struct CacheRecord_c {
    char unk00[0xc];
    uint32_t field;  // c
};

CacheRecord_c* BSTCachedCalculation_op_call_2(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_c {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_c* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_c* BSTCachedCalculation_op_call_83(CachedFieldU32_c* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_op_call_2(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140ac82d0

// @f4 0x140ac8300
// BSTCachedCalculation<<lambda_bda0d8e55fea561367ddbfd65363851c> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8310 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_84();
};

uint8_t lambda_bda0d8e5_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_84()
{
    if (!ready) {
        value = lambda_bda0d8e5_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8310

// @f4 0x140ac8340
// BSTCachedCalculation<<lambda_c1fd63a3bd72a224e9bf0ca88a84b9a7> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8350 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TextValue_140ac8350 {
    char* text;          // 00
    uint16_t length;     // 08
    uint16_t capacity;   // 0a

    TextValue_140ac8350() {}
    TextValue_140ac8350(const TextValue_140ac8350& other)
    {
        length = other.length;
        capacity = other.capacity;
        text = other.text;
    }
};

struct TextSource_140ac8350;

struct CachedText_140ac8350 {
    TextValue_140ac8350 value;      // 00
    uint8_t hasValue;               // 10
    uint8_t unk11[7];
    TextSource_140ac8350* source;   // 18
};

void lambda_0dc22272_op_call(TextSource_140ac8350* source, TextValue_140ac8350* out);

CachedText_140ac8350* BSTCachedCalculation_op_call_85(CachedText_140ac8350* cache)
{
    if (!cache->hasValue) {
        TextValue_140ac8350 fresh;
        lambda_0dc22272_op_call(cache->source, &fresh);
        if (cache->hasValue) {
            char* old = cache->value.text;
            cache->value.text = fresh.text;
            cache->value.length = fresh.length;
            cache->value.capacity = fresh.capacity;
            if (old) {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, old, false);
            }
        } else {
            new (&cache->value) TextValue_140ac8350(fresh);
            cache->hasValue = 1;
        }
    }
    return cache;
}
}   // namespace f4m_140ac8350

// @f4 0x140ac8400
// BSTCachedCalculation<<lambda_c92af657b8750c1d74f346ce3eadfe4a> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8410 {
class LazySource;
class LazyGlobalOwner;
extern LazyGlobalOwner* DAT_1458d0780;  // the object asked

bool BSInputEnableManager_UserEventEnabled(LazyGlobalOwner* owner, uint32_t which);  // the test

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b {
    bool value;  // 00
    bool present;  // 1
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b* BSTCachedCalculation_op_call_86(LazyFlag_1_b* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSInputEnableManager_UserEventEnabled(DAT_1458d0780, 12));
    }
    return cache;
}
}   // namespace f4m_140ac8410

// @f4 0x140ac8460
// BSTCachedCalculation<<lambda_cb0ee6111ae68c35867d2fc05764dafd> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8470 {
class LazySource;
// src: reasoned name. What the lookup returns; its 16-bit count at +8 is tested.
struct LazyCounted {
    char unk00[8];
    uint16_t count;  // 08
};

LazyCounted* BSTCachedCalculation_op_call_14(LazySource* source);  // the record for the source

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b_src {
    bool value;  // 00
    bool present;  // 1
    char unk2[0x6];
    LazySource* source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b_src* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b_src* BSTCachedCalculation_op_call_87(LazyFlag_1_b_src* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_op_call_14(cache->source)->count != 0);
    }
    return cache;
}
}   // namespace f4m_140ac8470

// @f4 0x140ac84a0
// BSTCachedCalculation<<lambda_cbd5779dc508b30efb9b5e3d90f1c272> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac84b0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_88();
};

uint8_t lambda_cbd5779d_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_88()
{
    if (!ready) {
        value = lambda_cbd5779d_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac84b0

// @f4 0x140ac84e0
// BSTCachedCalculation<<lambda_ccbb3670fadf61ea13622aeccd277e23> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac84f0 {
class LazyGlobalSource;
extern LazyGlobalSource* pPlayer_f;  // the object the value comes from

void* PlayerCharacter_GetActorDoingPlayerCommand(LazyGlobalSource* owner);  // computes the value

// src: reasoned name. A pointer computed on first use from the global owner.
struct GlobalLazyCache {
    void* value;          // 00
    bool present;         // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(GlobalLazyCache* cache, void* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the global-sourced cache on first use and returns its value.
inline void* GetCached(GlobalLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_f));
    }
    return cache->value;
}

// src: reasoned name. The flags word the test reads.
struct FlagsView_43c {
    char unk[0x43c];
    uint32_t flags;  // 43c
};

// src: reasoned name. A bool computed on first use from the inner cache held at +8.
struct LazyTestOver_G {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    GlobalLazyCache* inner;        // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyTestOver_G* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Tests flag bit 9 of the global-sourced object the
// first time and returns the cache.
LazyTestOver_G* BSTCachedCalculation_op_call_11(LazyTestOver_G* test)
{
    if (!test->present) {
        GlobalLazyCache* cache = test->inner;
        AssignCached(test, ((reinterpret_cast<FlagsView_43c*>(GetCached(cache))->flags >> 9) & 1) != 0);
    }
    return test;
}
}   // namespace f4m_140ac84f0

// @f4 0x140ac8550
// BSTCachedCalculation<<lambda_cd9435bfb2b1b40e0cae46a9548f8d41> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8560 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x0.
struct CacheRecord_0 {
    uint32_t field;  // 0
};

CacheRecord_0* BSTCachedCalculation_op_call_2(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_0 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_0* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_0* BSTCachedCalculation_op_call_89(CachedFieldU32_0* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_op_call_2(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140ac8560

// @f4 0x140ac8590
// BSTCachedCalculation<<lambda_cdaa485ba958184098f74a5de7f5a979> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac85a0 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_op_call_7(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

struct FlagsView_130 {
    char unk[0x130];
    uint32_t flags;  // 130
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_7(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_op_call_21(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0);
    }
    return test;
}
}   // namespace f4m_140ac85a0

// @f4 0x140ac8600
// BSTCachedCalculation<<lambda_cde4dfa078990b370dfae0a78ee74170> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8610 {
uint64_t BSInputEnableManager_UserEventEnabled(uint64_t, uint32_t);

extern uint64_t DAT_1458d0780;

uint64_t BSTCachedCalculation_op_call_90(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value201 + 0x1);
        if (!(value241 != 0)) {
            const uint64_t value301 = DAT_1458d0780;
            const uint64_t callResult421 = BSInputEnableManager_UserEventEnabled(value301, 12);
            const uint8_t value471 = *reinterpret_cast<const uint8_t*>(value201 + 0x1);
            *reinterpret_cast<uint8_t*>(value201) = static_cast<uint8_t>(callResult421);
            if (!(value471 != 0)) {
                *reinterpret_cast<uint8_t*>(value201 + 0x1) = 1;
            }
        }
        const uint8_t value591 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1);
        const uint8_t value631 = *reinterpret_cast<const uint8_t*>(value201);
        *reinterpret_cast<uint8_t*>(arg1) = static_cast<uint8_t>(static_cast<uint32_t>(value631));
        if (!(value591 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x1) = 1;
        }
    }
    return arg1;
}
}   // namespace f4m_140ac8610

// @f4 0x140ac8670
// BSTCachedCalculation<<lambda_ce70b2069907b90f274fb71f5dcdd1b7> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8680 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object5* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    Object2* m10;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    uint8_t pad0[0xc];
    int mc;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
Object3* BSTCachedCalculation_op_call_2(void*);

Object* BSTCachedCalculation_op_call_5(Object* apArg1)
{
    Object4* tmp;
    void* value4;
    Object2* value;
    Object3* result;
    void* result2;
    Object5* value7;
    void* value6;
    Object6* sub;
    long result3;
    void* result4;
    int value14;
    Object7* sub2;
    long result5;
    void* result6;
    if (apArg1->m8 == 0)
    {
        value4 = apArg1->m10;
        if (apArg1->m10->m4 == 0)
        {
            value = apArg1->m10;
            result = (Object3*)BSTCachedCalculation_op_call_2(apArg1->m10->m8);
            if (value->m4 != 0)
            {
                value->m0 = result->mc;
            }
            else
            {
                value->m0 = result->mc;
                value->m4 = 1;
            }
            value4 = value;
        }
        tmp = 0;
        result2 = BSPointerHandleManagerInterface_GetSmartPointer(value4, &tmp);
        if (apArg1->m8 != 0)
        {
            if ((void*)apArg1->m0 == (void*)tmp)
            {
                goto L_b5;
            }
            value7 = apArg1->m0;
            if (tmp != 0)
            {
                value6 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value7 = (Object5*)value6;
            }
            apArg1->m0 = (Object5*)tmp;
            if (value7 == 0)
            {
                goto L_b5;
            }
            sub = (Object6*)&value7->m20;
            result3 = _InterlockedDecrement((long*)&sub->m8);
            if (((result3) & 0x3ff) == 0)
            {
                result4 = sub->vf1();
            }
        }
        else
        {
            apArg1->m0 = (Object5*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object5*)tmp;
            apArg1->m8 = 1;
        }
        L_b5: ;
        value14 = -1;
        if (tmp != 0)
        {
            sub2 = (Object7*)&tmp->m20;
            result5 = _InterlockedDecrement((long*)&sub2->m8);
            if (((result5) & 0x3ff) == 0)
            {
                result6 = sub2->vf1();
            }
            value14 = result5;
        }
    }
    return apArg1;
}
}   // namespace f4m_140ac8680

// @f4 0x140ac8770
// BSTCachedCalculation<<lambda_d0d58322d3b4799b11583f63f6222ee9> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8780 {
extern "C" uint32_t lambda_f68d4242_op_call(void* self, uint32_t* out);

struct Cls_140a9eec0 {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    void* unk08;
};

extern "C" Cls_140a9eec0* BSTCachedCalculation_op_call_91(Cls_140a9eec0* self)
{
    if (self->unk04 == 0) {
        uint32_t val;
        lambda_f68d4242_op_call(self->unk08, &val);
        uint32_t v = val;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        bool flag = (self->unk04 == 0);
        self->unk00 = v;
        if (flag) {
            self->unk04 = 1;
        }
    }
    return self;
}
}   // namespace f4m_140ac8780

// @f4 0x140ac87b0
// BSTCachedCalculation<<lambda_d183f9fceabe6d1130e00e793f294d3b> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac87c0 {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t lambda_d183f9fc_op_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedWord* BSTCachedCalculation_op_call_92(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, lambda_d183f9fc_op_call(&cache->key));
    }
    return cache;
}
}   // namespace f4m_140ac87c0

// @f4 0x140ac87f0
// BSTCachedCalculation<<lambda_d446bb1e501fc3edb675fd42c15d57eb> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8800 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_93();
};

uint8_t lambda_d446bb1e_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_93()
{
    if (!ready) {
        value = lambda_d446bb1e_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8800

// @f4 0x140ac8830
// BSTCachedCalculation<<lambda_d824e8eaf3e6dc37b66cac72444f98f9> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8840 {
uint64_t BSTCachedCalculation_op_call_7(uint64_t);
uint64_t BGSObjectInstance_ctor(uint64_t, uint64_t, uint32_t);
uint64_t BGSObjectInstance_ctor_2(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140ac8840_5e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BGSObjectInstance_op_assign(uint64_t, uint64_t);

uint64_t BSTCachedCalculation_op_call_12(uint64_t arg1)
{
    struct LocalRecord1 {
        uint8_t unusedData0[8];
        uint64_t value8;
    };
    LocalRecord1 localRecord1;
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x10);
    if (!(value61 != 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        const uint64_t callResult191 = BSTCachedCalculation_op_call_7(value151);
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(callResult191);
        BGSObjectInstance_ctor(reinterpret_cast<uintptr_t>(&localRecord1), value321, 0);
        const uint8_t value401 = *reinterpret_cast<const uint8_t*>(arg1 + 0x10);
        if (!(value401 == 0)) {
            BGSObjectInstance_op_assign(arg1, reinterpret_cast<uintptr_t>(&localRecord1));
        } else {
            BGSObjectInstance_ctor_2(arg1, reinterpret_cast<uintptr_t>(&localRecord1));
            *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 1;
        }
        const uint64_t value701 = localRecord1.value8;
        if (!(value701 == 0)) {
            const uint32_t atomicValue801 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value701)->value));
            if (!(atomicValue801 != 0)) {
                const uint64_t value861 = *reinterpret_cast<const uint64_t*>(value701);
                reinterpret_cast<DispatchInterface140ac8840_5e*>(value701)->Invoke(1);
            }
        }
    }
    return arg1;
}
}   // namespace f4m_140ac8840

// @f4 0x140ac88a0
// BSTCachedCalculation<<lambda_db75e3a214cf81c3c1c80c885f5d6e19> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac88b0 {
class LazyGlobalSource;

extern LazyGlobalSource* pPlayer_f;  // the object the value comes from

uint8_t PowerArmor_QActorInPowerArmor(LazyGlobalSource* source);  // computes the value

// src: reasoned name. A value computed once from the global source, and whether it has been.
struct LazyGlobalValue_u8_1 {
    uint8_t value;  // 00
    bool present;  // 1
};

// Stores the value, constructing it when the cache was empty (an optional-style assignment).
inline void AssignCached(LazyGlobalValue_u8_1* cache, uint8_t const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyGlobalValue_u8_1* BSTCachedCalculation_op_call_94(LazyGlobalValue_u8_1* cache)
{
    if (!cache->present) {
        AssignCached(cache, PowerArmor_QActorInPowerArmor(pPlayer_f));
    }
    return cache;
}
}   // namespace f4m_140ac88b0

// @f4 0x140ac88e0
// BSTCachedCalculation<<lambda_de2e78296680cee40c0ba07f7abfa906> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac88f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    void* m8;
    Object3* m10;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    void* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Object4
{
    void* m0;
};

void* GetAsActor_f(void*);
Object4* BSTCachedCalculation_op_call_7(void*);
Object2* BSTCachedCalculation_op_call_9(void*);
unsigned char ActorUtils_PlayerCanCommandHealTarget(void*);

Object* BSTCachedCalculation_op_call_95(Object* apArg1)
{
    Object2* result;
    Object3* value5;
    Object3* value2;
    Object4* result2;
    void* result3;
    unsigned char result4;
    if (apArg1->m1 == 0)
    {
        result = (Object2*)BSTCachedCalculation_op_call_9(apArg1->m8);
        unsigned char value7;
        if (result->m0 != 0)
        {
            value5 = apArg1->m10;
            if (apArg1->m10->m8 == 0)
            {
                value2 = apArg1->m10;
                result2 = (Object4*)BSTCachedCalculation_op_call_7(apArg1->m10->m10);
                result3 = GetAsActor_f(result2->m0);
                value2->m0 = result3;
                if (value2->m8 == 0)
                {
                    value2->m8 = 1;
                }
                value5 = value2;
            }
            result4 = ActorUtils_PlayerCanCommandHealTarget(value5->m0);
            if (result4 == 0)
            {
                goto L_5f;
            }
            value7 = 1;
        }
        else
        {
            L_5f: ;
            value7 = 0;
        }
        apArg1->m0 = value7;
        if (apArg1->m1 == 0)
        {
            apArg1->m1 = 1;
        }
    }
    return apArg1;
}
}   // namespace f4m_140ac88f0

// @f4 0x140ac8960
// BSTCachedCalculation<<lambda_de86d76b8ff0355338ee0a4b61c351d9> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8970 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TextValue_140ac8970 {
    char* text;          // 00
    uint16_t length;     // 08
    uint16_t capacity;   // 0a

    TextValue_140ac8970() {}
    TextValue_140ac8970(const TextValue_140ac8970& other)
    {
        length = other.length;
        capacity = other.capacity;
        text = other.text;
    }
};

struct TextSource_140ac8970;

struct CachedText_140ac8970 {
    TextValue_140ac8970 value;      // 00
    uint8_t hasValue;               // 10
    uint8_t unk11[7];
    TextSource_140ac8970* source;   // 18
};

void lambda_0e508ef3_op_call(TextSource_140ac8970* source, TextValue_140ac8970* out);

CachedText_140ac8970* BSTCachedCalculation_op_call_31(CachedText_140ac8970* cache)
{
    if (!cache->hasValue) {
        TextValue_140ac8970 fresh;
        lambda_0e508ef3_op_call(cache->source, &fresh);
        if (cache->hasValue) {
            char* old = cache->value.text;
            cache->value.text = fresh.text;
            cache->value.length = fresh.length;
            cache->value.capacity = fresh.capacity;
            if (old) {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, old, false);
            }
        } else {
            new (&cache->value) TextValue_140ac8970(fresh);
            cache->hasValue = 1;
        }
    }
    return cache;
}
}   // namespace f4m_140ac8970

// @f4 0x140ac8a20
// BSTCachedCalculation<<lambda_e27444fe702926fc867b8318c0f626cd> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8a30 {
// A handle to a reference.
class ObjectRefHandle {
public:
    ObjectRefHandle() : m_uiHandle(0) {}
    ObjectRefHandle(const ObjectRefHandle& aOther) : m_uiHandle(aOther.m_uiHandle) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& aOther)
    {
        m_uiHandle = aOther.m_uiHandle;
        return *this;
    }

    uint32_t m_uiHandle;
};

// What the view caster currently points at.
struct ViewCasterData {
    ObjectRefHandle unk00;
    ObjectRefHandle unk04;
    ObjectRefHandle unk08;
    ObjectRefHandle unk0C;
    void* unk10;
    void* unk18;
    uint32_t unk20;
};

class ViewCasterUpdateEvent;

// A value that may be absent.
template <class T>
class BSTOptional {
public:
    bool HasValue() const { return m_bHasValue; }
    T& GetValue() { return m_Value; }

    void SetValue(T&& aValue)
    {
        if (m_bHasValue) {
            m_Value = aValue;
        } else {
            new (&m_Value) T(aValue);
            m_bHasValue = true;
        }
    }

    T m_Value;
    bool m_bHasValue;
};

// Receives an event and keeps the last value it carried.
template <class Event>
class BSTValueEventSink {
public:
    class BSTEventValueData {
    public:
        ViewCasterData m_Data;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
    };

    BSTEventValueData CopyEventData() const;
};

typedef BSTValueEventSink<ViewCasterUpdateEvent>::BSTEventValueData ViewCasterEventValue;

template <>
void BSTOptional<ViewCasterEventValue>::SetValue(ViewCasterEventValue&& aValue);

// The object that owns the view caster's event sink.
struct ViewCasterSinkOwner {
    char unk000[0x3B0];
    BSTValueEventSink<ViewCasterUpdateEvent> m_ViewCasterSink;
};

// The last view caster event value, copied from the sink the first time it is asked for.
struct ViewCasterEventReader {
    const ViewCasterEventValue& GetValue()
    {
        if (!m_Value.HasValue()) {
            ViewCasterEventValue kValue = m_pOwner->m_ViewCasterSink.CopyEventData();
            m_Value.SetValue(static_cast<ViewCasterEventValue&&>(kValue));
        }
        return m_Value.GetValue();
    }

    BSTOptional<ViewCasterEventValue> m_Value;
    ViewCasterSinkOwner* m_pOwner;
};

// Stands for the unnamed function object of the game: gives the view caster data of the reader it was made with.
struct ViewCasterDataGetter {
    ViewCasterData operator()() const { return m_pReader->GetValue().m_Data; }

    ViewCasterEventReader* m_pReader;
};

// A value worked out by a function the first time it is asked for, then kept.
template <class Function>
class BSTCachedCalculation {
public:
    // src: PC_PDB_2019 0x140ac8a30
    ViewCasterData& operator()()
    {
        if (!m_Cache.HasValue()) {
            m_Cache.SetValue(m_Function());
        }
        return m_Cache.GetValue();
    }

    BSTOptional<ViewCasterData> m_Cache;
    Function m_Function;
};

template class BSTCachedCalculation<ViewCasterDataGetter>;
}   // namespace f4m_140ac8a30

// @f4 0x140ac8ac0
// BSTCachedCalculation<<lambda_e3d1ba53a9d64074add6ec78ca67f6ae> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8ad0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_96();
};

uint8_t lambda_e3d1ba53_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_96()
{
    if (!ready) {
        value = lambda_e3d1ba53_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8ad0

// @f4 0x140ac8b00
// BSTCachedCalculation<<lambda_e9b5912bfaf07e2906df034070109dc4> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8b10 {
// src: reasoned
struct Cached_140ac8b10 {
    bool value;
    bool computed;
    uint8_t pad[6];
    void* pCapture;
};
struct Flags_140ac76c0 { bool a; bool b; };
Flags_140ac76c0* BSTCachedCalculation_op_call(void* p);
bool& BSTCachedCalculation_op_call_97(Cached_140ac8b10* self)
{
    if (!self->computed) {
        bool result;
        if (BSTCachedCalculation_op_call(self->pCapture)->b && BSTCachedCalculation_op_call(self->pCapture)->a)
            result = true;
        else
            result = false;
        self->value = result;
        if (!self->computed)
            self->computed = true;
    }
    return self->value;
}
}   // namespace f4m_140ac8b10

// @f4 0x140ac8b50
// BSTCachedCalculation<<lambda_ea3ec6694dec976227db15d9208de618> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8b60 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_98();
};

uint8_t lambda_ea3ec669_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_98()
{
    if (!ready) {
        value = lambda_ea3ec669_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8b60

// @f4 0x140ac8b90
// BSTCachedCalculation<<lambda_ea7887a4a5a5b7f81780546e0fc515d0> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8ba0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_99();
};

uint8_t lambda_ea7887a4_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_99()
{
    if (!ready) {
        value = lambda_ea7887a4_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac8ba0

// @f4 0x140ac8bd0
// BSTCachedCalculation<<lambda_eb2c4bf419e6ce28e998930bc9af490e> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8be0 {
extern void* pPlayer_f;
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern void* BSTCachedCalculation_op_call_12(void* source);
extern bool BGSEntryPoint_HandleEntryPoint(uint32_t entryPoint, void* actor, ...);
extern void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);
extern void MemoryManager_Deallocate(char* buffer, void* ptr, bool aligned);

inline void FreeStringBuffer(void* ptr) {
    if (ptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, ptr, false);
    }
}

struct BSStringT_140ac8be0 {
    char* data;
    uint16_t length;
    uint16_t capacity;

    BSStringT_140ac8be0() : data(0), length(0), capacity(0) {}
    BSStringT_140ac8be0(BSStringT_140ac8be0&& other)
        : length(other.length), capacity(other.capacity) {
        data = other.data;
    }
};

struct CachedCalculation_140ac8be0 {
    BSStringT_140ac8be0 value;
    bool hasValue;
    void* source;

    BSStringT_140ac8be0& operator()();
};

// src: PC_PDB_2019 0x140ac8be0
BSStringT_140ac8be0& CachedCalculation_140ac8be0::operator()() {
    if (!hasValue) {
        void* resolved = BSTCachedCalculation_op_call_12(source);

        BSStringT_140ac8be0 temp;
        temp.data = 0;
        temp.length = 0;
        temp.capacity = 0;

        BGSEntryPoint_HandleEntryPoint(0x51, pPlayer_f, resolved, &temp);

        if (hasValue) {
            std::swap(temp.data, value.data);
            std::swap(temp.length, value.length);
            std::swap(temp.capacity, value.capacity);
            FreeStringBuffer(temp.data);
        } else {
            new (&value) BSStringT_140ac8be0(std::move(temp));
            hasValue = true;
        }
    }
    return value;
}
}   // namespace f4m_140ac8be0

// @f4 0x140ac8db0
// BSTCachedCalculation<<lambda_ec15795b15d4c5f84ad88931dfa5f437> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8dc0 {
struct Provider1Arg_140ac8dc0 {
    uint64_t unk00;                    
};

struct Provider1_140ac8dc0 {
    uint8_t value;                     
    uint8_t computed;                  
    Provider1Arg_140ac8dc0 arg;        
};

struct EventData_140ac8dc0 {
    uint32_t unk00;                    
};

struct Provider2_140ac8dc0 {
    uint32_t value;                    
    uint8_t computed;                  
    void* arg;                         
};

struct Provider3Result_140ac8dc0 {
    const char* text;                  
};

struct BSString_140ac8dc0 {
    char* data;                        
    uint16_t length;                   
    uint16_t capacity;                 
};

struct Args_140ac8dc0 {
    Provider1_140ac8dc0* first;        
    Provider2_140ac8dc0* second;       
    void* third;                       
};

struct CachedCalculation_140ac8dc0 {
    BSString_140ac8dc0 value;          
    uint8_t initialized;               
    Args_140ac8dc0* args;              
};

extern "C" {
extern char DAT_142c4bb73[0x10];
extern char DAT_1438cc970[0x10];
extern char DAT_1438ccdf0[0x10];
char lambda_34357358_op_call(Provider1Arg_140ac8dc0* arg);
const EventData_140ac8dc0& BSTCachedCalculation_op_call_15(void* arg);
Provider3Result_140ac8dc0* BSTCachedCalculation_op_call_16(void* provider);
BSString_140ac8dc0& BSStringT_op_add(BSString_140ac8dc0* str, const char* suffix);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* block, int freeAll);
}

const BSString_140ac8dc0& BSTCachedCalculation_op_call_100(CachedCalculation_140ac8dc0* self)
{
    if (!self->initialized) {
        BSString_140ac8dc0 result;
        char* newData = 0;
        Args_140ac8dc0* args = self->args;
        (&result.data)[0] = 0;
        uint16_t newLength = 0;
        Provider1_140ac8dc0* __restrict first = args->first;
        ((uint32_t*)&result.length)[0] = 0;
        uint16_t newCapacity = 0;

        if (!first->computed) {
            first->value = lambda_34357358_op_call(&first->arg);
            if (!first->computed)
                first->computed = 1;
        }

        if (first->value) {
            Provider2_140ac8dc0* second = args->second;
            if (!second->computed) {
                second->value = BSTCachedCalculation_op_call_15(second->arg).unk00;
                if (!second->computed)
                    second->computed = 1;
            }
            if (second->value == 1) {
                auto thirdArg = args->third;
                Provider3Result_140ac8dc0* third = BSTCachedCalculation_op_call_16(thirdArg);
                auto text = third->text;
                const char* suffix = third->text != 0 ? text : (char*)(DAT_142c4bb73 + 0x10);
                BSStringT_op_add(&result, suffix);
                newCapacity = result.capacity;
                newLength = result.length;
                newData = result.data;
            }
        }

        if (self->initialized) {
            char* old = self->value.data;
            self->value.data = newData;
            (&self->value.length)[0] = newLength;
            (&self->value.capacity)[0] = newCapacity;
            if (old != 0) {
                if (*(int32_t*)(DAT_1438ccdf0 + 0x10) != 2)
                    MemoryManager_UpdateInitState((void*)(DAT_1438cc970 + 0x10), (int*)(DAT_1438ccdf0 + 0x10));
                MemoryManager_Deallocate((void*)(DAT_1438cc970 + 0x10), old, 0);
            }
        } else {
            (&self->value.length)[0] = newLength;
            (&self->value.capacity)[0] = newCapacity;
            self->value.data = newData;
            self->initialized = 1;
        }
    }

    return self->value;
}
}   // namespace f4m_140ac8dc0

// @f4 0x140ac8ef0
// BSTCachedCalculation<<lambda_f1836b7b055ebbb1e533311ab360df81> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8f00 {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct HeldLazyCache {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_op_call_7(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_f(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_f(*BSTCachedCalculation_op_call_7(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_op_call_9(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, GetCached(cache) != 0);
    }
    return test;
}
}   // namespace f4m_140ac8f00

// @f4 0x140ac8f60
// BSTCachedCalculation<<lambda_f2190dfdaf47eae9d8e000512f41ea59> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8f70 {
class ValueSource {
public:
    virtual void v00();
    virtual float GetValue(void* key);
};

struct PlayerData {
    uint8_t unk00[0x58];
    ValueSource source;
};

extern PlayerData* pPlayer_f;

struct GlobalKeys {
    uint8_t unk00[0x258];
    void* key;
};

GlobalKeys* BSTSingletonImplicit_QInstance();

struct CachedFlag {
    CachedFlag* BSTCachedCalculation_op_call_8();

    bool value;
    bool initialized;
};

// Lazily computes whether the player's value is positive.
CachedFlag* CachedFlag::BSTCachedCalculation_op_call_8() {
    if (!initialized) {
        PlayerData* player = pPlayer_f;
        void* key = BSTSingletonImplicit_QInstance()->key;
        value = player->source.GetValue(key) > 0.0f;
        if (!initialized) {
            initialized = true;
        }
    }
    return this;
}
}   // namespace f4m_140ac8f70

// @f4 0x140ac8fc0
// BSTCachedCalculation<<lambda_f242fd3462805c6a3aff02b3489ea2e9> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac8fd0 {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x8.
struct CacheRecord_8 {
    char unk00[0x8];
    uint32_t field;  // 8
};

CacheRecord_8* BSTCachedCalculation_op_call_2(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_8 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_8* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_8* BSTCachedCalculation_op_call_101(CachedFieldU32_8* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_op_call_2(cache->source)->field);
    }
    return cache;
}
}   // namespace f4m_140ac8fd0

// @f4 0x140ac9000
// BSTCachedCalculation<<lambda_f36bc0b57b0f34e66cffe948de5f22ad> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac9010 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_102();
};

uint8_t lambda_f36bc0b5_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_102()
{
    if (!ready) {
        value = lambda_f36bc0b5_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac9010

// @f4 0x140ac9040
// BSTCachedCalculation<<lambda_f4087031aa2597e0d7c431c310137444> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac9050 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_103();
};

uint8_t lambda_f4087031_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_103()
{
    if (!ready) {
        value = lambda_f4087031_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac9050

// @f4 0x140ac9080
// BSTCachedCalculation<<lambda_f869debaeec46f69b86f8ad22d64165d> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac9090 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_104();
};

uint8_t lambda_f869deba_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_104()
{
    if (!ready) {
        value = lambda_f869deba_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac9090

// @f4 0x140ac90c0
// BSTCachedCalculation<<lambda_f9cf8c493007a86a599fa5a389cc1725> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac90d0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_105();
};

uint8_t lambda_f9cf8c49_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_105()
{
    if (!ready) {
        value = lambda_f9cf8c49_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac90d0

// @f4 0x140ac9130
// BSTCachedCalculation<<lambda_fb0c2852d25a374e3e41f7ad410785f4> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac9140 {
class LazyGlobalSource;

extern LazyGlobalSource* pPlayer_f;  // the object the value comes from

uint8_t Actor_IsOnMount(LazyGlobalSource* source);  // computes the value

// src: reasoned name. A value computed once from the global source, and whether it has been.
struct LazyGlobalValue_u8_1 {
    uint8_t value;  // 00
    bool present;  // 1
};

// Stores the value, constructing it when the cache was empty (an optional-style assignment).
inline void AssignCached(LazyGlobalValue_u8_1* cache, uint8_t const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyGlobalValue_u8_1* BSTCachedCalculation_op_call_106(LazyGlobalValue_u8_1* cache)
{
    if (!cache->present) {
        AssignCached(cache, Actor_IsOnMount(pPlayer_f));
    }
    return cache;
}
}   // namespace f4m_140ac9140

// @f4 0x140ac9170
// BSTCachedCalculation<<lambda_fc351500a8b073be7bda0a45faad812c> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac9180 {
class LazySource;
class LazyGlobalOwner;
extern LazyGlobalOwner* DAT_1458d0780;  // the object asked

bool BSInputEnableManager_OtherEventEnabled(LazyGlobalOwner* owner, uint32_t which);  // the test

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b {
    bool value;  // 00
    bool present;  // 1
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b* BSTCachedCalculation_op_call_107(LazyFlag_1_b* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, 2));
    }
    return cache;
}
}   // namespace f4m_140ac9180

// @f4 0x140ac91b0
// BSTCachedCalculation<<lambda_ffd5fc989af2362490fe5078ce0c7b78> >::operator()   bstcachedcalculation.h:54
namespace f4m_140ac91c0 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_op_call_108();
};

uint8_t lambda_ffd5fc98_op_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_op_call_108()
{
    if (!ready) {
        value = lambda_ffd5fc98_op_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140ac91c0

// @f4 0x140ac9390
// BSTEventSink<TESCommandModeEnterEvent>::`scalar deleting destructor'
namespace f4m_140ac93a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCommandModeEnterEvent;

// src: RTTI (BSTEventSink<TESCommandModeEnterEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<TESCommandModeEnterEvent>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac93a0

// @f4 0x140ac93e0
// BSTEventSink<TESCommandModeExitEvent>::`scalar deleting destructor'
namespace f4m_140ac93f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCommandModeExitEvent;

// src: RTTI (BSTEventSink<TESCommandModeExitEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* BSTEventSink<TESCommandModeExitEvent>::BSTEventSink_scalar_deleting_destructor_5(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac93f0

// @f4 0x140ac9610
// BSTEventSink<InventoryUpdateEvent>::`scalar deleting destructor'
namespace f4m_140ac9620 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class InventoryUpdateEvent;

// src: RTTI (BSTEventSink<InventoryUpdateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_12(unsigned int flags);
};

template <>
void* BSTEventSink<InventoryUpdateEvent>::BSTEventSink_scalar_deleting_destructor_12(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac9620

// @f4 0x140ac9660
// BSTEventSink<PlayerCommandTypeEvent>::`scalar deleting destructor'
namespace f4m_140ac9670 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class PlayerCommandTypeEvent;

// src: RTTI (BSTEventSink<PlayerCommandTypeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_13(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerCommandTypeEvent>::BSTEventSink_scalar_deleting_destructor_13(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac9670

// @f4 0x140ac96b0
// BSTEventSink<QuickContainerStateRequiresUpdate>::`scalar deleting destructor'
namespace f4m_140ac96c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class QuickContainerStateRequiresUpdate;

// src: RTTI (BSTEventSink<QuickContainerStateRequiresUpdate>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_14(unsigned int flags);
};

template <>
void* BSTEventSink<QuickContainerStateRequiresUpdate>::BSTEventSink_scalar_deleting_destructor_14(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac96c0

// @f4 0x140ac9700
// BSTEventSink<RolloverSuppressedEvent>::`scalar deleting destructor'
namespace f4m_140ac9710 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class RolloverSuppressedEvent;

// src: RTTI (BSTEventSink<RolloverSuppressedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_15(unsigned int flags);
};

template <>
void* BSTEventSink<RolloverSuppressedEvent>::BSTEventSink_scalar_deleting_destructor_15(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ac9710

// @f4 0x140ac99f0
// BSTValueEventSink<InventoryUpdateEvent>::`scalar deleting destructor'
namespace f4m_140ac9a00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (InventoryUpdateEvent): the event; its value is four bytes.
class InventoryUpdateEvent {
public:
    uint32_t value;
};

extern BSTValueEventSourceSingleton<InventoryUpdateEvent>* DAT_145a66380;  // the event's value source

void BSTEventSource_UnregisterSink_5(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<InventoryUpdateEvent>::~BSTValueEventSink()
{
    if (DAT_145a66380) {
        BSTEventSource_UnregisterSink_5(DAT_145a66380->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<InventoryUpdateEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<InventoryUpdateEvent>* BSTValueEventSink_scalar_deleting_destructor_5(BSTValueEventSink<InventoryUpdateEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<InventoryUpdateEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140ac9a00

// @f4 0x140ac9a80
// BSTValueEventSink<PlayerCommandTypeEvent>::`scalar deleting destructor'
namespace f4m_140ac9a90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (PlayerCommandTypeEvent): the event; its value is four bytes.
class PlayerCommandTypeEvent {
public:
    uint32_t value;
};

extern BSTValueEventSourceSingleton<PlayerCommandTypeEvent>* DAT_145a66370;  // the event's value source

void BSTEventSource_UnregisterSink_6(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<PlayerCommandTypeEvent>::~BSTValueEventSink()
{
    if (DAT_145a66370) {
        BSTEventSource_UnregisterSink_6(DAT_145a66370->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<PlayerCommandTypeEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<PlayerCommandTypeEvent>* BSTValueEventSink_scalar_deleting_destructor_6(BSTValueEventSink<PlayerCommandTypeEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<PlayerCommandTypeEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140ac9a90

// @f4 0x140ac9b10
// BSTValueEventSink<QuickContainerStateRequiresUpdate>::`scalar deleting destructor'
namespace f4m_140ac9b20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (QuickContainerStateRequiresUpdate): the event; its value is one byte.
class QuickContainerStateRequiresUpdate {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<QuickContainerStateRequiresUpdate>* DAT_145a65b10;  // the event's value source

void BSTEventSource_UnregisterSink_7(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<QuickContainerStateRequiresUpdate>::~BSTValueEventSink()
{
    if (DAT_145a65b10) {
        BSTEventSource_UnregisterSink_7(DAT_145a65b10->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<QuickContainerStateRequiresUpdate>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<QuickContainerStateRequiresUpdate>* BSTValueEventSink_scalar_deleting_destructor_7(BSTValueEventSink<QuickContainerStateRequiresUpdate>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<QuickContainerStateRequiresUpdate>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140ac9b20

// @f4 0x140ac9ba0
// BSTValueEventSink<RolloverSuppressedEvent>::`scalar deleting destructor'
namespace f4m_140ac9bb0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (RolloverSuppressedEvent): the event; its value is one byte.
class RolloverSuppressedEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<RolloverSuppressedEvent>* DAT_145a65b38;  // the event's value source

void BSTEventSource_UnregisterSink_8(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<RolloverSuppressedEvent>::~BSTValueEventSink()
{
    if (DAT_145a65b38) {
        BSTEventSource_UnregisterSink_8(DAT_145a65b38->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<RolloverSuppressedEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<RolloverSuppressedEvent>* BSTValueEventSink_scalar_deleting_destructor_8(BSTValueEventSink<RolloverSuppressedEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<RolloverSuppressedEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140ac9bb0

// @f4 0x140aca120
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >::`scalar deleting destructor'
namespace f4m_140aca130 {
extern void* DAT_145a66388;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_8(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventInventoryUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventInventoryUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_8(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a66388 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aca130

// @f4 0x140aca190
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >::`scalar deleting destructor'
namespace f4m_140aca1a0 {
extern void* DAT_145a66348;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_9(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventPlayerCommandTypeEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventPlayerCommandTypeEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_9(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a66348 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aca1a0

// @f4 0x140aca200
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >::`scalar deleting destructor'
namespace f4m_140aca210 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >::`scalar deleting destructor'  // src: PDB 1.10.155

extern const void* DAT_142c4b900[];        // vftable restored on this source
extern void* DAT_145a66390;                // singleton instance pointer
extern unsigned char DAT_1438cc980[];      // MemoryManager allocation buffer
extern unsigned DAT_1438cce00;             // MemoryManager init fence

void __fastcall BSTEventSource_dtor_10(void* base);                            // BSTEventSource<...>::~BSTEventSource  // src: PDB 1.10.155
void __fastcall MemoryManager_UpdateInitState(void* buffer, void* fence);             // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void __fastcall MemoryManager_Deallocate(void* buffer, void* ptr, bool zero);    // MemoryManager::Deallocate  // src: PDB 1.10.155

// vftable at offset 0, base subobject at offset 0x10  // src: PDB 1.10.155
struct EventSource_QuickContainerStateRequiresUpdate {
    void* __vftable;
    char pad_0x8[0x8];
};

void* __fastcall BSTGlobalEvent_EventSource_scalar_deleting_destructor_3(EventSource_QuickContainerStateRequiresUpdate* thisPtr, int flags)
{
    BSTEventSource_dtor_10((void*)((uintptr_t)thisPtr + 0x10));
    thisPtr->__vftable = (void*)&DAT_142c4b900;
    DAT_145a66390 = nullptr;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_140aca210

// @f4 0x140aca270
// BSTGlobalEvent::EventSource<InventoryUpdateEvent>::`scalar deleting destructor'
namespace f4m_140aca280 {
extern void* DAT_145a66380;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_11(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfInventoryUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfInventoryUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_11(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a66380 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aca280

// @f4 0x140aca350
// BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>::`scalar deleting destructor'
namespace f4m_140aca360 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a66370;

struct EventSource140aca360 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140aca360* BSTGlobalEvent_EventSource_scalar_deleting_destructor_4(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_13(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140aca360* EventSource140aca360::BSTGlobalEvent_EventSource_scalar_deleting_destructor_4(uint32_t flags)
{
    BSTEventSource_dtor_13(source);
    vftable = DAT_142c4b900;
    DAT_145a66370 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140aca360

// @f4 0x140aca460
// BSTValueEventSink<RolloverSuppressedEvent>::BSTEventValueData::`scalar deleting destructor'
namespace f4m_140aca470 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. A heap object whose only non-trivial member is an optional value with its flag at +0x1.
struct OptionalHolderF1 {
    char unk00[0x1];
    bool present;  // 1
};

// src: reasoned name (the scalar deleting destructor of such an object, written out). Clears the optional's flag
// and returns the memory to the engine heap when bit 0 of flags is set.
OptionalHolderF1* BSTValueEventSink_BSTEventValueData_scalar_deleting_destructor_3(OptionalHolderF1* holder, uint32_t flags)
{
    if (holder->present) {
        holder->present = false;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140aca470

// @f4 0x140aca510
// HUDRolloverModel::`scalar deleting destructor'
namespace f4m_140aca520 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDRolloverModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDRolloverModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDRolloverModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140aca520

// @f4 0x140aca810
// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aca820 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_10(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aca820

// @f4 0x140aca870
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aca880 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_11(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aca880

// @f4 0x140aca8d0
// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aca8e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_12(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aca8e0

// @f4 0x140aca930
// BSTArray<BSTEventSink<InventoryUpdateEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140aca940 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_13(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aca940

// @f4 0x140aca9f0
// BSTArray<BSTEventSink<PlayerCommandTypeEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140acaa00 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_15(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140acaa00

// @f4 0x140acac10
// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140acac20 {
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventInventoryUpdateEvent*));
}
}   // namespace f4m_140acac20

// @f4 0x140acac50
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140acac60 {
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent*));
}
}   // namespace f4m_140acac60

// @f4 0x140acac90
// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140acaca0 {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate*));
}
}   // namespace f4m_140acaca0

// @f4 0x140acacd0
// BSTArray<BSTEventSink<InventoryUpdateEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140acace0 {
struct BSTEventSinkInventoryUpdateEvent;  // BSTEventSink<InventoryUpdateEvent>

// BSTArray<BSTEventSink<InventoryUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInventoryUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInventoryUpdateEvent*));
}
}   // namespace f4m_140acace0

// @f4 0x140acad50
// BSTArray<BSTEventSink<PlayerCommandTypeEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140acad60 {
struct BSTEventSinkPlayerCommandTypeEvent;  // BSTEventSink<PlayerCommandTypeEvent>

// BSTArray<BSTEventSink<PlayerCommandTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerCommandTypeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerCommandTypeEvent*));
}
}   // namespace f4m_140acad60

// @f4 0x140acb360
// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140acb370 {
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb370

// @f4 0x140acb390
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140acb3a0 {
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb3a0

// @f4 0x140acb3c0
// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140acb3d0 {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb3d0

// @f4 0x140acb3f0
// BSTArray<BSTEventSink<InventoryUpdateEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140acb400 {
struct BSTEventSinkInventoryUpdateEvent;  // BSTEventSink<InventoryUpdateEvent>

// BSTArray<BSTEventSink<InventoryUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInventoryUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb400

// @f4 0x140acb450
// BSTArray<BSTEventSink<PlayerCommandTypeEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140acb460 {
struct BSTEventSinkPlayerCommandTypeEvent;  // BSTEventSink<PlayerCommandTypeEvent>

// BSTArray<BSTEventSink<PlayerCommandTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerCommandTypeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140acb460

// @f4 0x140acbb90
// BSTValueEventSink<PlayerCommandTypeEvent>::CopyEventData   bstvalueevent.h:218
namespace f4m_140acbba0 {
enum COMMAND_TYPE {};

template <class T>
class BSTOptional
{
public:
    BSTOptional() throw() : bHasValue(false) {}
    BSTOptional(const BSTOptional& aRhs) throw() : bHasValue(false)
    {
        if (aRhs.bHasValue)
        {
            new (&Value) T(aRhs.Value);
            bHasValue = true;
        }
    }

    T Value;
    bool bHasValue;
};

struct BSAutoLock_140acbba0
{
    explicit BSAutoLock_140acbba0(BSSpinLock* apLock) throw() : pLock(apLock) { pLock->Lock(); }
    ~BSAutoLock_140acbba0() throw()
    {
        if (pLock)
            pLock->Unlock();
    }

    BSSpinLock* pLock;
};

class PlayerCommandTypeEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    class BSTEventValueData
    {
    public:
        BSTOptional<COMMAND_TYPE> OptionalValue;  // 0x00
        bool EventReceived;                         // 0x08
    };

    BSTEventValueData CopyEventData() const;

    BSTEventValueData EventDataStruct;  // 0x08
    mutable BSSpinLock DataLock;        // 0x14
};

// src: PC_PDB_2019 0x140acbba0
template <>
BSTValueEventSink<PlayerCommandTypeEvent>::BSTEventValueData BSTValueEventSink<PlayerCommandTypeEvent>::CopyEventData() const
{
    BSAutoLock_140acbba0 lock(&DataLock);
    return EventDataStruct;
}
}   // namespace f4m_140acbba0

// @f4 0x140acbc10
// BSTValueEventSink<RolloverSuppressedEvent>::CopyEventData   bstvalueevent.h:218
namespace f4m_140acbc20 {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct Holder {
    uint64_t field_00;
    uint8_t first;
    uint8_t flag;
    uint8_t third;
    uint8_t field_0b;
    BSSpinLock lock;
};

struct Pair3 {
    uint8_t first;
    uint8_t second;
    uint8_t third;
};

// Copies the holder's fields into the result under the holder's lock.
Pair3* BSTValueEventSink_CopyEventData_2(Holder* holder, Pair3* result)
{
    AutoLock guard(&holder->lock);
    result->second = 0;
    if (holder->flag != 0) {
        uint8_t* p = &result->first;
        *p = holder->first;
        p[1] = 1;
    }
    result->third = holder->third;
    return result;
}
}   // namespace f4m_140acbc20

// @f4 0x140acc560
// BSTValueEventSink<InventoryUpdateEvent>::GetEventReceived   bstvalueevent.h:256
namespace f4m_140acc570 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a four-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool BSTValueEventSink_GetEventReceived_5(ValueEventSinkFields<uint32_t>* sink, uint32_t mode)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (mode == 1) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace f4m_140acc570

// @f4 0x140acc6e0
// BSTValueEventSink<PlayerCommandTypeEvent>::GetEventReceived   bstvalueevent.h:256
namespace f4m_140acc6f0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a four-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool BSTValueEventSink_GetEventReceived_8(ValueEventSinkFields<uint32_t>* sink, uint32_t mode)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (mode == 1) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace f4m_140acc6f0

// @f4 0x140acc760
// BSTValueEventSink<QuickContainerStateEvent>::GetEventReceived   bstvalueevent.h:256
namespace f4m_140acc770 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a latch byte at +0xc8 under its spin lock at +0xd0.
struct LockedLatch_d0_c8 {
    char unk000[0xc8];
    bool latch;  // C8
    char unk0C9[0x7];
    BSSpinLock lock;  // D0
};

// src: reasoned name (one instance of a template). Under the lock, reads the latch and clears it when the mode is 1;
// returns what it was.
bool BSTValueEventSink_GetEventReceived_9(LockedLatch_d0_c8* owner, int32_t mode)
{
    BSAutoSpinLock locker(&owner->lock);
    bool latched = owner->latch;
    if (mode == 1) {
        owner->latch = false;
    }
    return latched;
}
}   // namespace f4m_140acc770

// @f4 0x140acc7e0
// BSTValueEventSink<QuickContainerStateRequiresUpdate>::GetEventReceived   bstvalueevent.h:256
namespace f4m_140acc7f0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool BSTValueEventSink_GetEventReceived_10(ValueEventSinkFields<uint8_t>* sink, uint32_t mode)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (mode == 1) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace f4m_140acc7f0

// @f4 0x140acc860
// BSTValueEventSink<RolloverSuppressedEvent>::GetEventReceived   bstvalueevent.h:256
namespace f4m_140acc870 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool BSTValueEventSink_GetEventReceived_11(ValueEventSinkFields<uint8_t>* sink, uint32_t mode)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (mode == 1) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace f4m_140acc870

// @f4 0x140acc9f0
// Actor::IsInBleedout   actor.h:1283
namespace f4m_140acca00 {
// True while the life state of the actor is 8 (used by the combat behavior trees).
bool Actor_IsInBleedout(const Actor* actor)
{
    return actor->nLifeState == 8;
}
}   // namespace f4m_140acca00

// @f4 0x140accb60
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140accb70 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent* g_145a66388;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEventSDM::KillSDM()
{
    if (g_145a66388) {
        g_145a66388->~BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent();
        g_145a66388 = nullptr;
    }
}
}   // namespace f4m_140accb70

// @f4 0x140accb90
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140accba0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent* g_145a66348;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEventSDM::KillSDM()
{
    if (g_145a66348) {
        g_145a66348->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent();
        g_145a66348 = nullptr;
    }
}
}   // namespace f4m_140accba0

// @f4 0x140accbc0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140accbd0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate* g_145a66390;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdateSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdateSDM::KillSDM()
{
    if (g_145a66390) {
        g_145a66390->~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate();
        g_145a66390 = nullptr;
    }
}
}   // namespace f4m_140accbd0

// @f4 0x140accbf0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<InventoryUpdateEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140accc00 {
// BSTGlobalEvent::EventSource<InventoryUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceInventoryUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceInventoryUpdateEvent();
};

extern BSTGlobalEvent_EventSourceInventoryUpdateEvent* g_145a66380;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<InventoryUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceInventoryUpdateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceInventoryUpdateEventSDM::KillSDM()
{
    if (g_145a66380) {
        g_145a66380->~BSTGlobalEvent_EventSourceInventoryUpdateEvent();
        g_145a66380 = nullptr;
    }
}
}   // namespace f4m_140accc00

// @f4 0x140accc50
// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140accc60 {
// BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerCommandTypeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerCommandTypeEvent();
};

extern BSTGlobalEvent_EventSourcePlayerCommandTypeEvent* g_145a66370;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerCommandTypeEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerCommandTypeEventSDM::KillSDM()
{
    if (g_145a66370) {
        g_145a66370->~BSTGlobalEvent_EventSourcePlayerCommandTypeEvent();
        g_145a66370 = nullptr;
    }
}
}   // namespace f4m_140accc60

// @f4 0x140accdd0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdate   bstsingleton.h:128
namespace f4m_140accde0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent* g_145a66388;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEventSDMBase::KillSDM()
{
    if (g_145a66388) {
        g_145a66388->~BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent();
        g_145a66388 = nullptr;
    }
}
}   // namespace f4m_140accde0

// @f4 0x140acce00
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommand   bstsingleton.h:128
namespace f4m_140acce10 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent* g_145a66348;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEventSDMBase::KillSDM()
{
    if (g_145a66348) {
        g_145a66348->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent();
        g_145a66348 = nullptr;
    }
}
}   // namespace f4m_140acce10

// @f4 0x140acce30
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<Qu   bstsingleton.h:128
namespace f4m_140acce40 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate* g_145a66390;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdateSDMBase::KillSDM()
{
    if (g_145a66390) {
        g_145a66390->~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate();
        g_145a66390 = nullptr;
    }
}
}   // namespace f4m_140acce40

// @f4 0x140acce60
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<InventoryUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<InventoryUpdateEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140acce70 {
// BSTGlobalEvent::EventSource<InventoryUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceInventoryUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceInventoryUpdateEvent();
};

extern BSTGlobalEvent_EventSourceInventoryUpdateEvent* g_145a66380;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<InventoryUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<InventoryUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceInventoryUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceInventoryUpdateEventSDMBase::KillSDM()
{
    if (g_145a66380) {
        g_145a66380->~BSTGlobalEvent_EventSourceInventoryUpdateEvent();
        g_145a66380 = nullptr;
    }
}
}   // namespace f4m_140acce70

// @f4 0x140accec0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140acced0 {
extern unsigned __int64 DAT_145a66370;

// The shared instance of the event source singleton; slot 0 of its vtable is the
// destructor, which takes the delete flag as its second argument.  // src: PDB 1.10.155
struct SDMInstance
{
    virtual void Destroy(int deleteFlag);
};

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent> > > >::KillSDM  // src: PDB 1.10.155
void BSTSingletonSDMBase_KillSDM()
{
    SDMInstance* instance = (SDMInstance*)DAT_145a66370;
    if (instance)
    {
        instance->Destroy(0);
        DAT_145a66370 = 0;
    }
}
}   // namespace f4m_140acced0

// @f4 0x140acd040
// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140acd050 {
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventInventoryUpdateEvent*));
}
}   // namespace f4m_140acd050

// @f4 0x140acd070
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140acd080 {
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent*));
}
}   // namespace f4m_140acd080

// @f4 0x140acd0a0
// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140acd0b0 {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate*));
}
}   // namespace f4m_140acd0b0

// @f4 0x140acd0d0
// BSTArray<BSTEventSink<InventoryUpdateEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140acd0e0 {
struct BSTEventSinkInventoryUpdateEvent;  // BSTEventSink<InventoryUpdateEvent>

// BSTArray<BSTEventSink<InventoryUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInventoryUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkInventoryUpdateEvent*));
}
}   // namespace f4m_140acd0e0

// @f4 0x140acd130
// BSTArray<BSTEventSink<PlayerCommandTypeEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140acd140 {
struct BSTEventSinkPlayerCommandTypeEvent;  // BSTEventSink<PlayerCommandTypeEvent>

// BSTArray<BSTEventSink<PlayerCommandTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerCommandTypeEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPlayerCommandTypeEvent*));
}
}   // namespace f4m_140acd140

// @f4 0x140ace360
// BSTEventSource<BSTValueRequestEvent<InventoryUpdateEvent> >::Notify   bstevent.h:207
namespace f4m_140ace370 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ace370Functor {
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
        Unknown140ace370Functor functor;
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

class UnknownEvent140ace370;
class Unknown140ace370;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ace370 {
public:
    virtual ~UnknownSink140ace370();
    virtual int ProcessEvent(const UnknownEvent140ace370* event, Unknown140ace370* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ace370 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ace370*> sinks;
    BSTArray<UnknownSink140ace370*> pendingRegisters;
    BSTArray<UnknownSink140ace370*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_8(const UnknownEvent140ace370* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ace370::BSTEventSource_Notify_8(const UnknownEvent140ace370* event)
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
}   // namespace f4m_140ace370

// @f4 0x140ace660
// BSTEventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >::Notify   bstevent.h:207
namespace f4m_140ace670 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ace670Functor {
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
        Unknown140ace670Functor functor;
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

class UnknownEvent140ace670;
class Unknown140ace670;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ace670 {
public:
    virtual ~UnknownSink140ace670();
    virtual int ProcessEvent(const UnknownEvent140ace670* event, Unknown140ace670* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ace670 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ace670*> sinks;
    BSTArray<UnknownSink140ace670*> pendingRegisters;
    BSTArray<UnknownSink140ace670*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_9(const UnknownEvent140ace670* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ace670::BSTEventSource_Notify_9(const UnknownEvent140ace670* event)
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
}   // namespace f4m_140ace670

// @f4 0x140ace960
// BSTEventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >::Notify   bstevent.h:207
namespace f4m_140ace970 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ace970Functor {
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
        Unknown140ace970Functor functor;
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

class UnknownEvent140ace970;
class Unknown140ace970;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ace970 {
public:
    virtual ~UnknownSink140ace970();
    virtual int ProcessEvent(const UnknownEvent140ace970* event, Unknown140ace970* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ace970 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ace970*> sinks;
    BSTArray<UnknownSink140ace970*> pendingRegisters;
    BSTArray<UnknownSink140ace970*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_10(const UnknownEvent140ace970* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ace970::BSTEventSource_Notify_10(const UnknownEvent140ace970* event)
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
}   // namespace f4m_140ace970

// @f4 0x140acec60
// BSTEventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >::Notify   bstevent.h:207
namespace f4m_140acec70 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140acec70Functor {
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
        Unknown140acec70Functor functor;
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

class UnknownEvent140acec70;
class Unknown140acec70;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140acec70 {
public:
    virtual ~UnknownSink140acec70();
    virtual int ProcessEvent(const UnknownEvent140acec70* event, Unknown140acec70* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140acec70 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140acec70*> sinks;
    BSTArray<UnknownSink140acec70*> pendingRegisters;
    BSTArray<UnknownSink140acec70*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_11(const UnknownEvent140acec70* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140acec70::BSTEventSource_Notify_11(const UnknownEvent140acec70* event)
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
}   // namespace f4m_140acec70

// @f4 0x140acfff0
// BSTValueEventSink<InventoryUpdateEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140ad0000 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name. A four-byte event value with its own assignment (an object handle, copied through its
// assignment operator).
class HandleEventValue {
public:
    HandleEventValue& operator=(const HandleEventValue& other)
    {
        handle = other.handle;
        return *this;
    }

    uint32_t handle;
};

// src: reasoned name (BSTValueEventSink<InventoryUpdateEvent>, called from its ProcessEvent at 0x140ad02c0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived_4(ValueEventSinkFields<HandleEventValue>* sink, const OptionalEventValue<HandleEventValue>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140ad0000

// @f4 0x140ad0090
// BSTValueEventSink<PlayerCommandTypeEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140ad00a0 {
struct SpinLock
{
    long owner;
    volatile long count;
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinLimit);

struct ScopedLock
{
    SpinLock* lock;

    void Enter(SpinLock* source)
    {
        lock = source;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long previous = lock->count;
            const long remaining = previous - 1;
            if (!remaining)
            {
                lock->owner = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->count, remaining, previous);
            }
            else
            {
                _InterlockedDecrement(&lock->count);
            }
        }
    }
};

struct OptionalSelection
{
    uint32_t selectionId;
    bool engaged;

    void Assign(const OptionalSelection& source)
    {
        if (&source == this)
            return;
        if (source.engaged)
        {
            if (engaged)
                selectionId = source.selectionId;
            else
            {
                selectionId = source.selectionId;
                engaged = true;
            }
        }
        else if (engaged)
        {
            engaged = false;
        }
    }
};

struct SelectionState
{
    const void* dispatch;
    OptionalSelection selection;
    bool updated;
    SpinLock lock;

    void BSTValueEventSink_OnEventReceived_5(const OptionalSelection& source);
};

void SelectionState::BSTValueEventSink_OnEventReceived_5(const OptionalSelection& source)
{
    ScopedLock guard;
    guard.Enter(&lock);
    selection.Assign(source);
    updated = true;
    guard.Leave();
}
}   // namespace f4m_140ad00a0

// @f4 0x140ad0130
// BSTValueEventSink<QuickContainerStateRequiresUpdate>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140ad0140 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (QuickContainerStateRequiresUpdate): the event; its value is one byte.
class QuickContainerStateRequiresUpdate {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<QuickContainerStateRequiresUpdate>, called from its ProcessEvent at 0x140ad02e0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived_6(ValueEventSinkFields<QuickContainerStateRequiresUpdate>* sink, const OptionalEventValue<QuickContainerStateRequiresUpdate>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140ad0140

// @f4 0x140ad01d0
// BSTValueEventSink<RolloverSuppressedEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140ad01e0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (RolloverSuppressedEvent): the event; its value is one byte.
class RolloverSuppressedEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<RolloverSuppressedEvent>, called from its ProcessEvent at 0x140ad02f0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived_7(ValueEventSinkFields<RolloverSuppressedEvent>* sink, const OptionalEventValue<RolloverSuppressedEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140ad01e0

// @f4 0x140ad02b0
// BSTValueEventSink<InventoryUpdateEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140ad02c0 {
void BSTValueEventSink_OnEventReceived_4();

int BSTValueEventSink_ProcessEvent_5()
{
    BSTValueEventSink_OnEventReceived_4();
    return 0;
}
}   // namespace f4m_140ad02c0

// @f4 0x140ad02c0
// BSTValueEventSink<PlayerCommandTypeEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140ad02d0 {
void BSTValueEventSink_OnEventReceived_5();

int BSTValueEventSink_ProcessEvent_6()
{
    BSTValueEventSink_OnEventReceived_5();
    return 0;
}
}   // namespace f4m_140ad02d0

// @f4 0x140ad02d0
// BSTValueEventSink<QuickContainerStateRequiresUpdate>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140ad02e0 {
void BSTValueEventSink_OnEventReceived_6();

int BSTValueEventSink_ProcessEvent_7()
{
    BSTValueEventSink_OnEventReceived_6();
    return 0;
}
}   // namespace f4m_140ad02e0

// @f4 0x140ad02e0
// BSTValueEventSink<RolloverSuppressedEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140ad02f0 {
void BSTValueEventSink_OnEventReceived_7();

int BSTValueEventSink_ProcessEvent_8()
{
    BSTValueEventSink_OnEventReceived_7();
    return 0;
}
}   // namespace f4m_140ad02f0

// @f4 0x140ad0820
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140ad0830 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class InventoryUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_13(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent > >* g_145a66388;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_13(this);
    if (g_145a66388) {
        g_145a66388->~EventSource();
        g_145a66388 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140ad0830

// @f4 0x140ad0860
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140ad0870 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class PlayerCommandTypeEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_13(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent > >* g_145a66348;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_13(this);
    if (g_145a66348) {
        g_145a66348->~EventSource();
        g_145a66348 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140ad0870

// @f4 0x140ad08a0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140ad08b0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class QuickContainerStateRequiresUpdate;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_13(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate > >* g_145a66390;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_13(this);
    if (g_145a66390) {
        g_145a66390->~EventSource();
        g_145a66390 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140ad08b0

// @f4 0x140ad08e0
// BSTGlobalEvent::EventSource<InventoryUpdateEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140ad08f0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class InventoryUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_13(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<InventoryUpdateEvent >* g_145a66380;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<InventoryUpdateEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_13(this);
    if (g_145a66380) {
        g_145a66380->~EventSource();
        g_145a66380 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140ad08f0

// @f4 0x140ad0960
// BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140ad0970 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class PlayerCommandTypeEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_13(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PlayerCommandTypeEvent >* g_145a66370;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerCommandTypeEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_13(this);
    if (g_145a66370) {
        g_145a66370->~EventSource();
        g_145a66370 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140ad0970

// @f4 0x140ad1170
// UserEvents::QSecondaryActivate   usereventdefines.h:199
namespace f4m_140ad1180 {
extern int DAT_145a66328;
extern unsigned char DAT_145a66320[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSecondaryActivate_2_destroy_SecondaryActivateStr();

void* UserEvents_QSecondaryActivate()
{
    if ((DAT_145a66328 & 1) == 0)
    {
        DAT_145a66328 = DAT_145a66328 | 1;
        BSFixedString_ctor(DAT_145a66320, "SecondaryActivate");
        atexit_f(QSecondaryActivate_2_destroy_SecondaryActivateStr);
    }
    return DAT_145a66320;
}
}   // namespace f4m_140ad1180

// @f4 0x140ad11d0
// UserEvents::QSpecialActivate   usereventdefines.h:203
namespace f4m_140ad11e0 {
extern int DAT_145a66338;
extern unsigned char DAT_145a66330[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSpecialActivate_2_destroy_SpecialActivateStr();

void* UserEvents_QSpecialActivate()
{
    if ((DAT_145a66338 & 1) == 0)
    {
        DAT_145a66338 = DAT_145a66338 | 1;
        BSFixedString_ctor(DAT_145a66330, "SpecialActivate");
        atexit_f(QSpecialActivate_2_destroy_SpecialActivateStr);
    }
    return DAT_145a66330;
}
}   // namespace f4m_140ad11e0

// @f4 0x140ad1230
// ActorValue::QTELEKINESIS   actorvalue.h:267
namespace f4m_140ad1240 {
// src: reasoned name. What the getter returns: a record whose word at +0x258 is wanted.
struct GotRecord258 {
    char unk00[0x258];
    void* field;  // 258
};

GotRecord258* BSTSingletonImplicit_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x258 of the source's record.
void* ActorValue_QTELEKINESIS(void* source)
{
    return BSTSingletonImplicit_QInstance(source)->field;
}
}   // namespace f4m_140ad1240

// @f4 0x140ad2300
// BSTEventSource<InventoryUpdateEvent>::RegisterSink   bstevent.h:131
namespace f4m_140ad2310 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_2(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140ad2310

// @f4 0x140ad24b0
// BSTEventSource<PlayerCommandTypeEvent>::RegisterSink   bstevent.h:131
namespace f4m_140ad24c0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink_6(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink_6(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ad24c0

// @f4 0x140ad2660
// BSTEventSource<QuickContainerStateRequiresUpdate>::RegisterSink   bstevent.h:131
namespace f4m_140ad2670 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_7(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140ad2670

// @f4 0x140ad2810
// BSTEventSource<RolloverSuppressedEvent>::RegisterSink   bstevent.h:131
namespace f4m_140ad2820 {
extern const unsigned char DAT_142c4a948[];

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);  // BSSpinLock::Lock  // src: PDB 1.10.155

struct BSTEventSink  // src: PDB 1.10.155
{
    virtual ~BSTEventSink() throw();
    virtual uint32_t ProcessEvent(const void* arEvent, void* arSource);
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase  // src: PDB 1.10.155
{
    uint32_t Find(const T& item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < this->size && index == 0xFFFFFFFF; ++i) {
            if (((const T*)this->data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void QRemove(uint32_t index)
    {
        uint32_t count = 1;
        uint32_t tail = this->size - index - 1;
        if (tail < count) {
            count = tail;
        }
        this->MoveItems(this->data, index, this->size - count, count, sizeof(T));
        --this->size;
    }
};

struct BSTEventSource  // src: PDB 1.10.155
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;
};

struct AllocatorFunctorStorage
{
    const void* vftable;
    void* allocator;
};

// BSTEventSource<RolloverSuppressedEvent>::RegisterSink  // src: PDB 1.10.155
void BSTEventSource_RegisterSink_8(BSTEventSource* this_, BSTEventSink* pSink)
{
    if (pSink == nullptr)
        return;

    BSSpinLock_Lock(&this_->mLock, nullptr);

    BSTArray<BSTEventSink*>* target;
    if (this_->cNotifying > 0) {
        target = &this_->pPendingRegistersA;
        if (target->Find(pSink) == 0xFFFFFFFF) {
            AllocatorFunctorStorage functor;
            functor.vftable = DAT_142c4a948;
            functor.allocator = target;
            uint32_t index = target->AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                target->capacity, 8);
            if (index != 0xFFFFFFFF) {
                BSTEventSink** dest = (BSTEventSink**)target->data + index;
                if (dest)
                    *dest = pSink;
            }
        }
    } else {
        target = &this_->pSinksA;
        if (target->Find(pSink) == 0xFFFFFFFF) {
            AllocatorFunctorStorage functor;
            functor.vftable = DAT_142c4a948;
            functor.allocator = target;
            uint32_t index = target->AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                target->capacity, 8);
            if (index != 0xFFFFFFFF) {
                BSTEventSink** dest = (BSTEventSink**)target->data + index;
                if (dest)
                    *dest = pSink;
            }
        }
    }

    uint32_t unregIndex = this_->pPendingUnregistersA.Find(pSink);
    if (unregIndex != 0xFFFFFFFF) {
        this_->pPendingUnregistersA.QRemove(unregIndex);
    }

    long lockCount = this_->mLock.lockCount;
    if (lockCount - 1 == 0) {
        this_->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&this_->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&this_->mLock.lockCount);
    }
}
}   // namespace f4m_140ad2820

// @f4 0x140ad2c60
// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140ad2c70 {
void BSTArray_RemoveFast_8(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ad2c70

// @f4 0x140ad2cc0
// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140ad2cd0 {
void BSTArray_RemoveFast_9(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ad2cd0

// @f4 0x140ad2d20
// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140ad2d30 {
void BSTArray_RemoveFast_10(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ad2d30

// @f4 0x140ad2d80
// BSTArray<BSTEventSink<InventoryUpdateEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140ad2d90 {
void BSTArray_RemoveFast_11(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ad2d90

// @f4 0x140ad2e40
// BSTArray<BSTEventSink<PlayerCommandTypeEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140ad2e50 {
void BSTArray_RemoveFast_13(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140ad2e50

// @f4 0x140ad33e0
// BSTOptional<ShowRolloverParameters>::SetValueIfDifferent   bstoptional.h:275
namespace f4m_140ad33f0 {
// BSTOptional_SetValueIfDifferent: 173 bytes.
// Real name (PC_PDB_2019): BSTOptional<ShowRolloverParameters>::SetValueIfDifferent
// Declaration: bool BSTOptional<ShowRolloverParameters>::SetValueIfDifferent(ShowRolloverParameters const& arValue)
// Decorated: ?SetValueIfDifferent@?$BSTOptional@VShowRolloverParameters@@@@QEAA_NAEBVShowRolloverParameters@@@Z
// Original source file: Game/Interface/HUD/HUDRolloverModel.cpp
// Tag it: // src: PC_PDB_2019 0x140ad33f0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x140ad33f0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 (BSFixedString: a pooled string, equal when the pool entries are the same)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

    const char* pData;
};

namespace UserEvents {
// src: PC_PDB_2019 (UserEvents::INPUT_CONTEXT_ID)
enum INPUT_CONTEXT_ID
{
};
}

// src: PC_PDB_2019 (ShowRolloverParameters)
class ShowRolloverParameters
{
public:
    ShowRolloverParameters(const ShowRolloverParameters& arOther) throw();
    ShowRolloverParameters& operator=(const ShowRolloverParameters& arOther) throw();

    bool operator==(const ShowRolloverParameters& arOther) const
    {
        return ActivateButtonEnabled == arOther.ActivateButtonEnabled
            && SecondaryButtonEnabled == arOther.SecondaryButtonEnabled
            && Holotape == arOther.Holotape
            && Legendary == arOther.Legendary
            && TaggedForSearch == arOther.TaggedForSearch
            && RolloverNoun == arOther.RolloverNoun
            && ActivateButtonText == arOther.ActivateButtonText
            && ActivateButtonTextSecondary == arOther.ActivateButtonTextSecondary
            && InputContextOverride == arOther.InputContextOverride;
    }

    BSFixedString RolloverNoun;                         // 00
    BSFixedString ActivateButtonText;                   // 08
    BSFixedString ActivateButtonTextSecondary;          // 10
    bool ActivateButtonEnabled;                         // 18
    bool SecondaryButtonEnabled;                        // 19
    bool Holotape;                                      // 1a
    bool Legendary;                                     // 1b
    bool TaggedForSearch;                               // 1c
    UserEvents::INPUT_CONTEXT_ID InputContextOverride;  // 20
};

// src: PC_PDB_2019 0x140ad33f0
template <class T>
class BSTOptional
{
public:
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    bool SetValueIfDifferent(const T& arValue);
    bool operator==(const T& arValue) const { return hasValue && Value() == arValue; }


    union
    {
        double dAlign;
        char Buffer[sizeof(T)];
    } AlignedBuffer;        // 00
    bool hasValue;          // 28
};

template <class T>
bool BSTOptional<T>::SetValueIfDifferent(const T& arValue)
{
    const bool bDifferent = !(*this == arValue);
    if (bDifferent) {
        if (hasValue) {
            Value() = arValue;
        } else {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }
    return bDifferent;
}

template bool BSTOptional<ShowRolloverParameters>::SetValueIfDifferent(const ShowRolloverParameters&);
}   // namespace f4m_140ad33f0

// @f4 0x140ad4620
// BSTEventSource<InventoryUpdateEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140ad4630 {
class BSTEventSink;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    BSTEventSink** GetData() const { return static_cast<BSTEventSink**>(data); }

    uint32_t GetItemIndex(BSTEventSink* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
            if (GetData()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void PushBack(BSTEventSink* item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(BSTEventSink*));
        if (index != 0xFFFFFFFF) {
            new (GetData() + index) BSTEventSink*(item);
        }
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t remaining = size - index - count;
        uint32_t moved = remaining < count ? remaining : count;
        MoveItems(data, index, size - moved, moved, sizeof(BSTEventSink*));
        size -= count;
    }

    void BSTArray_RemoveFast_11(uint32_t index, uint32_t count);
};

struct EventSource {
    BSSpinLock lock;                // 00
    SinkArray sinks;                // 08
    SinkArray pendingRegisters;     // 20
    SinkArray pendingUnregisters;   // 38
    uint8_t notifying;              // 50

    void Unlock()
    {
        lock.Unlock();
    }

    void BSTEventSource_UnregisterSink_5(BSTEventSink* sink);
};

// Removes a sink: deferred while events are being sent, at once otherwise; a pending registration is dropped.
void EventSource::BSTEventSource_UnregisterSink_5(BSTEventSink* sink)
{
    if (!sink) {
        return;
    }
    BSSpinLock_Lock(&lock, 0);
    if (notifying > 0) {
        if (pendingUnregisters.GetItemIndex(sink) == 0xFFFFFFFF) {
            pendingUnregisters.PushBack(sink);
        }
    } else {
        uint32_t index = sinks.GetItemIndex(sink);
        if (index != 0xFFFFFFFF) {
            sinks.BSTArray_RemoveFast_11(index, 1);
        }
    }
    uint32_t pending = pendingRegisters.GetItemIndex(sink);
    if (pending != 0xFFFFFFFF) {
        pendingRegisters.RemoveFast(pending, 1);
    }
    Unlock();
}
}   // namespace f4m_140ad4630

// @f4 0x140ad47c0
// BSTEventSource<PlayerCommandTypeEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140ad47d0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_13(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_6(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_6(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_13(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ad47d0

// @f4 0x140ad4960
// BSTEventSource<QuickContainerStateRequiresUpdate>::UnregisterSink   bstevent.h:166
namespace f4m_140ad4970 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_21(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_7(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_7(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_21(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ad4970

// @f4 0x140ad4b00
// BSTEventSource<RolloverSuppressedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140ad4b10 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_22(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_UnregisterSink_8(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_8(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_22(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ad4b10

// @f4 0x142a814c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a814d0 {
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
}   // namespace f4m_142a814d0

// @f4 0x142a814f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a81500 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a81500

// @f4 0x142a81500
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a81510 {
// A 3x4 orientation transform stored as three rows of four floats.
struct Transform {
    float r0c0, r0c1, r0c2, r0c3;
    float r1c0, r1c1, r1c2, r1c3;
    float r2c0, r2c1, r2c2, r2c3;
};

extern "C" {
extern Transform Render_Matrix3x4_Identity;
}

// Reset the transform to the identity orientation.  // src: RTTI of the global transform object
void init_Identity()
{
    uint64_t z = 0;
    *(uint64_t*)&Render_Matrix3x4_Identity.r0c0 = z;
    *(uint64_t*)&Render_Matrix3x4_Identity.r1c0 = z;
    *(uint64_t*)&Render_Matrix3x4_Identity.r2c2 = z;
    Render_Matrix3x4_Identity.r0c0 = 1.0f;
    Render_Matrix3x4_Identity.r1c1 = 1.0f;
    Render_Matrix3x4_Identity.r2c2 = 1.0f;
    *(uint64_t*)&Render_Matrix3x4_Identity.r0c2 = z;
    *(uint64_t*)&Render_Matrix3x4_Identity.r1c2 = z;
    *(uint64_t*)&Render_Matrix3x4_Identity.r2c0 = z;
}
}   // namespace f4m_142a81510

// @f4 0x142a81580
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a81590 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_4;

void init_MaxKeyValue_4()
{
    atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a81590

// @f4 0x142a81590
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a815a0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_5;

void init_MaxKeyValue_5()
{
    atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a815a0

// @f4 0x142a815a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a815b0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_6;

void init_MaxKeyValue_6()
{
    atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a815b0

// @f4 0x142a815f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a81600 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a81600

// @f4 0x142a81600
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a81610 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a81610

// @f4 0x142a81620
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a81630 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a81630

// @f4 0x142a81640
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a81650 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a81650

// @f4 0x142a81660
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a81670 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a81670

// @f4 0x142a81680
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a81690 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a81690

// @f4 0x142a816a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a816b0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a66314;
extern float DAT_145a66318;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a66314 = fBS2HkScaleSC_f;
    DAT_145a66318 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a816b0

// @f4 0x142a816d0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a816e0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a66304;
extern float DAT_145a66308;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a66304 = fHk2BSScaleSC;
    DAT_145a66308 = fHk2BSScaleSC;
}
}   // namespace f4m_142a816e0

// @f4 0x142bcaff0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcb000 {
class BSHandleRefObject
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();

    volatile long refCount;
};

struct HandleTableEntry
{
    BSHandleRefObject* object;
    uint64_t handleData;
};

extern HandleTableEntry DAT_1438cd038[0x200000];

// src: reasoned name (exit-time destructor: releases every object reference in the handle table, back to front)
void ReleaseHandleTableReferences()
{
    int i = 0x1fffff;
    HandleTableEntry* entry = &DAT_1438cd038[0x200000];
    for (; i >= 0; --i) {
        --entry;
        BSHandleRefObject* object = entry->object;
        if (object) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bcb000

// @f4 0x142bcb080
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bcb090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bcb090

// @f4 0x142bcb090
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcb0a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bcb0a0

// @f4 0x142bcb0a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bcb0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bcb0b0

// @f4 0x142bcb0b0
// `UserEvents::QSecondaryActivate'::`2'::`dynamic atexit destructor for 'SecondaryActivateStr''
namespace f4m_142bcb0c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66320;
void BSFixedString_dtor(void *object);

void QSecondaryActivate_2_destroy_SecondaryActivateStr() { BSFixedString_dtor(&DAT_145a66320); }
}   // namespace f4m_142bcb0c0

// @f4 0x142bcb0c0
// `UserEvents::QSpecialActivate'::`2'::`dynamic atexit destructor for 'SpecialActivateStr''
namespace f4m_142bcb0d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a66330;
void BSFixedString_dtor(void *object);

void QSpecialActivate_2_destroy_SpecialActivateStr() { BSFixedString_dtor(&DAT_145a66330); }
}   // namespace f4m_142bcb0d0
