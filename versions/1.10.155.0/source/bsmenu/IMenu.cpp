#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <string.h>
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include <wchar.h>

// @f4 0x14210ed70
// IMenu::~IMenu   imenu.cpp:51
namespace f4m_14210ed80 {
// src: PC_PDB_2019 0x14210ed80 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c5fba8[];
extern uint8_t DAT_142eb4bf8[];
extern uint8_t DAT_142eb4c98[];
uint8_t* Scaleform_GetCurrentThreadId();
void BSFixedString_dtor(uint8_t*);
void Value_ObjectInterface_ObjectRelease(uint8_t*, uint8_t*, uint8_t*);
void GFx_Movie_Release(uint8_t*);
void Scaleform_MemoryHeap_AssignToCurrentThread(uint8_t*);
void SWFToCodeFunctionHandler_dtor(uint8_t*);

void IMenu_dtor(uint8_t* a0)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    uint64_t r5;
    t0 = *(uint64_t*)(a0 + 0x40);
    *(uint64_t*)(a0) = (uint64_t)DAT_142eb4bf8;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)DAT_142eb4c98;
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
        r2 = Scaleform_GetCurrentThreadId();
        ((void (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0xd8))(t0, r2);
        t3 = *(uint64_t*)(a0 + 0x40);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        r5 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x180))(t3);
        Scaleform_MemoryHeap_AssignToCurrentThread((uint8_t*)r5);
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    BSFixedString_dtor((a0 + 0x50));
    BSFixedString_dtor((a0 + 0x48));
    if ((*(uint64_t*)(a0 + 0x40) != (uint64_t)0)) {
        GFx_Movie_Release((uint8_t*)*(uint64_t*)(a0 + 0x40));
    }
    if (((uint8_t)((uint8_t)(*(uint32_t*)(a0 + 0x28) >> (uint8_t)0x6) & (uint8_t)0x1) != (uint8_t)0x0)) {
        Value_ObjectInterface_ObjectRelease((uint8_t*)*(uint64_t*)(a0 + 0x20), (a0 + 0x20), (uint8_t*)*(uint64_t*)(a0 + 0x30));
        *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    }
    ((uint32_t*)(a0 + 0x28))[0] = 0;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)DAT_142c5fba8;
    SWFToCodeFunctionHandler_dtor(a0);
}
}   // namespace f4m_14210ed80

// @f4 0x14210ee40
// IMenu::ProcessMessage   imenu.cpp:205
namespace f4m_14210ee50 {
struct ContainerMovie_14210ee50;
struct ContainerMessageData_14210ee50;

struct ContainerMessage_14210ee50 {
    virtual void Slot0();
    virtual void Slot1();
    virtual ContainerMessageData_14210ee50* GetData();

    char unknown[8];
    uint32_t type;
};

struct ContainerMenuBase {
    char unknown[0x40];
    ContainerMovie_14210ee50* movie;

    int IMenu_ProcessMessage(ContainerMessage_14210ee50* message);
};

void IMenu_RefreshPlatform(ContainerMenuBase* menu, ContainerMessage_14210ee50* message);
int IMenu_ProcessScaleformEvent(ContainerMenuBase* menu, ContainerMovie_14210ee50* movie,
                   ContainerMessageData_14210ee50* data);

int ContainerMenuBase::IMenu_ProcessMessage(ContainerMessage_14210ee50* message)
{
    switch (message->type) {
    case 1:
    case 3:
        return 0;
    case 5: {
        ContainerMovie_14210ee50* view = movie;
        ContainerMessageData_14210ee50* data = message->GetData();
        return IMenu_ProcessScaleformEvent(this, view, data);
    }
    case 7:
        return 2;
    case 11:
        IMenu_RefreshPlatform(this, message);
        return 2;
    default:
        return 2;
    }
}
}   // namespace f4m_14210ee50

// @f4 0x14210eec0
// IMenu::AdvanceMovie   imenu.cpp:431
namespace f4m_14210eed0 {
// A Scaleform movie view: slot 24 advances it.  src: modding community (CommonLibF4 Scaleform::GFx::Movie)
class Movie {
public:
    virtual ~Movie();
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
    virtual void Advance(float deltaT, uint32_t frameCatchUpCount, bool capture);
};

// The base of the game's menus: its movie at 0x40, the advance count at 0x5c, the first-advance mark at 0x63.  src: modding community (CommonLibF4 IMenu)
class GameMenuBase {
public:
    void AdvanceMovie(float timeDelta, uint32_t currentTime);

