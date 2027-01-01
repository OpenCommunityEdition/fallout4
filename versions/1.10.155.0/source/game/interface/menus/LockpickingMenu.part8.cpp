#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x14129c040
// LocksPicked::RegisterSink   lockpickingmenu.cpp:110
namespace f4m_14129c050 {
struct Object;
struct Owner;
Owner* LocksPicked_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocksPicked_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(LocksPicked_QEventSource(object), object);
}
}   // namespace f4m_14129c050

// @f4 0x14129c070
// LocksPicked::UnregisterSink   lockpickingmenu.cpp:115
namespace f4m_14129c080 {
struct Object;
struct Owner;
Owner* LocksPicked_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocksPicked_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(LocksPicked_QEventSource(object), object);
}
}   // namespace f4m_14129c080

// @f4 0x14129c590
// LockpickingMenu::~LockpickingMenu   lockpickingmenu.cpp:237
namespace f4m_14129c5a0 {
extern "C" {
extern const unsigned char DAT_142d8a5b8[];
extern const unsigned char DAT_142d8a668[];
extern struct EntryDB* DAT_1458cd0a0;
extern void* DAT_1458d0ac8;
extern void* LockpickingMenu_pLockTarget_S;
extern struct ImageSpaceManager* ImageSpaceManager_pInstance;
}

struct ReleaseBucket
{
    void* entries[3];
};

struct EntryDB
{
    char pad0[0x88700];
    ReleaseBucket ReleaseQueueBuckets[512];
    volatile unsigned int uiStep;
};

struct ImageSpaceManager
{
    char pad0[0x1b0];
    int ForceNoBokehDepthOfField;
};

struct NiObjectVftable
{
    void (*destructor)(void*);
    void (*deleteThis)(void*);
};

struct NiRefObject
{
    NiObjectVftable* vftable;
    volatile long refCount;
};

struct LockpickingMenu
{
    const void* primaryVftable;
    char pad008[8];
    const void* inputVftable;
    char pad018[0x168 - 0x18];
    void* hLockModelEntry;
    void* hPickModelEntry;
    NiRefObject* spLockRoot;
    char pad180[0x1b6 - 0x180];
    bool VATSWasEnabled;
    bool VATSDepthTestMask;
    char pad1b8[8];

    ~LockpickingMenu();  // src: PC_PDB_2019 0x14129c5a0
};

extern "C" {
void LockpickingMenu_CleanupMenu(LockpickingMenu* self);
const char* InterfaceStrings_QVignetteMenu();
void UIMessageQueue_AddMessage(void* queue, const char* message, int messageType);
void VatsEffectControl_Enable(bool enable, bool depthMask);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
void BSResource_EntryQueue_Push(void* bucket, void* entry);
void GameMenuBase_dtor(LockpickingMenu* self);
}

LockpickingMenu::~LockpickingMenu()
{
    this->primaryVftable = DAT_142d8a5b8;
    this->inputVftable = DAT_142d8a668;

    NiRefObject* lockRoot = this->spLockRoot;
    if (lockRoot != nullptr)
    {
        this->spLockRoot = nullptr;
        unsigned int newRefCount = _InterlockedDecrement(&lockRoot->refCount);
        if (newRefCount == 0)
            lockRoot->vftable->deleteThis(lockRoot);
    }

    LockpickingMenu_CleanupMenu(this);
    LockpickingMenu_pLockTarget_S = nullptr;

    void* queue = DAT_1458d0ac8;
    const char* vignette = InterfaceStrings_QVignetteMenu();
    UIMessageQueue_AddMessage(queue, vignette, 3);

    --ImageSpaceManager_pInstance->ForceNoBokehDepthOfField;

    if (this->VATSWasEnabled)
        VatsEffectControl_Enable(false, this->VATSDepthTestMask);

    NiRefObject* remainingRoot = this->spLockRoot;
    if (remainingRoot != nullptr)
    {
        unsigned int remainingRefCount = _InterlockedDecrement(&remainingRoot->refCount);
        if (remainingRefCount == 0)
            remainingRoot->vftable->deleteThis(remainingRoot);
    }

    void* pickEntry = this->hPickModelEntry;
    if (pickEntry != nullptr)
    {
        EntryDB* entryDb = DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pickEntry))
        {
            unsigned int bucketIndex = entryDb->uiStep + 511;
            bucketIndex &= 0x1ff;
            BSResource_EntryQueue_Push(&entryDb->ReleaseQueueBuckets[bucketIndex], pickEntry);
        }
    }

    void* lockEntry = this->hLockModelEntry;
    if (lockEntry != nullptr)
    {
        EntryDB* entryDb = DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(lockEntry))
        {
            unsigned int bucketIndex = entryDb->uiStep + 511;
            bucketIndex &= 0x1ff;
            BSResource_EntryQueue_Push(&entryDb->ReleaseQueueBuckets[bucketIndex], lockEntry);
        }
    }

    GameMenuBase_dtor(this);
}
}   // namespace f4m_14129c5a0

