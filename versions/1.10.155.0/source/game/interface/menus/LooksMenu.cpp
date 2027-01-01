#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140b3baa0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140b3bab0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140b3bab0

// @f4 0x140b3bac0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140b3bad0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140b3bad0

// @f4 0x140b3bb00
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140b3bb10 {
// mov eax, dword ptr [rdx]. // src: reasoned name

void* lambda_3917b636_ctor(void* self, void* a2, void* a3, void* a4)
{
    *(int*)((char*)self + 0) = *(int*)((char*)a2 + 0);
    return self;
}
}   // namespace f4m_140b3bb10

// @f4 0x140b3bb10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b3bb20 {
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
}   // namespace f4m_140b3bb20

// @f4 0x140b3bb80
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b3bb90 {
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
}   // namespace f4m_140b3bb90

// @f4 0x140b3bbf0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140b3bc00 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140b3bc00

// @f4 0x140b3bc50
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140b3bc60 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140b3bc60;

class Checker_140b3bc60 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140b3bc60* a_item);  // 20
};

struct Callback_140b3bc60 {
    bool*              result;   // 00
    Checker_140b3bc60* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140b3bc60* a_item);
};

uint32_t Callback_140b3bc60::lambda_8070c6ed_op_call(void* a_key, Item_140b3bc60* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140b3bc60

// @f4 0x140b3bc90
// LooksMenuUtils::ResetLooksMenuUtilsOnModGameReset   looksmenu.cpp:162
namespace f4m_140b3bca0 {
// LooksMenuUtils::ResetLooksMenuUtilsOnModGameReset // src: PDB 1.10.155
// Unloads both cached chargen preset-texture sets, drops the face-gen mesh
// cache and releases the two BGSChargenUtils singletons.

extern void *LooksMenuUtils_pChargenUtils[2];          // LooksMenuUtils::pChargenUtils[2]
extern void *DAT_1458d0880;             // BSFaceGenManager pinstanceS
extern unsigned char DAT_1438cc980[];   // MemoryManager instance buffer
extern unsigned int DAT_1438cce00;      // MemoryManager uiinitFence

void BGSChargenUtils_UnloadAllPresetTextures(void *);                       // BGSChargenUtils::UnloadAllPresetTextures
void BSFaceGenManager_UnloadAllCachedModelMeshData(void *);                       // BSFaceGenManager::UnloadAllCachedModelMeshData
void BGSChargenUtils_dtor(void *);                       // BGSChargenUtils::~BGSChargenUtils
void MemoryManager_UpdateInitState(void *, void *);               // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(void *, void *, bool);         // MemoryManager::Deallocate

void LooksMenuUtils_ResetLooksMenuUtilsOnModGameReset()
{
    if (LooksMenuUtils_pChargenUtils[0])
        BGSChargenUtils_UnloadAllPresetTextures(LooksMenuUtils_pChargenUtils[0]);
    if (LooksMenuUtils_pChargenUtils[1])
        BGSChargenUtils_UnloadAllPresetTextures(LooksMenuUtils_pChargenUtils[1]);

    BSFaceGenManager_UnloadAllCachedModelMeshData(DAT_1458d0880);

    void *pChargen0 = LooksMenuUtils_pChargenUtils[0];
    if (pChargen0)
    {
        BGSChargenUtils_dtor(pChargen0);
        if (DAT_1438cce00 != 2u)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, pChargen0, false);
    }

    void *pChargen1 = LooksMenuUtils_pChargenUtils[1];
    if (pChargen1)
    {
        BGSChargenUtils_dtor(pChargen1);
        if (DAT_1438cce00 != 2u)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, pChargen1, false);
    }

    LooksMenuUtils_pChargenUtils[1] = LooksMenuUtils_pChargenUtils[0] = nullptr;
}
}   // namespace f4m_140b3bca0

// @f4 0x140b3bd70
// LooksInputRepeatHandler::LooksInputRepeatHandler   looksmenu.cpp:2550
namespace f4m_140b3bd80 {
struct Object_140b3bd80 {
    void* data;                       
};

struct Handler_140b3bd80 {
    const void* dispatch;             
    bool enabled;                     
    uint32_t unk0c;                   
    uint32_t counts[3];               
    float slowThreshold;              
    float fastThreshold;              
    Object_140b3bd80* names[3];  
    bool active[3];                   
    bool unk43;                       
    bool unk44;                       
    bool finalFlag;                   
};

extern const void* const DAT_142d1e288[];
extern float DAT_14377e200;
extern float DAT_14377e1e8;
extern Object_140b3bd80 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern uint8_t QEmptyString_2_destroy_empty;

void BSFixedString_ctor(Object_140b3bd80* string, const char* text);
void atexit_f(void* target);

Handler_140b3bd80* LooksInputRepeatHandler_ctor(Handler_140b3bd80* handler)
{
    handler->enabled = true;
    handler->dispatch = DAT_142d1e288;
    handler->slowThreshold = DAT_14377e200;
    handler->fastThreshold = DAT_14377e1e8;
    handler->unk43 = false;
    handler->unk44 = false;
    handler->finalFlag = true;

    for (uint32_t i = 0; i < 3; ++i) {
        handler->counts[i] = 0;
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty);
        }
        handler->names[i] = &DAT_1458d4170;
        handler->active[i] = false;
    }

    return handler;
}
}   // namespace f4m_140b3bd80

// @f4 0x140b3be50
// LooksInputRepeatHandler::ShouldHandleEvent   looksmenu.cpp:2565
namespace f4m_140b3be60 {
// src: PDB 1.10.155
enum INPUT_EVENT_TYPE
{
    IET_BUTTON = 0,
    IET_MOUSE_MOVE = 1,
    IET_CURSOR_MOVE = 2,
    IET_CHAR = 3,
    IET_THUMBSTICK = 4,
    IET_DEVICE_CONNECT = 5,
    IET_KINECT = 6,
    IET_NONE = 7
};

// src: PDB 1.10.155
class InputEvent
{
public:
    enum HANDLED_RESULT
    {
        HR_UNHANDLED = 0,
        HR_HANDLED_CONTINUE = 1,
        HR_HANDLED_STOP = 2
    };

    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString *QUserEvent() const;

    int eDevice;
    int _DeviceID;
    INPUT_EVENT_TYPE eEventType;
    InputEvent *pNext;
    unsigned int uiTimeCode;
    HANDLED_RESULT eHandled;
};

// src: PDB 1.10.155
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);

    bool InputEventHandlingEnabled;
};

// src: PC_PDB_2019 0x140b3be60
class LooksInputRepeatHandler : public BSInputEventUser
{
public:
    float RepeatTimerA[3];
    const float fLongRepeatRate;
    const float fShortRepeatRate;
    const BSFixedString *pLastEventA[3];
    bool ProcessInputEventA[3];
    bool SculptMode;
    bool FeatureMode;
    bool BumpersRepeat;

    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
};

// src: PC_PDB_2019
namespace UserEvents
{
    const BSFixedString &QLShoulder();  // 0x1409f5ba0
    const BSFixedString &QRShoulder();  // 0x140b03f50
    const BSFixedString &QLTrigger();   // 0x1409f5c00
    const BSFixedString &QRTrigger();   // 0x1409f5c70
    const BSFixedString &QLeft();       // 0x140b454d0
    const BSFixedString &QRight();      // 0x140b45540
    const BSFixedString &QUp();         // 0x140b455d0
    const BSFixedString &QDown();       // 0x140b45210
    const BSFixedString &QKeyUp();      // 0x140b45450
    const BSFixedString &QKeyDown();    // 0x140b45330
    const BSFixedString &QKeyLeft();    // 0x140b45390
    const BSFixedString &QKeyRight();   // 0x140b453f0
}

// src: PC_PDB_2019 0x140b3be60
bool LooksInputRepeatHandler::ShouldHandleEvent(const InputEvent *apEvent)
{
    if (apEvent->eHandled == InputEvent::HR_HANDLED_STOP || apEvent->eEventType != IET_BUTTON)
        return false;

    const BSFixedString *pEvent = apEvent->QUserEvent();

    if (BumpersRepeat
        && (pEvent->pData == UserEvents::QLShoulder().pData
            || pEvent->pData == UserEvents::QRShoulder().pData))
    {
        return true;
    }

    if (SculptMode)
    {
        if (pEvent->pData == UserEvents::QLTrigger().pData
            || pEvent->pData == UserEvents::QRTrigger().pData)
        {
            return true;
        }

        bool bLeftRightFree = false;
        if (pEvent->pData == UserEvents::QLeft().pData
            || pEvent->pData == UserEvents::QRight().pData
            || pEvent->pData == UserEvents::QKeyLeft().pData
            || pEvent->pData == UserEvents::QKeyRight().pData)
        {
            bLeftRightFree = pLastEventA[2]->QLength() == 0;
        }

        if (pEvent->pData == UserEvents::QUp().pData
            || pEvent->pData == UserEvents::QDown().pData
            || pEvent->pData == UserEvents::QKeyUp().pData
            || pEvent->pData == UserEvents::QKeyDown().pData)
        {
            return pLastEventA[1]->QLength() == 0;
        }

        return bLeftRightFree;
    }

    if (FeatureMode)
    {
        if (pEvent->pData == UserEvents::QLTrigger().pData)
            return true;
        if (pEvent->pData == UserEvents::QRTrigger().pData)
            return true;
        if (pEvent->pData == UserEvents::QKeyLeft().pData)
            return true;
        if (pEvent->pData == UserEvents::QKeyRight().pData)
            return true;
    }

    return false;
}
}   // namespace f4m_140b3be60

// @f4 0x140b3c1c0
// LooksInputRepeatHandler::SetSculptMode   looksmenu.cpp:2595
namespace f4m_140b3c1d0 {
extern "C" void* UserEvents_QLTrigger();
extern "C" void* UserEvents_QRTrigger();
extern "C" void* BSFixedString_QEmptyString();

struct Cls_140b3c1d0 {
    uint8_t unk00[0x28];
    void* ptr28;
    void* ptr30;
    void* ptr38;
    uint8_t unk40;
    uint8_t flag41;
    uint8_t flag42;
    uint8_t flag43;
};

extern "C" void LooksInputRepeatHandler_SetSculptMode(Cls_140b3c1d0* self, uint8_t value)
{
    if (self->flag43 == value) {
        return;
    }
    self->flag43 = value;
    if (value != 0) {
        return;
    }
    if (self->ptr28 == UserEvents_QLTrigger() || self->ptr28 == UserEvents_QRTrigger()) {
        self->ptr28 = BSFixedString_QEmptyString();
    }
    void* p = BSFixedString_QEmptyString();
    self->flag41 = 0;
    self->flag42 = 0;
    self->ptr38 = p;
    self->ptr30 = p;
}
}   // namespace f4m_140b3c1d0

