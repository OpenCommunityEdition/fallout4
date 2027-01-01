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

// @f4 0x142bcd070
// `anonymous namespace'::`dynamic atexit destructor for 'strLookAtGainC''
namespace f4m_142bcd080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strLookAtGainC_f;
void BSFixedString_dtor(void *object);

void destroy_strLookAtGainC() { BSFixedString_dtor(&strLookAtGainC_f); }
}   // namespace f4m_142bcd080