// @f4 0x14129c6f0
// LockpickingMenu::ProcessMessage   lockpickingmenu.cpp:255
namespace f4m_14129c700 {
extern __declspec(thread) uint32_t etMemContextS;

struct LockMenuMessage_14129c700 {
    char unknown[0x10];
    uint32_t type;
};

struct ScopedLockMenuMemory_14129c700 {
    uint32_t previous;

    ScopedLockMenuMemory_14129c700() throw() : previous(etMemContextS)
    {
        etMemContextS = 0x42;
    }

    ~ScopedLockMenuMemory_14129c700() throw()
    {
        etMemContextS = previous;
    }
};

struct LockpickingMenu {
    int LockpickingMenu_ProcessMessage(LockMenuMessage_14129c700* message);
};

void LockpickingMenu_CreateSweetSpot(LockpickingMenu* menu) throw();
int IMenu_ProcessMessage(LockpickingMenu* menu, LockMenuMessage_14129c700* message) throw();

int LockpickingMenu::LockpickingMenu_ProcessMessage(LockMenuMessage_14129c700* message)
{
    ScopedLockMenuMemory_14129c700 memory;
    switch (message->type) {
    case 1:
        LockpickingMenu_CreateSweetSpot(this);
        return 0;
    default:
        return IMenu_ProcessMessage(this, message);
    }
}
}   // namespace f4m_14129c700

// @f4 0x14129c8e0
// LockpickingMenu::ShouldHandleEvent   lockpickingmenu.cpp:968
namespace f4m_14129c8f0 {
// src: RTTI (LockpickingMenu : IMenu : SWFToCodeFunctionHandler, BSInputEventUser; this is BSInputEventUser slot 1)
// and modding community (BSInputEventUser slot 1 = ShouldHandleEvent). The lock-picking menu takes input only while
// its menu flag 0x80000 is set, the menu passes IMenu_IsMenuDisplayEnabled, the pick is ready and neither break nor exit is pending.

class InputEvent;

// src: RTTI (SWFToCodeFunctionHandler)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    void* unk08;
};

// src: RTTI (BSInputEventUser)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* event) = 0;

    bool inputEventHandlingEnabled;   // 08
};

// src: RTTI (IMenu)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    bool IMenu_IsMenuDisplayEnabled();

    char unk20[0x58 - 0x20];
    uint32_t menuFlags;               // 58
    uint32_t unk5c;                   // 5c
};

// src: RTTI (LockpickingMenu)
class LockpickingMenu : public IMenu
{
public:
    bool ShouldHandleEvent(const InputEvent* event);

    char unk60[0x1b0 - 0x60];
    bool pickReady;                   // 1b0
    bool pickBreaking;                // 1b1
    char unk1b2[0x1b4 - 0x1b2];
    bool exiting;                     // 1b4
};

bool LockpickingMenu::ShouldHandleEvent(const InputEvent* event)
{
    if ((menuFlags & 0x80000) > 0 && IMenu_IsMenuDisplayEnabled() && pickReady && !pickBreaking && !exiting)
        return true;
    return false;
}
}   // namespace f4m_14129c8f0

// @f4 0x14129c930
// LockpickingMenu::HandleEvent   lockpickingmenu.cpp:1012
namespace f4m_14129c940 {
class BSFixedString;
class LockpickingMenu;

// src: modding community (ButtonEvent: slot 2 gives the control name; +0x24 marks it handled, the value at +0x38)
class LockpickingButtonEvent {
public:
    virtual void v00();
    virtual void v01();
    virtual const BSFixedString* v02();

    uint8_t unk08[0x1c];
    uint32_t handled;   // 24
    uint8_t unk28[0x10];
    float value;        // 38
};

// src: RTTI (LockpickingMenu's input handler base at +0x10)
class LockpickingInputHandler;

// src: RTTI (LockpickingMenu's input handler base at +0x10); fields from this function
struct LockpickingInputHandlerView {
    uint8_t unk000[0x1a2];
    bool unk1A2;   // 1A2 (set: the rotate control is ignored)
};

extern const void* strRotatePick_f;   // the rotate control (a BSFixedString)
extern const void* strRotateLock_f;   // the pick control (a BSFixedString)
extern float DAT_143808778;         // the rotate speed
extern float DAT_145b5b6d4;         // the frame time
void LockpickingMenu_RotateLockpick(LockpickingMenu* menu, float amount);   // rotates the lock
void LockpickingMenu_RotateLockInputHelper(LockpickingMenu* menu, float value);    // turns the pick

// src: RTTI (slot 4 of LockpickingMenu's vtable for its input handler at +0x10); the function's name is not known.
// Rotates the lock by the cubed thumbstick value (scaled by speed and frame time) for the rotate control, or turns the
// pick for the pick control, and marks the event handled.
void LockpickingMenu_HandleEvent(LockpickingInputHandler* handler, LockpickingButtonEvent* event)
{
    if (!reinterpret_cast<LockpickingInputHandlerView*>(handler)->unk1A2 &&
        *reinterpret_cast<const void* const*>(event->v02()) == strRotatePick_f) {
        float value = event->value;
        LockpickingMenu_RotateLockpick(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(handler) - 0x10), value * value * value * DAT_143808778 * DAT_145b5b6d4);
        event->handled = 2;
        return;
    }
    if (*reinterpret_cast<const void* const*>(event->v02()) == strRotateLock_f) {
        LockpickingMenu_RotateLockInputHelper(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(handler) - 0x10), event->value);
    }
    event->handled = 2;
}
}   // namespace f4m_14129c940