// @f4 0x140b3c220
// LooksInputRepeatHandler::SetFeatureMode   looksmenu.cpp:2616
namespace f4m_140b3c230 {
extern "C" uint64_t UserEvents_QLTrigger();
extern "C" uint64_t UserEvents_QRTrigger();
extern "C" uint64_t BSFixedString_QEmptyString();

extern "C" void LooksInputRepeatHandler_SetFeatureMode(uint8_t* self, uint8_t value)
{
    if (self[0x44] == value) {
        return;
    }
    self[0x44] = value;
    if (value != 0) {
        return;
    }
    uint64_t a = UserEvents_QLTrigger();
    if (*(uint64_t*)(self + 0x28) != a) {
        uint64_t b = UserEvents_QRTrigger();
        if (*(uint64_t*)(self + 0x28) != b) {
            goto skip;
        }
    }
    *(uint64_t*)(self + 0x28) = BSFixedString_QEmptyString();
skip:
    uint64_t c = BSFixedString_QEmptyString();
    self[0x41] = 0;
    *(uint64_t*)(self + 0x30) = c;
}
}   // namespace f4m_140b3c230

// @f4 0x140b3c270
// LooksInputRepeatHandler::SetBumpersRepeat   looksmenu.cpp:2637
namespace f4m_140b3c280 {
class BSFixedString;

extern "C" void BSFixedString_ctor(BSFixedString* str, const char* text);
extern "C" void atexit_f(void (*function)());
extern "C" const BSFixedString& UserEvents_QRShoulder();

extern uint32_t DAT_145a5fa18;
extern BSFixedString DAT_145a5fa10;
extern void QLShoulder_2_destroy_LShoulderStr();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern void QEmptyString_2_destroy_empty();

class BSInputEventUser
{
public:
    void* vtable;
};

class LooksInputRepeatHandler : public BSInputEventUser
{
public:
    void SetBumpersRepeat(bool abVal);

    float RepeatTimerA[3];
    const float fLongRepeatRate;
    const float fShortRepeatRate;
    const BSFixedString* pLastEventA[3];
    bool ProcessInputEventA[3];
    bool SculptMode;
    bool FeatureMode;
    bool BumpersRepeat;
};

// src: PC_PDB_2019 0x140b3c280
void LooksInputRepeatHandler::SetBumpersRepeat(bool abVal)
{
    *((uint8_t*)this + 0x45) = abVal;
    if (!abVal) {
        uint32_t guard = DAT_145a5fa18;
        BSFixedString* name = &DAT_145a5fa10;
        if (!(guard & 1)) {
            DAT_145a5fa18 = guard | 1;
            BSFixedString_ctor(name, "LShoulder");
            atexit_f(QLShoulder_2_destroy_LShoulderStr);
        }
        if (pLastEventA[1] != name && pLastEventA[1] != &UserEvents_QRShoulder())
            return;
        guard = DAT_1458d4178;
        name = &DAT_1458d4170;
        if (!(guard & 1)) {
            DAT_1458d4178 = guard | 1;
            BSFixedString_ctor(name, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty);
        }
        pLastEventA[1] = name;
        *((uint8_t*)this + 0x40) = 0;
    }
}
}   // namespace f4m_140b3c280

// @f4 0x140b3e2b0
// LooksMenu::ShouldHandleEvent   looksmenu.cpp:1041
namespace f4m_140b3e2c0 {
struct StateRequest_140b3e2c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t mode;
};

extern void* DAT_145a5f668;

bool BSInputDeviceManager_IsGamepadConnected(void* object);

bool LooksMenu_ShouldHandleEvent(void* unused, StateRequest_140b3e2c0* request)
{
    if ((request->mode & 0xfffffffb) != 0)
    {
        if (request->mode == 1)
        {
            if (BSInputDeviceManager_IsGamepadConnected(DAT_145a5f668))
                return false;
        }
        else
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140b3e2c0

// @f4 0x140b3ef40
// LooksMenu::ProcessEvent   looksmenu.cpp:1261
namespace f4m_140b3ef50 {
extern void* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueLooksMenuPick(void*);

int LooksMenu_ProcessEvent()
{
    TaskQueueInterface_QueueLooksMenuPick(TaskQueueInterface_pInstance);
    return 0;
}
}   // namespace f4m_140b3ef50

// @f4 0x140b3ef60
// LooksMenu::MapCodeObjectFunctions   looksmenu.cpp:1316
namespace f4m_140b3ef70 {
// Registers the character editing menu's script callbacks by name, each with its own index.

struct CharacterMenu_140b3ef70;

void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(CharacterMenu_140b3ef70* menu, const char* name, uint32_t index);

void LooksMenu_MapCodeObjectFunctions(CharacterMenu_140b3ef70* menu)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ConfirmAndCloseMenu", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeSex", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeCharacterPreset", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "HighlightBoneRegion", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ClearBoneRegionTint", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeBoneRegionAxis", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeBoneRegionMorphSlider", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangePreset", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangePresetIntensity", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetLastCharacterPreset", 9);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "StartBodyEdit", 10);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "EndBodyEdit", 11);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "SetSculptMode", 12);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "SetFeatureMode", 13);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "SetBumpersRepeat", 14);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeBeard", 15);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeHairStyle", 16);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeHairColor", 17);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ChangeColor", 18);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetStepperMax", 19);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetStepperCurrent", 20);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "NotifyForWittyBanter", 21);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "SetHairHighlight", 22);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "CreateUndoPoint", 23);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "UndoLastAction", 24);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "CreateSavePoint", 25);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "LoadLastSave", 26);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetDetailIntensity", 27);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "SetDetailIntensity", 28);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetDetailColorCount", 29);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetDetailColor", 30);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "SetDetailColor", 31);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ClearDetails", 32);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ClearTemporaryDetail", 33);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetHasDetailsApplied", 34);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetFeatureData", 35);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetExtraGroupName", 36);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ClearPickData", 37);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "WeightPointChange", 38);
}
}   // namespace f4m_140b3ef70

// @f4 0x140b41150
// LooksMenu::CommitCharacterPresetChange   looksmenu.cpp:2440
namespace f4m_140b41160 {
namespace Scaleform
{
namespace GFx
{
    class Movie;

    class Value
    {
    public:
        enum ValueTypeControl
        {
            VTC_ManagedBit = 0x40,
            VTC_TypeMask = 0x8f
        };
        enum ValueType
        {
            VT_Undefined = 0,
            VT_UInt = 4,
            VT_DisplayObject = 10
        };

        class ObjectInterface
        {
        public:
            virtual ~ObjectInterface();

            bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj) throw();
            void ObjectRelease(Value* val, void* pobj) throw();

            Movie* pMovieRoot;  // 0x08
        };

        Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
        Value(unsigned int v) throw() : pObjectInterface(0), Type(VT_UInt) { mValue.UInt = v; }
        ~Value() throw()
        {
            if (IsManagedValue())
                ReleaseManagedValue();
        }

        bool IsManagedValue() const { return (Type >> 6) & 1; }
        bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
        void ReleaseManagedValue() throw() { pObjectInterface->ObjectRelease(this, mValue.pData); }
        bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs) throw()
        {
            return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
        }

        ObjectInterface* pObjectInterface;  // 0x00
        unsigned int Type;                  // 0x08
        union ValueUnion { unsigned int UInt; int Int; double Number; const char* pString; void* pData; } mValue;  // 0x10
        void* pAux;                         // 0x18
    };
}
}

class BGSChargenUtils
{
public:
    void CopyFromCharacterPreset(unsigned int auiPreset) throw();
};

extern BGSChargenUtils* LooksMenuUtils_pChargenUtils[];
extern unsigned int LooksMenu_uiSelectedCharacter;

class LooksMenu
{
public:
    void CommitCharacterPresetChange(unsigned int aNewPreset) throw();
protected:
    void InitializeBoneRegions() throw();

    char pad00[0x20];
    Scaleform::GFx::Value root;     // 0x20
};

// src: PC_PDB_2019 0x140b41160
void LooksMenu::CommitCharacterPresetChange(unsigned int aNewPreset) throw()
{
    LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->CopyFromCharacterPreset(aNewPreset);
    InitializeBoneRegions();
    Scaleform::GFx::Value arg(aNewPreset);
    root.Invoke("onCommitCharacterPresetChange", 0, &arg, 1);
}
}   // namespace f4m_140b41160

// @f4 0x140b41200
// LooksMenu::ThrowPick   looksmenu.cpp:2358
namespace f4m_140b41210 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
static_assert(sizeof(BSTArray<unsigned char>) == 0x18, "Indexed facial region array layout");

class NiCamera {
public:
    bool WindowPointToRay(long x, long y, NiPoint3& origin, NiPoint3& direction, float width, float height) const;
};

class PlayerCamera {
public:
    unsigned char cameraState[0x140];
    NiCamera* camera;
};

enum SEX : unsigned int { kMale = 0, kFemale = 1 };
class Actor;

class TESForm {
protected:
    enum { kActorReference = 0x41 };
    unsigned char formState[0x1A];
    unsigned char formType;
};

class TESObjectREFR : public TESForm {
public:
    Actor* AsActor();
};

class Actor : public TESObjectREFR {
public:
    SEX GetSex() const;
};

inline Actor* TESObjectREFR::AsActor()
{
    return formType == kActorReference ? static_cast<Actor*>(this) : nullptr;
}

namespace BSFaceGenUtils {
enum PickFaceGeomType { kNoFace, kFace, kBoneRegion };
PickFaceGeomType PickFaceRegion(TESObjectREFR* reference, const NiPoint3& origin, const NiPoint3& direction,
    unsigned int& regionIndex, const BSTArray<unsigned char>& mask, unsigned int maskWidth, bool pickSkin);
}

extern PlayerCamera* Main_spWorldRoot;
extern unsigned int DAT_146541f68;
extern unsigned int DAT_146541f6c;
extern float LooksMenu_CursorLocation;
extern float DAT_14377e19c;
extern TESObjectREFR* LooksMenuUtils_pTarget1;
extern TESObjectREFR* LooksMenuUtils_pTarget2;
extern unsigned int LooksMenu_uiSelectedCharacter;
extern unsigned int LooksMenuUtils_EditMode;
extern unsigned int LooksMenu_uiPickedRegionMask;
extern BSFaceGenUtils::PickFaceGeomType LooksMenuUtils_eType;
extern unsigned int LooksMenuUtils_uiMaskWidth[2];
extern BSTArray<unsigned char> LooksMenuUtils_FaceRegionPickMask[2];

class LooksMenu {
public:
    static void ThrowPick();
};

namespace {
const unsigned int kLastFacePickMode = 2;
const unsigned int kEyeRegionMode = 3;
const unsigned int kNoRegion = UINT32_MAX;
}

