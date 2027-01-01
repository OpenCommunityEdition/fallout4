#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include <type_traits>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <new>
#include <cstring>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140be9fe0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140be9ff0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140be9ff0

// @f4 0x140bea030
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bea040 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bea040

// @f4 0x140bea080
// WorkbenchMenuBase::InitParams::InitParams   workbenchmenubase.cpp:967
namespace f4m_140bea090 {
extern uint8_t InventoryInterface_Handle_INVALID_HANDLE[];
extern uint32_t BSUntypedPointerHandle_hNull;
extern uint64_t pPlayer;
void TESObjectREFR_GetHandle(uint64_t, uint64_t);
void InventoryInterface_Handle_ctor(uint64_t, uint64_t);

uint32_t * WorkbenchMenuBase_InitParams_ctor(uint32_t *argument1)

{
  *argument1 = BSUntypedPointerHandle_hNull;
  TESObjectREFR_GetHandle((uint64_t)(pPlayer),(uint64_t)(argument1 + 1));
  InventoryInterface_Handle_ctor((uint64_t)(argument1 + 2),(uint64_t)(InventoryInterface_Handle_INVALID_HANDLE));
  *(uint64_t *)(argument1 + 4) = 0;
  argument1[6] = 0;
  argument1[7] = 0x1000000;
  return argument1;
}
}   // namespace f4m_140bea090

// @f4 0x140bea2c0
// WorkbenchMenuBase::~WorkbenchMenuBase   workbenchmenubase.cpp:142
namespace f4m_140bea2d0 {
struct WorkbenchMenuBase;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;

struct WorkbenchMenuBase
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x38];
    unsigned char m50; // +0x50
    uint8_t pad51[0x8f];
    Object11* me0; // +0xe0
    Object9* me8; // +0xe8
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x1f];
    unsigned char m110; // +0x110
    uint8_t pad111[0x13f];
    unsigned char m250; // +0x250
    uint8_t pad251[0x7f];
    unsigned char m2d0; // +0x2d0
    uint8_t pad2d1[0x22];
    unsigned char m2f3; // +0x2f3
    uint8_t pad2f4[0x4];
    Object7* m2f8; // +0x2f8
    Object2* m300; // +0x300
    Object6* m308; // +0x308
    void* m310; // +0x310
    uint8_t pad318[0x8];
    int m320; // +0x320
    uint8_t pad324[0x10];
    unsigned char m334; // +0x334
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
    uint8_t pad20[0x190];
    int m1b0; // +0x1b0
};

struct Object4
{
    uint8_t pad0[0x50];
    Object5* m50; // +0x50
};

struct Object5
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object7
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object8
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object9
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object10
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object11
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object12
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object3* ImageSpaceManager_pInstance;
extern int DAT_1438cce00;
extern unsigned char DAT_142d28608[];
extern unsigned char DAT_142d286f8[];
extern unsigned char TextureManagerDoDetachedDegrades;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_145a690d1;
extern void* DAT_1458d0ac8;
extern void* DAT_1459da210;
void* ExtraDataList_dtor(void*);
void* BGSInventoryList_dtor(void*);
void* VatsEffectControl_Enable(int, int);
void* ImageSpaceModifierInstanceForm_Stop(void*);
void* TESImageSpaceModifier_GetInspectIMod(void*);
void* BSTArray_dtor(void*);
void* TESObjectREFR_GetHandle(void*, void*);
void* HUDMode_QInspectMode();
void* SendHUDMessage_PopHudMode(void*);
void GameMenuBase_dtor(void*);
void* BSTArray_dtor_2(void*);
void* WorkbenchMenuBase_ShutdownMenu(WorkbenchMenuBase*);
void* DeferredDeleter_Add(void*);
void* Inventory3DManager_dtor(void*);
void* UIUtils_PlayMenuSound(const char*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* Rumble_AutoRumblePause_dtor(void*);
void* ControlMap_PopInputContext(void*, int);
void* BSFixedString_QString(void*);
void* InterfaceStrings_QVignetteMenu();
void* UIMessageQueue_AddMessage(void*, void*, int);

void WorkbenchMenuBase_dtor(WorkbenchMenuBase* apThis)
{
    apThis->m0 = DAT_142d28608;
    apThis->m10 = DAT_142d286f8;
    WorkbenchMenuBase_ShutdownMenu(apThis);
    void* value6 = apThis->m300;
    if (apThis->m300 != 0)
    {
        Object2* value2 = apThis->m300;
        apThis->m300 = 0;
        long count0 = _InterlockedDecrement((long*)&value2->m0);
        if (count0 == 0)
        {
            ExtraDataList_dtor(value2);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value2, 0);
        }
        value6 = value2;
    }
    UIUtils_PlayMenuSound("UIModsMenuExit");
    ControlMap_PopInputContext(DAT_1459da210, 1);
    ControlMap_PopInputContext(DAT_1459da210, 2);
    ControlMap_PopInputContext(DAT_1459da210, 3);
    void* result9 = HUDMode_QInspectMode();
    SendHUDMessage_PopHudMode(result9);
    void* value13 = DAT_1458d0ac8;
    void* result11 = InterfaceStrings_QVignetteMenu();
    UIMessageQueue_AddMessage(value13, result11, 3);
    void* result13 = BSFixedString_QString(&apThis->m50);
    void* result14 = TESImageSpaceModifier_GetInspectIMod(result13);
    ImageSpaceModifierInstanceForm_Stop(result14);
    ImageSpaceManager_pInstance->m18->m50->m8 = DAT_145a690d1;
    --ImageSpaceManager_pInstance->m1b0;
    if (apThis->m2f3 != 0)
    {
        VatsEffectControl_Enable(0, 0);
    }
    TextureManagerDoDetachedDegrades = 1;
    {
        char tmp;
        if (apThis->me0 != 0)
        {
            void* result17 = TESObjectREFR_GetHandle(apThis->me0, &tmp);
            DeferredDeleter_Add(result17);
        }
    }
    Rumble_AutoRumblePause_dtor(&apThis->m334);
    if (apThis->m310 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->m310);
        apThis->m320 = 0;
    }
    BSTArrayBase_dtor(&apThis->m320);
    BSTArrayHeapAllocator_dtor(&apThis->m310);
    if (apThis->m308 != 0)
    {
        Object6* value28 = apThis->m308;
        if (_InterlockedDecrement((long*)&apThis->m308->m8) == 0)
        {
            value28->vf1();
        }
    }
    void* value34 = apThis->m300;
    if (apThis->m300 != 0)
    {
        void* value30 = apThis->m300;
        if (_InterlockedDecrement((long*)&apThis->m300->m0) == 0)
        {
            ExtraDataList_dtor(value30);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value30, 0);
        }
        value34 = value30;
    }
    if (apThis->m2f8 != 0)
    {
        Object8* sub = (Object8*)&apThis->m2f8->m20;
        long result27 = _InterlockedDecrement((long*)&sub->m8);
        if (((result27) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    BSTArray_dtor_2(&apThis->m2d0);
    BGSInventoryList_dtor(&apThis->m250);
    Inventory3DManager_dtor(&apThis->m110);
    BSTArray_dtor(&apThis->mf0);
    if (apThis->me8 != 0)
    {
        Object10* sub2 = (Object10*)&apThis->me8->m20;
        long result33 = _InterlockedDecrement((long*)&sub2->m8);
        if (((result33) & 0x3ff) == 0)
        {
            sub2->vf1();
        }
    }
    int value48 = -1;
    if (apThis->me0 != 0)
    {
        Object12* sub3 = (Object12*)&apThis->me0->m20;
        long result35 = _InterlockedDecrement((long*)&sub3->m8);
        if (((result35) & 0x3ff) == 0)
        {
            sub3->vf1();
        }
        value48 = result35;
    }
    GameMenuBase_dtor(apThis);
}
}   // namespace f4m_140bea2d0

// @f4 0x140bea800
// WorkbenchMenuBase::ShutdownMenu   workbenchmenubase.cpp:677
namespace f4m_140bea810 {
class BSFixedString {
    void* m_data;
public:
    BSFixedString(char const* aText) throw();
    BSFixedString& operator=(BSFixedString const& arOther) throw();
};

class Inventory3DManager {
public:
    void End3D();
};

class TESObjectREFR;
class TESBoundObject;

extern "C" {
    void VatsEffectControl_ClearTargets(void*);
    void VatsEffectControl_Disable(bool);
    void Inventory3DManager_End3D(void*);
    void* Interface3D_Renderer_GetByName(BSFixedString const&);
    void Interface3D_Renderer_Disable(void*);
    void Interface3D_Renderer_Release(void*);
    bool BSSoundHandle_IsValid(void*);
    void BSSoundHandle_Stop(void*);
    void TESFurniture_Activate(void*, void*, void*, int, int);
    int atexit(void (*)());
    extern BSFixedString strWorkbenchItem3D_f;
    extern BSFixedString DAT_1458d4170;
    extern unsigned int DAT_1458d4178;
    extern char DAT_142c4bb83[];
    extern void QEmptyString_2_destroy_empty();
    extern char DAT_143783460[];
    extern void* pPlayer;
}

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }

struct InitHelper {
    unsigned int flags;
    InitHelper() throw() : flags(DAT_1458d4178) {}
    bool need() const throw() { return !(flags & 1); }
    void run() throw() {
        flags |= 1;
        DAT_1458d4178 = flags;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(&QEmptyString_2_destroy_empty);
    }
};

struct WorkbenchMenuBase {
    char m_pad0[0x110];
    Inventory3DManager m_3DManager;
    char m_pad1[0xbf];
    BSFixedString m_str;
    char m_pad2[0x120];
    void* m_ref;
public:
    void ShutdownMenu();
};

void WorkbenchMenuBase::ShutdownMenu() // src: PC_PDB_2019 0x140bea810
{
    VatsEffectControl_ClearTargets(this);
    VatsEffectControl_Disable(true);
    Inventory3DManager_End3D(&m_3DManager);

    void* pRenderer = Interface3D_Renderer_GetByName(strWorkbenchItem3D_f);
    if (pRenderer)
    {
        InitHelper init;
        if (!(init.flags & 1)) { init.run(); }
        m_str = DAT_1458d4170;
        Interface3D_Renderer_Disable(pRenderer);
        Interface3D_Renderer_Release(pRenderer);
    }

    if (BSSoundHandle_IsValid(&DAT_143783460))
        BSSoundHandle_Stop(&DAT_143783460);

    if (m_ref)
    {
        char* pHolder = (char*)pPlayer + 0x128;
        void** vtbl = *(void***)pHolder;
        int state = ((int(*)(void*))vtbl[0x120 / 8])(pHolder);
        if (state == 3)
        {
            void* pRef = m_ref;
            TESFurniture_Activate(*(void**)((char*)pRef + 0xe0), pRef, pPlayer, 0, 0);
        }
    }
}
}   // namespace f4m_140bea810