// @f4 0x14129c9e0
// LockpickingMenu::HandleEvent   lockpickingmenu.cpp:1055
namespace f4m_14129c9f0 {
class LockpickingMenu;

// src: modding community (BSFixedString: one pooled string pointer, compared by pointer)
struct LockpickControlName {
    const char* data;
};

extern LockpickControlName strRotatePick_f;  // the control the menu turns the pick with
extern float DAT_143808790;               // mouse-to-pick scale
extern float DAT_145b5b6d4;               // pick sensitivity setting

// src: modding community (MouseMoveEvent: InputEvent with the handled state at +0x24, mouse X at +0x38; slot 2
// gives the user-event name)
class LockpickMouseMoveEvent {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const LockpickControlName* GetUserEvent();  // slot 2

    uint8_t unk08[0x1c];
    int handled;     // 24 (2 = stop)
    uint8_t unk28[0x10];
    int mouseInputX; // 38
};

// src: RTTI (.?AVLockpickingMenu@@: its BSInputEventUser part is at +0x10); fields from this function
struct LockpickingMenuInputView {
    uint8_t unk000[0x1a2];
    bool busy;  // 1A2 (LockpickingMenu + 1B2)
};

void LockpickingMenu_RotateLockpick(LockpickingMenu* menu, float delta);  // turns the pick

// src: modding community (BSInputEventUser::OnMouseMoveEvent, slot 6) and RTTI (LockpickingMenu). Turns the pick by
// the horizontal mouse move when the move is the pick control and the menu is not busy; the event stops here.
void OnMouseMoveEvent(LockpickingMenuInputView* input, LockpickMouseMoveEvent* event)
{
    if (!input->busy) {
        if (event->GetUserEvent()->data == strRotatePick_f.data) {
            LockpickingMenu_RotateLockpick(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(input) - 0x10),
                          (float)event->mouseInputX * DAT_143808790 * DAT_145b5b6d4);
        }
    }
    event->handled = 2;
}
}   // namespace f4m_14129c9f0

// @f4 0x14129ca60
// LockpickingMenu::HandleEvent   lockpickingmenu.cpp:978
namespace f4m_14129ca70 {
class BSFixedString;
class LockpickingMenu;

// src: modding community (ButtonEvent: slot 2 gives the control name; +0x24 marks it handled, the value at +0x38)
class LockpickingButtonEvent {
public:
    virtual void v00();
    virtual void v01();
    virtual const BSFixedString* v02();

    uint8_t unk08[0x1c];
    uint32_t handled;   // 24
    uint8_t unk28[0x10];
    float value;        // 38
};

// src: RTTI (LockpickingMenu's input handler base at +0x10)
class LockpickingInputHandler;

extern const void* strRotateLock_f;   // the control handled here (a BSFixedString)
void LockpickingMenu_RotateLockInputHelper(LockpickingMenu* menu, float value);                                   // turns the pick
bool IMenu_ShouldHandleEvent(LockpickingInputHandler* handler, LockpickingButtonEvent* event);       // the base check
void IMenu_HandleEvent(LockpickingInputHandler* handler, LockpickingButtonEvent* event);       // the base handling

// src: RTTI (slot 8 of LockpickingMenu's vtable for its input handler at +0x10); the function's name is not known.
// For its control, turns the pick by the event's value and marks the event handled; other events go to the base.
void LockpickingMenu_HandleEvent_2(LockpickingInputHandler* handler, LockpickingButtonEvent* event)
{
    if (*reinterpret_cast<const void* const*>(event->v02()) == strRotateLock_f) {
        LockpickingMenu_RotateLockInputHelper(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(handler) - 0x10), event->value);
        event->handled = 2;
        return;
    }
    if (IMenu_ShouldHandleEvent(handler, event)) {
        IMenu_HandleEvent(handler, event);
    }
}
}   // namespace f4m_14129ca70