// src: PC_PDB_2019 0x140b41210
void LooksMenu::ThrowPick()
{
    NiPoint3 origin;
    NiPoint3 direction;
    Main_spWorldRoot->camera->WindowPointToRay(static_cast<long>(LooksMenu_CursorLocation), static_cast<long>(DAT_14377e19c),
        origin, direction, static_cast<float>(DAT_146541f68), static_cast<float>(DAT_146541f6c));

    TESObjectREFR* reference = LooksMenu_uiSelectedCharacter && LooksMenuUtils_pTarget2 ? LooksMenuUtils_pTarget2 : LooksMenuUtils_pTarget1;

    if (reference && reference->AsActor()) {
        const SEX sex = static_cast<Actor*>(reference)->GetSex();
        LooksMenu_uiPickedRegionMask = 0;
        LooksMenuUtils_eType = BSFaceGenUtils::PickFaceRegion(reference, origin, direction, LooksMenu_uiPickedRegionMask,
            LooksMenuUtils_FaceRegionPickMask[sex], LooksMenuUtils_uiMaskWidth[sex], LooksMenuUtils_EditMode != kEyeRegionMode);
    }

    if (LooksMenuUtils_eType == BSFaceGenUtils::kFace) {
        if (LooksMenuUtils_EditMode > kLastFacePickMode) {
            LooksMenuUtils_eType = BSFaceGenUtils::kNoFace;
            LooksMenu_uiPickedRegionMask = kNoRegion;
            return;
        }
    } else if (LooksMenuUtils_eType == BSFaceGenUtils::kBoneRegion) {
        return;
    }
    LooksMenu_uiPickedRegionMask = kNoRegion;
}
}   // namespace f4m_140b41210

// @f4 0x140b41350
// LooksMenu::InitializeControls   looksmenu.cpp:2192
namespace f4m_140b41360 {
struct CountHolder { char pad[0x10]; uint32_t count; };
struct SlotOwner { char pad[0x70]; CountHolder* holder; };

struct ListArg {
    uint64_t data;
    uint32_t flags;
    union { uint32_t small; uint64_t wide; } size;
};

struct Reader {
    char pad20[0x20];
    void* ctx;
    uint32_t mode;
    char pad2c[4];
    void* stream;
};

extern uint32_t LooksMenu_uiSelectedCharacter;
extern SlotOwner* LooksMenuUtils_pChargenUtils[];

void LooksMenu_InitializeBoneRegions(Reader* self);
void Value_ObjectInterface_SetMember(void* ctx, void* stream, const char* name, ListArg* arg, bool flag);
void Value_ObjectInterface_ObjectRelease(uint64_t data, ListArg* arg, uint64_t size);
void Value_ObjectInterface_Invoke(void* ctx, void* stream, void* a, const char* name, void* b, void* c, bool flag);

static inline bool IsWriteMode(uint32_t m) { return (m & 0x8f) == 0xa; }
static inline bool HasBit6(uint32_t f) { return ((f >> 6) & 1) != 0; }

void LooksMenu_InitializeControls(Reader* self)
{
    LooksMenu_InitializeBoneRegions(self);
    CountHolder* h = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->holder;
    ListArg arg;
    uint32_t n = h ? h->count : 0;
    arg.size.small = n;
    arg.data = 0;
    arg.flags = 4;
    Value_ObjectInterface_SetMember(self->ctx, self->stream, "characterPresetCount", &arg, IsWriteMode(self->mode));
    if (HasBit6(arg.flags))
        Value_ObjectInterface_ObjectRelease(arg.data, &arg, arg.size.wide);
    Value_ObjectInterface_Invoke(self->ctx, self->stream, 0, "InitList", 0, 0, IsWriteMode(self->mode));
}
}   // namespace f4m_140b41360

// @f4 0x140b420a0
// LooksMenu::ChangeHeadPart   looksmenu.cpp:2398
namespace f4m_140b420b0 {
class BGSHeadPart {
public:
    enum HeadPartType : int;
};

class AIProcess {
public:
    bool QFaceGenLoadPending() const;
};

class Actor {
public:
    char referenceData[0x300];
    AIProcess* currentProcess;
};

class BGSChargenUtils {
public:
    uint32_t GetHeadPartIndex(BGSHeadPart::HeadPartType type) const;
    void SetHeadPart(BGSHeadPart::HeadPartType type, uint32_t index);

    char characterData[0x58];
    Actor* editedActor;
};

extern "C" BGSChargenUtils* LooksMenuUtils_pChargenUtils[];
extern "C" uint32_t LooksMenu_uiSelectedCharacter;

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry;
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, unsigned MinimumBits>
struct BSTScatterTableTraits;

template <class Traits>
class BSTScatterTableKernel;

template <class K, class V, class Storage, class Hash, class Allocator, unsigned MinimumBits>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, Storage, Hash, Allocator, MinimumBits>> {
public:
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, uint32_t hash, const K& key, const V& value, PreviousValueFunctor& previous);

protected:
    char tableState[0x20];
    Entry* entries;
    uint32_t allocationState;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    void Rehash();

public:
    template <class K>
    static uint32_t GetHash(K key)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, static_cast<uint32_t>(key), 0);
        return hash;
    }

    template <class K, class V>
    void SetAt(const K& key, const V& value, uint32_t hash)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previous;
        if (!BSTScatterTableKernel<Traits>::SetAt(this->entries, hash, key, value, previous)) {
            do {
                Rehash();
            } while (!BSTScatterTableKernel<Traits>::SetAt(this->entries, hash, key, value, previous));
        }
    }
};

class LooksMenu {
protected:
    bool ChangeHeadPart(BGSHeadPart::HeadPartType type, uint32_t partIndex);

private:
    enum EditState { kApplyHeadPartsImmediately = 8 };
    typedef BGSHeadPart::HeadPartType HeadPartType;
    typedef BSTScatterTableDefaultKVStorage Storage;
    typedef BSTScatterTableEntry<HeadPartType, uint32_t, Storage> Entry;
    typedef BSTScatterTableTraits<HeadPartType, uint32_t, Storage,
        BSTScatterTableDefaultHashPolicy<HeadPartType>, BSTScatterTableHeapAllocator<Entry>, 8> HeadPartTraits;

    char menuState[0x170];
    BSTScatterTableBase<HeadPartTraits> pendingHeadParts[2];
    char previewState[0x10];
    EditState editState;
};

// src: PC_PDB_2019 0x140b420b0
bool LooksMenu::ChangeHeadPart(const BGSHeadPart::HeadPartType type, const uint32_t partIndex)
{
    const BGSHeadPart::HeadPartType requestedType = type;
    const uint32_t requestedIndex = partIndex;
    const uint32_t previousPart = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPartIndex(requestedType);
    if (requestedIndex != previousPart) {
        const AIProcess* process = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->editedActor->currentProcess;
        const uint32_t pendingQueue = editState != kApplyHeadPartsImmediately;
        if (process->QFaceGenLoadPending() || pendingQueue) {
            typedef BSTScatterTableBase<HeadPartTraits> Queue;
            Queue& queue = pendingHeadParts[pendingQueue];
            const uint32_t hash = Queue::GetHash(requestedType);
            queue.SetAt(type, partIndex, hash);
        } else {
            LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetHeadPart(requestedType, requestedIndex);
        }
    }
    return requestedIndex != previousPart;
}
}   // namespace f4m_140b420b0

// @f4 0x140b421f0
// LooksMenu::ChangePresetIntensity   looksmenu.cpp:2420
namespace f4m_140b42200 {
struct AIProcess
{
    bool QFaceGenLoadPending() const;
};

struct ChargenActor
{
    uint64_t unk00[0x60];
    AIProcess* currentProcess;
};

struct BGSChargenUtils
{
    uint64_t unk00[0x0B];
    ChargenActor* actor;

    float GetFacialMorphPresetValue(unsigned int auiRegionID, unsigned int& auiActivePreset) const;
    void SetFacialMorphPresetValue(unsigned int auiRegionID, unsigned int auiActivePreset, float afIntensity);
};

extern unsigned int LooksMenu_uiSelectedCharacter;
extern BGSChargenUtils* LooksMenuUtils_pChargenUtils[];

class GameMenuBase
{
public:
    uint64_t unk00[28];
};

class LooksMenu : public GameMenuBase
{
public:
    struct QueuedPresetIntensityChangeData
    {
        unsigned int uiRegionID;
        float fIntensity;
    };

    struct QueuedSaveData
    {
        unsigned int uiType;
        unsigned int uiValue;
    };

    uint64_t unkE0;
    void* spInputLayer;
    uint64_t InputRepeatHandler[9];
    void* pBracketExtents;
    uint64_t hFacePickMask[2];
    unsigned int uiCurrentRegionID;
    unsigned int uiLastRegionID;
    QueuedPresetIntensityChangeData QueuedPresetIntensityChange[2];
    uint64_t QueuedHeadPartChange[12];
    unsigned int QueuedEyeColorChange[2];
    unsigned int QueuedHairColorChange[2];
    unsigned int QueuedSkinColorChange[2];
    QueuedSaveData QueuedSave;

protected:
    void ChangePresetIntensity(unsigned int auiRegionID, float afNewIntensity);
};

// src: PC_PDB_2019 0x140b42200
void LooksMenu::ChangePresetIntensity(unsigned int auiRegionID, float afNewIntensity)
{
    AIProcess* process = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->actor->currentProcess;
    unsigned int bQueued = (QueuedSave.uiType != 8);
    if (process->QFaceGenLoadPending() || bQueued)
    {
        QueuedPresetIntensityChange[bQueued].fIntensity = afNewIntensity;
        QueuedPresetIntensityChange[bQueued].uiRegionID = auiRegionID;
    }
    else
    {
        unsigned int uiactivePreset = 0;
        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFacialMorphPresetValue(auiRegionID, uiactivePreset);
        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetFacialMorphPresetValue(auiRegionID, uiactivePreset, afNewIntensity);
    }
}
}   // namespace f4m_140b42200

// @f4 0x140b42a90
// <lambda_195b744c60c187e2bdf33da086992189>::operator()   aiprocess.h:1380
namespace f4m_140b42aa0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_195b744c_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140b42aa0

// @f4 0x140b42ac0
// <lambda_b27f3e1f20c3e4b2415790f64ac9a3b4>::operator()   aiprocess.h:1395
namespace f4m_140b42ad0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_b27f3e1f_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140b42ad0

// @f4 0x140b42bf0
// LooksMenuUtils::ClearCachedCharGenData   looksmenu.cpp:149
namespace f4m_140b42c00 {
extern void* LooksMenuUtils_pChargenUtils;
extern void* DAT_145a67428;

void BGSChargenUtils_UnloadAllPresetTextures(void*);

void LooksMenuUtils_ClearCachedCharGenData()
{
    if (LooksMenuUtils_pChargenUtils != 0) {
        BGSChargenUtils_UnloadAllPresetTextures(LooksMenuUtils_pChargenUtils);
    }
    if (DAT_145a67428 != 0) {
        BGSChargenUtils_UnloadAllPresetTextures(DAT_145a67428);
    }
}
}   // namespace f4m_140b42c00