// @f4 0x140bea910
// WorkbenchMenuBase::ShouldHandleEvent   workbenchmenubase.cpp:840
namespace f4m_140bea920 {
struct FixedString
{
    const char* text;
};

struct InputEvent
{
    virtual ~InputEvent();
    virtual bool HasUserEvent() const;
    virtual const FixedString& GetUserEvent() const;
};

struct InputHandler;

struct InputHandlerDispatch
{
    void (*destroy)(InputHandler* handler);
    bool (*canProcess)(InputHandler* handler, InputEvent* event);
};

struct InputHandler
{
    const InputHandlerDispatch* dispatch;

    bool CanProcess(InputEvent* event)
    {
        return dispatch->canProcess(this, event);
    }
};

struct WorkbenchMenuBase
{
    std::aligned_storage<0x100, 8>::type menuState;
    InputHandler inputHandler;
    std::aligned_storage<0x1d9, 1>::type workbenchState;
    bool inputBlocked;
    bool inputSuspended;
};

const FixedString& UserEvents_QRightStick();
bool IMenu_ShouldHandleEvent(WorkbenchMenuBase* menu, InputEvent* event);

bool WorkbenchMenuBase_ShouldHandleEvent(WorkbenchMenuBase* menu, InputEvent* event)
{
    if (!menu->inputBlocked && !menu->inputSuspended)
    {
        const FixedString& rightStick = UserEvents_QRightStick();
        const FixedString& userEvent = event->GetUserEvent();
        if (userEvent.text == rightStick.text ||
            IMenu_ShouldHandleEvent(menu, event) ||
            menu->inputHandler.CanProcess(event))
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140bea920

// @f4 0x140bea9a0
// WorkbenchMenuBase::OnMenuStackChanged   workbenchmenubase.cpp:394
namespace f4m_140bea9b0 {
extern unsigned char strWorkbenchItem3D_f[];

void Interface3D_Renderer_Enable(void*, int);
void Interface3D_Renderer_Disable(void*);
void* Interface3D_Renderer_GetByName(void*);
void IMenu_OnMenuStackChanged(void*);
uint8_t IMenu_IsMenuDisplayEnabled(void*);

void WorkbenchMenuBase_OnMenuStackChanged(void* object)
{
    IMenu_OnMenuStackChanged(object);
    void* result = Interface3D_Renderer_GetByName(strWorkbenchItem3D_f);
    if (result != 0) {
        if (IMenu_IsMenuDisplayEnabled(object) != 0) {
            Interface3D_Renderer_Enable(result, 0);
            return;
        }
        Interface3D_Renderer_Disable(result);
    }
}
}   // namespace f4m_140bea9b0

// @f4 0x140beaa00
// WorkbenchMenuBase::OnHideMenu   workbenchmenubase.cpp:952
namespace f4m_140beaa10 {
extern uint32_t DAT_146541f9c;

void WorkbenchMenuBase_OnHideMenu()
{
    DAT_146541f9c--;
}
}   // namespace f4m_140beaa10

// @f4 0x140beaa10
// WorkbenchMenuBase::MapCodeObjectFunctions   workbenchmenubase.cpp:181
namespace f4m_140beaa20 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void WorkbenchMenuBase_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "RegisterComponents", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PlaySound", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "StartAnimation", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "ConfirmBuild", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "StartBuildConfirm", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "CancelConfirm", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "HideMenu", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "SendTutorialEvent", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "OnAlternateButton", 8);
}
}   // namespace f4m_140beaa20

// @f4 0x140beaae0
// WorkbenchMenuBase::PreDisplay   workbenchmenubase.cpp:174
namespace f4m_140beaaf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void Inventory3DManager_Display(void*);

void WorkbenchMenuBase_PreDisplay(Object* apArg1)
{
    Inventory3DManager_Display(&apArg1->m110);
}
}   // namespace f4m_140beaaf0

// @f4 0x140beafa0
// WorkbenchMenuBase::PlayCraftingUseSound   workbenchmenubase.cpp:490
namespace f4m_140beafb0 {
class TESForm;
class BGSSoundDescriptorForm;
class BSISoundDescriptor;
class BSAudioManager;
struct ExtraResolutionData;

struct BSSoundHandle {
    int32_t index;
    uint8_t subIndex;
    uint8_t subIndex_hi;
    uint16_t pad06;
};

extern "C" BGSSoundDescriptorForm* BGSCraftingUseSound_GetCraftingUseSound(TESForm* component);
extern "C" BGSSoundDescriptorForm* BGSPickupPutdownSounds_GetPutdownSound(TESForm* component, bool flag);
extern "C" BSAudioManager* BSAudioManager_QInstance();
extern "C" bool BSAudioManager_GetSoundHandle(BSAudioManager* manager, BSSoundHandle& handle, const BSISoundDescriptor* descriptor, float volume, int count, ExtraResolutionData* extra);
extern "C" void BSSoundHandle_SetCompletionCallback(BSSoundHandle& handle, void (*callback)(void*, bool), void* data);
extern "C" bool BSSoundHandle_Play(BSSoundHandle& handle);
extern "C" void StopBackgroundSoundLoop_f(void* data, bool completed);
extern uint8_t DAT_143783460;

class WorkbenchMenuBase {
public:
    void PlayCraftingUseSound(TESForm* apComponent, bool abIsFinalSound);
};

// src: PC_PDB_2019 0x140beafb0
void WorkbenchMenuBase::PlayCraftingUseSound(TESForm* apComponent, bool abIsFinalSound)
{
    BGSSoundDescriptorForm* sound = BGSCraftingUseSound_GetCraftingUseSound(apComponent);
    if (!sound)
        sound = BGSPickupPutdownSounds_GetPutdownSound(apComponent, true);
    if (!sound)
        return;

    BSSoundHandle soundHand;
    soundHand.index = -1;
    soundHand.subIndex = 0x0; soundHand.subIndex_hi = 0x0;

    BSISoundDescriptor* descriptor = sound ? reinterpret_cast<BSISoundDescriptor*>(reinterpret_cast<uint8_t*>(sound) + 0x20) : nullptr;

    BSAudioManager* manager = BSAudioManager_QInstance();
    BSAudioManager_GetSoundHandle(manager, soundHand, descriptor, 0.0f, 0x10, nullptr);

    if (abIsFinalSound)
        BSSoundHandle_SetCompletionCallback(soundHand, StopBackgroundSoundLoop_f, &DAT_143783460);
    BSSoundHandle_Play(soundHand);
}
}   // namespace f4m_140beafb0