// @f4 0x14129cad0
// LockpickingMenu::OnButtonEventRelease   lockpickingmenu.cpp:991
namespace f4m_14129cae0 {
void BSFixedString_ctor(char**, const char*);
void atexit_f(char*);
char* InterfaceStrings_QLockpickingMenu(char*);
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
extern char QCancel_2_destroy_CancelStr[];
extern char* DAT_1458d0ac8;
extern char* DAT_145a66d70;
extern char* DAT_145adbeb0;
extern uint32_t DAT_145a66d78;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool LockpickingMenu_OnButtonEventRelease(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145a66d78;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145a66d78 = value2;
        BSFixedString_ctor(&DAT_145a66d70, "Cancel");
        atexit_f(QCancel_2_destroy_CancelStr);
    }
    char* value6 = DAT_145a66d70;
    char* value7 = *reinterpret_cast<char**>(arg1);
    if (value7 == value6) {
        char* value8 = DAT_145adbeb0;
        if (value8 == 0) {
            char* value9 = DAT_1458d0ac8;
            char* result10 = InterfaceStrings_QLockpickingMenu(value6);
            UIMessageQueue_AddMessage(value9, result10, 3);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_14129cae0

// @f4 0x14129d2a0
// LockpickingMenu::CleanupMenu   lockpickingmenu.cpp:403
namespace f4m_14129d2b0 {
struct Object;

struct Member168_Object
{
	char data[0x8];
};

struct Member170_Object
{
	char data[0x28];
};

struct Member198_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x168];
	Member168_Object k168;
	Member170_Object k170;
	Member198_Object k198;
	unsigned char u1b0;
	char pad1b1[0x2];
	unsigned char u1b3;
};

extern unsigned int LockpickingMenu_uiPickDamageRumbleID_S;
extern unsigned int LockpickingMenu_uiRotateLockRumbleID_S;
extern unsigned int LockpickingMenu_eLockLevel_S;
void Rumble_ModifyContinuous(unsigned int, float);
unsigned __int64 HUDMode_QLockpickingMode();
void SendHUDMessage_PopHudMode(unsigned __int64);
void BSSoundHandle_Release(void*, unsigned char);
unsigned __int64 InterfaceStrings_QLockpickingMenu3D();
unsigned __int64 Interface3D_Renderer_GetByName(unsigned __int64);
void Interface3D_Renderer_Release(unsigned __int64);
void BSResource_RHandleType_op_assign(void*, unsigned int);

void LockpickingMenu_CleanupMenu(Object* apThis)
{
	if (!apThis->u1b3)
	{
	Rumble_ModifyContinuous(LockpickingMenu_uiPickDamageRumbleID_S, 0.0f);
	Rumble_ModifyContinuous(LockpickingMenu_uiRotateLockRumbleID_S, 0.0f);
	unsigned __int64 r2 = HUDMode_QLockpickingMode();
	SendHUDMessage_PopHudMode(r2);
	BSSoundHandle_Release(&apThis->k198, 1);
	unsigned __int64 r5 = InterfaceStrings_QLockpickingMenu3D();
	unsigned __int64 r6 = Interface3D_Renderer_GetByName(r5);
	if (r6)
	{
	Interface3D_Renderer_Release(r6);
	}
	LockpickingMenu_eLockLevel_S = 9;
	BSResource_RHandleType_op_assign(&apThis->k170, 0);
	BSResource_RHandleType_op_assign(&apThis->k168, 0);
	apThis->u1b0 = 0;
	apThis->u1b3 = 1;
	return;
	}
	apThis->u1b3 = 1;
}
}   // namespace f4m_14129d2b0

// @f4 0x14129d360
// LockpickingMenu::GetLockCenterOffset   lockpickingmenu.cpp:474
namespace f4m_14129d370 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class LockpickingMenu
{
public:
    NiPoint3 LockpickingMenu_GetLockCenterOffset();

    uint8_t unknown000[0x18c];
    float fLockAngle;
    uint8_t unknown190[0x30];
};

extern float DAT_1438087d8;
extern float DEG_TO_RAD;
extern float DAT_143808850;

NiPoint3 LockpickingMenu::LockpickingMenu_GetLockCenterOffset()
{
    NiPoint3 result;
    float angle = (DAT_1438087d8 - fLockAngle) * DEG_TO_RAD;
    result.x = cosf(angle) * DAT_143808850;
    result.y = 0.0f * DAT_143808850;
    result.z = sinf(angle) * DAT_143808850;
    return result;
}
}   // namespace f4m_14129d370

// @f4 0x14129d7d0
// LockpickingMenu::ResetLock   lockpickingmenu.cpp:883
namespace f4m_14129d7e0 {
void LockpickingMenu_PlayPickIntroAnimation(float);
void LockpickingMenu_UpdateAnimations(char*);
void LockpickingMenu_RotateLockpickModel(char*, float);
void LockpickingMenu_SendLockInfoToMenu(char*);
extern float DAT_142c4b7a8;
extern float LockpickingMenu_fPickHealth_S;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LockpickingMenu_ResetLock(char* arg0)
{
    float value1 = DAT_142c4b7a8;
    LockpickingMenu_fPickHealth_S = value1;
    *reinterpret_cast<uint8_t*>((arg0 + 0x1B2)) = 0;
    LockpickingMenu_PlayPickIntroAnimation(value1);
    LockpickingMenu_UpdateAnimations(arg0);
    float value4 = *reinterpret_cast<float*>((arg0 + 0x188));
    LockpickingMenu_RotateLockpickModel(arg0, value4);
    LockpickingMenu_SendLockInfoToMenu(arg0);
}
}   // namespace f4m_14129d7e0