// @f4 0x140b42d80
// <lambda_f0b5b0e1d4bfd6710731a62570848487>::operator()   looksmenu.cpp:590
namespace f4m_140b42d90 {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);

extern "C" int lambda_f0b5b0e1_op_call(void* self, void* obj)
{
    uint32_t flags;
    bhkNPCollisionObject_GetCollisionFilterInfo(obj, &flags);
    uint32_t value = static_cast<uint16_t>(flags);
    void** vtable = *reinterpret_cast<void***>(obj);
    value |= 0x80000U;
    flags = value;
    typedef void (__fastcall *Fn)(void*, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
    fn(obj, flags);
    return 0;
}
}   // namespace f4m_140b42d90

// @f4 0x140b42dc0
// <lambda_f0b5b0e1d4bfd6710731a62570848487>::<helper_func_cdecl>   looksmenu.cpp:595
namespace f4m_140b42dd0 {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);

extern "C" int lambda_f0b5b0e1(void* self)
{
    uint32_t flags;
    bhkNPCollisionObject_GetCollisionFilterInfo(self, &flags);
    uint32_t value = static_cast<uint16_t>(flags);
    void** vtable = *reinterpret_cast<void***>(self);
    value |= 0x80000U;
    flags = value;
    typedef void (__fastcall *Fn)(void*, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
    fn(self, flags);
    return 0;
}
}   // namespace f4m_140b42dd0

// @f4 0x140b42e20
// <lambda_a1c8c96848843568cbf775cadd3cfdf7>::operator()   looksmenu.cpp:949
namespace f4m_140b42e30 {
struct Target;
void LooksMenu_ChangeHeadPart(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a1c8c968_op_call(Target** slot)
{
    LooksMenu_ChangeHeadPart(*slot);
    return 1;
}
}   // namespace f4m_140b42e30

// @f4 0x140b42e60
// <lambda_67582782da85b69052941a80ca4e0643>::operator()   looksmenu.cpp:2039
namespace f4m_140b42e70 {
// src: PC_PDB_2019 0x140b42e70

namespace Scaleform { namespace GFx {

class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
        bool SetMember(void* obj, char const* name, Value const& val, bool isDisplayObj);
        bool PushBack(void* obj, Value const& val);
    };

    ObjectInterface* pObj;    // +0x00
    unsigned int     flags;   // +0x08
    unsigned int     pad0;    // +0x0c
    union {
        void*          ptr;   // +0x10
        unsigned char  uc;
        char           c;
    } u;
};

}} // namespace Scaleform::GFx

struct LambdaCtx
{
    void*              f0;      // +0x00
    Scaleform::GFx::Value* f8;  // +0x08
    Scaleform::GFx::Value* f10; // +0x10
    Scaleform::GFx::Value* f18; // +0x18
};

extern "C" void GFx_Movie_CreateObject(void*, void*, unsigned int, unsigned int, unsigned int);

namespace {

struct lambda_67582782da85b69052941a80ca4e0643
{
    bool operator()(char const* apText, unsigned char aApplied);
};

} // namespace

// src: PC_PDB_2019 0x140b42e70
bool lambda_67582782da85b69052941a80ca4e0643::operator()(char const* apText, unsigned char aApplied)
{
    LambdaCtx* const ctx = (LambdaCtx*)this;

    GFx_Movie_CreateObject(*(void**)((char*)ctx->f0 + 0x40), ctx->f8, 0, 0, 0);

    Scaleform::GFx::Value* textVal = ctx->f10;
    unsigned int tf = textVal->flags;
    if (((tf >> 6) & 1) ? true : false)
    {
        textVal->pObj->ObjectRelease(textVal, textVal->u.ptr);
        textVal->pObj = 0;
    }
    textVal->flags = 6;
    textVal->u.ptr = (void*)apText;

    {
        Scaleform::GFx::Value* target = ctx->f8;
        unsigned int af = target->flags;
        bool isDisplayObj = ((af & 0x8f) == 0xa);
        target->pObj->SetMember(target->u.ptr, "text", *ctx->f10, isDisplayObj);
    }

    {
        Scaleform::GFx::Value boolVal;
        boolVal.pObj = 0;
        boolVal.flags = 2;
        boolVal.u.uc = aApplied;

        Scaleform::GFx::Value* target = ctx->f8;
        unsigned int af = target->flags;
        bool isDisplayObj = ((af & 0x8f) == 0xa);
        target->pObj->SetMember(target->u.ptr, "applied", boolVal, isDisplayObj);

        unsigned int bf = boolVal.flags;
        if (((bf >> 6) & 1) ? true : false)
        {
            boolVal.pObj->ObjectRelease(&boolVal, boolVal.u.ptr);
        }
    }

    Scaleform::GFx::Value* arr = ctx->f18;
    return arr->pObj->PushBack(arr->u.ptr, *ctx->f8);
}
}   // namespace f4m_140b42e70

// @f4 0x140b42fa0
// <lambda_0f156e64efcacbd469ffb786ef7dd483>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b42fb0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_0f156e64_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b42fb0

// @f4 0x140b43020
// <lambda_d276795fe4317d82a8e7d61e28cf881c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b43030 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d276795f_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b43030

// @f4 0x140b430d0
// <lambda_6932865c1ca89b95a5afb01e736b0865>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b430e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b430e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b430e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b430e0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140b430e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_6932865c_op_call(void* context, Entry140b430e0** item)
{
    EntryManager140b430e0* manager = DAT_1438ccfd0;
    Entry140b430e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b430e0

// @f4 0x140b43120
// <lambda_6932865c1ca89b95a5afb01e736b0865>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b43130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6932865c(ManagedObject* const& object)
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
}   // namespace f4m_140b43130

// @f4 0x140b431a0
// <lambda_3e5461beec11569490c025c487535ce9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b431b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3e5461be_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b431b0

// @f4 0x140b431c0
// <lambda_3e5461beec11569490c025c487535ce9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b431d0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_3e5461be(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b431d0

// @f4 0x140b43250
// <lambda_8f9db9e7e5d6a52cd40bedf29e931ef1>::operator()   aiprocess.h:1441
namespace f4m_140b43260 {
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
int lambda_8f9db9e7_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140b43260

// @f4 0x140b43290
// <lambda_4df45cb58cdca797e23d3e39c6233abc>::operator()   aiprocess.h:1453
namespace f4m_140b432a0 {
void BSTArray_Add_2(void* apArg1);

int lambda_4df45cb5_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140b432a0

// @f4 0x140b432d0
// <lambda_54cd5d979f9b70ac78632624127dc0f5>::operator()   aiprocess.h:1441
namespace f4m_140b432e0 {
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
int lambda_54cd5d97_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140b432e0

// @f4 0x140b43300
// BSCRC32::CRC<enum BGSHeadPart::HeadPartType>   bscrc32.h:107
namespace f4m_140b43310 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC(const uint32_t* id, int flags)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_140b43310

// @f4 0x140b43320
// BSCRC32::CRC<enum BGSHeadPart::HeadPartType>   bscrc32.h:88
namespace f4m_140b43330 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_2(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_140b43330

// @f4 0x140b433a0
// BSTHashMapBase<BSTHashMapTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTDefaultScatterTable<enum BGSHeadPart::HeadPartType,unsigned int> > >::CopyTo<BSTHashMapTraits<enum BGSHeadPart::HeadPartT   bsthashmap.inl:35
namespace f4m_140b433b0 {
// The 16-byte element walked by the clear loop.
struct Entry {
    uint32_t field00;
    uint32_t field04;
    void*    field08;
};

// The array that the loop clears: size at +4, two range fields after it and
// the element block at +0x20.
struct Inner {
    uint32_t unk00;
    uint32_t count;      // +0x04
    uint32_t count10;    // +0x08
    uint32_t count14;    // +0x0c
    uint8_t  unk18[0x10];
    Entry*   data;       // +0x20
};

struct Container {
    uint8_t vtablePad[8];
    Inner   inner;       // +0x08
};

extern void BSTScatterTableKernel_NoOpFunctor(void* object, void* field);
extern void BSTScatterTableBase_ForEachImpl(Inner* inner, Container** source);

void BSTHashMapBase_CopyTo(Container* self, Container* source)
{
    if (self == source)
        return;

    Entry* entry = source->inner.data;
    if (entry != 0) {
        uint32_t count = source->inner.count;
        while (count != 0) {
            --count;
            if (entry->field08 != 0) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->field04);
                entry->field08 = 0;
            }
            ++entry;
        }
    } else {
        source->inner.count = 0;
    }

    uint32_t count = source->inner.count;
    source->inner.count10 = count;
    source->inner.count14 = count;
    Container* temp = source;
    BSTScatterTableBase_ForEachImpl(&self->inner, &temp);
}
}   // namespace f4m_140b433b0

// @f4 0x140b43440
// Find<BSTEventSink<ChargenCharacterUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTEventSink<ChargenCharacterUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ChargenCh   bstarrayalg.h:197
namespace f4m_140b43450 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b43450

// @f4 0x140b43490
// Find<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<ChargenCharacterUpdateEvent> *>   bstarrayalg.h:220
namespace f4m_140b434a0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b434a0

// @f4 0x140b434e0
// Find<BSTEventSink<LooksMenuEvent> *,ArrayEqualFunctor<BSTEventSink<LooksMenuEvent> *,BSTEventSink<LooksMenuEvent> *>,BSTArrayHeapAllocator,BSTEventSink<LooksMenuEvent> *>   bstarrayalg.h:197
namespace f4m_140b434f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b434f0

// @f4 0x140b43530
// Find<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator,BSTEventSink<LooksMenuEvent> *>   bstarrayalg.h:220
namespace f4m_140b43540 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b43540

// @f4 0x140b435a0
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:1505
namespace f4m_140b435b0 {
// One pending record: a key, a value and the link that marks it as live.  src: reasoned name
struct PendingEntry {
    uint32_t key;    // 0x00
    uint32_t value;  // 0x04
    void* link;      // 0x08
};

// The list of pending records.  src: reasoned name
struct PendingList {
    uint32_t unknown00;              // 0x00
    uint32_t count;                  // 0x04
    unsigned char unknown08[0x18];   // 0x08
    PendingEntry* entries;           // 0x20
};

// The bucket array of the table the records are inserted into.  src: reasoned name
struct EntryTable {
    unsigned char unknown00[0x20];  // 0x00
    void* buckets;                  // 0x20
};

// The result slot of the hash routine and the padding that follows it.  src: reasoned name
struct HashSlot {
    volatile uint32_t value;  // 0x00, written by the hash routine
    uint32_t padding;         // 0x04
};

extern "C" void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);
extern "C" char BSTScatterTableKernel_SetAt(EntryTable* table, void* buckets, uint32_t hash, const PendingEntry* entry,
                             const uint32_t* value, const uint32_t* extra);
extern "C" void BSTScatterTableBase_Rehash(EntryTable* table);

// True while p is inside the range and its record has no link yet.  src: reasoned name
inline bool Skip(PendingEntry* p, const PendingEntry* end)
{
    return p < end && p->link == 0;
}

// Inserts every live record of the pending list into the entry table, growing the
// table and retrying when the insert cannot complete.
// src: reasoned name
void InsertPendingEntries(PendingList* list, void** holder)
{
    PendingEntry* it = 0;
    PendingEntry* end1 = 0;
    if (list->entries) {
        it = list->entries;
        end1 = it + list->count;
        while (Skip(it, end1))
            ++it;
    }

    PendingEntry* end2 = 0;
    if (list->entries)
        end2 = list->entries + list->count;

    for (; it != end2; ) {
        EntryTable* table = (EntryTable*)((char*)*holder + 8);
        uint32_t* value = &it->value;
        HashSlot hash;
        uint32_t extra;
        BSCRC32_GenerateCRC((uint32_t*)&hash.value, it->key, 0);
        uint32_t h = hash.value;
        while (!BSTScatterTableKernel_SetAt(table, table->buckets, h, it, value, &extra))
            BSTScatterTableBase_Rehash(table);
        do {
            ++it;
        } while (it < end1 && it->link == 0);
    }
}
}   // namespace f4m_140b435b0

// @f4 0x140b436c0
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:1505
namespace f4m_140b436d0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A head part.  src: RTTI
class BGSHeadPart {
public:
    // The kind of a head part.  src: modding community (Buffout 4 PDB, name)
    enum HeadPartType {
        kMisc = 0
    };
};

// The character creation menu.  src: RTTI
class LooksMenu {
public:
    // LooksMenu::ChangeHeadPart  // src: modding community (Buffout 4 PDB)
    void LooksMenu_ChangeHeadPart(BGSHeadPart::HeadPartType type, uint32_t index);
};

// A hash table: head part types to head parts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class HeadPartTable {
public:
    struct Entry {
        BGSHeadPart::HeadPartType key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_a1c8c96848843568cbf775cadd3cfdf7_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_a1c8c96848843568cbf775cadd3cfdf7_: puts each head part on (its type has no name in C++).
struct ChangeHeadPartsa1c8c968 {
    BSContainer::ForEachResult operator()(BGSHeadPart::HeadPartType& type, uint32_t& index)
    {
        menu->LooksMenu_ChangeHeadPart(type, index);
        return BSContainer::kContinue;
    }