// @f4 0x140beb050
// WorkbenchMenuBase::QueueCraftingComponent   workbenchmenubase.cpp:525
namespace f4m_140beb060 {
struct FUN_140beb060_Owner {
    uint8_t unk0[0x310];
    BSTArrayHeapAllocator allocator; // 0x310
    BSTArrayBase base;               // 0x320
};

void WorkbenchMenuBase_QueueCraftingComponent(FUN_140beb060_Owner* owner, void* value) {
    BSTArrayHeapAllocator* allocator = &owner->allocator;
    BSTArrayBase* base = (BSTArrayBase*)(allocator + 1);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
    uint32_t index = base->AddUninitialized(functor, allocator->capacity, 8);
    if (index != (uint32_t)-1) {
        void** data = (void**)allocator->data;
        void** slot = data + index;
        if (slot) {
            *slot = value;
        }
    }
}
}   // namespace f4m_140beb060

// @f4 0x140beb0c0
// WorkbenchMenuBase::StartCraftingSoundLoop   workbenchmenubase.cpp:536
namespace f4m_140beb0d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x320];
    int m320; // +0x320
    uint8_t pad324[0x4];
    void* m328; // +0x328
    uint8_t pad330[0x6];
    unsigned char m336; // +0x336
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

extern unsigned char DAT_143783460[];
extern void* DAT_145b5b6d8;
void* BSSoundHandle_Play(void*);
void* BSSoundHandle_Stop(void*);
unsigned char BSSoundHandle_IsValid(void*, void*);
void* BSAudioManager_QInstance();
void* BSAudioManager_GetSoundHandle(void*, void*, void*, float, int, __int64);

void WorkbenchMenuBase_StartCraftingSoundLoop(Object* apArg1, Object2* apArg2)
{
    unsigned char result = BSSoundHandle_IsValid(DAT_143783460, apArg2);
    if (result != 0)
    {
        BSSoundHandle_Stop(DAT_143783460);
    }
    if (apArg1->m320 != 0)
    {
        apArg1->m336 = 1;
        apArg1->m328 = DAT_145b5b6d8;
        if (0 != apArg2)
        {
            BSAudioManager_GetSoundHandle((BSAudioManager_QInstance()), DAT_143783460, &apArg2->m20, 0.0f, 0x10, 0);
            BSSoundHandle_Play(DAT_143783460);
        }
    }
}
}   // namespace f4m_140beb0d0

// @f4 0x140beba00
// WorkbenchMenuBase::ModChoiceData::ModChoiceData   workbenchmenubase.cpp:856
namespace f4m_140beba10 {
class TESBoundObject;
class TESForm;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_base);

struct PerkRankArray
{
	PerkRankArray()
	{
		BSTArrayHeapAllocator_ctor(&allocator);
		BSTArrayBase_ctor(&base);
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

struct RequiredItemArray;

class BGSConstructibleObject
{
public:
	void BGSConstructibleObject_CalcRequiredItemListForTier(RequiredItemArray*& a_items, uint32_t a_tier) const;
};

class WorkbenchMenuBase
{
public:
	class ModChoiceData
	{
	public:
		ModChoiceData(BGSConstructibleObject* a_recipe, TESBoundObject* a_object, uint8_t a_tier);
		void WorkbenchMenuBase_ModChoiceData_FillPerkRankInfo();

		TESBoundObject* object;              // 00
		BGSConstructibleObject* recipe;      // 08
		RequiredItemArray* requiredItems;    // 10
		PerkRankArray perkRanks;             // 18
		uint8_t tier;                        // 30
		int8_t perkRank;                     // 31
	};
};

// src: PC_PDB_2019 0x140beba10
WorkbenchMenuBase::ModChoiceData::ModChoiceData(BGSConstructibleObject* a_recipe, TESBoundObject* a_object, uint8_t a_tier) :
	object(a_object),
	recipe(a_recipe),
	requiredItems(0),
	tier(a_tier),
	perkRank(-1)
{
	if (recipe)
		recipe->BGSConstructibleObject_CalcRequiredItemListForTier(requiredItems, a_tier);
	WorkbenchMenuBase_ModChoiceData_FillPerkRankInfo();
}
}   // namespace f4m_140beba10

// @f4 0x140bebbb0
// WorkbenchMenuBase::ModChoiceData::ModChoiceData   workbenchmenubase.cpp:880
namespace f4m_140bebbc0 {
// The engine's dynamic array, built on the shared allocator and base types.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator); // constructor
void BSTArrayBase_ctor(BSTArrayBase* base);               // constructor
void BSTArray_CopyTo(const ItemArray* source, ItemArray* destination);

struct SharedObject;
void BGSTypedFormValuePair_Copy(SharedObject** reference, SharedObject* object); // assigns a counted reference

struct Record
{
    Record* WorkbenchMenuBase_ModChoiceData_ctor(const Record& source);

    uint64_t      unk00;
    uint64_t      unk08;
    SharedObject* shared; // 0x10
    ItemArray     items;  // 0x18
    bool          unk30;
    bool          unk31;
};

// Copy constructor, written out by hand.
Record* Record::WorkbenchMenuBase_ModChoiceData_ctor(const Record& source)
{
    unk00 = source.unk00;
    unk08 = source.unk08;
    shared = NULL;
    BSTArrayHeapAllocator_ctor(&items.allocator);
    BSTArrayBase_ctor(&items.base);
    unk30 = source.unk30;
    unk31 = source.unk31;
    BGSTypedFormValuePair_Copy(&shared, source.shared);
    BSTArray_CopyTo(&source.items, &items);
    return this;
}
}   // namespace f4m_140bebbc0

// @f4 0x140bebc90
// WorkbenchMenuBase::ModChoiceData::operator=   workbenchmenubase.cpp:893
namespace f4m_140bebca0 {
void BGSTypedFormValuePair_Copy(char*, char*);
void BSTArray_CopyTo(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* WorkbenchMenuBase_ModChoiceData_op_assign(char* arg0, char* arg1)
{
    if (arg0 != arg1) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(((arg0 + 0x10) - 0x10)) = value1;
        char* value2 = *reinterpret_cast<char**>((arg1 + 0x8));
        *reinterpret_cast<char**>(((arg0 + 0x10) - 0x8)) = value2;
        uint8_t value3 = *reinterpret_cast<uint8_t*>((arg1 + 0x30));
        *reinterpret_cast<uint8_t*>(((arg0 + 0x10) + 0x20)) = value3;
        uint8_t value4 = *reinterpret_cast<uint8_t*>((arg1 + 0x31));
        *reinterpret_cast<uint8_t*>(((arg0 + 0x10) + 0x21)) = value4;
        char* value5 = *reinterpret_cast<char**>((arg1 + 0x10));
        BGSTypedFormValuePair_Copy((arg0 + 0x10), value5);
        BSTArray_CopyTo((arg1 + 0x18), (arg0 + 0x18));
    }
    return arg0;
}
}   // namespace f4m_140bebca0

// @f4 0x140bebe40
// WorkbenchMenuBase::GetInventoryFilterFlag   workbenchmenubase.cpp:559
namespace f4m_140bebe50 {
// src: reasoned (layout by offset)
struct WorkbenchData {
    uint8_t pad000[0x178];
    int8_t workbenchType;  // src: reasoned
};

// A placed workbench.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct WorkbenchReference {
    uint8_t pad000[0xE0];
    WorkbenchData* baseObject;  // src: reasoned
};

// src: modding community (Buffout 4 PDB)
class WorkbenchMenuBase {
public:
    uint32_t GetInventoryFilterFlag();

    uint8_t pad000[0x2F8];
    WorkbenchReference* workbench;  // src: reasoned
};

// The inventory filter for the workbench type (2: 2, 7: 4, else 0).  src: modding community (Buffout 4 PDB, name);
// body src: reasoned
uint32_t WorkbenchMenuBase::GetInventoryFilterFlag()
{
    if (workbench) {
        int type = workbench->baseObject->workbenchType;
        switch (type) {
        case 2:
            return 2;
        case 7:
            return 4;
        }
    }
    return 0;
}
}   // namespace f4m_140bebe50