    char unk00[0x40];
    Movie* uiMovie;
    char unk48[0x14];
    volatile long advanceWithoutRenderCount;
    bool passesTopMenuTest;
    bool menuCanBeVisible;
    bool hasQuadsForCustomRenderer;
    bool hasDoneFirstAdvanceMovie;
};

// Advances the menu's movie by the frame time and counts the advance until the next render.  src: modding community (F4SE 0.6.23)
void GameMenuBase::AdvanceMovie(float timeDelta, uint32_t currentTime)
{
    if (uiMovie) {
        _InterlockedIncrement(&advanceWithoutRenderCount);
        uiMovie->Advance(timeDelta, 2, true);
        hasDoneFirstAdvanceMovie = true;
    }
}
}   // namespace f4m_14210eed0

// @f4 0x14210ef00
// IMenu::DoAdvanceMovie   imenu.cpp:468
namespace f4m_14210ef10 {
class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0(uint32_t context, uint32_t value, bool flag);
};

struct Object
{
    uint8_t unknown000[0x40];
    Interface* owner;
    uint8_t unknown048[0x14];
    uint32_t count;
};

void IMenu_DoAdvanceMovie(Object* object, uint32_t context)
{
    _InterlockedIncrement((long*)&object->count);
    object->owner->unknown0c0(context, 2, true);
}
}   // namespace f4m_14210ef10

// @f4 0x14210f0c0
// IMenu::OnSetSafeRect   imenu.cpp:413
namespace f4m_14210f0d0 {
extern "C" const char DAT_142eb4cf0[]; // "SetSafeRect"

struct SafeRect
{
    float x1;
    float y1;
    float x2;
    float y2;
};

// Layout mirrored from the value type used by the Scaleform code (src: PDB 1.10.155).
struct GFxValue
{
    void* pObjectInterface; // +0x00
    union
    {
        unsigned int Type;  // +0x08
        struct
        {
            unsigned int typeLow : 6;
            unsigned int flags : 26;
        } typeBits;
    };
    unsigned int reserved;  // +0x0C
    union
    {
        double NValue;      // +0x10
        void* pObject;      // +0x10
    } mValue;
    char pad[8];            // +0x18

    void SetNumber(float value)
    {
        mValue.NValue = (double)value;
        pObjectInterface = nullptr;
        Type = 5;
    }
};

struct GFxMovieVTable
{
    char pad[0x98];
    void (*GetSafeRect)(void* movie, SafeRect* rect);
};

struct GFxMovie
{
    GFxMovieVTable* vtable;
};

struct IMenu
{
    char pad0[0x20];
    GFxValue MenuObj;       // +0x20
    void* pUIMovieObject;   // +0x40
};

extern "C" bool Value_ObjectInterface_HasMember(void* pObjectInterface, void* pStringManaged, const char* name, bool isString);
extern "C" void Value_ObjectInterface_Invoke(void* pObjectInterface, void* pStringManaged, void* pUnused, const char* name, GFxValue* args, unsigned __int64 count, bool isString);
extern "C" void Value_ObjectInterface_ObjectRelease(void* pObjectInterface, GFxValue* value, void* pObject);

// IMenu::OnSetSafeRect (src: PDB 1.10.155)
void IMenu_OnSetSafeRect(IMenu* self)
{
    SafeRect safeRect;

    GFxMovie* movie = (GFxMovie*)self->pUIMovieObject;
    if (movie == nullptr)
        return;

    movie->vtable->GetSafeRect(movie, &safeRect);

    unsigned int menuType = self->MenuObj.Type & 0x8f;
    if ((unsigned int)(menuType - 8) > 3)
        return;

    if (!Value_ObjectInterface_HasMember(self->MenuObj.pObjectInterface, self->MenuObj.mValue.pObject, DAT_142eb4cf0, menuType == 10))
        return;

    GFxValue paramsA[2];
    paramsA[0].SetNumber(safeRect.x1);
    menuType = self->MenuObj.Type & 0x8f;
    paramsA[1].SetNumber(safeRect.y1);

    Value_ObjectInterface_Invoke(self->MenuObj.pObjectInterface, self->MenuObj.mValue.pObject, nullptr, DAT_142eb4cf0, paramsA, 2, menuType == 10);

    GFxValue* cursor = paramsA + 2;
    for (int i = 1; i >= 0; --i)
    {
        unsigned int releaseFlags = (cursor - 1)->typeBits.flags;
        --cursor;
        if ((releaseFlags & 1) != 0)
        {
            Value_ObjectInterface_ObjectRelease(cursor->pObjectInterface, cursor, cursor->mValue.pObject);
            cursor->pObjectInterface = nullptr;
        }
        cursor->Type = 0;
    }
}
}   // namespace f4m_14210f0d0