    LooksMenu* menu;
};

// Calls the functor on each used entry until it says to stop.
template <>
void HeadPartTable::BSTScatterTableBase_ForEachImpl_2<ChangeHeadPartsa1c8c968>(ChangeHeadPartsa1c8c968& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140b436d0

// @f4 0x140b43760
// IsInArray<BSTEventSink<ChargenCharacterUpdateEvent> *,ArrayEqualFunctor<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTEventSink<ChargenCharacterUpdateEvent> *>,BSTArrayHeapAllocator,BSTEventSink<Char   bstarrayalg.h:305
namespace f4m_140b43770 {
// Private type for IsInArray_f (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_f(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140b43770

// @f4 0x140b437c0
// IsInArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator,BSTEventSink<ChargenCharacterUpdateEvent> *>   bstarrayalg.h:310
namespace f4m_140b437d0 {
struct BSTEventSinkChargenCharacterUpdateEvent;  // BSTEventSink<ChargenCharacterUpdateEvent>

// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkChargenCharacterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkChargenCharacterUpdateEventPtrArray& array, BSTEventSinkChargenCharacterUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkChargenCharacterUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b437d0

// @f4 0x140b43820
// IsInArray<BSTEventSink<LooksMenuEvent> *,ArrayEqualFunctor<BSTEventSink<LooksMenuEvent> *,BSTEventSink<LooksMenuEvent> *>,BSTArrayHeapAllocator,BSTEventSink<LooksMenuEvent> *>   bstarrayalg.h:305
namespace f4m_140b43830 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LooksMenuEvent>*, BSTEventSink<LooksMenuEvent>*>: tells whether two items are the same.
struct BSTEventSinkLooksMenuEventEqualFunctor {
    bool operator()(const BSTEventSinkLooksMenuEvent* a, const BSTEventSinkLooksMenuEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLooksMenuEventPtrArray& array, BSTEventSinkLooksMenuEvent*& key, BSTEventSinkLooksMenuEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLooksMenuEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b43830

// @f4 0x140b43880
// IsInArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator,BSTEventSink<LooksMenuEvent> *>   bstarrayalg.h:310
namespace f4m_140b43890 {
// A container whose element storage is a flat array of pointers.  The layout is stand-in:
// data at offset 0, count at offset 0x10.
struct PointerArray {
    void** data;      // 0x00
    uint64_t unk08;   // 0x08
    uint32_t count;   // 0x10
};

// Returns whether the array contains the pointer value pointed to by key.
bool IsInArray_2(PointerArray* self, void** key) {
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < self->count && found == (uint32_t)-1; ++i) {
        if (self->data[i] == *key) {
            found = i;
        }
    }
    return found != (uint32_t)-1;
}
}   // namespace f4m_140b43890

// @f4 0x140b438e0
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:962
namespace f4m_140b438f0 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_140b438f0

// @f4 0x140b439d0
// BSTScatterTableKernel<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTable   bstscattertable.h:438
namespace f4m_140b439e0 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140b439e0

// @f4 0x140b43b40
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:1058
namespace f4m_140b43b50 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140b43b50

// @f4 0x140b43bd0
// BSVisit::TraverseScenegraphNPCollision<<lambda_f0b5b0e1d4bfd6710731a62570848487> >   bsnodevisitation.h:241
namespace f4m_140b43be0 {
class NiAVObject;
class NiNode;
class CollisionObject;
class CollisionTraversalState;

struct CollisionNodeChildren {
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t extent;
};

void bhkNPCollisionObject_GetCollisionFilterInfo(CollisionObject* object, uint32_t* filterInfo);

// src: reasoned name from setting collision filter bit 19 on the scene object and its descendants.
uint32_t SetSceneCollisionFilterBit19(NiAVObject* object, CollisionTraversalState* traversal)
{
    uint32_t index = 0;
    uint32_t result = 0;
    if (object) {
        CollisionObject* collision = *reinterpret_cast<CollisionObject**>(
            reinterpret_cast<unsigned char*>(object) + 0x100);
        if (collision) {
            typedef void* (*GetBody)(CollisionObject*);
            GetBody* getBody = *reinterpret_cast<GetBody**>(collision);
            if (getBody[25](collision)) {
                uint32_t filterInfo;
                bhkNPCollisionObject_GetCollisionFilterInfo(collision, &filterInfo);
                filterInfo = (filterInfo & 0xffff) | (1u << 19);
                typedef void (*SetFilterInfo)(CollisionObject*, uint32_t);
                SetFilterInfo* setFilter = *reinterpret_cast<SetFilterInfo**>(collision);
                setFilter[48](collision, filterInfo);
            }
        }

        typedef NiNode* (*AsNode)(NiAVObject*);
        AsNode* asNode = *reinterpret_cast<AsNode**>(object);
        NiNode* node = asNode[4](object);
        if (node) {
            const CollisionNodeChildren* children = reinterpret_cast<const CollisionNodeChildren*>(
                reinterpret_cast<unsigned char*>(node) + 0x128);
            const uint32_t count = children->extent;
            if (count != 0) {
                do {
                    if (result == 1) {
                        break;
                    }
                    NiAVObject* child = children->entries[index];
                    result = SetSceneCollisionFilterBit19(child, traversal);
                    ++index;
                } while (index < count);
            }
        }
    }
    return result;
}
}   // namespace f4m_140b43be0

// @f4 0x140b43cb0
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,Scaleform::GFx::Value,char const [46]>   bsgfxobject.h:91
namespace f4m_140b43cc0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor(memory, first, second) : 0));
}
}   // namespace f4m_140b43cc0

// @f4 0x140b43d70
// BSTArray<unsigned char,BSTArrayHeapAllocator>::BSTArray<unsigned char,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b43d80 {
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
}   // namespace f4m_140b43d80

// @f4 0x140b43ee0
// TMenuFactory<LooksMenu,&g_pLooksMenuNameA>::TMenuFactory<LooksMenu,&g_pLooksMenuNameA>   tmenufactory.h:39
namespace f4m_140b43ef0 {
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

// Registers the LooksMenu creator with the UI, creating the UI on first use.  src: STRING "LooksMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "LooksMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140b43ef0

// @f4 0x140b43f40
// ButtonEvent::ButtonEvent   bsinputevent.h:120
namespace f4m_140b43f50 {
void IDEvent_ctor(char*);
extern char DAT_142d1e238[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ButtonEvent_ctor(char* p0)
{
    IDEvent_ctor(p0);
    *reinterpret_cast<char**>(p0) = DAT_142d1e238;
    *reinterpret_cast<char**>((p0 + 0x38)) = 0;
    *reinterpret_cast<uint32_t*>((p0 + 0x10)) = 0;
    return p0;
}
}   // namespace f4m_140b43f50

// @f4 0x140b43fc0
// IDEvent::IDEvent   bsinputevent.h:93
namespace f4m_140b43fd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned int m20; // +0x20
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned int m30; // +0x30
    unsigned char m34; // +0x34
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142d1e218[];
extern unsigned char DAT_1458d4170[];
void* BSFixedString_ctor(void*, void*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_f(void (*)());
void QEmptyString_2_destroy_empty_2();

Object* IDEvent_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffffffff;
    apArg1->m10 = 7;
    apArg1->mc = 0;
    apArg1->m18 = 0;
    apArg1->m24 = 0;
    apArg1->m20 = 0xffffffff;
    apArg1->m0 = DAT_142d1e218;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    BSFixedString_ctor_2(&apArg1->m28, DAT_1458d4170);
    apArg1->m30 = 0xffffffff;
    apArg1->m34 = 0;
    return apArg1;
}
}   // namespace f4m_140b43fd0

// @f4 0x140b440d0
// BSTArray<unsigned char,BSTArrayHeapAllocator>::~BSTArray<unsigned char,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140b440e0 {
struct Uchar;  // uchar
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UcharArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140b440e0

// @f4 0x140b44180
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:1024
namespace f4m_140b44190 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* status);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct StringEntry
{
    uint32_t hash;
    uint32_t handle;
    const char* text;
};

void BSTScatterTableKernel_NoOpFunctor(StringEntry* entry, uint32_t* handle);

inline void FreeStringEntries(StringEntry* entries)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, entries, false);
}