// @f4 0x140bebe80
// WorkbenchMenuBase::UpdateMenu   workbenchmenubase.cpp:329
namespace f4m_140bebe90 {
// src: PC_PDB_2019 0x140bebe90
// WorkbenchMenuBase::UpdateMenu

class TESForm;
class TESObjectREFR;
class NiRTTI;
class NiCamera;
class NiAVObject;
class NiNode;

extern const float DAT_142c48d60; // 1.0f
extern const char DAT_142d28830[]; // "RegisterComponents"
extern const char DAT_142d289d8[]; // "Interface/GunModMenu/ModMenuRenderMesh.nif"
extern const char DAT_142d28a08[]; // "ModMenuRenderMesh:0"
extern float DAT_1437833f0;        // fExamine3DScreenPositionX.uValue.i
extern float DAT_143783408;        // fExamine3DScreenPositionY.uValue.i
extern float DAT_143783438;        // fWorkbenchItemScreenScale.uValue.f
extern unsigned DAT_143783450;     // uModConsumptionSoundTime.uValue.u
extern BSFixedString strWorkbenchItem3D_f; // strWorkbenchItem3D
extern unsigned __int64 DAT_145b5b6d8; // appTimer.uiLastTime

void BSFixedString_op_assign(BSFixedString* dst, const BSFixedString* src); // BSFixedString::operator=

class NiObject : public NiRefObject
{
public:
	virtual const NiRTTI* GetRTTI() const; // slot 2
	virtual NiNode* IsNode();              // slot 3
	virtual NiNode* IsFadeNode();          // slot 4
};

NiObject* NiObject_Clone(NiObject* obj); // NiObject::Clone
void NiAVObject_Update(NiAVObject* obj, void* updateData); // NiAVObject::Update

template <class T>
class NiPointer
{
public:
	T* m_pObject;
};

struct NiUpdateData
{
	float time;                   // 0x00
	NiCamera* camera;             // 0x08
	unsigned __int64 updateFlags; // 0x10
	unsigned int updatePass;      // 0x18
};

class NiAVObject : public NiObject
{
public:
	unsigned char pad010[0x50]; // 0x10..0x60
	NiPoint3 m_kLocalTranslate; // 0x60
};

class NiNode : public NiAVObject
{
};

namespace BSModelDB
{
struct DBTraits
{
	struct ArgsType
	{
		void* textureSubstitutions; // 0x00
		unsigned char flags;        // 0x08
		unsigned char pad09[7];     // 0x09
	};
};
}

void* BSModelDB_Demand(const char* path, NiPointer<NiNode>* result, BSModelDB::DBTraits::ArgsType* args); // BSModelDB::Demand

namespace Interface3D
{
class Renderer
{
public:
	unsigned char pad00[0x54];
	bool bUseFullPremultAlpha; // 0x54
};
}

Interface3D::Renderer* Interface3D_Renderer_Create(BSFixedString* name, unsigned int id, float f, bool b); // Interface3D::Renderer::Create
void Interface3D_Renderer_Enable(Interface3D::Renderer* renderer, bool b); // Interface3D::Renderer::Enable
void Interface3D_Renderer_MainScreen_SetBackgroundMode(Interface3D::Renderer* renderer, unsigned int mode); // Interface3D::Renderer::MainScreen_SetBackgroundMode
void Interface3D_Renderer_MainScreen_SetScreenAttached3D(Interface3D::Renderer* renderer, NiNode* node); // Interface3D::Renderer::MainScreen_SetScreenAttached3D
void Interface3D_Renderer_MainScreen_RegisterGeometryRequiringFullViewport(Interface3D::Renderer* renderer, NiNode* node); // Interface3D::Renderer::MainScreen_RegisterGeometryRequiringFullViewport
void Interface3D_Renderer_Offscreen_SetRenderTargetSize(Interface3D::Renderer* renderer, unsigned int size); // Interface3D::Renderer::Offscreen_SetRenderTargetSize
void Interface3D_Renderer_Offscreen_SetDisplayMode(Interface3D::Renderer* renderer, unsigned int mode, const char* name, void* p); // Interface3D::Renderer::Offscreen_SetDisplayMode
void Interface3D_Renderer_Offscreen_SetPostEffect(Interface3D::Renderer* renderer, unsigned int effect); // Interface3D::Renderer::Offscreen_SetPostEffect

class Inventory3DManager
{
public:
	unsigned char pad000[0xC0];      // 0x000
	BSFixedString str3DRendererName; // 0x0C0
	unsigned char pad0C8[0x140 - 0xC8];
};

void Inventory3DManager_Begin3D(Inventory3DManager* mgr); // Inventory3DManager::Begin3D
void Inventory3DManager_SetModelScreenPosition(Inventory3DManager* mgr, NiPoint3* pos, bool b); // Inventory3DManager::SetModelScreenPosition

class BGSInventoryList
{
public:
	unsigned char pad[0x80];
};

class ExtraDataList;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
	T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount
{
};

namespace Rumble
{
struct AutoRumblePause
{
	bool bPaused;
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
	Allocator _allocator; // 0x00: data, capacity
	BSTArrayBase _base;   // 0x10: size
};

class GameMenuBase
{
public:
	virtual ~GameMenuBase();
	void* unk08;                  // 0x08
	void* unk10;                  // 0x10
	void* unk18;                  // 0x18
	void* pObjectInterface;       // 0x20
	unsigned int Type;            // 0x28
	unsigned int pad2C;           // 0x2C
	void* pStringManaged;         // 0x30
	unsigned char pad38[0xE0 - 0x38];
};

class WorkbenchMenuBase : public GameMenuBase
{
public:
	NiPointer<TESObjectREFR> spSharedContainerRef;                                // 0x0E0
	NiPointer<TESObjectREFR> spWorkbenchContainerRef;                              // 0x0E8
	BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> SharedContainersA;  // 0x0F0
	unsigned char pad108[8];                                                       // 0x108
	Inventory3DManager _3DModelManager;                                            // 0x110
	BGSInventoryList OptimizedAutoBuildInv;                                        // 0x250
	BSTArray<void*, BSTArrayHeapAllocator> ModChoiceArray;                         // 0x2D0
	unsigned int uiModChoiceIndex;                                                 // 0x2E8
	unsigned int uiLastModChoiceIndex;                                             // 0x2EC
	bool bRepairing;                                                               // 0x2F0
	bool bQueueHide;                                                               // 0x2F1
	bool bHiding;                                                                  // 0x2F2
	bool VATSWasEnabled;                                                           // 0x2F3
	unsigned int pad2F4;                                                           // 0x2F4
	NiPointer<TESObjectREFR> spWorkbenchRef;                                       // 0x2F8
	BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spRecipeExtraDataList; // 0x300
	NiPointer<NiNode> spdbItem3DGeometry;                                          // 0x308
	BSTArray<TESForm*, BSTArrayHeapAllocator> QueuedCraftingComponentsA;           // 0x310
	unsigned __int64 uiSoundTimer;                                                 // 0x328
	unsigned int eHighlightMode;                                                   // 0x330
	Rumble::AutoRumblePause AutoRumblePause;                                      // 0x334
	bool bInitialized;                                                             // 0x335
	bool bSoundsQueued;                                                            // 0x336