// @f4 0x14210f200
// IMenu::SetMenuCodeObject   imenu.cpp:352
namespace f4m_14210f210 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20_Object k20;
};

void GFx_Movie_GetVariable(unsigned __int64, void*);
void SWFToCodeFunctionHandler_RegisterCodeObject(Object*, unsigned __int64, void*);

void IMenu_SetMenuCodeObject(Object* apThis, unsigned __int64 auiArg1)
{
	GFx_Movie_GetVariable(auiArg1, &apThis->k20);
	SWFToCodeFunctionHandler_RegisterCodeObject(apThis, auiArg1, &apThis->k20);
}
}   // namespace f4m_14210f210

// @f4 0x14210f250
// IMenu::ReleaseMenuCodeObject   imenu.cpp:361
namespace f4m_14210f260 {
void SWFToCodeFunctionHandler_UnregisterCodeObject(void* first, void* second);
void Value_ObjectInterface_ObjectRelease(void* first, void* second, void* third);

struct Handle_14210f260
{
    void* unk00;
    uint32_t flags;
    uint32_t unk0C;
    void* unk10;
};

struct Holder_14210f260
{
    char pad00[0x20];
    Handle_14210f260 handle;
};

void IMenu_ReleaseMenuCodeObject(Holder_14210f260* self)
{
    Handle_14210f260* handle = &self->handle;
    SWFToCodeFunctionHandler_UnregisterCodeObject(self, handle);
    if ((uint8_t)(handle->flags >> 6) & 1)
    {
        Value_ObjectInterface_ObjectRelease(handle->unk00, handle, handle->unk10);
        handle->unk00 = 0;
        handle->flags = 0;
    }
    else
    {
        handle->flags = 0;
    }
}
}   // namespace f4m_14210f260

// @f4 0x14210f2a0
// IMenu::SetCaptureThreadID   imenu.cpp:334
namespace f4m_14210f2b0 {
extern "C" void* Scaleform_GetCurrentThreadId();
extern "C" void Scaleform_MemoryHeap_AssignToCurrentThread(void* self);

struct Cls_14210f2b0 {
    uint8_t unk00[0x40];
    void* ptr40;
};

extern "C" void IMenu_SetCaptureThreadID(Cls_14210f2b0* self)
{
    void* p = self->ptr40;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        void* r = Scaleform_GetCurrentThreadId();
        reinterpret_cast<void(*)(void*, void*)>(vtable[0x1b])(p, r);
        void* q = self->ptr40;
        void** vt2 = *reinterpret_cast<void***>(q);
        void* r2 = reinterpret_cast<void*(*)(void*)>(vt2[0x30])(q);
        Scaleform_MemoryHeap_AssignToCurrentThread(r2);
    }
}
}   // namespace f4m_14210f2b0

// @f4 0x14210f300
// IMenu::PassesRenderConditionText   imenu.cpp:150
namespace f4m_14210f310 {
class BSFixedString {
public:
    unsigned int QLength() const;
    const void* pData;
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString& aMenuName);
    char pad00[0x24a];
    bool bFlag24a;
};

namespace InterfaceStrings {
const BSFixedString& QPauseMenu();
}

extern UI* DAT_1458d0898;
extern bool UI_UseFreezeFrameDuringGamePause(const UI* self);

enum MENU_RENDER_CONTEXT {
    kMenuDelete,
    kPreDisplay,
    kRenderScreenspace,
    kRenderCopyQuads,
    kRenderImagespace,
    kEnsureDisplayMenuCalled,
    kPostDisplay
};

class IMenu {
public:
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT aeReason, const BSFixedString& arCustomRendererName) const;

    char pad08[0x48 - 8];
    BSFixedString CustomRendererName;
    char pad50[0x58 - 0x50];
    unsigned int uiMenuFlags;
    unsigned int AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
};