// @f4 0x14129d840
// LockpickingMenu::PlayPickIntroAnimation   lockpickingmenu.cpp:277
namespace f4m_14129d850 {
// LockpickingMenu_PlayPickIntroAnimation: lockpicking start: when the player carries bobby pins (or the alternate pick
// item), begins picking and plays "UILockpickingEnter"; otherwise shows the no-picks message
// and closes the menu.

struct DefaultObjectList
{
    unsigned char pad00[0x48];
    void* alternatePick;
};

DefaultObjectList* BSTSingletonImplicit_QInstance();

struct PickPlayer;

extern PickPlayer* pPlayer_f;
extern void* pLockpick;
extern void* DAT_14372e7f8;

int TESObjectREFR_GetInventoryObjectCount(PickPlayer* a_player, void* a_item);
void SendHUDMessage_ShowHUDMessage(void* a_message, void* a_unk, bool a_flag1, bool a_flag2);
void UIUtils_PlayMenuSound(const char* a_sound);

void* InterfaceStrings_QLockpickingMenu();

struct MenuQueue
{
    void UIMessageQueue_AddMessage(void* a_menu, unsigned int a_action);
};

extern MenuQueue* DAT_1458d0ac8;

struct LockpickingMenu
{
    void LockpickingMenu_PlayPickIntroAnimation();
    void LockpickingMenu_PlayAnimation(void* a_lock, void* a_target);

    unsigned char pad000[0x138];
    void* lock;
    void* target;
};

void LockpickingMenu::LockpickingMenu_PlayPickIntroAnimation()
{
    void* alternate = BSTSingletonImplicit_QInstance()->alternatePick;
    if (TESObjectREFR_GetInventoryObjectCount(pPlayer_f, pLockpick) || (alternate && TESObjectREFR_GetInventoryObjectCount(pPlayer_f, alternate))) {
        LockpickingMenu_PlayAnimation(lock, target);
        UIUtils_PlayMenuSound("UILockpickingEnter");
        return;
    }
    SendHUDMessage_ShowHUDMessage(DAT_14372e7f8, 0, true, true);
    MenuQueue* queue = DAT_1458d0ac8;
    queue->UIMessageQueue_AddMessage(InterfaceStrings_QLockpickingMenu(), 3);
}
}   // namespace f4m_14129d850

// @f4 0x14129db50
// LockpickingMenu::PlayAnimation   lockpickingmenu.cpp:486
namespace f4m_14129db60 {
extern float DAT_142c48d60;

void NiControllerSequence_Activate(void* p, int a, bool b, float d, float e, long long f, bool g);

struct ItemTarget
{
    char pad0[0x120];
    void* p120;
    char pad128[0x30];
    void* p158;
    void* p160;
    char pad168[0x18];
    int i180;
    int i184;
    char pad188[0x29];
    bool b1b1;
};

void LockpickingMenu_PlayAnimation(ItemTarget* self, void* key, void* obj)
{
    if (!key)
        return;
    if (!obj)
        return;

    NiControllerSequence_Activate(obj, 0, true, DAT_142c48d60, 0.0f, 0, false);

    if (key == self->p120)
    {
        self->p160 = obj;
        self->i184 = 0;
    }
    else
    {
        self->p158 = obj;
        self->i180 = 0;
    }
    self->b1b1 = true;
}
}   // namespace f4m_14129db60

// @f4 0x14129ddc0
// LockpickingMenu::OnAnimationFinished   lockpickingmenu.cpp:553
namespace f4m_14129ddd0 {
// src: PC_PDB_2019 0x14129ddd0
class NiControllerSequence
{
public:
    bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence* pkTimeSyncSeq, bool bTransition);
};

enum DEFAULT_OBJECT { kTutorialPad = 0x118, kTutorialKbd = 0x117 };

class TutorialMenu
{
public:
    static void OpenTutorialMenu(DEFAULT_OBJECT aeObject);
};

class BSInputDeviceManager
{
public:
    bool BSInputDeviceManager_QUsingGamepad(); // IsGamepadConnected
};
extern BSInputDeviceManager* DAT_145a5f668;

class LockpickingMenu
{
public:
    char pad000[0x128];
    NiControllerSequence* pAnimA;      // +0x128
    NiControllerSequence* pSeqA;       // +0x130
    char pad138[0x8];
    NiControllerSequence* pAnimB;      // +0x140
    NiControllerSequence* pSeqB;       // +0x148
    NiControllerSequence* pAnimReset;  // +0x150
    char pad158[0x5c];
    bool bTutorialShown;               // +0x1b4
protected:
    void ResetLock();
    void OnAnimationFinished(NiControllerSequence* apAnimComplete);
};

void LockpickingMenu::OnAnimationFinished(NiControllerSequence* apAnimComplete)
{
    if (apAnimComplete == pAnimA)
    {
        pSeqA->Activate(0, true, 1.0f, 0.0f, 0, false);
        if (DAT_145a5f668->BSInputDeviceManager_QUsingGamepad())
            TutorialMenu::OpenTutorialMenu(kTutorialPad);
        else
            TutorialMenu::OpenTutorialMenu(kTutorialKbd);
        bTutorialShown = true;
    }
    else if (apAnimComplete == pAnimB)
    {
        pSeqB->Activate(0, true, 1.0f, 0.0f, 0, false);
    }
    else if (apAnimComplete == pAnimReset)
    {
        ResetLock();
    }
}
}   // namespace f4m_14129ddd0