	// src: PC_PDB_2019 0x140bebe90
	virtual void UpdateMenu();
};

void WorkbenchMenuBase_PlayCraftingUseSound(WorkbenchMenuBase* menu, TESForm* form, bool last); // WorkbenchMenuBase::PlayCraftingUseSound
bool IMenu_IsMenuDisplayEnabled(WorkbenchMenuBase* menu); // IMenu::IsMenuDisplayEnabled
void IMenu_SetMenuCanBeVisible(WorkbenchMenuBase* menu, bool canBeVisible); // IMenu::SetMenuCanBeVisible
void Value_ObjectInterface_Invoke(void* objectInterface, void* stringManaged, void* a3, const char* method, void* a5, unsigned __int64 a6, bool a7); // Scaleform::GFx::Value::ObjectInterface::Invoke

// src: PC_PDB_2019 0x140bebe90
void WorkbenchMenuBase::UpdateMenu()
{
	if (!this->bInitialized)
	{
		struct InitLocals
		{
			BSModelDB::DBTraits::ArgsType dbArgs;
			NiPoint3 itemLoc;
		};
		InitLocals initLocals;
		NiUpdateData updateData;
		NiPointer<NiNode> spgeom;

		this->bInitialized = true;
		Inventory3DManager_Begin3D(&this->_3DModelManager);

		*(unsigned __int64*)&initLocals.dbArgs.textureSubstitutions = 0;
		initLocals.dbArgs.flags = (initLocals.dbArgs.flags & 0xC0) | 0x3D;

		spgeom.m_pObject = 0;
		BSModelDB_Demand(DAT_142d289d8, &spgeom, &initLocals.dbArgs);

		NiNode* clonedNode;
		if (spgeom.m_pObject != 0)
		{
			NiObject* clonedObject = NiObject_Clone(spgeom.m_pObject);
			clonedNode = clonedObject->IsFadeNode();
		}
		else
		{
			clonedNode = 0;
		}

		NiNode* oldNode = this->spdbItem3DGeometry.m_pObject;
		if (oldNode != clonedNode)
		{
			if (clonedNode != 0)
			{
				clonedNode->IncRefCount();
			}
			this->spdbItem3DGeometry.m_pObject = clonedNode;
			if (oldNode != 0)
			{
				oldNode->DecRefCount();
			}
		}

		Interface3D::Renderer* renderer = Interface3D_Renderer_Create(&strWorkbenchItem3D_f, 7, 0.0f, false);
		Interface3D_Renderer_MainScreen_SetBackgroundMode(renderer, 0);
		Interface3D_Renderer_MainScreen_SetScreenAttached3D(renderer, this->spdbItem3DGeometry.m_pObject);
		Interface3D_Renderer_MainScreen_RegisterGeometryRequiringFullViewport(renderer, this->spdbItem3DGeometry.m_pObject);
		Interface3D_Renderer_Offscreen_SetRenderTargetSize(renderer, 1);
		Interface3D_Renderer_Offscreen_SetDisplayMode(renderer, 2, DAT_142d28a08, 0);

		unsigned int postEffect = 0;
		renderer->bUseFullPremultAlpha = true;
		if (this->spWorkbenchRef.m_pObject != 0)
		{
			unsigned int highlightMode = this->eHighlightMode;
			if (highlightMode == 0)
			{
				postEffect = 4;
			}
			else if (highlightMode == 1)
			{
				postEffect = 5;
			}
		}
		Interface3D_Renderer_Offscreen_SetPostEffect(renderer, postEffect);

		NiNode* geometry = this->spdbItem3DGeometry.m_pObject;
		geometry->m_kLocalTranslate.x = 0.0f;
		*(unsigned __int64*)&geometry->m_kLocalTranslate.y = 0x0000000043BB8000ull;

		updateData.time = 0.0f;
		updateData.camera = 0;
		updateData.updateFlags = 0;
		updateData.updatePass = 0;
		NiAVObject_Update(this->spdbItem3DGeometry.m_pObject, &updateData);

		BSFixedString_op_assign(&this->_3DModelManager.str3DRendererName, &strWorkbenchItem3D_f);

		initLocals.itemLoc.x = DAT_1437833f0;
		initLocals.itemLoc.y = DAT_143783408;
		initLocals.itemLoc.z = DAT_142c48d60 / DAT_143783438;
		Inventory3DManager_SetModelScreenPosition(&this->_3DModelManager, &initLocals.itemLoc, true);

		Value_ObjectInterface_Invoke(this->pObjectInterface, this->pStringManaged, 0, DAT_142d28830, 0, 0i64, (this->Type & 0x8Fu) == 10);

		IMenu_SetMenuCanBeVisible(this, true);
		if (IMenu_IsMenuDisplayEnabled(this))
		{
			Interface3D_Renderer_Enable(renderer, false);
		}

		NiNode* spgeomNode = spgeom.m_pObject;
		if (spgeomNode != 0)
		{
			spgeomNode->DecRefCount();
		}
	}

	if (this->bSoundsQueued)
	{
		unsigned __int64 lastTime = DAT_145b5b6d8;
		if (lastTime - this->uiSoundTimer > DAT_143783450)
		{
			unsigned int size = this->QueuedCraftingComponentsA._base.size;
			if (size != 0)
			{
				TESForm** buffer = (TESForm**)this->QueuedCraftingComponentsA._allocator.data;
				WorkbenchMenuBase_PlayCraftingUseSound(this, buffer[size - 1], size == 1);
				--this->QueuedCraftingComponentsA._base.size;
				lastTime = DAT_145b5b6d8;
			}
			this->uiSoundTimer = lastTime;
		}
	}
}
}   // namespace f4m_140bebe90

// @f4 0x140bec1b0
// WorkbenchMenuBase::SetHighlightMode   workbenchmenubase.cpp:647
namespace f4m_140bec1c0 {
extern uint8_t strWorkbenchItem3D_f;
void* Interface3D_Renderer_GetByName(void* registry);
void Interface3D_Renderer_Offscreen_SetPostEffect(void* target, uint32_t state);

// An object that tracks a mode and reports it to a shared target.
struct ModeOwner {
    uint8_t unknown000[0x2f8];
    void* active;
    uint8_t unknown300[0x30];
    int32_t mode;

    void WorkbenchMenuBase_SetHighlightMode(int32_t newMode);
};

// Stores the new mode and passes the matching state to the target when it exists.
void ModeOwner::WorkbenchMenuBase_SetHighlightMode(int32_t newMode)
{
    mode = newMode;
    void* target = Interface3D_Renderer_GetByName(&strWorkbenchItem3D_f);
    if (target) {
        uint32_t state = 0;
        if (active) {
            if (mode == 0) {
                state = 4;
            } else if (mode == 1) {
                state = 5;
            }
        }
        Interface3D_Renderer_Offscreen_SetPostEffect(target, state);
    }
}
}   // namespace f4m_140bec1c0

// @f4 0x140bec220
// WorkbenchMenuBase::UpdateOptimizedAutoBuildInv   workbenchmenubase.cpp:636
namespace f4m_140bec230 {
struct Object_140bec230
{
    uint8_t unk000[0xe0];
    void* unk0e0;                   
    uint8_t unk0e8[0x250 - 0xe8];
    uint8_t unk250[0x2a8 - 0x250];
    uint8_t unk2a8[0x10];
    uint32_t unk2b8;                
};

extern char DAT_145a690d2;

void WorkbenchMenuBase_BuildSharedContainer(Object_140bec230* self);
void BGSInventoryList_Clear(void* arg);
void TESObjectREFR_CopyInventoryList(void* a, void* b, uint8_t c);
uint32_t ArrayPartitionRecursive_f(void* self, const char* str, uint32_t a, uint32_t b);
void ArrayQuickSortRecursive_f(void* self, const char* str, uint32_t a, uint32_t b);

void WorkbenchMenuBase_UpdateOptimizedAutoBuildInv(Object_140bec230* self)
{
    WorkbenchMenuBase_BuildSharedContainer(self);
    BGSInventoryList_Clear(self->unk250);
    TESObjectREFR_CopyInventoryList(self->unk0e0, self->unk250, 1);

    uint8_t* list = self->unk2a8;
    uint32_t count = *(uint32_t*)(list + 0x10);
    if (count > 1) {
        --count;
        if (count != 0) {
            uint32_t index = ArrayPartitionRecursive_f(list, &DAT_145a690d2, 0, count);
            if (index != 0)
                ArrayQuickSortRecursive_f(list, &DAT_145a690d2, 0, index - 1);
            uint32_t last = *(uint32_t*)(list + 0x10) - 1;
            if (index < last)
                ArrayQuickSortRecursive_f(list, &DAT_145a690d2, index + 1, count);
        }
    }
}
}   // namespace f4m_140bec230

// @f4 0x140bec2e0
// WorkbenchMenuBase::BuildCanceled   workbenchmenubase.cpp:507
namespace f4m_140bec2f0 {
class CookingMenu;

// src: RTTI (slot 22 of CookingMenu's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void WorkbenchMenuBase_BuildCanceled(CookingMenu* object)
{
}
}   // namespace f4m_140bec2f0

// @f4 0x140bec2f0
// WorkbenchMenuBase::GetWorkbenchHasInventory   workbenchmenubase.cpp:629
namespace f4m_140bec300 {
class CookingMenu;

bool WorkbenchMenuBase_GetWorkbenchHasInventory(const CookingMenu*)
{
    return false;
}
}   // namespace f4m_140bec300

// @f4 0x140bec300
// WorkbenchMenuBase::QCurrentModChoiceData   workbenchmenubase.cpp:514
namespace f4m_140bec310 {
uint64_t WorkbenchMenuBase_QCurrentModChoiceData(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x2e8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x2e0);
    if (!(value1 >= value2)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2d0);
        return ((static_cast<uint64_t>(value1) * 0x38) + value3);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140bec310

// @f4 0x140bec330
// WorkbenchMenuBase::ShowBuildFailureMessage   workbenchmenubase.cpp:659
namespace f4m_140bec340 {
extern void* DAT_143732338;

void SendHUDMessage_ShowHUDMessage(void*, int, bool, bool);

void WorkbenchMenuBase_ShowBuildFailureMessage()
{
    SendHUDMessage_ShowHUDMessage(DAT_143732338, 0, true, true);
}
}   // namespace f4m_140bec340

// @f4 0x140bec350
// WorkbenchMenuBase::RemoveItemFromWorkshopContainers   workbenchmenubase.cpp:817
namespace f4m_140bec360 {
class TESBoundObject;
class TESObjectREFR;

struct BSPointerHandle {
    unsigned int uiHandle;
};

struct RemoveItemData {
    struct StackData {
        unsigned int uiCapacity : 31;
        unsigned int uiUsingInternalBuffer : 1;
        union {
            void* pExternal;
            unsigned int uiStack[4];
        };
        BSTArrayBase base;
    } stackData;