// src: PC_PDB_2019 0x14210f310
bool IMenu::PassesRenderConditionText(MENU_RENDER_CONTEXT aeReason, const BSFixedString& arCustomRendererName) const {
    bool bResult = false;
    switch (aeReason) {
    case kMenuDelete:
    case kPreDisplay:
    case kPostDisplay:
        bResult = true;
        break;
    case kRenderScreenspace:
        if (bHasDoneFirstAdvanceMovie && !((uiMenuFlags & 0x8000) > 0)) {
            bResult = true;
            if (UI_UseFreezeFrameDuringGamePause(DAT_1458d0898)) {
                UI* pUI = DAT_1458d0898;
                if (pUI->GetMenuOpen(InterfaceStrings::QPauseMenu()) && (uiMenuFlags & 0x2000000) > 0 && !DAT_1458d0898->bFlag24a)
                    bResult = false;
            }
        } else {
            bResult = false;
        }
        break;
    case kRenderCopyQuads:
        if (bPassesTopMenuTest && bMenuCanBeVisible && bHasDoneFirstAdvanceMovie && bHasQuadsForCumstomRenderer &&
            (uiMenuFlags & 0x8000) > 0 && arCustomRendererName.QLength() && arCustomRendererName.pData == CustomRendererName.pData)
            bResult = true;
        else
            bResult = false;
        break;
    case kRenderImagespace:
        if (bHasDoneFirstAdvanceMovie && (uiMenuFlags & 0x8000) > 0 && arCustomRendererName.QLength() &&
            arCustomRendererName.pData == CustomRendererName.pData)
            bResult = true;
        else
            bResult = false;
        break;
    case kEnsureDisplayMenuCalled:
        bResult = AdvanceWithoutRenderCount > 0;
        break;
    }
    return bResult;
}
}   // namespace f4m_14210f310

// @f4 0x14210f440
// IMenu::DisplayMenu   imenu.cpp:189
namespace f4m_14210f450 {
struct Settings {
    uint8_t pad0[0x248];
    uint8_t flag;
};

struct Manager {
    uint8_t pad0[0x18];
    void* inner;
};

extern "C" {
void Scaleform_RefCountImpl_AddRef(void* p);
void ContextImpl_RTHandle_dtor(void* p);
void BSScaleformRenderer_DisplayMovie(void* mgr, void* handle, bool flag);
extern Settings* DAT_1458d0898;
extern uint8_t* DAT_1458de410;
}

struct Handle {
    void* p;
    Handle(const Handle& o)
    {
        if (o.p) {
            Scaleform_RefCountImpl_AddRef(o.p);
        }
        p = o.p;
    }
};

extern "C" void IMenu_DisplayMenu(void* self, bool enable)
{
    void* obj = *(void**)((uint8_t*)self + 0x40);
    if (obj) {
        Handle* src = ((Handle*(*)(void*))(*(void***)obj)[26])(obj);
        Handle h(*src);
        BSScaleformRenderer_DisplayMovie(*(void**)(DAT_1458de410 + 0x18), &h, enable && DAT_1458d0898->flag != 0);
        _InterlockedExchange((long*)((uint8_t*)self + 0x5c), 0);
        ContextImpl_RTHandle_dtor(&h);
    }
}
}   // namespace f4m_14210f450

// @f4 0x14210f4e0
// IMenu::ShutdownRendering   imenu.cpp:129
namespace f4m_14210f4f0 {
extern "C" {
    void FUN_14210f4f0_VirtualMethod(void* rcx, uint32_t edx);
}

extern "C" {
    void FUN_14210f4f0_VirtualTable_Callee(void* rcx, uint32_t edx);
}

struct FUN_14210f4f0_Context {
    uint8_t unk00[0x40];
    void* target_ptr;
};

extern "C" void IMenu_ShutdownRendering(void* rcx)
{
    FUN_14210f4f0_Context* self = (FUN_14210f4f0_Context*)rcx;
    void* target = self->target_ptr;

    if (target != nullptr)
    {
        void* vtable_ptr = *(void**)target;
        void** vtable = (void**)vtable_ptr;
        void* method_ptr = vtable[0xe0 >> 3];

        ((void (*)(void*, uint32_t))method_ptr)(target, 0);
    }
}
}   // namespace f4m_14210f4f0