// @f4 0x14129ea40
// LockpickingMenu::RotateLockModel   lockpickingmenu.cpp:691
namespace f4m_14129ea50 {
// src: RTTI / symbols in the executable
extern "C" void NiControllerSequence_SetPhase(void* self, float phase, bool immediate);
extern "C" void NiAVObject_Update(void* target, const void* request);
extern const float DAT_1438087d8;

struct Seq
{
    char   pad[0x48];
    float  start;
    float  end;
};
struct Forwarder
{
    char   pad[0x20];
    void*  target;
};
struct Menu
{
    char       pad[0x130];
    Seq*       seq;
    char       pad2[0x168 - 0x138];
    Forwarder* forwarder;
};
struct Request
{
    float    f00;
    uint64_t f08;
    uint64_t f10;
    uint32_t f18;
};

void LockpickingMenu_RotateLockModel(Menu* self, float angle)
{
    if (!self->forwarder || !self->forwarder->target)
        return;
    Seq* seq = self->seq;
    Request req;
    *(float*)((char*)&req + 0x00) = 0.0f;
    *(uint64_t*)((char*)&req + 0x08) = 0;
    *(uint64_t*)((char*)&req + 0x10) = 1;
    *(uint32_t*)((char*)&req + 0x18) = 0;
    if (!seq)
        return;
    float ratio = angle / DAT_1438087d8;
    float phase = (seq->end - seq->start) * ratio + seq->start;
    NiControllerSequence_SetPhase(seq, phase, false);
    NiAVObject_Update(self->forwarder->target, &req);
}
}   // namespace f4m_14129ea50

// @f4 0x14129eb80
// LockpickingMenu::CheckForLockpickingCrime   lockpickingmenu.cpp:768
namespace f4m_14129eb90 {
extern SettingT<GameSettingCollection> sLockpickingCaught;

class TESForm {
public:
  char formState[0x1a];
  unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESObjectCELL {
public:
  TESForm *GetOwner() const throw();
};
class DoorTeleportData {
public:
  TESObjectCELL *GetTeleportCell() throw();
};
class TESObjectREFR : public TESForm {
public:
  TESForm *GetOwner() const throw();
  DoorTeleportData *GetTeleport() const throw();
  char refState[0xe0 - sizeof(TESForm)];
  TESBoundObject *pObjectReference;
};
struct PrisonData {
  char pad[0xa0];
  unsigned short usCount;
};
class Actor : public TESObjectREFR {
public:
  void TrespassAlarm(TESObjectREFR *apRef, TESForm *apOwnership, int aiCrime) throw();
};
class PlayerCharacter : public Actor {
public:
  void SetEscaping(bool abFlag, bool abEscaped) throw();
  char playerState[0xa28 - sizeof(Actor)];
  PrisonData *pPrison;
};
class ProcessLists {
public:
  int RequestHighestDetectionLevelAgainstActor(Actor *apActor, unsigned int &aruiLOSCount) throw();
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT : int { kLockpickingCrimeChance = 0x56 };
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...) throw();
};
namespace BSRandom {
float Float0To1() throw();
}
namespace SendHUDMessage {
void ShowHUDMessage(const char *apcMessageA, const char *apcSoundA, bool abThrottle, bool abWarning) throw();
}
int FormatTextBuffer(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...) throw();

extern TESObjectREFR *LockpickingMenu_pLockTarget_S;
extern PlayerCharacter *pPlayer_f;
extern ProcessLists *DAT_1458cee98;

class LockpickingMenu {
public:
  char menuState[0x1b5];
  bool bCrimeDetected;

protected:
  bool CheckForLockpickingCrime();
};

// src: PC_PDB_2019 0x14129eb90
bool LockpickingMenu::CheckForLockpickingCrime() {
  TESForm *pOwner = LockpickingMenu_pLockTarget_S->GetOwner();
  if (!pOwner && LockpickingMenu_pLockTarget_S->pObjectReference->formType == 0x20) {
    DoorTeleportData *pTeleport = LockpickingMenu_pLockTarget_S->GetTeleport();
    if (pTeleport) {
      TESObjectCELL *pCell = pTeleport->GetTeleportCell();
      if (pCell)
        pOwner = pCell->GetOwner();
    }
  }
  if (pOwner) {
    unsigned int uiLOSCount = 1;
    if (pOwner && DAT_1458cee98->RequestHighestDetectionLevelAgainstActor(pPlayer_f, uiLOSCount) > 0) {
      float fchance = 1.0f;
      BGSObjectInstance lockInstance(LockpickingMenu_pLockTarget_S, 0);
      BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kLockpickingCrimeChance, pPlayer_f, &lockInstance, &fchance);
      if (!(BSRandom::Float0To1() >= fchance)) {
        PlayerCharacter *pPlayer = pPlayer_f;
        if (pPlayer->pPrison && pPlayer->pPrison->usCount > 0) {
          pPlayer->SetEscaping(true, false);
        } else {
          pPlayer->TrespassAlarm(LockpickingMenu_pLockTarget_S, pOwner, -1);
          char strTemp[260];
          FormatTextBuffer(strTemp, 260, "%s", sLockpickingCaught.uValue.str);
          SendHUDMessage::ShowHUDMessage(strTemp, 0, true, true);
        }
        bCrimeDetected = true;
      }
    }
  }
  return bCrimeDetected;
}
}   // namespace f4m_14129eb90