    TESBoundObject* pObject;
    int iNumber;
    int eReason;
    TESObjectREFR* pOtherContainer;
    void* pDropLoc;
    void* pRotate;
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void IncRefCount() {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR {
public:
    virtual void v00() {} virtual void v01() {} virtual void v02() {} virtual void v03() {}
    virtual void v04() {} virtual void v05() {} virtual void v06() {} virtual void v07() {}
    virtual void v08() {} virtual void v09() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {}
    virtual void v16() {} virtual void v17() {} virtual void v18() {} virtual void v19() {}
    virtual void v20() {} virtual void v21() {} virtual void v22() {} virtual void v23() {}
    virtual void v24() {} virtual void v25() {} virtual void v26() {} virtual void v27() {}
    virtual void v28() {} virtual void v29() {} virtual void v30() {} virtual void v31() {}
    virtual void v32() {} virtual void v33() {} virtual void v34() {} virtual void v35() {}
    virtual void v36() {} virtual void v37() {} virtual void v38() {} virtual void v39() {}
    virtual void v40() {} virtual void v41() {} virtual void v42() {} virtual void v43() {}
    virtual void v44() {} virtual void v45() {} virtual void v46() {} virtual void v47() {}
    virtual void v48() {} virtual void v49() {} virtual void v50() {} virtual void v51() {}
    virtual void v52() {} virtual void v53() {} virtual void v54() {} virtual void v55() {}
    virtual void v56() {} virtual void v57() {} virtual void v58() {} virtual void v59() {}
    virtual void v60() {} virtual void v61() {} virtual void v62() {} virtual void v63() {}
    virtual void v64() {} virtual void v65() {} virtual void v66() {} virtual void v67() {}
    virtual void v68() {} virtual void v69() {} virtual void v70() {} virtual void v71() {}
    virtual void v72() {} virtual void v73() {} virtual void v74() {} virtual void v75() {}
    virtual void v76() {} virtual void v77() {} virtual void v78() {} virtual void v79() {}
    virtual void v80() {} virtual void v81() {} virtual void v82() {} virtual void v83() {}
    virtual void v84() {} virtual void v85() {} virtual void v86() {} virtual void v87() {}
    virtual void v88() {} virtual void v89() {} virtual void v90() {} virtual void v91() {}
    virtual void v92() {} virtual void v93() {} virtual void v94() {} virtual void v95() {}
    virtual void v96() {} virtual void v97() {} virtual void v98() {} virtual void v99() {}
    virtual void v100() {} virtual void v101() {} virtual void v102() {} virtual void v103() {}
    virtual void v104() {} virtual void v105() {} virtual void v106() {} virtual void v107() {}
    virtual void v108() {}
    virtual void RemoveItem(BSPointerHandle* apOutHandle, RemoveItemData* apData);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct NiPointerRef {
    TESObjectREFR* m_pObject;
};

struct SharedContainersIterator {
    NiPointerRef* pCurrent;
    SharedContainersIterator() {}
    SharedContainersIterator(NiPointerRef* p) : pCurrent(p) {}
};
struct SharedContainersArray : BSTArrayHeapAllocator, BSTArrayBase {
    SharedContainersIterator begin() const { return SharedContainersIterator(size == 0 ? 0 : reinterpret_cast<NiPointerRef*>(data)); }
    NiPointerRef* end() const { return size == 0 ? 0 : reinterpret_cast<NiPointerRef*>(data) + size; }
};

class GameMenuBase {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
};

class WorkbenchMenuBase : public GameMenuBase {
public:
    NiPointerRef spSharedContainerRef;
    NiPointerRef spWorkbenchContainerRef;
    SharedContainersArray SharedContainersA;

protected:
    void RemoveItemFromWorkshopContainers(TESBoundObject* apObj, unsigned int auiCount);
};

unsigned int TESObjectREFR_GetInventoryObjectCount(TESObjectREFR* apObject, TESBoundObject* apItem);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTSmallArrayHeapAllocatorCore_Deallocate(RemoveItemData::StackData* apAllocator);

// src: PC_PDB_2019 0x140bec360
void WorkbenchMenuBase::RemoveItemFromWorkshopContainers(TESBoundObject* apObj, unsigned int auiCount) {
    if (apObj != 0) {
        unsigned int uiRemaining = auiCount;
        if (uiRemaining != 0) {
            BSPointerHandle removedHandle;
                        SharedContainersIterator it[1];
            it[0] = SharedContainersA.begin();
            NiPointerRef* itEnd = SharedContainersA.end();
            for (; it[0].pCurrent != itEnd; ++it[0].pCurrent) {
                NiPointerRef& spRef = *it[0].pCurrent;
                TESObjectREFR* pObject = spRef.m_pObject;
                if (pObject != 0) {
                    pObject->handleRefObject.IncRefCount();
                    unsigned int uiHave = TESObjectREFR_GetInventoryObjectCount(pObject, apObj);
                    unsigned int uiNumber = uiHave < uiRemaining ? uiHave : uiRemaining;

                    RemoveItemData remdata;
                    remdata.stackData.uiCapacity = 0;
                    remdata.stackData.uiUsingInternalBuffer |= 1;
                    BSTArrayBase_ctor(&remdata.stackData.base);
                    remdata.pObject = apObj;
                    remdata.iNumber = uiNumber;
                    remdata.eReason = 0;
                    remdata.pOtherContainer = 0;
                    remdata.pDropLoc = 0;
                    remdata.pRotate = 0;

                    pObject->RemoveItem(&removedHandle, &remdata);
                    uiRemaining -= uiNumber;

                    if (remdata.stackData.uiUsingInternalBuffer != 0 || remdata.stackData.pExternal != 0) {
                        BSTSmallArrayHeapAllocatorCore_Deallocate(&remdata.stackData);
                        remdata.stackData.base.size = 0;
                    }
                    BSTArrayBase_dtor(&remdata.stackData.base);
                }
                if (uiRemaining == 0) {
                    if (pObject != 0) pObject->handleRefObject.DecRefCount();
                    break;
                }
                if (pObject != 0) pObject->handleRefObject.DecRefCount();
            }
        }
    }
}
}   // namespace f4m_140bec360

// @f4 0x140bec520
// `anonymous namespace'::StopBackgroundSoundLoop   workbenchmenubase.cpp:475
namespace f4m_140bec530 {
void BSSoundHandle_Stop(void*);
uint8_t BSSoundHandle_IsValid(void*);

void StopBackgroundSoundLoop_f(void* object)
{
    if (BSSoundHandle_IsValid(object) != 0) {
        BSSoundHandle_Stop(object);
    }
}
}   // namespace f4m_140bec530

// @f4 0x140bec570
// <lambda_7a9d09f809625782f34eedcc49f0b2f0>::operator()   workbenchmenubase.cpp:605
namespace f4m_140bec580 {
void BGSInventoryList_AddItem(char*, char*, uint16_t, char*, uint16_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_7a9d09f8_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint16_t value2 = *reinterpret_cast<uint16_t*>((arg1 + 0x8));
    char* value3 = *reinterpret_cast<char**>(arg1);
    char* value4 = *reinterpret_cast<char**>((value1 + 0x300));
    char* value5 = *reinterpret_cast<char**>(arg0);
    BGSInventoryList_AddItem(value5, value3, value2, value4, 0);
    return 1;
}
}   // namespace f4m_140bec580

// @f4 0x140bec6d0
// <lambda_bb6d3378bb042b4157b49ae3fd568b68>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bec6e0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_bb6d3378_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bec6e0

// @f4 0x140bec750
// <lambda_ad24f9d82ef35e94b4f0ef566ffe42a7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bec760 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ad24f9d8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bec760

// @f4 0x140bec7d0
// <lambda_6f88caecc15947f777d916c3a03b2efb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bec7e0 {
struct TrackedObject;

// Registry inside the global manager at 0x200.
struct ObjectRegistry
{
    uint8_t registryData[0x8];
};

// Global manager owning the registry.
struct RegistryManager
{
    uint8_t pad000[0x200];
    ObjectRegistry registry;  // 0x200
};

extern RegistryManager* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry_3(ObjectRegistry* registry, TrackedObject* object, uint32_t id);

// Visitor callback: registers each present object under the id; returns false to keep visiting.
bool lambda_6f88caec_op_call(const uint32_t* id, TrackedObject* const* object)
{
    if (*object)
        BSResource_Streamer_RescheduleEntry_3(&DAT_1458d0800->registry, *object, *id);
    return false;
}
}   // namespace f4m_140bec7e0

// @f4 0x140bec850
// <lambda_f767946ac5f1b139014ffed8d5923ee4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bec860 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f767946a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bec860

// @f4 0x140bec8d0
// <lambda_f4167d2036b6290b6683880315e0a7c2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bec8e0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f4167d20_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bec8e0

// @f4 0x140bec960
// <lambda_c47276b8077cd60264e3dbd86a881d94>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bec970 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bec970 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bec970 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bec970* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140bec970* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_c47276b8_op_call(void* context, Entry140bec970** item)
{
    EntryManager140bec970* manager = DAT_1438ccfd0;
    Entry140bec970* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bec970

// @f4 0x140bec9b0
// <lambda_c47276b8077cd60264e3dbd86a881d94>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bec9c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c47276b8(ManagedObject* const& object)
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
}   // namespace f4m_140bec9c0

// @f4 0x140beca10
// <lambda_7f2f6d9435be8a51b34669286099dc06>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140beca20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7f2f6d94_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140beca20

// @f4 0x140beca60
// <lambda_7f2f6d9435be8a51b34669286099dc06>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140beca70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7f2f6d94(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140beca70

// @f4 0x140becac0
// <lambda_57cb0f8489f1bed8fdbd9b6bbad02ded>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140becad0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_57cb0f84_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140becad0

// @f4 0x140becae0
// <lambda_57cb0f8489f1bed8fdbd9b6bbad02ded>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140becaf0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_57cb0f84(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140becaf0

// @f4 0x140becb10
// <lambda_01dba64ec4c1bd10f17114867ddf1955>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140becb20 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_01dba64e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140becb20

// @f4 0x140becb30
// <lambda_01dba64ec4c1bd10f17114867ddf1955>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140becb40 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_01dba64e(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140becb40

// @f4 0x140becb80
// <lambda_a3da316f152fa7c7ccedfbb7729598bd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140becb90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_a3da316f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140becb90

// @f4 0x140becba0
// <lambda_a3da316f152fa7c7ccedfbb7729598bd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140becbb0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_a3da316f(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140becbb0

// @f4 0x140becc10
// BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator>::Add<NiPointer<PlayerCharacter> >   bstarray.inl:629
namespace f4m_140becc20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void** m0;
    uint32_t m8;
    uint8_t padc[0x4];
    uint8_t m10;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x20];
    uint8_t m20;
    uint8_t pad21[0x7];
    int32_t m28;
};

struct Object4
{
    Object3* m0;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int32_t m8;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int32_t m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c4a948[];
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

uint32_t BSTArray_Add(Object* aP0, Object2* apArg1)
{
    StackObj20 allocatorFunctor;
    allocatorFunctor.m0 = DAT_142c4a948;
    allocatorFunctor.m8 = aP0;

    uint32_t index = BSTArrayBase_AddUninitialized((uint8_t*)aP0 + 0x10, &allocatorFunctor, aP0->m8, 8);
    int32_t decrementValue = -1;

    if (index != 0xffffffff)
    {
        Object3* item = apArg1->m0;
        if (item != 0)
        {
            _InterlockedIncrement((long*)&item->m28);
        }

        Object4* destination = (Object4*)(aP0->m0 + index);
        if (destination != 0)
        {
            destination->m0 = item;
            if (item != 0)
            {
                _InterlockedIncrement((long*)&item->m28);
            }
        }

        if (item != 0)
        {
            Object5* refCount = (Object5*)((uint8_t*)item + 0x20);
            int32_t oldCount = _InterlockedExchangeAdd((long*)&refCount->m8, decrementValue);
            if (((oldCount - 1) & 0x3ff) == 0)
            {
                refCount->vf1();
            }
        }
    }

    if (apArg1->m0 != 0)
    {
        Object6* refCount = (Object6*)((uint8_t*)apArg1->m0 + 0x20);
        if ((((_InterlockedExchangeAdd((long*)&refCount->m8, decrementValue)) - 1) & 0x3ff) == 0)
        {
            refCount->vf1();
        }
    }

    return index;
}
}   // namespace f4m_140becc20

// @f4 0x140becdf0
// ArrayPartitionRecursive<BGSInventoryItem,<lambda_1285365fa7318c83fd116141101a06a3>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140bece00 {
enum { miscellaneousForm = 35 };
struct Form {
  char header[26];
  unsigned char type;
};
struct MiscItem : Form {
  char boundObjectAndComponents[181];
  int value;
  char weightComponent[12];
  float weight;
};
struct Entry {
  Form *item;
  void *data;
};
extern bool DAT_145a690d0;
struct ItemOrder {
  static int compare(const Entry &left, const Entry &right) {

    int result = 0;
    if (left.item->type == miscellaneousForm &&
        right.item->type != miscellaneousForm)
      return -1;
    if (left.item->type != miscellaneousForm &&
        right.item->type == miscellaneousForm)
      return 1;
    if (left.item->type == miscellaneousForm &&
        right.item->type == miscellaneousForm) {
      const MiscItem *a = static_cast<const MiscItem *>(left.item);
      const MiscItem *b = static_cast<const MiscItem *>(right.item);
      result = a->value - b->value;
      if (!result)
        result = static_cast<int>(b->weight - a->weight);
    }
    return result;
  }
};
struct Entries {
  Entry *entries;
  Entry &operator[](unsigned index) const { return entries[index]; }
};
extern void BSTArrayInternal_SwapElements(void *left, void *right, void *temporary,
                          unsigned itemSize);

unsigned ArrayPartitionRecursive_f(Entries &array, const ItemOrder &order, unsigned first,
                       unsigned end) {
  unsigned left = first;
  const Entry &pivot = array[first];
  Entry temporary;
  unsigned last = end;
  while (left < last) {
    while (left < last &&
           ((DAT_145a690d0 ? -1 : 1) * order.compare(array[last], pivot) > 0))
      --last;
    while (left < last &&
           (DAT_145a690d0 ? -1 : 1) * order.compare(array[left], pivot) <= 0)
      ++left;
    if (left < last)
      BSTArrayInternal_SwapElements(&array[left], &array[last], &temporary, sizeof(temporary));
  }
  BSTArrayInternal_SwapElements(&array[first], &array[last], &temporary, sizeof(temporary));
  return last;
}
}   // namespace f4m_140bece00

// @f4 0x140bed1f0
// ArrayPartitionRecursive<BGSInventoryItem,<lambda_566394d5df0e0e24db21263cfafa33f9>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140bed200 {
// src: PC_PDB_2019 0x140bed200

class TESForm {
public:
	void* vfptr;
	void* SourceFiles;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned short sInGameFormFlags;
	unsigned char cFormType;