// @f4 0x14210f500
// IMenu::IsShutdownRenderingComplete   imenu.cpp:137
namespace f4m_14210f510 {
class FUN_14210f510_Check
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();    virtual bool Passes(); // 0xe8
};

// Reasoned: the check at 0x40 (true without one).
struct FUN_14210f510_Owner
{
    bool IMenu_IsShutdownRenderingComplete();

    uint8_t               unk00[0x40];
    FUN_14210f510_Check* check; // 0x40
};

bool FUN_14210f510_Owner::IMenu_IsShutdownRenderingComplete()
{
    if (check)
        return check->Passes();
    return true;
}
}   // namespace f4m_14210f510

// @f4 0x14210f520
// IMenu::UpdateFlag   imenu.cpp:79
namespace f4m_14210f530 {
// An object with 32-bit flags at +0x58.  src: reasoned name
struct Flags {
    char unknown000[0x58];
    uint32_t bits;

    void IMenu_UpdateFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::IMenu_UpdateFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace f4m_14210f530

// @f4 0x14210f540
// IMenu::OnMenuStackChanged   imenu.cpp:91
namespace f4m_14210f550 {
// A pooled string (one pointer); equal strings share one entry.  src: Fallout 3 twin (BSFixedString)
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    void* data;
};

const BSFixedString& InterfaceStrings_QPauseMenu();

// The base of the game's menus: flags at 0x58 (0x200000: shown only on top), the top-menu test result at 0x60; slot 10
// reacts to a display state change.  src: modding community (CommonLibF4 IMenu)
class GameMenuBase {
public:
    virtual ~GameMenuBase();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void OnMenuDisplayStateChanged();

    void OnMenuStackChanged(const BSFixedString& menuName, bool onStack);

    char unk08[0x50];
    uint32_t menuFlags;
    uint32_t unk5C;
    bool passesTopMenuTest;
};

// Re-evaluates whether the menu passes the top-menu test after the menu stack changed, and reacts if that changed.  src: modding community (F4SE 0.6.23)
void GameMenuBase::OnMenuStackChanged(const BSFixedString& menuName, bool onStack)
{
    bool passes = onStack || (menuName == InterfaceStrings_QPauseMenu() && (menuFlags & 0x200000) > 0);
    if (passesTopMenuTest != passes) {
        passesTopMenuTest = passes;
        OnMenuDisplayStateChanged();
    }
}
}   // namespace f4m_14210f550

// @f4 0x14210f5a0
// IMenu::OnAddedToMenuStack   imenu.cpp:59
namespace f4m_14210f5b0 {
class Object;

class Object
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
	char pad08[0x50];
	unsigned int u58;
};



void IMenu_OnAddedToMenuStack(Object* apThis)
{
	apThis->u58 = apThis->u58 | 0x40;
	apThis->V10();
}
}   // namespace f4m_14210f5b0

// @f4 0x14210f5c0
// IMenu::OnRemovedFromMenuStack   imenu.cpp:66
namespace f4m_14210f5d0 {
class Object;

class Object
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
	char pad08[0x50];
	unsigned int u58;
};



void IMenu_OnRemovedFromMenuStack(Object* apThis)
{
	apThis->u58 = apThis->u58 & 0xffffffbf;
	apThis->V10();
}
}   // namespace f4m_14210f5d0

// @f4 0x14210f5e0
// IMenu::ReleaseMenu   imenu.cpp:73
namespace f4m_14210f5f0 {
class DispatchInterface14210f5f0_10 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t SWFToCodeFunctionHandler_UnregisterCodeObject(uint64_t, uint64_t);
uint64_t Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

uint32_t IMenu_ReleaseMenu(uint64_t arg1)
{
    reinterpret_cast<DispatchInterface14210f5f0_10*>(arg1)->Invoke();
    SWFToCodeFunctionHandler_UnregisterCodeObject(arg1, arg1 + 0x20);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x28);
    if (!((static_cast<uint8_t>((value4 >> 6)) & 1) == 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
        Value_ObjectInterface_ObjectRelease(value6, arg1 + 0x20, value5);
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(arg1 + 0x28) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = 0;
    return 0;
}
}   // namespace f4m_14210f5f0

// @f4 0x14210f670
// IMenu::IsMenuDisplayEnabled   imenu.cpp:115
namespace f4m_14210f680 {
// Reasoned: whether both flags (0x60, 0x61) are set.
struct FUN_14210f680_Object
{
    bool IMenu_IsMenuDisplayEnabled() const;