struct StringTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t size;
    uint32_t freeCount;
    void* allocatorContext;
    void* endOfChain;
    StringEntry* entries;

    void BSTScatterTableBase_dtor();
};

void StringTable::BSTScatterTableBase_dtor()
{
    StringEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->text)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->handle);
                entry->text = 0;
            }
            ++entry;
        }
        FreeStringEntries(entries);
        capacity = 0;
        size = 0;
        entries = 0;
        freeCount = 0;
    }
    else
    {
        capacity = 0;
        size = 0;
        freeCount = 0;
    }
}
}   // namespace f4m_140b44190

// @f4 0x140b44280
// ButtonEvent::~ButtonEvent
namespace f4m_140b44290 {
void BSFixedString_dtor(char*);
extern char DAT_142d1e1f8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ButtonEvent_dtor(char* arg0)
{
    BSFixedString_dtor((arg0 + 0x28));
    *reinterpret_cast<char**>(arg0) = DAT_142d1e1f8;
}
}   // namespace f4m_140b44290

// @f4 0x140b442e0
// IDEvent::~IDEvent
namespace f4m_140b442f0 {
void BSFixedString_dtor(char*);
extern char DAT_142d1e1f8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void IDEvent_dtor(char* arg0)
{
    BSFixedString_dtor((arg0 + 0x28));
    *reinterpret_cast<char**>(arg0) = DAT_142d1e1f8;
}
}   // namespace f4m_140b442f0

// @f4 0x140b44410
// BSTHashMapBase<BSTHashMapTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTDefaultScatterTable<enum BGSHeadPart::HeadPartType,unsigned int> > >::CopyKV<BSTHashMapTraits<enum BGSHeadPart::HeadPartT   bsthashmap.h:435
namespace f4m_140b44420 {
void BSTScatterTableBase_SetAtImpl_2(void*);

int BSTHashMapBase_CopyKV_op_call(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_2(v1);
    return 1;
}
}   // namespace f4m_140b44420

// @f4 0x140b44430
// LooksMenuUtils::ChangePresetConfirmCallback::operator()   looksmenu.cpp:1398
namespace f4m_140b44440 {
void LooksMenu_CommitCharacterPresetChange(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LooksMenuUtils_ChangePresetConfirmCallback_op_call(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x18));
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
        LooksMenu_CommitCharacterPresetChange(value2, value1);
    }
}
}   // namespace f4m_140b44440

// @f4 0x140b44530
// BSTEventSink<ChargenCharacterUpdateEvent>::`scalar deleting destructor'
namespace f4m_140b44540 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct ChargenCharacterUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UChargenCharacterUpdateEvent@@@@)
template <>
class BSTEventSink<ChargenCharacterUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ChargenCharacterUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ChargenCharacterUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ChargenCharacterUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b44540

// @f4 0x140b44580
// BSTScatterTableEntry<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140b44590 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b44590

// @f4 0x140b445d0
// BGSChargenUtils::`scalar deleting destructor'
namespace f4m_140b445e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSChargenUtils_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSChargenUtils_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSChargenUtils_dtor(apArg1, apArg2);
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
}   // namespace f4m_140b445e0

// @f4 0x140b44630
// ButtonEvent::`scalar deleting destructor'
namespace f4m_140b44640 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// src: RTTI (vtable ??_7InputEvent@@6B@)
class InputEvent
{
public:
    virtual ~InputEvent() {}

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    char pad08[0x28 - 0x8];
};

// Stand-in for the event's name member; its destructor is BSFixedString_dtor.
class EventName_FUN_141b41e60
{
public:
    ~EventName_FUN_141b41e60() throw();

    const char* data;
};

// src: RTTI (ButtonEvent, virtual slot 0: deleting destructor)
class ButtonEvent : public InputEvent
{
public:

    void* ButtonEvent_scalar_deleting_destructor(uint32_t flags);

    EventName_FUN_141b41e60 name;   // 0x28
};

// Destroys the event and frees it when bit 0 of the flags is set.
void* ButtonEvent::ButtonEvent_scalar_deleting_destructor(uint32_t flags)
{
    this->ButtonEvent::~ButtonEvent();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140b44640

// @f4 0x140b446a0
// LooksMenuUtils::ChangePresetConfirmCallback::`scalar deleting destructor'
namespace f4m_140b446b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVChangePresetConfirmCallback@LooksMenuUtils@@)
namespace LooksMenuUtils {
    class ChangePresetConfirmCallback : public IMessageBoxCallback {
    public:
        virtual ~ChangePresetConfirmCallback() {}
    };
}

// src: RTTI (slot 0 of LooksMenuUtils::ChangePresetConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LooksMenuUtils::ChangePresetConfirmCallback* object, unsigned int flags)
{
    object->LooksMenuUtils::ChangePresetConfirmCallback::~ChangePresetConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b446b0

// @f4 0x140b446f0
// LooksMenuUtils::ExitConfirmCallback::`scalar deleting destructor'
namespace f4m_140b44700 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVExitConfirmCallback@LooksMenuUtils@@)
namespace LooksMenuUtils {
    class ExitConfirmCallback : public IMessageBoxCallback {
    public:
        virtual ~ExitConfirmCallback() {}
    };
}

// src: RTTI (slot 0 of LooksMenuUtils::ExitConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LooksMenuUtils::ExitConfirmCallback* object, unsigned int flags)
{
    object->LooksMenuUtils::ExitConfirmCallback::~ExitConfirmCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b44700

// @f4 0x140b44740
// IDEvent::`scalar deleting destructor'
namespace f4m_140b44750 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d1e1f8;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct InputEvent_140b44750 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" InputEvent_140b44750* IDEvent_scalar_deleting_destructor(InputEvent_140b44750* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &DAT_142d1e1f8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b44750

// @f4 0x140b447b0
// InputEvent::`scalar deleting destructor'
namespace f4m_140b447c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVInputEvent@@)
class InputEvent {
public:
    virtual ~InputEvent() {}
};

// src: RTTI (slot 0 of InputEvent's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InputEvent* object, unsigned int flags)
{
    object->InputEvent::~InputEvent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b447c0

// @f4 0x140b44800
// LooksInputRepeatHandler::`scalar deleting destructor'
namespace f4m_140b44810 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AULooksInputRepeatHandler@@)
struct LooksInputRepeatHandler : public BSInputEventUser {
public:
    virtual ~LooksInputRepeatHandler() {}
};

// src: RTTI (slot 0 of LooksInputRepeatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LooksInputRepeatHandler* object, unsigned int flags)
{
    object->LooksInputRepeatHandler::~LooksInputRepeatHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b44810

// @f4 0x140b44850
// LooksMenu::`scalar deleting destructor'
namespace f4m_140b44860 {
extern "C" void LooksMenu_dtor(void *obj);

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
    void *LooksMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::LooksMenu_scalar_deleting_destructor(unsigned int flag)
{
    LooksMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140b44860

// @f4 0x140b44890
// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b448a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140b448a0

// @f4 0x140b448f0
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140b44900 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140b44900

// @f4 0x140b44950
// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b44960 {
struct BSTEventSinkChargenCharacterUpdateEvent;  // BSTEventSink<ChargenCharacterUpdateEvent>

// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkChargenCharacterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkChargenCharacterUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkChargenCharacterUpdateEvent*));
}
}   // namespace f4m_140b44960

// @f4 0x140b44990
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140b449a0 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLooksMenuEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLooksMenuEvent*));
}
}   // namespace f4m_140b449a0

// @f4 0x140b449d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140b449e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140b449e0

// @f4 0x140b44ae0
// BSTArray<unsigned char,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b44af0 {
struct Uchar;  // uchar

// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UcharArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b44af0

// @f4 0x140b44b10
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140b44b20 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLooksMenuEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b44b20

// @f4 0x140b44c40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140b44c50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b44c50

// @f4 0x140b44c90
// BSTArray<unsigned char,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b44ca0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140b44ca0

// @f4 0x140b44ca0
// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b44cb0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140b44cb0

// @f4 0x140b44cb0
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140b44cc0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140b44cc0

// @f4 0x140b44cc0
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:1340
namespace f4m_140b44cd0 {
struct SourceContainer
{
    uint8_t unk00[0x20];
    uint64_t data_ptr;
};

struct ResultStruct
{
    uint64_t field_0x00;
    uint64_t field_0x08;
};

extern "C" ResultStruct* BSTScatterTableBase_EndImpl(SourceContainer* self, ResultStruct* out_result)
{
    uint64_t base_ptr = self->data_ptr;

    if (base_ptr != 0)
    {
        uint32_t count = *(uint32_t*)&self->unk00[0x04];
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        uint64_t element_ptr = base_ptr + offset;

        out_result->field_0x00 = element_ptr;
        out_result->field_0x08 = element_ptr;
        return out_result;
    }

    out_result->field_0x00 = 0;
    out_result->field_0x08 = 0;
    return out_result;
}
}   // namespace f4m_140b44cd0

// @f4 0x140b44cf0
// BGSChargenUtils::GetHairColor   chargenutils.h:137
namespace f4m_140b44d00 {
// BGSChargenUtils_GetHairColor: entry a_index of the pointer array at +0x78, or null when a_index is not below the count at +0x88.
// src: reasoned (name unknown)
struct Object_140b44d00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    void**   data;  // 78
    uint32_t capacity;  // 80
    uint32_t unk84;  // 84
    uint32_t count;  // 88

    void* BGSChargenUtils_GetHairColor(uint32_t a_index);
};