	bool GetFlag(unsigned int aiBit) const { return (iFormFlags >> aiBit) & 1; }
};

class TESBoundObject : public TESForm {
};

class BGSInventoryItem {
public:
	TESBoundObject* pObject;
	void* spStackData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct InventoryItemFunctor {
	static bool Matches(const TESBoundObject* apObject)
	{
		return apObject && apObject->cFormType == 0x23 && apObject->GetFlag(7);
	}

	bool operator()(const BGSInventoryItem& arLeft, const BGSInventoryItem& arRight) const
	{
		const TESBoundObject* pLeft = arLeft.pObject;
		const TESBoundObject* pRight = arRight.pObject;
		return Matches(pLeft) && !Matches(pRight);
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot))
			--uiHigh;
		while (uiLow < uiHigh && !arFunctor(arArray[uiLow], kPivot))
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BGSInventoryItem, InventoryItemFunctor, BSTArrayHeapAllocator>(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>&, const InventoryItemFunctor&, unsigned int, unsigned int);
}   // namespace f4m_140bed200

// @f4 0x140bed330
// ArrayQuickSortRecursive<BGSInventoryItem,<lambda_1285365fa7318c83fd116141101a06a3>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140bed340 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140bed340

// @f4 0x140bed3c0
// ArrayQuickSortRecursive<BGSInventoryItem,<lambda_566394d5df0e0e24db21263cfafa33f9>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140bed3d0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_2(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_2(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140bed3d0

// @f4 0x140bed4e0
// BSTArray<BSTTuple<BGSPerk *,unsigned int>,BSTArrayHeapAllocator>::CopyTo<BSTTuple<BGSPerk *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140bed4f0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140bed4f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140bed4f0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140bed4f0Iterator {
public:
    explicit Unknown140bed4f0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140bed4f0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140bed4f0Iterator& other) const { return item != other.item; }

    T* item;
};

// An item of the array: a pointer and a 32-bit value.
struct Unknown140bed4f0Item {
    Unknown140bed4f0Item(const Unknown140bed4f0Item& other) : unk00(other.unk00), unk08(other.unk08) {}
    Unknown140bed4f0Item& operator=(const Unknown140bed4f0Item& other)
    {
        if (&other != this) {
            unk00 = other.unk00;
            unk08 = other.unk08;
        }
        return *this;
    }