// @f4 0x14129ed40
// LocksPicked::`anonymous namespace'::QEventSource   lockpickingmenu.cpp:103
namespace f4m_14129ed50 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145adbf88;
extern EventSource evtSource_f;
void QEventSource_2_destroy_evtSource();
int atexit_f(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* LocksPicked_QEventSource()
{
	if (!(DAT_145adbf88 & 1))
	{
		DAT_145adbf88 |= 1;
		evtSource_f.kLock.owningThread = 0;
		evtSource_f.kLock.lockCount = 0;
		(void)evtSource_f.kLock;
		InitArray(&evtSource_f.kSinks);
		InitArray(&evtSource_f.kPendingRegister);
		InitArray(&evtSource_f.kPendingUnregister);
		evtSource_f.ucNotifying = 0;
		atexit_f(QEventSource_2_destroy_evtSource);
	}
	return &evtSource_f;
}
}   // namespace f4m_14129ed50

// @f4 0x14129ede0
// LocksPicked::NotifyOfLockPicked   lockpickingmenu.cpp:120
namespace f4m_14129edf0 {
// An empty tag object.
struct Tag14129edf0 {
};
// Get the target.
void* LocksPicked_QEventSource();
void BSTEventSource_Notify(void* target, const Tag14129edf0& tag);

void LocksPicked_NotifyOfLockPicked()
{
    BSTEventSource_Notify(LocksPicked_QEventSource(), Tag14129edf0());
}
}   // namespace f4m_14129edf0

// @f4 0x14129eea0
// <lambda_3e70bee196de0e6de40ea3f47de0425b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14129eeb0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3e70bee1_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14129eeb0

// @f4 0x14129f020
// <lambda_c16bfc13c22b9c82b30e856254f83b69>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14129f030 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c16bfc13_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14129f030

// @f4 0x14129f040
// <lambda_c16bfc13c22b9c82b30e856254f83b69>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14129f050 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_c16bfc13(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14129f050

// @f4 0x14129f300
// TMenuFactory<LockpickingMenu,&g_pLockpickingMenuNameA>::TMenuFactory<LockpickingMenu,&g_pLockpickingMenuNameA>   tmenufactory.h:39
namespace f4m_14129f310 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the LockpickingMenu creator with the UI, creating the UI on first use.  src: STRING "LockpickingMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "LockpickingMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_14129f310

// @f4 0x14129f3c0
// BSTEventSource<LocksPicked::Event>::~BSTEventSource<LocksPicked::Event>
namespace f4m_14129f3d0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray on the heap allocator.
struct HeapArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
    uint32_t pad14;

    // Frees the storage and runs the base destructors.
    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct ThreeArrays
{
    void* owner;        // 0x00
    HeapArray first;    // 0x08
    HeapArray second;   // 0x20
    HeapArray third;    // 0x38

    void BSTEventSource_dtor();
};

// Destructor: releases the arrays in reverse order of declaration.
void ThreeArrays::BSTEventSource_dtor()
{
    third.Destroy();
    second.Destroy();
    first.Destroy();
}
}   // namespace f4m_14129f3d0

// @f4 0x14129f4d0
// LockpickingMenu::`scalar deleting destructor'
namespace f4m_14129f4e0 {
extern "C" void LockpickingMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *LockpickingMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::LockpickingMenu_scalar_deleting_destructor(unsigned int flag)
{
    LockpickingMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_14129f4e0

// @f4 0x14129f670
// BSGraphics::State::GetWideScreen   bsgraphicsstate.h:140
namespace f4m_14129f680 {
extern float DAT_142d8ac1c;

bool BSGraphics_State_GetWideScreen(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x78);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x7c);
    const float value3 = DAT_142d8ac1c;
    return (static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value1))) / static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value2)))) > value3;
}
}   // namespace f4m_14129f680

// @f4 0x142accec0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142acced0 {
union Pair_142acced0 { float f[2]; uint64_t q; };

extern Pair_142acced0 Render_Matrix3x4_Identity;
extern uint64_t DAT_1458d0818;
extern Pair_142acced0 DAT_1458d0820;
extern uint64_t DAT_1458d0828;
extern uint64_t DAT_1458d0830;
extern Pair_142acced0 DAT_1458d0838;

void init_Identity()
{
    Render_Matrix3x4_Identity.q = 0;
    DAT_1458d0820.q = 0;
    DAT_1458d0838.q = 0;
    Render_Matrix3x4_Identity.f[0] = 1.0f;
    DAT_1458d0820.f[1] = 1.0f;
    DAT_1458d0838.f[0] = 1.0f;
    DAT_1458d0818 = 0;
    DAT_1458d0828 = 0;
    DAT_1458d0830 = 0;
}
}   // namespace f4m_142acced0