    uint8_t unk00[0x60];
    bool    first;  // 0x60
    bool    second; // 0x61
};

bool FUN_14210f680_Object::IMenu_IsMenuDisplayEnabled() const
{
    if (first && second)
        return true;
    return false;
}
}   // namespace f4m_14210f680

// @f4 0x14210f690
// IMenu::CanAdvanceMovie   imenu.cpp:120
namespace f4m_14210f6a0 {
// A menu: flags at 0x58, depth at 0x64.  src: modding community (F4SE IMenu)
class GameMenuBase {
public:
    bool CanAdvanceMovie(bool paused);

    char unk00[0x58];
    uint32_t flags;
    uint32_t unk5C;
    uint32_t unk60;
    uint8_t depth;
};

// Whether the menu's movie runs: always when not paused, else for deep menus or menus flagged to run while paused.  src: modding community (F4SE 0.6.23)
bool GameMenuBase::CanAdvanceMovie(bool paused)
{
    return !paused || depth >= 11 || (flags & 0x100000) > 0;
}
}   // namespace f4m_14210f6a0

// @f4 0x14210f6b0
// IMenu::SetMenuCanBeVisible   imenu.cpp:106
namespace f4m_14210f6c0 {
// Reasoned: sets the flag at 0x61 and notifies (virtual 0x50) when it changes.
class FUN_14210f6c0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();    virtual void OnFlagChanged(bool value); // 0x50

    void IMenu_SetMenuCanBeVisible(bool value);

    uint8_t unk08[0x59];
    bool    flag; // 0x61
};

void FUN_14210f6c0_Object::IMenu_SetMenuCanBeVisible(bool value)
{
    if (flag != value)
    {
        flag = value;
        OnFlagChanged(value);
    }
}
}   // namespace f4m_14210f6c0

// @f4 0x14210f6d0
// IMenu::CanHandleWhenDisabled   imenu.cpp:258
namespace f4m_14210f6e0 {
class BarterMenu;

bool IMenu_CanHandleWhenDisabled(const BarterMenu*)
{
    return false;
}
}   // namespace f4m_14210f6e0