    void* unk00;
    uint32_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown140bed4f0 {
public:
    Unknown140bed4f0Iterator<const Unknown140bed4f0Item> begin() const
    {
        const Unknown140bed4f0Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown140bed4f0Iterator<const Unknown140bed4f0Item>(first);
    }
    Unknown140bed4f0Iterator<const Unknown140bed4f0Item> end() const
    {
        const Unknown140bed4f0Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140bed4f0Iterator<const Unknown140bed4f0Item>(last);
    }

    Unknown140bed4f0Item* Data() const { return static_cast<Unknown140bed4f0Item*>(allocator.data); }
    Unknown140bed4f0Item& operator[](uint32_t index) const { return Data()[index]; }

    void BSTArray_SetSize(uint32_t count);

    void Push(const Unknown140bed4f0Item& item)
    {
        Unknown140bed4f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 16);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) Unknown140bed4f0Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies source into dest, reusing dest's items and growing its block first when it is too small; false when the
// block could not grow.
bool BSTArray_CopyTo(const Unknown140bed4f0& source, Unknown140bed4f0& dest)
{
    if (dest.base.size >= source.base.size) {
        uint32_t i = 0;
        for (auto& item : source) {
            dest[i++] = item;
        }
        dest.BSTArray_SetSize(source.base.size);
        return true;
    }
    if (dest.allocator.capacity < source.base.size) {
        Unknown140bed4f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &dest.allocator;
        bool grown = BSTArrayBase_SetAllocSize(&dest.base, functor, dest.allocator.capacity, source.base.size, 16);
        functor.vtable = DAT_142c496c8;
        if (!grown) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = dest.base.size;
    for (auto& item : source) {
        if (i < count) {
            dest[i++] = item;
        } else {
            dest.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_140bed4f0

// @f4 0x140bed670
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::ForEach<<lambda_7a9d09f809625782f34eedcc49f0b2f0> >   bstarray.h:700
namespace f4m_140bed680 {
struct Tuple_140bed680 {
    void* first;
    uint16_t second;
};

struct Array_140bed680 {
    void* allocator;
    Tuple_140bed680* data;
    uint32_t cap;
    uint32_t pad;
    uint32_t size;

    inline Tuple_140bed680* begin() { return size == 0 ? 0 : data; }
    inline Tuple_140bed680* end() { return size == 0 ? 0 : data + size; }
};

struct ExtraListProvider_140bed680 {
    char pad[0x300];
    void* extraList;
};

struct Ctx_140bed680 {
    void* a;
    ExtraListProvider_140bed680* b;
};

void BGSInventoryList_AddItem(void* a, void* first, uint32_t second, void* extraList, uint16_t flag);

int BSTArray_ForEach(Array_140bed680* arr, Ctx_140bed680* ctx)
{
    Tuple_140bed680* it = arr->begin();
    Tuple_140bed680* last = arr->end();
    for (; it != last; ++it) {
        void* first = it->first;
        uint32_t second = it->second;
        BGSInventoryList_AddItem(ctx->a, first, second, ctx->b->extraList, 0);
    }
    return 1;
}
}   // namespace f4m_140bed680

// @f4 0x140bed710
// QuickSort<BGSInventoryItem,<lambda_1285365fa7318c83fd116141101a06a3>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140bed720 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140bed720

// @f4 0x140bed790
// QuickSort<BGSInventoryItem,<lambda_566394d5df0e0e24db21263cfafa33f9>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140bed7a0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_2(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_2(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_2(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_2(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_2(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_2(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140bed7a0

// @f4 0x140bed840
// BSTArray<BSTTuple<BGSPerk *,unsigned int>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<BGSPerk *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140bed850 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140bed850

// @f4 0x140bed8a0
// BSTArray<BSTTuple<BGSPerk *,unsigned int>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<BGSPerk *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140bed8b0 {
struct BSTTupleBGSPerkUint;  // BSTTuple<BGSPerk*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSPerkUintArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140bed8b0

// @f4 0x140bed9c0
// WorkbenchMenuBase::`scalar deleting destructor'
namespace f4m_140bed9d0 {
extern "C" void WorkbenchMenuBase_dtor(void *obj);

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
    void *WorkbenchMenuBase_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::WorkbenchMenuBase_scalar_deleting_destructor(unsigned int flag)
{
    WorkbenchMenuBase_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140bed9d0

// @f4 0x140beda00
// BSTArray<BSTTuple<BGSPerk *,unsigned int>,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140beda10 {
// BSTTuple<BGSPerk*,uint>
struct BSTTupleBGSPerkUint {
    BSTTupleBGSPerkUint(const BSTTupleBGSPerkUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleBGSPerkUint&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleBGSPerkUintArray::Add(BSTTupleBGSPerkUint&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSPerkUint));
    new (&static_cast<BSTTupleBGSPerkUint*>(data)[index]) BSTTupleBGSPerkUint(static_cast<BSTTupleBGSPerkUint&&>(item));
    return index;
}
}   // namespace f4m_140beda10

// @f4 0x140beda60
// BSTArray<BSTTuple<BGSPerk *,unsigned int>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140beda70 {
// BSTTuple<BGSPerk*,uint>
struct BSTTupleBGSPerkUint {
    BSTTupleBGSPerkUint(const BSTTupleBGSPerkUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSPerkUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSPerkUintArray::Add(const BSTTupleBGSPerkUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSPerkUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSPerkUint*>(data)[index]) BSTTupleBGSPerkUint(item);
    }
    return index;
}
}   // namespace f4m_140beda70

// @f4 0x140bedac0
// BSTArray<BSTTuple<BGSPerk *,unsigned int>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140bedad0 {
uint32_t BSTArrayBase_AddUninitialized(char*, void*, uint32_t, uint32_t);
extern char DAT_142c4a948[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_AddUninitialized(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c4a948;
    uint32_t result2 = BSTArrayBase_AddUninitialized((arg0 + 0x10), &out1, value1, 0x10);
    return result2;
}
}   // namespace f4m_140bedad0

// @f4 0x140bedb00
// BSTArray<BSTTuple<BGSPerk *,unsigned int>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140bedb10 {
struct BSTTupleBGSPerkUint;  // BSTTuple<BGSPerk*,uint>

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSPerkUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140bedb10

// @f4 0x140bedb70
// InterfaceStrings::QRobotModMenu   interfacestrings.h:131
namespace f4m_140bedb80 {
extern int DAT_145a69128;
extern unsigned char DAT_145a69120[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QRobotModMenu_2_destroy_RobotModMenuStr();

void* InterfaceStrings_QRobotModMenu()
{
    if ((DAT_145a69128 & 1) == 0)
    {
        DAT_145a69128 = DAT_145a69128 | 1;
        BSFixedString_ctor(DAT_145a69120, "RobotModMenu");
        atexit_f(QRobotModMenu_2_destroy_RobotModMenuStr);
    }
    return DAT_145a69120;
}
}   // namespace f4m_140bedb80

// @f4 0x140bedbf0
// BSTArray<BSTTuple<BGSPerk *,unsigned int>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140bedc00 {
struct BSTTupleBGSPerkUint;  // BSTTuple<BGSPerk*,uint>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTTupleBGSPerkUintArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BSTTuple<BGSPerk*,uint>) */);
}
}   // namespace f4m_140bedc00

// @f4 0x140bedc30
// BSTArray<BSTTuple<BGSPerk *,unsigned int>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140bedc40 {
struct BSTTupleBGSPerkUint;  // BSTTuple<BGSPerk*,uint>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSPerkUintArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 16  /* sizeof(BSTTuple<BGSPerk*,uint>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSPerk*,uint>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140bedc40

// @f4 0x140bedcc0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_140bedcd0 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_Swap(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_140bedcd0

// @f4 0x140bedd00
// BSTArrayInternal::SwapItems<BGSInventoryItem,16>::Swap   bstarray.inl:1231
namespace f4m_140bedd10 {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_Swap(void* apA, void* apB)
{
	char acBuffer[16];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 16);
}
}   // namespace f4m_140bedd10

// @f4 0x142a8d800
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a8d810 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a8d810

// @f4 0x142a8d820
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a8d830 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a8d830

// @f4 0x142a8d840
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8d850 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8d850

// @f4 0x142a8d850
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8d860 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8d860

// @f4 0x142a8d9c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a8d9d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a8d9d0

// @f4 0x142a8d9e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a8d9f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a8d9f0

// @f4 0x142a8da00
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a8da10 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a8da10

// @f4 0x142a8da90
// `anonymous namespace'::`dynamic initializer for 'strWorkbenchItem3D''   workbenchmenubase.cpp:90
namespace f4m_142a8daa0 {
class BSFixedString;

extern BSFixedString strWorkbenchItem3D_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strWorkbenchItem3D();

// src: The initializer's string literal supplies the name.
void InitializeWorkbenchItem3DFixedString()
{
    BSFixedString_ctor(&strWorkbenchItem3D_f, "WorkbenchItem3D");
    atexit_f(destroy_strWorkbenchItem3D);
}
}   // namespace f4m_142a8daa0

// @f4 0x142a8db20
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8db30 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69114;
extern float DAT_145a69118;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a69114 = fBS2HkScaleSC_f;
    DAT_145a69118 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a8db30

// @f4 0x142a8db50
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8db60 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69104;
extern float DAT_145a69108;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a69104 = fHk2BSScaleSC;
    DAT_145a69108 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8db60

// @f4 0x142bd1b50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd1b60 {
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
void DestroyNiPtrArray_142bd1b60() {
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
}   // namespace f4m_142bd1b60

// @f4 0x142bd1c20
// `InterfaceStrings::QRobotModMenu'::`2'::`dynamic atexit destructor for 'RobotModMenuStr''
namespace f4m_142bd1c30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a69120;
void BSFixedString_dtor(void *object);

void QRobotModMenu_2_destroy_RobotModMenuStr() { BSFixedString_dtor(&DAT_145a69120); }
}   // namespace f4m_142bd1c30

// @f4 0x142bd1d30
// `anonymous namespace'::`dynamic atexit destructor for 'strWorkbenchItem3D''
namespace f4m_142bd1d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strWorkbenchItem3D_f;
void BSFixedString_dtor(void *object);

void destroy_strWorkbenchItem3D() { BSFixedString_dtor(&strWorkbenchItem3D_f); }
}   // namespace f4m_142bd1d40