// @f4 0x142accf30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142accf40 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142accf40

// @f4 0x142accf40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142accf50 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142accf50

// @f4 0x142accf50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142accf60 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142accf60

// @f4 0x142accf60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142accf70 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142accf70

// @f4 0x142accfc0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142accfd0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142accfd0

// @f4 0x142acd970
// `dynamic initializer for 'g_LockpickingMenuFactory''   lockpickingmenu.cpp:57
namespace f4m_142acd980 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_LockpickingMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "LockpickingMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142acd980

// @f4 0x142acd9b0
// `anonymous namespace'::`dynamic initializer for 'strDebugMode''   lockpickingmenu.cpp:130
namespace f4m_142acd9c0 {
class BSFixedString;

extern BSFixedString strDebugMode_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strDebugMode();
extern int atexit_f(void (*cleanup)());

void init_strDebugMode()
{
    BSFixedString_ctor(&strDebugMode_f, "DebugMode");
    atexit_f(destroy_strDebugMode);
}
}   // namespace f4m_142acd9c0

// @f4 0x142acd9e0
// `anonymous namespace'::`dynamic initializer for 'strForceLock''   lockpickingmenu.cpp:129
namespace f4m_142acd9f0 {
class BSFixedString;

extern BSFixedString strForceLock_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strForceLock();
extern int atexit_f(void (*cleanup)());

void init_strForceLock()
{
    BSFixedString_ctor(&strForceLock_f, "ForceLock");
    atexit_f(destroy_strForceLock);
}
}   // namespace f4m_142acd9f0

// @f4 0x142acda10
// `anonymous namespace'::`dynamic initializer for 'strRotateLock''   lockpickingmenu.cpp:128
namespace f4m_142acda20 {
class BSFixedString;

extern BSFixedString strRotateLock_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strRotateLock();
extern int atexit_f(void (*cleanup)());

void init_strRotateLock()
{
    BSFixedString_ctor(&strRotateLock_f, "RotateLock");
    atexit_f(destroy_strRotateLock);
}
}   // namespace f4m_142acda20

// @f4 0x142acda40
// `anonymous namespace'::`dynamic initializer for 'strRotatePick''   lockpickingmenu.cpp:127
namespace f4m_142acda50 {
class BSFixedString;

extern BSFixedString strRotatePick_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strRotatePick();
extern int atexit_f(void (*cleanup)());

void init_strRotatePick()
{
    BSFixedString_ctor(&strRotatePick_f, "RotatePick");
    atexit_f(destroy_strRotatePick);
}
}   // namespace f4m_142acda50

// @f4 0x142acda70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142acda80 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adbf24;
extern float DAT_145adbf28;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adbf24 = fBS2HkScaleSC_f;
	DAT_145adbf28 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142acda80

// @f4 0x142acdaa0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142acdab0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adbf14;
extern float DAT_145adbf18;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adbf14 = fHk2BSScaleSC;
	DAT_145adbf18 = fHk2BSScaleSC;
}
}   // namespace f4m_142acdab0

// @f4 0x142bf4100
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf4110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bf4110

// @f4 0x142bf4110
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bf4120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bf4120

// @f4 0x142bf4120
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bf4130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bf4130

// @f4 0x142bf4130
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf4140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bf4140

// @f4 0x142bf4140
// `LocksPicked::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142bf4150 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145adbf68;
extern ElementArray DAT_145adbf50;
extern ElementArray DAT_145adbf38;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_145adbf68);
    DestroyArray(&DAT_145adbf50);
    DestroyArray(&DAT_145adbf38);
}
}   // namespace f4m_142bf4150

// @f4 0x142bf4770
// `anonymous namespace'::`dynamic atexit destructor for 'strDebugMode''
namespace f4m_142bf4780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strDebugMode_f;
void BSFixedString_dtor(void *object);

void destroy_strDebugMode() { BSFixedString_dtor(&strDebugMode_f); }
}   // namespace f4m_142bf4780

// @f4 0x142bf4780
// `anonymous namespace'::`dynamic atexit destructor for 'strForceLock''
namespace f4m_142bf4790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strForceLock_f;
void BSFixedString_dtor(void *object);

void destroy_strForceLock() { BSFixedString_dtor(&strForceLock_f); }
}   // namespace f4m_142bf4790

// @f4 0x142bf4790
// `anonymous namespace'::`dynamic atexit destructor for 'strRotateLock''
namespace f4m_142bf47a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strRotateLock_f;
void BSFixedString_dtor(void *object);

void destroy_strRotateLock() { BSFixedString_dtor(&strRotateLock_f); }
}   // namespace f4m_142bf47a0

// @f4 0x142bf47a0
// `anonymous namespace'::`dynamic atexit destructor for 'strRotatePick''
namespace f4m_142bf47b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strRotatePick_f;
void BSFixedString_dtor(void *object);

void destroy_strRotatePick() { BSFixedString_dtor(&strRotatePick_f); }
}   // namespace f4m_142bf47b0