// @f4 0x14210f9b0
// IMenu::CacheShaderFXQuadsForRenderer   imenu.cpp:344
namespace f4m_14210f9c0 {
class DispatchInterface14210f9c0_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t IMenu_CacheShaderFXQuadsForRenderer(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14210f9c0_c*>(arg1)->Invoke();
    *reinterpret_cast<uint8_t*>(arg1 + 0x62) = static_cast<uint8_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_14210f9c0

// @f4 0x14210f9e0
// IMenu::ProcessScaleformEvent   imenu.cpp:299
namespace f4m_14210f9f0 {
enum UI_MESSAGE_RESULTS {
    kHandled = 0,
    kPassOn = 1,
    kIgnore = 2
};

namespace Scaleform {
namespace GFx {

struct Event {
    uint32_t Type;
    uint32_t Pad04;
    float x;
    float y;
};

struct Viewport {
    int32_t BufferWidth;
    int32_t BufferHeight;
    int32_t Left;
    int32_t Top;
    int32_t Width;
    int32_t Height;
    int32_t ScissorLeft;
    int32_t ScissorTop;
    int32_t ScissorWidth;
    int32_t ScissorHeight;
    uint32_t Flags;
    float Scale;
    float AspectRatio;

    Viewport() {
        BufferWidth = 0;
        BufferHeight = 0;
        Left = 0;
        Top = 0;
        Height = 1;
        Width = 1;
        ScissorWidth = 0;
        ScissorHeight = 0;
        ScissorLeft = 0;
        ScissorTop = 0;
        Flags = 0;
        AspectRatio = 1.0f;
        Scale = 1.0f;
    }
};

class Movie {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void GetViewport(Viewport* pdesc) const;
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual unsigned int HandleEvent(const Event& event);
};

} // namespace GFx
} // namespace Scaleform

class IUIMessageData {
public:
    uint64_t pad00[3];
};

class BSUIScaleformData : public IUIMessageData {
public:
    Scaleform::GFx::Event* pEvent;
};

class IMenu {
protected:
    UI_MESSAGE_RESULTS ProcessScaleformEvent(Scaleform::GFx::Movie* apMovie, const IUIMessageData* apData);
};

// src: PC_PDB_2019 0x14210f9f0
UI_MESSAGE_RESULTS IMenu::ProcessScaleformEvent(Scaleform::GFx::Movie* apMovie, const IUIMessageData* apData) {
    UI_MESSAGE_RESULTS eResult = kIgnore;
    if (apMovie && apData) {
        Scaleform::GFx::Event* pEvent = static_cast<const BSUIScaleformData*>(apData)->pEvent;
        if (pEvent->Type >= 1 && pEvent->Type <= 4) {
            Scaleform::GFx::Viewport viewport;
            apMovie->GetViewport(&viewport);
            pEvent->x -= static_cast<float>(viewport.Left);
            pEvent->y -= static_cast<float>(viewport.Top);
        }

        apMovie->HandleEvent(*pEvent);
        eResult = kHandled;
    }
    return eResult;
}
}   // namespace f4m_14210f9f0

// @f4 0x14210fab0
// Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot>::DisplayHandle<Scaleform::Render::TreeRoot>
namespace f4m_14210fac0 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* ContextImpl_DisplayHandle_ctor(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::ContextImpl_DisplayHandle_ctor(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_14210fac0

// @f4 0x14210faf0
// Scaleform::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData>::Ptr<Scaleform::Render::ContextImpl::RTHandle::HandleData>   sf_refcount.h:402
namespace f4m_14210fb00 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_ctor(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_ctor(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_14210fb00

// @f4 0x14210fb30
// Scaleform::Render::ContextImpl::RTHandle::RTHandle   render_context.h:163
namespace f4m_14210fb40 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* ContextImpl_RTHandle_ctor(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::ContextImpl_RTHandle_ctor(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_14210fb40

// @f4 0x14210fb70
// IMenu::`scalar deleting destructor'
namespace f4m_14210fb80 {
extern "C" void IMenu_dtor(void *obj);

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
    void *IMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::IMenu_scalar_deleting_destructor(unsigned int flag)
{
    IMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_14210fb80

// @f4 0x14210fbb0
// IMenu::CacheShaderFXQuadsForRenderer_Impl   imenu.h:130
namespace f4m_14210fbc0 {
class IMenu;

bool IMenu_CacheShaderFXQuadsForRenderer_Impl(const IMenu*)
{
    return false;
}
}   // namespace f4m_14210fbc0

// @f4 0x14210fbc0
// IMenu::OnMenuDisplayStateChanged   imenu.h:93
namespace f4m_14210fbd0 {
class IMenu;

// src: RTTI (slot 10 of IMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void IMenu_OnMenuDisplayStateChanged(IMenu* object)
{
}
}   // namespace f4m_14210fbd0

// @f4 0x14210fbd0
// IDEvent::QDisabled   bsinputevent.h:101
namespace f4m_14210fbe0 {
// movzx eax, byte ptr [rcx + 0x34]. // src: reasoned name

unsigned char IDEvent_QDisabled(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x34);
}
}   // namespace f4m_14210fbe0

// @f4 0x14210fbe0
// IMenu::QPassesTopMenuTest   imenu.h:105
namespace f4m_14210fbf0 {
// movzx eax, byte ptr [rcx + 0x60]. // src: reasoned name

unsigned char IMenu_QPassesTopMenuTest(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x60);
}
}   // namespace f4m_14210fbf0

// @f4 0x14210fbf0
// IMenu::SetIsTopButtonBar   imenu.h:91
namespace f4m_14210fc00 {
class IMenu;

// src: RTTI (slot 8 of IMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void IMenu_SetIsTopButtonBar(IMenu* object)
{
}
}   // namespace f4m_14210fc00

// @f4 0x14210fc00
// IMenu::SetViewportRect   imenu.h:133
namespace f4m_14210fc10 {
class IMenu;

// src: RTTI (slot 18 of IMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void IMenu_SetViewportRect(IMenu* object)
{
}
}   // namespace f4m_14210fc10

// @f4 0x14210fc10
// IMenu::TransferCachedShaderFXQuadsForRenderer   imenu.h:132
namespace f4m_14210fc20 {
class IMenu;

// src: RTTI (slot 17 of IMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void IMenu_TransferCachedShaderFXQuadsForRenderer(IMenu* object)
{
}
}   // namespace f4m_14210fc20