void* Object_140b44d00::BGSChargenUtils_GetHairColor(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace f4m_140b44d00

// @f4 0x140b44d10
// BGSChargenUtils::GetHeadPart   chargenutils.h:149
namespace f4m_140b44d20 {
struct Entry;

// src: reasoned name
struct Bucket {
    Entry** data;
    void* unknown008;
    uint32_t count;
};

struct Table {
    char unknown000[0x98];
    Bucket buckets[1];

    Entry* BGSChargenUtils_GetHeadPart(int bucket, uint32_t index);
};

// The entry at the index in the bucket, or null when out of range.
Entry* Table::BGSChargenUtils_GetHeadPart(int bucket, uint32_t index)
{
    if (index < buckets[bucket].count)
        return buckets[bucket].data[index];
    return 0;
}
}   // namespace f4m_140b44d20

// @f4 0x140b44d40
// BSTScatterTableKernel<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTable   bstscattertable.h:236
namespace f4m_140b44d50 {
struct HashEntry_140b44d50
{
    uint64_t value;     // 00
    HashEntry_140b44d50* next;    // 08
};

struct HashTable_140b44d50
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140b44d50* BSTScatterTableKernel_GetNewEntry(HashTable_140b44d50* table, HashEntry_140b44d50* entries)
{
    HashEntry_140b44d50* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140b44d50* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140b44d50

// @f4 0x140b44d90
// BSTScatterTableKernel<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTable   bstscattertable.h:171
namespace f4m_140b44da0 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140b44da0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140b44da0(const Entry_140b44da0* a_it, const Entry_140b44da0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140b44da0* BSTScatterTableKernel_GetOccupied(Entry_140b44da0* a_begin, Entry_140b44da0* a_end)
{
    while (IsEmpty_140b44da0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140b44da0

// @f4 0x140b44db0
// IDEvent::HasIDCode   bsinputevent.h:105
namespace f4m_140b44dc0 {
class IDEvent;

bool IDEvent_HasIDCode(const IDEvent*)
{
    return true;
}
}   // namespace f4m_140b44dc0

// @f4 0x140b44dc0
// InputEvent::HasIDCode   bsinputevent.h:79
namespace f4m_140b44dd0 {
class InputEvent;

bool InputEvent_HasIDCode(const InputEvent*)
{
    return false;
}
}   // namespace f4m_140b44dd0

// @f4 0x140b44dd0
// BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>::Hash   bstscattertable.h:1634
namespace f4m_140b44de0 {
void BSCRC32_GenerateCRC(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_Hash(void* apThis, int* apValue)
{
	int iResult;
	BSCRC32_GenerateCRC(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_140b44de0

// @f4 0x140b44e40
// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b44e50 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140b44e50

// @f4 0x140b44e70
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140b44e80 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLooksMenuEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkLooksMenuEvent*));
}
}   // namespace f4m_140b44e80

// @f4 0x140b44ea0
// BSTScatterTableKernel<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTable   bstscattertable.h:148
namespace f4m_140b44eb0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140b44eb0

// @f4 0x140b44eb0
// BSTEventSource<LooksMenuEvent>::Notify   bstevent.h:207
namespace f4m_140b44ec0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b44ec0Functor {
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
        Unknown140b44ec0Functor functor;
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

class UnknownEvent140b44ec0;
class Unknown140b44ec0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b44ec0 {
public:
    virtual ~UnknownSink140b44ec0();
    virtual int ProcessEvent(const UnknownEvent140b44ec0* event, Unknown140b44ec0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b44ec0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b44ec0*> sinks;
    BSTArray<UnknownSink140b44ec0*> pendingRegisters;
    BSTArray<UnknownSink140b44ec0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140b44ec0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b44ec0::BSTEventSource_Notify(const UnknownEvent140b44ec0* event)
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
}   // namespace f4m_140b44ec0

// @f4 0x140b45200
// UserEvents::QDown   usereventdefines.h:120
namespace f4m_140b45210 {
extern int DAT_145a67528;
extern unsigned char DAT_145a67520[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QDown_2_destroy_DownStr();

void* UserEvents_QDown()
{
    if ((DAT_145a67528 & 1) == 0)
    {
        DAT_145a67528 = DAT_145a67528 | 1;
        BSFixedString_ctor(DAT_145a67520, "Down");
        atexit_f(QDown_2_destroy_DownStr);
    }
    return DAT_145a67520;
}
}   // namespace f4m_140b45210

// @f4 0x140b45320
// UserEvents::QKeyDown   usereventdefines.h:219
namespace f4m_140b45330 {
extern int DAT_145a67568;
extern unsigned char DAT_145a67560[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QKeyDown_2_destroy_KeyDownStr();

void* UserEvents_QKeyDown()
{
    if ((DAT_145a67568 & 1) == 0)
    {
        DAT_145a67568 = DAT_145a67568 | 1;
        BSFixedString_ctor(DAT_145a67560, "KeyDown");
        atexit_f(QKeyDown_2_destroy_KeyDownStr);
    }
    return DAT_145a67560;
}
}   // namespace f4m_140b45330

// @f4 0x140b45380
// UserEvents::QKeyLeft   usereventdefines.h:220
namespace f4m_140b45390 {
extern int DAT_145a67578;
extern unsigned char DAT_145a67570[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QKeyLeft_2_destroy_KeyLeftStr();

void* UserEvents_QKeyLeft()
{
    if ((DAT_145a67578 & 1) == 0)
    {
        DAT_145a67578 = DAT_145a67578 | 1;
        BSFixedString_ctor(DAT_145a67570, "KeyLeft");
        atexit_f(QKeyLeft_2_destroy_KeyLeftStr);
    }
    return DAT_145a67570;
}
}   // namespace f4m_140b45390

// @f4 0x140b453e0
// UserEvents::QKeyRight   usereventdefines.h:221
namespace f4m_140b453f0 {
extern int DAT_145a67588;
extern unsigned char DAT_145a67580[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QKeyRight_2_destroy_KeyRightStr();

void* UserEvents_QKeyRight()
{
    if ((DAT_145a67588 & 1) == 0)
    {
        DAT_145a67588 = DAT_145a67588 | 1;
        BSFixedString_ctor(DAT_145a67580, "KeyRight");
        atexit_f(QKeyRight_2_destroy_KeyRightStr);
    }
    return DAT_145a67580;
}
}   // namespace f4m_140b453f0

// @f4 0x140b45440
// UserEvents::QKeyUp   usereventdefines.h:222
namespace f4m_140b45450 {
extern int  DAT_145a67598;
extern char DAT_145a67590[];
extern char QKeyUp_2_destroy_KeyUpStr[];

void* BSFixedString_ctor(void* obj, const char* name);
int   atexit_f(void* arg);

char* UserEvents_QKeyUp() {
    if (!(DAT_145a67598 & 1)) {
        DAT_145a67598 |= 1;
        BSFixedString_ctor(DAT_145a67590, "KeyUp");
        atexit_f(QKeyUp_2_destroy_KeyUpStr);
    }
    return DAT_145a67590;
}
}   // namespace f4m_140b45450

// @f4 0x140b454c0
// UserEvents::QLeft   usereventdefines.h:127
namespace f4m_140b454d0 {
extern int DAT_145a67538;
extern unsigned char DAT_145a67530[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QLeft_2_destroy_LeftStr();

void* UserEvents_QLeft()
{
    if ((DAT_145a67538 & 1) == 0)
    {
        DAT_145a67538 = DAT_145a67538 | 1;
        BSFixedString_ctor(DAT_145a67530, "Left");
        atexit_f(QLeft_2_destroy_LeftStr);
    }
    return DAT_145a67530;
}
}   // namespace f4m_140b454d0

// @f4 0x140b45530
// UserEvents::QRight   usereventdefines.h:189
namespace f4m_140b45540 {
extern int DAT_145a67548;
extern unsigned char DAT_145a67540[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QRight_2_destroy_RightStr();

void* UserEvents_QRight()
{
    if ((DAT_145a67548 & 1) == 0)
    {
        DAT_145a67548 = DAT_145a67548 | 1;
        BSFixedString_ctor(DAT_145a67540, "Right");
        atexit_f(QRight_2_destroy_RightStr);
    }
    return DAT_145a67540;
}
}   // namespace f4m_140b45540

// @f4 0x140b455c0
// UserEvents::QUp   usereventdefines.h:211
namespace f4m_140b455d0 {
extern int DAT_145a67558;
extern unsigned char DAT_145a67550[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QUp_2_destroy_UpStr();

void* UserEvents_QUp()
{
    if ((DAT_145a67558 & 1) == 0)
    {
        DAT_145a67558 = DAT_145a67558 | 1;
        BSFixedString_ctor(DAT_145a67550, "Up");
        atexit_f(QUp_2_destroy_UpStr);
    }
    return DAT_145a67550;
}
}   // namespace f4m_140b455d0

// @f4 0x140b45620
// IDEvent::QUserEvent   bsinputevent.h:96
namespace f4m_140b45630 {
struct TargetStruct {
    uint8_t unk00[0x34];
    uint8_t flag_34;
    uint8_t unk_field_1[0x7];
};

extern "C" {
    extern void* IDEvent_DisabledEventSC;
}

extern "C" void* IDEvent_QUserEvent(TargetStruct* self) {
    if (self->flag_34 != 0) {
        return &IDEvent_DisabledEventSC;
    }
    return (void*)((uintptr_t)self + 0x28);
}
}   // namespace f4m_140b45630

// @f4 0x140b45640
// InputEvent::QUserEvent   bsinputevent.h:80
namespace f4m_140b45650 {
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty_2();

void* InputEvent_QUserEvent()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_2);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_140b45650

// @f4 0x140b456c0
// BSTEventSource<ChargenCharacterUpdateEvent>::RegisterSink   bstevent.h:131
namespace f4m_140b456d0 {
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
    void BSTEventSource_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink(BSTEventSink* sink) {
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
}   // namespace f4m_140b456d0

// @f4 0x140b45870
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:916
namespace f4m_140b45880 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140b45880
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140b45880* next;
};

struct Table_FUN_140b45880
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140b45880* entries;
};

void BSTScatterTableKernel_SetAt_2(Table_FUN_140b45880* table, Entry_FUN_140b45880* entries, unsigned int hash, Entry_FUN_140b45880* source);

void BSTScatterTableBase_Rehash(Table_FUN_140b45880* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140b45880* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140b45880* entries = (Entry_FUN_140b45880*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140b45880), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140b45880* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140b45880

// @f4 0x140b45980
// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140b45990 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140b45990

// @f4 0x140b459e0
// BSTArray<BSTEventSink<LooksMenuEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140b459f0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140b459f0

// @f4 0x140b45a40
// LooksMenuEventHelper::SendEvent   looksmenu.h:85
namespace f4m_140b45a50 {
void BSTEventSource_Notify(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void LooksMenuEventHelper_SendEvent(char* arg0, uint32_t arg1)
{
    uint32_t out1;
    out1 = arg1;
    BSTEventSource_Notify((arg0 + 0x8), &out1);
}
}   // namespace f4m_140b45a50

// @f4 0x140b45a70
// BSTScatterTableKernel<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTable   bstscattertable.h:370
namespace f4m_140b45a80 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140b45a80

// @f4 0x140b45c00
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:1077
namespace f4m_140b45c10 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140b45c10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140b45c10* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140b45c10* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_140b45c10* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140b45c10

// @f4 0x140b45cf0
// BSTArray<unsigned char,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140b45d00 {
struct Uchar;  // uchar
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UcharArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 1  /* sizeof(uchar) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 1  /* sizeof(uchar) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140b45d00

// @f4 0x140b45dc0
// BSTEventSource<ChargenCharacterUpdateEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140b45dd0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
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
    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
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
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b45dd0

// @f4 0x142a84b40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a84b50 {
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
}   // namespace f4m_142a84b50

// @f4 0x142a84b70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a84b80 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a84b80

// @f4 0x142a84b80
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a84b90 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a84b90()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a84b90

// @f4 0x142a84bd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a84be0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a84be0

// @f4 0x142a84be0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a84bf0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a84bf0

// @f4 0x142a84bf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a84c00 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a84c00

// @f4 0x142a84c00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a84c10 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a84c10

// @f4 0x142a84c10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a84c20 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a84c20

// @f4 0x142a84c20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a84c30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a84c30

// @f4 0x142a84c30
// `anonymous namespace'::`dynamic initializer for 'BodyCameraRotationSC''   looksmenu.cpp:315
namespace f4m_142a84c40 {
class BSFixedString;

extern BSFixedString BodyCameraRotationSC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_BodyCameraRotationSC();

// src: The initializer's string literal supplies the name.
void InitializeFBodyCameraRotationFixedString()
{
    BSFixedString_ctor(&BodyCameraRotationSC_f, "fBodyCameraRotation");
    atexit_f(destroy_BodyCameraRotationSC);
}
}   // namespace f4m_142a84c40

// @f4 0x142a84c60
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a84c70 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a84c70

// @f4 0x142a84c80
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a84c90 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a84c90

// @f4 0x142a84ca0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142a84cb0 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142a84cb0

// @f4 0x142a84cc0
// `anonymous namespace'::`dynamic initializer for 'DoNotInterruptSC''   looksmenu.cpp:314
namespace f4m_142a84cd0 {
class BSFixedString;

extern BSFixedString DAT_145a674e0;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_DoNotInterruptSC();

// src: The initializer's string literal supplies the name.
void InitializeBDoNotInterruptFixedString()
{
    BSFixedString_ctor(&DAT_145a674e0, "bDoNotInterrupt");
    atexit_f(destroy_DoNotInterruptSC);
}
}   // namespace f4m_142a84cd0

// @f4 0x142a84cf0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a84d00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a84d00

// @f4 0x142a84d00
// LooksMenuUtils::`dynamic initializer for 'FaceRegionPickMask''   looksmenu.cpp:132
namespace f4m_142a84d10 {
// One array: its heap block and its count.
struct HeapArray
{
    BSTArrayHeapAllocator block;  // 0x00
    BSTArrayBase count;           // 0x10
};

extern HeapArray LooksMenuUtils_FaceRegionPickMask[2];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* array);
int atexit_f(void (*function)());
void LooksMenuUtils_destroy_FaceRegionPickMask();

// Builds the pair of static arrays and registers their destruction at exit.
void LooksMenuUtils_init_FaceRegionPickMask()
{
    HeapArray* array = LooksMenuUtils_FaceRegionPickMask;
    for (int i = 1; i >= 0; --i)
    {
        BSTArrayHeapAllocator_ctor(&array->block);
        BSTArrayBase_ctor(&array->count);
        ++array;
    }
    atexit_f(LooksMenuUtils_destroy_FaceRegionPickMask);
}
}   // namespace f4m_142a84d10

// @f4 0x142a84d50
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a84d60 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a84d60

// @f4 0x142a85550
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a85560 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a85560

// @f4 0x142a85570
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a85580 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a85580

// @f4 0x142a85590
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a855a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a855a0

// @f4 0x142a855b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a855c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a855c0

// @f4 0x142a855d0
// `dynamic initializer for 'g_LooksMenuFactory''   looksmenu.cpp:73
namespace f4m_142a855e0 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu();

void init_g_LooksMenuFactory()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    UI_RegisterMenu(p, "LooksMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a855e0

// @f4 0x142a85610
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142a85620 {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    return atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142a85620

// @f4 0x142a85640
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142a85650 {
// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

extern BSFixedString sEmptyStateNameC_f;

void BSScript_Constants_destroy_sEmptyStateNameC();
int atexit_f(void (*function)());

// Constructs the empty fixed string sEmptyStateNameC_f and schedules its destructor BSScript_Constants_destroy_sEmptyStateNameC for exit.
void BSScript_Constants_init_sEmptyStateNameC()
{
    new (&sEmptyStateNameC_f) BSFixedString("");
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142a85650

// @f4 0x142a85730
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142a85740 {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    return atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142a85740

// @f4 0x142a85760
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142a85770 {
struct BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    return atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142a85770

// @f4 0x142a85790
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142a857a0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142a857a0

// @f4 0x142a857c0
// `anonymous namespace'::`dynamic initializer for 'strLookAtGainC''   looksmenu.cpp:319
namespace f4m_142a857d0 {
class BSFixedString;

extern BSFixedString strLookAtGainC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_strLookAtGainC();

// src: The initializer's string literal supplies the name.
void InitializeLookAtHeadOnGainFixedString()
{
    BSFixedString_ctor(&strLookAtGainC_f, "LookAtHead_OnGain");
    atexit_f(destroy_strLookAtGainC);
}
}   // namespace f4m_142a857d0

// @f4 0x142a85850
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a85860 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a67514;
extern float DAT_145a67518;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a67514 = fBS2HkScaleSC_f;
    DAT_145a67518 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a85860

// @f4 0x142a85880
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a85890 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a67504;
extern float DAT_145a67508;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a67504 = fHk2BSScaleSC;
    DAT_145a67508 = fHk2BSScaleSC;
}
}   // namespace f4m_142a85890

// @f4 0x142bcc950
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcc960 {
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
void DestroyNiPtrArray_142bcc960() {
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
}   // namespace f4m_142bcc960

// @f4 0x142bcc9b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcc9c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcc9c0

// @f4 0x142bcc9c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bcc9d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcc9d0

// @f4 0x142bcc9d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcc9e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcc9e0

// @f4 0x142bcc9e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bcc9f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bcc9f0

// @f4 0x142bcc9f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bcca00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bcca00

// @f4 0x142bcca00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcca10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bcca10

// @f4 0x142bcca10
// `anonymous namespace'::`dynamic atexit destructor for 'BodyCameraRotationSC''
namespace f4m_142bcca20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BodyCameraRotationSC_f;
void BSFixedString_dtor(void *object);

void destroy_BodyCameraRotationSC() { BSFixedString_dtor(&BodyCameraRotationSC_f); }
}   // namespace f4m_142bcca20

// @f4 0x142bcca20
// `anonymous namespace'::`dynamic atexit destructor for 'DoNotInterruptSC''
namespace f4m_142bcca30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a674e0;
void BSFixedString_dtor(void *object);

void destroy_DoNotInterruptSC() { BSFixedString_dtor(&DAT_145a674e0); }
}   // namespace f4m_142bcca30

// @f4 0x142bcca30
// `UserEvents::QDown'::`2'::`dynamic atexit destructor for 'DownStr''
namespace f4m_142bcca40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67520;
void BSFixedString_dtor(void *object);

void QDown_2_destroy_DownStr() { BSFixedString_dtor(&DAT_145a67520); }
}   // namespace f4m_142bcca40

// @f4 0x142bcca40
// LooksMenuUtils::`dynamic atexit destructor for 'FaceRegionPickMask''
namespace f4m_142bcca50 {
struct ArrayObject_142bcca50
{
    BSTArrayHeapAllocator allocator;    
    BSTArrayBase base;                  
    uint32_t unk14;                     
};

extern ArrayObject_142bcca50 DAT_145a674e0;

void BSTArray_DestructItems(ArrayObject_142bcca50* object, uint32_t flags, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void LooksMenuUtils_destroy_FaceRegionPickMask()
{
    ArrayObject_142bcca50* object = &DAT_145a674e0;
    int i = 1;
    do
    {
        --object;
        if (object->allocator.data != 0)
        {
            BSTArray_DestructItems(object, 0, object->base.size);
            object->allocator.Deallocate();
            object->base.size = 0;
        }
        BSTArrayBase_dtor(&object->base);
        BSTArrayHeapAllocator_dtor(&object->allocator);
        --i;
    } while (i >= 0);
}
}   // namespace f4m_142bcca50

// @f4 0x142bccab0
// `UserEvents::QKeyDown'::`2'::`dynamic atexit destructor for 'KeyDownStr''
namespace f4m_142bccac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67560;
void BSFixedString_dtor(void *object);

void QKeyDown_2_destroy_KeyDownStr() { BSFixedString_dtor(&DAT_145a67560); }
}   // namespace f4m_142bccac0

// @f4 0x142bccac0
// `UserEvents::QKeyLeft'::`2'::`dynamic atexit destructor for 'KeyLeftStr''
namespace f4m_142bccad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67570;
void BSFixedString_dtor(void *object);

void QKeyLeft_2_destroy_KeyLeftStr() { BSFixedString_dtor(&DAT_145a67570); }
}   // namespace f4m_142bccad0

// @f4 0x142bccad0
// `UserEvents::QKeyRight'::`2'::`dynamic atexit destructor for 'KeyRightStr''
namespace f4m_142bccae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67580;
void BSFixedString_dtor(void *object);

void QKeyRight_2_destroy_KeyRightStr() { BSFixedString_dtor(&DAT_145a67580); }
}   // namespace f4m_142bccae0

// @f4 0x142bccae0
// `UserEvents::QKeyUp'::`2'::`dynamic atexit destructor for 'KeyUpStr''
namespace f4m_142bccaf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67590;
void BSFixedString_dtor(void *object);

void QKeyUp_2_destroy_KeyUpStr_2() { BSFixedString_dtor(&DAT_145a67590); }
}   // namespace f4m_142bccaf0

// @f4 0x142bccaf0
// `UserEvents::QLeft'::`2'::`dynamic atexit destructor for 'LeftStr''
namespace f4m_142bccb00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67530;
void BSFixedString_dtor(void *object);

void QLeft_2_destroy_LeftStr() { BSFixedString_dtor(&DAT_145a67530); }
}   // namespace f4m_142bccb00

// @f4 0x142bccb00
// `UserEvents::QRight'::`2'::`dynamic atexit destructor for 'RightStr''
namespace f4m_142bccb10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67540;
void BSFixedString_dtor(void *object);

void QRight_2_destroy_RightStr() { BSFixedString_dtor(&DAT_145a67540); }
}   // namespace f4m_142bccb10

// @f4 0x142bccb10
// `UserEvents::QUp'::`2'::`dynamic atexit destructor for 'UpStr''
namespace f4m_142bccb20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67550;
void BSFixedString_dtor(void *object);

void QUp_2_destroy_UpStr() { BSFixedString_dtor(&DAT_145a67550); }
}   // namespace f4m_142bccb20

// @f4 0x142bccfa0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bccfb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bccfb0

// @f4 0x142bccfb0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bccfc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bccfc0

// @f4 0x142bcd040
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bcd050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bcd050

// @f4 0x142bcd050
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bcd060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bcd060

// @f4 0x142bcd060
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bcd070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bcd070

// @f4 0x142bcd070
// `anonymous namespace'::`dynamic atexit destructor for 'strLookAtGainC''
namespace f4m_142bcd080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strLookAtGainC_f;
void BSFixedString_dtor(void *object);

void destroy_strLookAtGainC() { BSFixedString_dtor(&strLookAtGainC_f); }
}   // namespace f4m_142bcd080
