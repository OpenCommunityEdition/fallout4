#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <utility>
#include <string.h>
#include "Setting.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x140b92f10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b92f20 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b92f20

// @f4 0x140b92f60
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b92f70 {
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
}   // namespace f4m_140b92f70

// @f4 0x140b92fb0
// <lambda_2c66d7b2bf99270bb3006dc1da7c4729>::operator()   bgsbasealias.h:166
namespace f4m_140b92fc0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_2c66d7b2_op_call: notify the optional object, then report success.
int lambda_2c66d7b2_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140b92fc0

// @f4 0x140b92fe0
// <lambda_2c66d7b2bf99270bb3006dc1da7c4729>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140b92ff0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_2c66d7b2(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140b92ff0

// @f4 0x140b93010
// PipboyMenu::PipboyMenu   pipboymenu.cpp:254
namespace f4m_140b93020 {
struct PipboyMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object2
{
    void* m0;
    unsigned int m8;
};

struct PipboyMenu
{
    void* __restrict m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x8];
    unsigned char m20;
    uint8_t pad21[0x1f];
    unsigned char m40;
    uint8_t pad41[0x17];
    unsigned int m58;
    uint8_t pad5c[0x8];
    unsigned char m64;
    uint8_t pad65[0xb];
    unsigned char m70;
    char pad71[0x7];
    unsigned int m78;
    uint8_t pad7c[0xc];
    void* m88;
    uint8_t pad90[0x50];
    void* me0;
    void* me8;
    unsigned char mf0;
    uint8_t padf1[0x1f];
    unsigned char m110;
    uint8_t pad111[0x1f];
    unsigned char m130;
    bool pad131[0x17];
    unsigned char m148;
    uint8_t pad149[0x17];
    unsigned char m160;
    uint8_t pad161[0x17];
    unsigned char m178;
    uint8_t pad179[0x17];
    unsigned char m190;
    uint8_t pad191[0x17];
    unsigned char m1a8;
    uint8_t pad1a9[0x17];
    unsigned char m1c0;
    uint8_t pad1c1[0x5f];
    unsigned char m220;
    uint8_t pad221[0x1f];
    uint8_t m240;
    uint8_t pad241[0x17];
    unsigned int m258;
    bool m25c;
};

struct Object3
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x18];
    unsigned char m18;
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object7
{
    uint8_t pad0[76];
    float m4c;
};

struct Object8
{
    uint8_t pad0[0x738];
    unsigned char m738;
};

struct StackObj50
{
    float m0;
    float m4;
    float m8;
    float mc;
};

struct StackObj60
{
    void* m0;
    void* m8;
};

extern Object5* DAT_1458d0898;
extern Object6* DAT_145a59238;
extern Object7* DAT_145a67210;
extern Object8* pPlayer;
extern float DAT_143781580;
extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_142d22b18[];
extern unsigned char DAT_142d22bc8[];
extern unsigned char DAT_142d22c18[];
extern unsigned char DAT_142d22c30[];
extern void* DAT_1458ceb28;
extern void* volatile DAT_1458d0af0;
extern void* DAT_1458de410;
extern void* DAT_1459d9dd0;
extern void* DAT_1459da210;
extern void* DAT_145a5f668;
extern "C" bool TESObjectREFR_GetInterior(void*);
void* BSTEventSource_RegisterSink(void*, void*);
void* HUDMode_QPipboy();
void* SendHUDMessage_PushHudMode(void*);
void* BSGFxObject_make_unique_ptr(void*, void*);
void GameMenuBase_ctor(void*);
void* GameMenuBase_SetUpButtonBar(void*, void*, const char*, int);
void* PipboyLogMenu_ctor(void*, Object2*, void*);
void* PipboyMapMenu_ctor(void*, Object2*, void*);
void* PipboyInventoryMenu_ctor(void*, Object2*, void*);
void* BSTArray_ForEach(void*, void*);
void* BSTEventSource_RegisterSink_2(void*, void*);
void* PipboyPerksMenu_ctor(void*, Object2*, void*);
void* PipboyQuestMenu_ctor(void*, Object2*, void*);
void* PipboyRadioMenu_ctor(void*, Object2*, void*);
void* PipboyPlayerInfoMenu_ctor(void*, Object2*, void*);
void* PipboySpecialMenu_ctor(void*, Object2*, void*);
void* PipboyStatsMenu_ctor(void*, Object2*, void*);
void* PipboyWorkshopMenu_ctor(void*, Object2*, void*);
void* PipboyDataManager_RegisterSink(void*, void*, int);
void* PipboyManager_AddMenuToPipboy(void*, void*, void*, void*);
int PlayerCharacter_GetDifficultyLevel(void*) throw();
void* PlayerCamera_SetAllowAutoVanityMode(void*, unsigned char);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* ControlMap_PushInputContext(void*, int);
unsigned char BSInputDeviceManager_QUsingGamepad(void*);
void* BSScaleformManager_LoadMovie(void*, void*, void*, const char*, const char*, int, float);

void* PipboyMenu_ctor(PipboyMenu* apThis, void* unusedArg2)
{
    StackObj50 tmp3;
    StackObj50 tmp2;
    void* tmp5;
    GameMenuBase_ctor(apThis);
    apThis->m0 = DAT_142d22b18;
    apThis->m10 = DAT_142d22bc8;
    apThis->me0 = DAT_142d22c18;
    apThis->me8 = DAT_142d22c30;
    Object2* sub = (Object2*)&apThis->mf0;
    memset(sub, 0, 12);
    PipboyStatsMenu_ctor(&apThis->m110, sub, &apThis->m20);
    PipboySpecialMenu_ctor(&apThis->m130, sub, &apThis->m20);
    PipboyPerksMenu_ctor(&apThis->m148, sub, &apThis->m20);
    PipboyInventoryMenu_ctor(&apThis->m160, sub, &apThis->m20);
    PipboyQuestMenu_ctor(&apThis->m178, sub, &apThis->m20);
    PipboyWorkshopMenu_ctor(&apThis->m190, sub, &apThis->m20);
    PipboyLogMenu_ctor(&apThis->m1a8, sub, &apThis->m20);
    PipboyMapMenu_ctor(&apThis->m1c0, sub, &apThis->m20);
    PipboyRadioMenu_ctor(&apThis->m220, sub, &apThis->m20);
    PipboyPlayerInfoMenu_ctor(&apThis->m240, sub, &apThis->m20);
    apThis->m58 |= 0xa0a101;
    apThis->m258 = 0;
    apThis->m25c = 0;
    if (BSInputDeviceManager_QUsingGamepad(DAT_145a5f668) != 0)
    {
        apThis->m58 |= 0x10000;
    }
    ControlMap_PushInputContext(DAT_1459da210, 1);
    ControlMap_PushInputContext(DAT_1459da210, 2);
    ControlMap_PushInputContext(DAT_1459da210, 3);
    BSScaleformManager_LoadMovie(DAT_1458de410, apThis, &apThis->m40, "PipboyMenu", "root1.Menu_mc", 1, 0.0f);
    BSGFxObject_make_unique_ptr(&apThis->m88, &apThis->m20);
    {
      __declspec(align(8)) Object3* sub2 = (Object3*)&apThis->m70;
      unsigned int value20 = apThis->m78;
      StackObj60 tmp;
      void* value21;
      value21 = apThis->m88;
      (&tmp.m0)[0] = DAT_142c4a948;
      tmp.m8 = sub2;
      uint32_t result18 = BSTArrayBase_AddUninitialized(&sub2->m10, &tmp, value20, 8);
      void** p = (void**)sub2->m0 + result18;
      if (p != 0)
      {
          *p = value21;
      }
    }
    GameMenuBase_SetUpButtonBar(apThis, apThis->m88, "ButtonHintBar_mc", 2);
    apThis->m64 = 8;
    SendHUDMessage_PushHudMode((HUDMode_QPipboy()));
    PlayerCamera_SetAllowAutoVanityMode(DAT_1458ceb28, 0);
    BSTEventSource_RegisterSink(&DAT_1458d0898->m18, &apThis->me0);
    BSTEventSource_RegisterSink_2(&DAT_145a59238->m20, &apThis->me8);
    DAT_145a67210->m4c = DAT_143781580;
    tmp3.m0 = 0.0375f;
    tmp3.m4 = 0.9625f;
    tmp3.m8 = 0.0f;
    tmp3.mc = 1.0f;
    tmp2.m0 = 0.0f;
    tmp2.m4 = 1.0f;
    tmp2.m8 = 0.15f;
    tmp2.mc = 0.85f;
    PipboyManager_AddMenuToPipboy(DAT_1459d9dd0, apThis, &tmp3, &tmp2);
    PipboyDataManager_RegisterSink(DAT_1458d0af0, &apThis->m240, 9);
    apThis->m25c = !TESObjectREFR_GetInterior(pPlayer) && PlayerCharacter_GetDifficultyLevel(pPlayer) != 6;
    uint32_t tmp4;
    tmp4 = 0;
    tmp5 = &tmp4;
    BSTArray_ForEach(&pPlayer->m738, &tmp5);
    return apThis;
}
}   // namespace f4m_140b93020

// @f4 0x140b933a0
// PipboyMenu::~PipboyMenu   pipboymenu.cpp:299
namespace f4m_140b933b0 {
struct PipboyMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct PipboyMenu
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc8];
    void* me0; // +0xe0
    void* me8; // +0xe8
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x1f];
    void* m110; // +0x110
    uint8_t pad118[0x18];
    void* m130; // +0x130
    uint8_t pad138[0x10];
    void* m148; // +0x148
    uint8_t pad150[0x10];
    void* m160; // +0x160
    uint8_t pad168[0x10];
    void* m178; // +0x178
    uint8_t pad180[0x10];
    void* m190; // +0x190
    uint8_t pad198[0x10];
    void* m1a8; // +0x1a8
    uint8_t pad1b0[0x10];
    unsigned char m1c0; // +0x1c0
    uint8_t pad1c1[0x5f];
    void* m220; // +0x220
    uint8_t pad228[0x18];
    void* m240; // +0x240
    uint8_t pad248[0x11];
    unsigned char m259; // +0x259
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object5
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern Object2* DAT_145a59238;
extern Object3* DAT_1458d0898;
extern Object4* DAT_1459d9dd0;
extern unsigned char DAT_142cb9d28[];
extern unsigned char DAT_142d22028[];
extern unsigned char DAT_142d22af8[];
extern unsigned char DAT_142d22b18[];
extern unsigned char DAT_142d22bc8[];
extern unsigned char DAT_142d22c18[];
extern unsigned char DAT_142d22c30[];
extern void* DAT_1458ceb28;
extern void* DAT_1459da210;
extern void* DAT_145a67210;
void* BSTEventSource_UnregisterSink(void*, void*);
void* HUDMode_QPipboy();
void* SendHUDMessage_PopHudMode(void*);
void GameMenuBase_dtor(void*);
void* PipboyMapMenu_dtor(void*);
void* PipboyMenu_RemoveAllDataListeners(void*);
void* BSTEventSource_UnregisterSink_2(void*, void*);
void* PipboyStatsMenu_StopPerkSound(void*);
void* PlayerCamera_SetAllowAutoVanityMode(void*, unsigned char);
void* Inventory3DManager_ClearModel(void*);
void* ControlMap_PopInputContext(void*, int);
void* Value_ObjectInterface_ObjectRelease(void*, Object5*, void*);
void* MenuCursor_UnregisterCursor(void*);
void* MenuCursor_RestoreDefaultGamepadCursorSpeed(void*);

void PipboyMenu_dtor(PipboyMenu* apThis)
{
    apThis->m0 = DAT_142d22b18;
    apThis->m10 = DAT_142d22bc8;
    apThis->me0 = DAT_142d22c18;
    apThis->me8 = DAT_142d22c30;
    PipboyMenu_RemoveAllDataListeners(apThis);
    PipboyStatsMenu_StopPerkSound(&apThis->m110);
    if (DAT_145a67210 != 0)
    {
        MenuCursor_RestoreDefaultGamepadCursorSpeed(DAT_145a67210);
        if (apThis->m259 != 0)
        {
            ControlMap_PopInputContext(DAT_1459da210, 5);
            MenuCursor_UnregisterCursor(DAT_145a67210);
        }
    }
    if (DAT_145a59238 != 0)
    {
        BSTEventSource_UnregisterSink_2(&DAT_145a59238->m20, &apThis->me8);
    }
    BSTEventSource_UnregisterSink(&DAT_1458d0898->m18, &apThis->me0);
    PlayerCamera_SetAllowAutoVanityMode(DAT_1458ceb28, 1);
    ControlMap_PopInputContext(DAT_1459da210, 0x17);
    ControlMap_PopInputContext(DAT_1459da210, 1);
    ControlMap_PopInputContext(DAT_1459da210, 2);
    ControlMap_PopInputContext(DAT_1459da210, 3);
    void* result13 = HUDMode_QPipboy();
    SendHUDMessage_PopHudMode(result13);
    PipboyMenu_RemoveAllDataListeners(apThis);
    if (DAT_1459d9dd0 != 0)
    {
        Inventory3DManager_ClearModel(&DAT_1459d9dd0->m40);
    }
    apThis->m240 = DAT_142d22028;
    apThis->m220 = DAT_142d22028;
    PipboyMapMenu_dtor(&apThis->m1c0);
    apThis->m1a8 = DAT_142d22028;
    apThis->m190 = DAT_142d22028;
    apThis->m178 = DAT_142d22028;
    apThis->m160 = DAT_142d22028;
    apThis->m148 = DAT_142d22028;
    apThis->m130 = DAT_142d22028;
    apThis->m110 = DAT_142d22028;
    Object5* sub = (Object5*)&apThis->mf0;
    if ((((uint8_t)(sub->m8 >> 6) & 1)) != 0)
    {
        Value_ObjectInterface_ObjectRelease(sub->m0, sub, sub->m10);
        sub->m0 = 0;
    }
    sub->m8 = 0;
    apThis->me8 = DAT_142d22af8;
    apThis->me0 = DAT_142cb9d28;
    GameMenuBase_dtor(apThis);
}
}   // namespace f4m_140b933b0

// @f4 0x140b93c00
// PipboyMenu::PreDisplay   pipboymenu.cpp:1331
namespace f4m_140b93c10 {
class BSFixedString;

// src: modding community (UI: the menu manager; UI_GetMenuOpen is UI::GetMenuOpen)
class UI {
public:
    bool UI_GetMenuOpen(const BSFixedString& menu);
};

extern UI* DAT_1458d0898;  // the UI singleton (modding community: UI::GetSingleton)

// src: reasoned layout from this function: the Pipboy manager (flags at +0x1C6, +0x1C7, a count at +0x1A8)
struct PipboyStateView {
    uint8_t unk000[0x40];
    uint8_t unk040[0x168];   // 40
    uint32_t unk1A8;         // 1A8
    uint8_t unk1AC[0x1a];
    bool unk1C6;             // 1C6
    bool unk1C7;             // 1C7
};

// src: RTTI (.?AVPipboyMenu@@); fields from this function
struct PipboyMenuView {
    uint8_t unk000[0x1c0];
    uint8_t unk1C0[8];       // 1C0
};

extern PipboyStateView* DAT_1459d9dd0;    // the Pipboy manager
const BSFixedString& InterfaceStrings_QExamineMenu();     // the Pipboy menu's name
void Inventory3DManager_Display(void* value);          // a Pipboy manager update
void PipboyMapMenu_InitMapTextures(void* value);          // the menu's update

// src: RTTI (slot 5 of PipboyMenu's vtable); the function's name is not known. Unless the Pipboy menu is open with
// the manager idle (both flags clear and no count), updates the manager's +0x40 member and the menu's +0x1C0 member.
void PipboyMenu_PreDisplay(PipboyMenuView* menu)
{
    UI* ui = DAT_1458d0898;
    bool open = ui->UI_GetMenuOpen(InterfaceStrings_QExamineMenu());
    PipboyStateView* state = DAT_1459d9dd0;
    if (!open || state->unk1C6 || state->unk1C7 || state->unk1A8) {
        Inventory3DManager_Display(state->unk040);
        PipboyMapMenu_InitMapTextures(menu->unk1C0);
    }
}
}   // namespace f4m_140b93c10

// @f4 0x140b93c70
// PipboyMenu::AdvanceMovie   pipboymenu.cpp:1348
namespace f4m_140b93c80 {
// A 2D point.  src: PC_PDB_2019 (class name)
class NiPoint2 {
public:
    NiPoint2(float x, float y) : x(x), y(y) {}
    float x;
    float y;
};

// Shows a 3D item in a menu.  src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound name)
    void RotateModel(const NiPoint2& rotation);
};

// The Pip-Boy's manager.  src: PC_PDB_2019 (class name); layout src: reasoned (the item viewer at +40)
class PipboyManager {
public:
    uint8_t pad00[0x40];
    Inventory3DManager inv3DModelManager;   // +40
};
// The Pip-Boy manager.  src: PC_PDB_2019 (PipboyManager* pinstanceS)
extern PipboyManager* DAT_1459d9dd0;

// How fast the Pip-Boy turns an item, per second.  src: PC_PDB_2019 (setting name)
extern SettingT<INISettingCollection> fPipboyItemRotateSpeed;
// The time the last frame took, in seconds.  src: reasoned
extern float DAT_145b5b6d0;

// The Pip-Boy's map page.  src: PC_PDB_2019 (class name)
class PipboyMapMenu {
public:
    // src: PC_PDB_2019 (bound name)
    void CheckForMapTexturesLoaded();
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage(void* message);
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    uint8_t pad08[0x1b8];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The Pip-Boy.  src: PC_PDB_2019 (class name and layout)
class PipboyMenu : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

    PipboyMapMenu MapMenuObj;     // +1C0
};

// Advances the Pip-Boy: turns the shown item by its speed for this frame, checks the map's textures, advances the
// movie.
// src: PC_PDB_2019 0x140b93c80
void PipboyMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    NiPoint2 rotation(fPipboyItemRotateSpeed.uValue.f * DAT_145b5b6d0, 0.0f);
    DAT_1459d9dd0->inv3DModelManager.RotateModel(rotation);
    MapMenuObj.CheckForMapTexturesLoaded();
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
}
}   // namespace f4m_140b93c80

// @f4 0x140b93cf0
// PipboyMenu::CanAdvanceMovie   pipboymenu.cpp:1342
namespace f4m_140b93d00 {
uint8_t JobListManager_CheckState(uint32_t);
uint8_t IMenu_CanAdvanceMovie();

bool PipboyMenu_CanAdvanceMovie()
{
    if (IMenu_CanAdvanceMovie() != 0) {
        if (JobListManager_CheckState(1) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140b93d00

// @f4 0x140b93d20
// PipboyMenu::MapCodeObjectFunctions   pipboymenu.cpp:336
namespace f4m_140b93d30 {
class SWFToCodeFunctionHandler {
public:
    void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(const char* name, unsigned id);
};

class PipboyMenu : public SWFToCodeFunctionHandler {
public:
    void PipboyMenu_MapCodeObjectFunctions();
};

void PipboyMenu::PipboyMenu_MapCodeObjectFunctions()
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlaySound", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlaySmallTransition", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PopulatePipboyInfoObj", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onNewPage", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onNewTab", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("toggleMovementToDirectional", 40);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("UseStimpak", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("UseRadaway", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ShowPerksMenu", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("PlayPerkSound", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("StopPerkSound", 9);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onPerksTabOpen", 10);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onPerksTabClose", 11);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("SelectItem", 12);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onInvItemSelection", 13);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("updateItem3D", 14);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("SetQuickkey", 15);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ItemDrop", 16);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("SortItemList", 17);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ExamineItem", 18);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onComponentViewToggle", 19);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ToggleComponentFavorite", 20);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onShowHotKeys", 39);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onQuestSelection", 22);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("SetQuestActive", 21);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ShowQuestOnMap", 23);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ShowWorkshopOnMap", 24);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("RegisterMap", 25);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("UnregisterMap", 26);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("FastTravel", 29);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("HasSetPlayerMarkerRequest", 32);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("SetPlayerMarker", 33);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ClearPlayerMarker", 34);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onSwitchBetweenWorldLocalMap", 35);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("CenterMarkerRequest", 36);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("onModalOpen", 37);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("CheckHardcoreModeFastTravel", 30);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("RefreshMapMarkers", 31);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction("ToggleRadioStationActiveStatus", 38);
}
}   // namespace f4m_140b93d30

// @f4 0x140b94e00
// PipboyMenu::RefreshMapMarkers   pipboymenu.cpp:1403
namespace f4m_140b94e10 {
struct Local18;
struct Type_145aa4388;

struct Local18
{
	void* p0;
};

struct Member738_Type_145aa4388
{
	char data[0x8];
};

struct Type_145aa4388
{
	char pad00[0x738];
	Member738_Type_145aa4388 k738;
};

extern Type_145aa4388* pPlayer;
void BSTArray_ForEach(void*, void*);

void PipboyMenu_RefreshMapMarkers(void*, unsigned int auiArg1)
{
	Local18 kLocal18;
	kLocal18.p0 = &auiArg1;
	BSTArray_ForEach(&pPlayer->k738, &kLocal18);
}
}   // namespace f4m_140b94e10

// @f4 0x140b94e40
// PipboyMenu::ShouldHandleEvent   pipboymenu.cpp:1191
namespace f4m_140b94e50 {
bool JobListManager_CheckState(uint32_t mode);

struct MenuState {
    uint8_t unk00[0x1a8];
    uint32_t pendingCount;
    uint8_t unk1ac[0x1a];
    bool busy;
    bool locked;
};

extern MenuState* DAT_1459d9dd0;

struct MenuOwner {
    bool PipboyMenu_ShouldHandleEvent();

    uint8_t unk00[0x248];
    uint8_t openCount;
};

// True when no menu blocks the action.
bool MenuOwner::PipboyMenu_ShouldHandleEvent() {
    return !JobListManager_CheckState(1) && !(openCount > 0) && !DAT_1459d9dd0->busy && !DAT_1459d9dd0->locked && !DAT_1459d9dd0->pendingCount;
}
}   // namespace f4m_140b94e50

// @f4 0x140b95200
// PipboyMenu::HandleEvent   pipboymenu.cpp:1198
namespace f4m_140b95210 {
// src: PC_PDB_2019 (event hierarchy and thumbstick fields)
enum DIRECTION_VAL
{
    DIRECTION_NONE = 0
};

class InputEvent
{
public:
    virtual ~InputEvent();

    void* inputDevice;
    InputEvent* next;
    uint64_t eventData18;
    uint32_t eventData20;
    mutable uint32_t handled;
};

class IDEvent : public InputEvent
{
public:
    const char* userEvent;
    uint32_t idCode;
    uint32_t eventData34;
};

class ThumbstickEvent : public IDEvent
{
public:
    enum THUMBSTICK_ID
    {
        kLeftStick = 11,
        kRightStick = 12
    };

    float fXValue;
    float fYValue;
    DIRECTION_VAL ePrevDir;
    DIRECTION_VAL eCurrDir;

    DIRECTION_VAL GetDirection() const throw()
    {
        return ePrevDir == DIRECTION_NONE && eCurrDir != DIRECTION_NONE
                   ? eCurrDir
                   : DIRECTION_NONE;
    }
};

// src: PC_PDB_2019 (input callback names)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* event);
    virtual void OnKinectEvent(const class KinectEvent* event);
    virtual void OnDeviceConnectEvent(const class DeviceConnectEvent* event);
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);
};

class BSInputDeviceManager;

// src: reasoned name (gamepad availability is queried before examining an item)
class BSGamepadDevice
{
public:
    virtual ~BSGamepadDevice();
    virtual void Initialize();
    virtual void Poll(float timeDelta);
    virtual void Release();
    virtual void GetButtonNameFromID();
    virtual void GetButtonIDFromName();
    virtual void GetKeyCodeFromID();
    virtual void Reset();
    virtual void DeviceSlot08();
    virtual void DeviceSlot09();
    virtual void DeviceSlot10();
    virtual bool IsEnabled() const;
};

BSGamepadDevice* BSInputDeviceManager_QGamepad(BSInputDeviceManager* manager);

// src: RTTI (event-sink and input-user bases)
class PipboyAnimationSink
{
public:
    virtual ~PipboyAnimationSink();
};

class PipboyManager : public PipboyAnimationSink, public BSInputEventUser
{
public:
    // The intervening manager state has not been identified.
    uint64_t state010;
    uint64_t state018;
    uint64_t state020;
    uint64_t state028;
    uint64_t state030;
    uint64_t state038;
    uint64_t state040;
    uint64_t state048;
    uint64_t state050;
    uint64_t state058;
    uint64_t state060;
    uint64_t state068;
    uint64_t state070;
    uint64_t state078;
    uint64_t state080;
    uint64_t state088;
    uint64_t state090;
    uint64_t state098;
    uint64_t state0A0;
    uint64_t state0A8;
    uint64_t state0B0;
    uint64_t state0B8;
    uint64_t state0C0;
    uint64_t state0C8;
    uint64_t state0D0;
    uint64_t state0D8;
    uint64_t state0E0;
    uint64_t state0E8;
    uint64_t state0F0;
    uint64_t state0F8;
    uint64_t state100;
    uint64_t state108;
    uint64_t state110;
    uint64_t state118;
    uint64_t state120;
    uint64_t state128;
    uint64_t state130;
    uint64_t state138;
    uint64_t state140;
    uint64_t state148;
    uint64_t state150;
    uint64_t state158;
    uint64_t state160;
    uint64_t state168;
    uint64_t state170;
    uint64_t state178;
    uint64_t state180;
    uint64_t state188;
    uint64_t state190;
    uint64_t state198;
    uint64_t state1A0;
    uint32_t examineMode;
};

namespace Scaleform
{
namespace GFx
{
// src: PC_PDB_2019 (class and called members)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Int = 4,
        VT_DisplayObject = 10,
        VTF_Managed = 0x40,
        VTF_TypeMask = 0x8F
    };

    class ObjectInterface
    {
    public:
        bool Invoke(void* object, Value* result, const char* name, const Value* args,
                    uint64_t argCount, bool isDisplayObject) throw(); // Q14: The call needs no cleanup frame.
        void ObjectRelease(Value* value, void* object) throw(); // Q14: The call needs no cleanup frame.
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union
    {
        void* pObject;
        int IValue;
    } Data;
    uintptr_t DataAux;

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}

    void SetInt(int value) throw()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, Data.pObject);
        Type = VT_Int;
        Data.IValue = value;
    }

    ~Value() throw()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, Data.pObject);
    }

    bool IsManagedValue() const throw()
    {
        return (Type & VTF_Managed) != 0;
    }

    bool IsDisplayObject() const
    {
        return (Type & VTF_TypeMask) == VT_DisplayObject;
    }

    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount) const throw()
    {
        return pObjectInterface->Invoke(Data.pObject, result, name, args, argCount,
                                        IsDisplayObject());
    }
};
}
}

// src: RTTI (submenu classes) and PC_PDB_2019 (member names and layout)
class PipboySubMenu
{
public:
    virtual ~PipboySubMenu();
    Scaleform::GFx::Value* menuObj;
    Scaleform::GFx::Value* dataObj;
};

class PipboyStatsMenu : public PipboySubMenu
{
    void* statsState;
};

class PipboySpecialMenu : public PipboySubMenu {};
class PipboyPerksMenu : public PipboySubMenu {};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    bool ExamineCurrentItem(int itemIndex);
};

class PipboyQuestMenu : public PipboySubMenu {};
class PipboyWorkshopMenu : public PipboySubMenu {};
class PipboyLogMenu : public PipboySubMenu {};

class PipboyMapMenu : public PipboySubMenu
{
public:
    void OnLeftStickInput(float x, float y);
    void OnRightStickInput(float x, float y);
};

// src: RTTI (menu function handler)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    uint32_t refCount;
    Scaleform::GFx::Value menuObj;
};

// src: PC_PDB_2019 (size of the menu base)
class GameMenuBase : public SWFToCodeFunctionHandler
{
    // The intervening menu state has not been identified.
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint64_t state60;
    uint64_t state68;
    uint64_t state70;
    uint64_t state78;
    uint64_t state80;
    uint64_t state88;
    uint64_t state90;
    uint64_t state98;
    uint64_t stateA0;
    uint64_t stateA8;
    uint64_t stateB0;
    uint64_t stateB8;
    uint64_t stateC0;
    uint64_t stateC8;
    };

struct MenuOpenCloseEvent;
struct IdleInputEvent;

// src: PC_PDB_2019 (event-sink bases)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class PipboyMenu : public GameMenuBase,
                   public BSTEventSink<MenuOpenCloseEvent>,
                   public BSTEventSink<IdleInputEvent>
{
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    Scaleform::GFx::Value DataObj;
    PipboyStatsMenu StatsMenuObj;
    PipboySpecialMenu SpecialMenuObj;
    PipboyPerksMenu PerksMenuObj;
    PipboyInventoryMenu InventoryMenuObj;
    PipboyQuestMenu QuestMenuObj;
    PipboyWorkshopMenu WorkshopMenuObj;
    PipboyLogMenu LogMenuObj;
    PipboyMapMenu MapMenuObj;
};

enum MEM_CONTEXT
{
    kPipboyMenuMemContext = 0x44
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PC_PDB_2019 (memory-context scope)
class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) throw() : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() throw()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

extern PipboyManager* DAT_1459d9dd0;
extern BSInputDeviceManager* DAT_145a5f668;
extern unsigned DAT_145a68260;
extern bool bleftDebounce;
extern const float DAT_143781628;
extern const __m128 DAT_142c48f30;
 
// src: reasoned name (clear the sign bit of the thumbstick axis)
static inline float StickMagnitude(float position)
{
    return _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(position), DAT_142c48f30));
}

enum
{
    kInventoryPage = 1,
    kMapPage = 3,
    kEventHandled = 2
};

// src: PC_PDB_2019 0x140b95210
void PipboyMenu::HandleEvent(const ThumbstickEvent* apEvent)
{
    if (apEvent->idCode == ThumbstickEvent::kRightStick &&
        DAT_145a68260 == kInventoryPage && DAT_1459d9dd0->examineMode == 0 &&
        BSInputDeviceManager_QGamepad(DAT_145a5f668) && BSInputDeviceManager_QGamepad(DAT_145a5f668)->IsEnabled())
    {
        InventoryMenuObj.ExamineCurrentItem(-1);
    }

    if (DAT_1459d9dd0->ShouldHandleEvent(apEvent))
    {
        DAT_1459d9dd0->OnThumbstickEvent(apEvent);
        apEvent->handled = kEventHandled;
        return;
    }

    if (apEvent->idCode == ThumbstickEvent::kLeftStick)
    {
        if (DAT_145a68260 == kMapPage)
        {
            MapMenuObj.OnLeftStickInput(apEvent->fXValue, apEvent->fYValue);
        }
        else if (!bleftDebounce && StickMagnitude(apEvent->fXValue) > DAT_143781628)
        {
            AutoMemContext context(kPipboyMenuMemContext);
            menuObj.Invoke(!(apEvent->fXValue >= 0.0f) ? "gotoPrevTab" : "gotoNextTab", 0, 0, 0);
            bleftDebounce = true;
        }

        if (StickMagnitude(apEvent->fXValue) >= DAT_143781628)
        {
            apEvent->handled = kEventHandled;
            return;
        }

        apEvent->handled = kEventHandled;
        bleftDebounce = false;
        return;
    }
    else
    {
        if (DAT_145a68260 == kMapPage)
            MapMenuObj.OnRightStickInput(apEvent->fXValue, apEvent->fYValue);

        if (apEvent->ePrevDir == DIRECTION_NONE && apEvent->eCurrDir != DIRECTION_NONE &&
            menuObj.IsDisplayObject())
        {
            AutoMemContext context(kPipboyMenuMemContext);
            Scaleform::GFx::Value directionVal;
            directionVal.SetInt(apEvent->GetDirection());
            menuObj.Invoke("onRightThumbstickInput", 0, &directionVal, 1);
        }
    }

    apEvent->handled = kEventHandled;
}
}   // namespace f4m_140b95210

// @f4 0x140b954d0
// PipboyMenu::HandleEvent   pipboymenu.cpp:1251
namespace f4m_140b954e0 {
extern "C" void* DAT_1459d9dd0;

struct Vtbl_140b954e0 {
    void* unk00;
    bool (*fn08)(void*);
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void (*fn30)(void*, void*);
};

extern "C" void PipboyMenu_HandleEvent(void* self, void* arg)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(DAT_1459d9dd0);
    Vtbl_140b954e0* vtbl = *reinterpret_cast<Vtbl_140b954e0**>(obj + 8);
    if (!vtbl->fn08(obj + 8)) {
        return;
    }
    uint8_t* obj2 = reinterpret_cast<uint8_t*>(DAT_1459d9dd0);
    Vtbl_140b954e0* vtbl2 = *reinterpret_cast<Vtbl_140b954e0**>(obj2 + 8);
    vtbl2->fn30(obj2 + 8, arg);
}
}   // namespace f4m_140b954e0

// @f4 0x140b95520
// PipboyMenu::OnButtonEventRelease   pipboymenu.cpp:1315
namespace f4m_140b95530 {
void BSFixedString_ctor(char**, const char*);
void atexit_f(char*);
char* InterfaceStrings_QPipboyMenu();
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
extern char QCancel_2_destroy_CancelStr[];
extern char QPipboy_2_destroy_PipboyStr[];
extern char* DAT_1458d0ac8;
extern char* DAT_145a66d70;
extern char* DAT_145a67390;
extern uint32_t DAT_145a66d78;
extern uint32_t DAT_145a67398;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool PipboyMenu_OnButtonEventRelease(char* arg0, char* arg1)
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
    if (value7 != value6) {
        uint32_t value8 = DAT_145a67398;
        if ((value8 & 1) == 0) {
            uint32_t value9 = value8 | 1;
            DAT_145a67398 = value9;
            BSFixedString_ctor(&DAT_145a67390, "Pipboy");
            atexit_f(QPipboy_2_destroy_PipboyStr);
        }
        char* value13 = DAT_145a67390;
        char* value14 = *reinterpret_cast<char**>(arg1);
        if (value14 != value13) {
            return false;
        }
        char* value15 = DAT_1458d0ac8;
        char* result16 = InterfaceStrings_QPipboyMenu();
        UIMessageQueue_AddMessage(value15, result16, 3);
        return true;
    }
    char* value18 = DAT_1458d0ac8;
    char* result19 = InterfaceStrings_QPipboyMenu();
    UIMessageQueue_AddMessage(value18, result19, 3);
    return true;
}
}   // namespace f4m_140b95530

// @f4 0x140b955e0
// PipboyMenu::ProcessEvent   pipboymenu.cpp:852
namespace f4m_140b955f0 {
extern void* DAT_1459da218;
void PlayerControls_DoAction(void* dispatcher, int command, int argument);

class PipboyMenu  // src: RTTI
{
public:
    int PipboyMenu_ProcessEvent(const bool& state);
};

int PipboyMenu::PipboyMenu_ProcessEvent(const bool& state)
{
    if (state) {
        PlayerControls_DoAction(DAT_1459da218, 53, 2);
    } else {
        PlayerControls_DoAction(DAT_1459da218, 70, 2);
    }
    return 0;
}
}   // namespace f4m_140b955f0

// @f4 0x140b95610
// PipboyMenu::ProcessEvent   pipboymenu.cpp:872
namespace f4m_140b95620 {
// src: PC_PDB_2019 0x140b95620
// Real name: PipboyMenu::ProcessEvent

extern "C" void PipboyInventoryMenu_DisableItem3D(void*);
extern "C" bool PipboyManager_QPipboyActive(void*);
extern "C" void Inventory3DManager_EnableRendering(void*, void*);
extern "C" void Inventory3DManager_DisableRendering(void*, void*);
extern "C" void* BSFixedString_ctor(void*, const char*);
extern "C" void* InterfaceStrings_QBookMenu();
extern "C" void* InterfaceStrings_QConsole();
extern "C" void* InterfaceStrings_QExamineMenu();
extern "C" void* InterfaceStrings_QLevelUpMenu();
extern "C" void* InterfaceStrings_QPipboyHolotapeMenu();
extern "C" void* InterfaceStrings_QTerminalMenu();
extern "C" void IMenu_SetMenuCanBeVisible(void*, bool);
extern "C" int atexit(void (*)());

template <class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue = 0 };
class MenuOpenCloseEvent { public: BSFixedString MenuName; bool bOpening; };
template <class T> class BSTEventSource { public: char pad[88]; };
class PipboyMenu {
public:
    virtual BSEventNotifyControl ProcessEvent(MenuOpenCloseEvent const& arEvent, BSTEventSource<MenuOpenCloseEvent>*);
    unsigned char pad[608];
};

// The menu base this event sink is embedded in, seen from PipboyMenu::this - 0xe0.
struct MenuBaseView {
    unsigned char pad0[0x258];
    unsigned char DisableInputCounter;        // +0x258
    unsigned char pad1[2];
    bool bPipboyHiddenByAnotherMenu;          // +0x25b
};

// The player-facing part of the menu object, from the PipboyMenu pointer.
struct PipboyMenuView {
    unsigned char pad0[0x17b];
    bool bPipboyHidden;                       // +0x17b
};

extern "C" void* DAT_1459d9dd0;               // PipboyManager* pinstanceS
extern "C" BSFixedString strExamineMenuDisable_f;       // BSFixedString strExamineMenuDisable
extern "C" unsigned int DAT_145a68338;        // init guard
extern "C" char DAT_142d23188[];              // "ExamineMenuDisable"
extern "C" void ProcessEvent_11_destroy_strExamineMenuDisable();              // exit-time destructor



BSEventNotifyControl PipboyMenu::ProcessEvent(MenuOpenCloseEvent const& arEvent, BSTEventSource<MenuOpenCloseEvent>* /*formal*/) {
    void* const pEvent = (void*)&arEvent;
    void* r8 = *(void**)InterfaceStrings_QBookMenu();
    if (*(void**)pEvent != r8) {
        r8 = *(void**)InterfaceStrings_QConsole();
        if (*(void**)pEvent != r8) {
            void* rcx = *(void**)InterfaceStrings_QExamineMenu();
            if (*(void**)pEvent != rcx) {
                rcx = *(void**)InterfaceStrings_QLevelUpMenu();
                if (*(void**)pEvent != rcx) {
                    rcx = *(void**)InterfaceStrings_QPipboyHolotapeMenu();
                    if (*(void**)pEvent != rcx) {
                        rcx = *(void**)InterfaceStrings_QTerminalMenu();
                        if (*(void**)pEvent != rcx) return kContinue;
                    }
                }
            }
        }
    }
    MenuBaseView* const pMenu = (MenuBaseView*)((char*)this - 0xe0);
    PipboyMenuView* const pView = (PipboyMenuView*)this;
    if (arEvent.bOpening)
        pMenu->DisableInputCounter++;
    else if (pMenu->DisableInputCounter)
        pMenu->DisableInputCounter--;

    if (*(void**)pEvent != *(void**)InterfaceStrings_QExamineMenu() &&
        *(void**)pEvent != *(void**)InterfaceStrings_QPipboyHolotapeMenu())
        return kContinue;

    if (!(DAT_145a68338 & 1)) {
        DAT_145a68338 |= 1;
        BSFixedString_ctor(&strExamineMenuDisable_f, DAT_142d23188);
        atexit(&ProcessEvent_11_destroy_strExamineMenuDisable);
    }

    if (arEvent.bOpening && *(void**)pEvent == *(void**)InterfaceStrings_QPipboyHolotapeMenu()) {
        Inventory3DManager_DisableRendering((char*)DAT_1459d9dd0 + 0x40, &strExamineMenuDisable_f);
        PipboyInventoryMenu_DisableItem3D((char*)this + 0x80);
        pView->bPipboyHidden = 1;
        IMenu_SetMenuCanBeVisible(pMenu, !pMenu->bPipboyHiddenByAnotherMenu && PipboyManager_QPipboyActive(DAT_1459d9dd0));
    } else if (!arEvent.bOpening) {
        Inventory3DManager_EnableRendering((char*)DAT_1459d9dd0 + 0x40, &strExamineMenuDisable_f);
        pView->bPipboyHidden = 0;
        IMenu_SetMenuCanBeVisible(pMenu, !pMenu->bPipboyHiddenByAnotherMenu && PipboyManager_QPipboyActive(DAT_1459d9dd0));
    }
    return kContinue;
}
}   // namespace f4m_140b95620

// @f4 0x140b957b0
// PipboyMenu::UpdateStoredPipboyPage   pipboymenu.cpp:1390
namespace f4m_140b957c0 {
void BSFixedString_ctor(char**, const char*);
void atexit_f(char*);
char* UserEvents_QQuickData();
char* UserEvents_QQuickMap(char*);
char* UserEvents_QQuickRadio(char*);
extern char QQuickInventory_2_destroy_QuickInventoryStr[];
extern char QQuickStats_2_destroy_QuickStatsStr[];
extern char* DAT_145a682e0;
extern char* DAT_145a68310;
extern uint32_t DAT_145a68260;
extern uint32_t DAT_145a682e8;
extern uint32_t DAT_145a68318;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyMenu_UpdateStoredPipboyPage(char* arg0)
{
    uint32_t value1 = DAT_145a68318;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145a68318 = value2;
        BSFixedString_ctor(&DAT_145a68310, "QuickStats");
        atexit_f(QQuickStats_2_destroy_QuickStatsStr);
    }
    char* value6 = DAT_145a68310;
    char* value7 = *reinterpret_cast<char**>(arg0);
    if (value7 == value6) {
        DAT_145a68260 = 0;
        return;
    }
    uint32_t value8 = DAT_145a682e8;
    if ((value8 & 1) == 0) {
        uint32_t value9 = value8 | 1;
        DAT_145a682e8 = value9;
        BSFixedString_ctor(&DAT_145a682e0, "QuickInventory");
        atexit_f(QQuickInventory_2_destroy_QuickInventoryStr);
    }
    char* value13 = DAT_145a682e0;
    char* value14 = *reinterpret_cast<char**>(arg0);
    if (value14 == value13) {
        DAT_145a68260 = 1;
        return;
    }
    char* result15 = UserEvents_QQuickData();
    char* value16 = *reinterpret_cast<char**>(result15);
    char* value17 = *reinterpret_cast<char**>(arg0);
    if (value17 == value16) {
        DAT_145a68260 = 2;
        return;
    }
    char* result18 = UserEvents_QQuickMap(value16);
    char* value19 = *reinterpret_cast<char**>(result18);
    char* value20 = *reinterpret_cast<char**>(arg0);
    if (value20 == value19) {
        DAT_145a68260 = 3;
        return;
    }
    char* result21 = UserEvents_QQuickRadio(value19);
    uint32_t value22 = DAT_145a68260;
    char* value23 = *reinterpret_cast<char**>(result21);
    char* value24 = *reinterpret_cast<char**>(arg0);
    uint32_t value25 = value24 == value23 ? 4 : value22;
    DAT_145a68260 = value25;
}
}   // namespace f4m_140b957c0

// @f4 0x140b958c0
// PipboyMenu::RefreshCursor   pipboymenu.cpp:940
namespace f4m_140b958d0 {
namespace UserEvents
{
    enum INPUT_CONTEXT_ID { kContextPipboy = 5 };
}

class ControlMap
{
public:
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
};

class UI
{
public:
    void RefreshCursor();
};

class MenuCursor
{
public:
    void CenterCursor();
};

class BSInputDeviceManager;
bool BSInputDeviceManager_QUsingGamepad(BSInputDeviceManager* self);

extern UI* DAT_1458d0898;
extern ControlMap* DAT_1459da210;
extern BSInputDeviceManager* DAT_145a5f668;
extern MenuCursor* DAT_145a67210;
extern unsigned DAT_145a68260;

class GameMenuBase
{
public:
    char pad00[0x58];
    unsigned int uiMenuFlags;           // 0x58
};

class PipboyMenu : public GameMenuBase
{
public:
    void RefreshCursor();

    char pad5c[0x259 - 0x5c];
    bool PipboyCursorEnabled;           // 0x259
    bool ShowingModalMessage;           // 0x25a
};

// src: PC_PDB_2019 0x140b958d0
void PipboyMenu::RefreshCursor()
{
    bool bShowCursor = false;
    if (DAT_145a68260 == 3 && !ShowingModalMessage)
        bShowCursor = true;
    if (!BSInputDeviceManager_QUsingGamepad(DAT_145a5f668))
        bShowCursor = true;

    if (bShowCursor != PipboyCursorEnabled)
    {
        PipboyCursorEnabled = bShowCursor;
        if (bShowCursor)
        {
            if (BSInputDeviceManager_QUsingGamepad(DAT_145a5f668))
                DAT_1459da210->PushInputContext(UserEvents::kContextPipboy);
            uiMenuFlags |= 4;
        }
        else
        {
            uiMenuFlags &= ~4u;
            if (BSInputDeviceManager_QUsingGamepad(DAT_145a5f668))
                DAT_1459da210->PopInputContext(UserEvents::kContextPipboy);
        }
        DAT_1458d0898->RefreshCursor();
        if (PipboyCursorEnabled && BSInputDeviceManager_QUsingGamepad(DAT_145a5f668))
            DAT_145a67210->CenterCursor();
    }
}
}   // namespace f4m_140b958d0

// @f4 0x140b959e0
// PipboyMenu::ShouldProcessInput   pipboymenu.cpp:984
namespace f4m_140b959f0 {
struct GlobalState_140b959f0 {
    uint8_t unk000[0x1a8];
    int unk1a8;
    uint8_t unk1ac[0x1c6 - 0x1ac];
    uint8_t flag1c6;
    uint8_t flag1c7;
};

struct ObjectState_140b959f0 {
    uint8_t unk000[0x258];
    uint8_t field258;
};

extern GlobalState_140b959f0* DAT_1459d9dd0;

bool PipboyMenu_ShouldProcessInput(ObjectState_140b959f0* obj)
{
    if (obj->field258 > 0)
        goto fail;

    {
        GlobalState_140b959f0* g = DAT_1459d9dd0;
        if (g->flag1c6 != 0)
            goto fail;
        if (g->flag1c7 != 0)
            goto fail;
        if (g->unk1a8 != 0)
            goto fail;
    }

    return true;

fail:
    return false;
}
}   // namespace f4m_140b959f0

// @f4 0x140b95a20
// PipboyMenu::UpdatePipboyData   pipboymenu.cpp:825
namespace f4m_140b95a30 {
void PipboyMenu_RefreshCursor(char*);
void Value_ObjectInterface_Invoke(char*, char*, uint32_t, const char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyMenu_UpdatePipboyData(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x110));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x110)))[2]((arg0 + 0x110));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x130));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x130)))[2]((arg0 + 0x130));
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x148));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x148)))[2]((arg0 + 0x148));
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x160));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x160)))[2]((arg0 + 0x160));
    char* value9 = *reinterpret_cast<char**>((arg0 + 0x178));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x178)))[2]((arg0 + 0x178));
    char* value11 = *reinterpret_cast<char**>((arg0 + 0x190));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x190)))[2]((arg0 + 0x190));
    char* value13 = *reinterpret_cast<char**>((arg0 + 0x1A8));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x1A8)))[2]((arg0 + 0x1A8));
    char* value15 = *reinterpret_cast<char**>((arg0 + 0x1C0));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x1C0)))[2]((arg0 + 0x1C0));
    char* value17 = *reinterpret_cast<char**>((arg0 + 0x220));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x220)))[2]((arg0 + 0x220));
    char* value19 = *reinterpret_cast<char**>((arg0 + 0x240));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x240)))[2]((arg0 + 0x240));
    PipboyMenu_RefreshCursor(arg0);
    uint32_t value22 = *reinterpret_cast<uint32_t*>((arg0 + 0x28));
    char* value23 = *reinterpret_cast<char**>((arg0 + 0x30));
    char* value24 = *reinterpret_cast<char**>((arg0 + 0x20));
    uint32_t value25 = value22 & 0x8f;
    bool value26 = value25 == 0xA;
    Value_ObjectInterface_Invoke(value24, value23, 0, "InvalidateData", 0, 0, value26);
}
}   // namespace f4m_140b95a30

// @f4 0x140b95b00
// PipboyMenu::OnLeavePage   pipboymenu.cpp:734
namespace f4m_140b95b10 {
// Leaves a Pip-Boy page: notifies the page change, then releases the data bindings of that page's sub-menus.

// src: PC_PDB_2019 (class name)
class PipboySubMenu {
public:
    virtual ~PipboySubMenu();

    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 (class name)
class PipboyStatsMenu : public PipboySubMenu {
public:
    uint64_t unk18;
};

// src: PC_PDB_2019 (class name)
class PipboySpecialMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyPerksMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyInventoryMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyQuestMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyWorkshopMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyLogMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyMapMenu : public PipboySubMenu {
public:
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// src: PC_PDB_2019 (class name)
class PipboyRadioMenu : public PipboySubMenu {
public:
    // src: PC_PDB_2019 0x140b9b250
    void ToggleRadioMode();

    // Set while the radio page shows the alternate mode.  src: reasoned name
    bool radioModeActive;
};

// src: PC_PDB_2019 (class name)
class PipboyDataManager;

// Releases the data bindings registered for a sub-menu of the given page slot.
void PipboyDataManager_UnregisterSink(PipboyDataManager* manager, PipboySubMenu* menu, uint32_t slot);

// Sends the page-change event for the given page.
void ProcessTutorialEvent_f(uint32_t page);

extern PipboyDataManager* DAT_1458d0af0;

// src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 0x14128c6e0
    void ClearModel();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint8_t unkE8;
};

// src: PC_PDB_2019 (class name)
class PipboyManager {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Inventory3DManager inventory3DManager;
};

extern PipboyManager* DAT_1459d9dd0;

// src: PC_PDB_2019 (class name)
namespace UserEvents {
    // src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
    };
}

// src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 0x141b28690
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);
};

extern ControlMap* DAT_1459da210;

// src: PC_PDB_2019 (class name)
class PipboyMenu {
private:
    void OnLeavePage(uint32_t page);

public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    PipboyStatsMenu statsMenu;
    PipboySpecialMenu specialMenu;
    PipboyPerksMenu perksMenu;
    PipboyInventoryMenu inventoryMenu;
    PipboyQuestMenu questMenu;
    PipboyWorkshopMenu workshopMenu;
    PipboyLogMenu logMenu;
    PipboyMapMenu mapMenu;
    PipboyRadioMenu radioMenu;
};

// src: PC_PDB_2019 0x140b95b10
void PipboyMenu::OnLeavePage(uint32_t page)
{
    ProcessTutorialEvent_f(page);
    switch (page) {
    case 0:
        PipboyDataManager_UnregisterSink(DAT_1458d0af0, &statsMenu, 0);
        PipboyDataManager_UnregisterSink(DAT_1458d0af0, &specialMenu, 1);
        PipboyDataManager_UnregisterSink(DAT_1458d0af0, &perksMenu, 2);
        DAT_1459da210->PopInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(0x17));
        break;
    case 1:
        ++DAT_1459d9dd0->inventory3DManager.unkE8;
        DAT_1459d9dd0->inventory3DManager.ClearModel();
        PipboyDataManager_UnregisterSink(DAT_1458d0af0, &inventoryMenu, 3);
        break;
    case 2:
        PipboyDataManager_UnregisterSink(DAT_1458d0af0, &questMenu, 4);
        PipboyDataManager_UnregisterSink(DAT_1458d0af0, &workshopMenu, 5);
        PipboyDataManager_UnregisterSink(DAT_1458d0af0, &logMenu, 6);
        break;
    case 3:
        PipboyDataManager_UnregisterSink(DAT_1458d0af0, &mapMenu, 7);
        break;
    case 4:
        if (radioMenu.radioModeActive) {
            radioMenu.ToggleRadioMode();
        }
        PipboyDataManager_UnregisterSink(DAT_1458d0af0, &radioMenu, 8);
        break;
    }
}
}   // namespace f4m_140b95b10

// @f4 0x140b95c90
// PipboyMenu::OnEnterPage   pipboymenu.cpp:771
namespace f4m_140b95ca0 {
// Stand-in for the menu base classes (GameMenuBase and two event sinks), 0xf0 bytes.
struct PipboyMenuBases
{
    void* vtbl;  // +0x00
    uint64_t unk08;  // +0x08
    uint64_t unk10;  // +0x10
    uint64_t unk18;  // +0x18
    uint64_t unk20;  // +0x20
    uint64_t unk28;  // +0x28
    uint64_t unk30;  // +0x30
    uint64_t unk38;  // +0x38
    uint64_t unk40;  // +0x40
    uint64_t unk48;  // +0x48
    uint64_t unk50;  // +0x50
    uint64_t unk58;  // +0x58
    uint64_t unk60;  // +0x60
    uint64_t unk68;  // +0x68
    uint64_t unk70;  // +0x70
    uint64_t unk78;  // +0x78
    uint64_t unk80;  // +0x80
    uint64_t unk88;  // +0x88
    uint64_t unk90;  // +0x90
    uint64_t unk98;  // +0x98
    uint64_t unka0;  // +0xa0
    uint64_t unka8;  // +0xa8
    uint64_t unkb0;  // +0xb0
    uint64_t unkb8;  // +0xb8
    uint64_t unkc0;  // +0xc0
    uint64_t unkc8;  // +0xc8
    uint64_t unkd0;  // +0xd0
    uint64_t unkd8;  // +0xd8
    uint64_t unke0;  // +0xe0
    uint64_t unke8;  // +0xe8
};

namespace Scaleform { namespace GFx {
class Value
{
public:
    void* pObjectInterface;  // +0x00
    uint32_t Type;  // +0x08
    void* pData;  // +0x10
    void* DataAux;  // +0x18
};
} }

// Common shape of the page objects: vtable, then two pointers.
class PipboySubMenu
{
public:
    void* vtbl;  // +0x00
    void* unk08;  // +0x08
    void* unk10;  // +0x10
};

class PipboyStatsMenu : public PipboySubMenu
{
public:
    void* unk18;  // +0x18
};

class PipboySpecialMenu : public PipboySubMenu
{
};

class PipboyPerksMenu : public PipboySubMenu
{
};

class PipboyInventoryMenu : public PipboySubMenu
{
};

class PipboyQuestMenu : public PipboySubMenu
{
};

class PipboyWorkshopMenu : public PipboySubMenu
{
};

class PipboyLogMenu : public PipboySubMenu
{
};

class PipboyPlayerInfoMenu : public PipboySubMenu
{
};

class PipboyMapMenu : public PipboySubMenu
{
public:
    uint64_t unk18;  // +0x18
    uint64_t unk20;  // +0x20
    uint64_t unk28;  // +0x28
    uint64_t unk30;  // +0x30
    uint64_t unk38;  // +0x38
    uint64_t unk40;  // +0x40
    uint64_t unk48;  // +0x48
    uint64_t unk50;  // +0x50
    uint64_t unk58;  // +0x58
    bool CheckFastTravel(unsigned int aiIndex);
};

class PipboyRadioMenu : public PipboySubMenu
{
public:
    bool unk18;  // +0x18
    void ToggleRadioMode();
};

enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_PIPBOY_STATS = 0x7e,
    DEFAULT_OBJECT_PIPBOY_INVENTORY = 0x7f,
    DEFAULT_OBJECT_PIPBOY_DATA = 0x80,
    DEFAULT_OBJECT_PIPBOY_MAP = 0x81
};

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_0 = 0,
        ACTIONPRIORITY_1 = 1,
        ACTIONPRIORITY_2 = 2
    };
};

class PlayerControls
{
public:
    bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
};

class PipboyManager
{
public:
    void* vtbl;  // +0x000

    uint64_t unk008;  // +0x008
    uint64_t unk010;  // +0x010
    uint64_t unk018;  // +0x018
    uint64_t unk020;  // +0x020
    uint64_t unk028;  // +0x028
    uint64_t unk030;  // +0x030
    uint64_t unk038;  // +0x038
    uint64_t unk040;  // +0x040
    uint64_t unk048;  // +0x048
    uint64_t unk050;  // +0x050
    uint64_t unk058;  // +0x058
    uint64_t unk060;  // +0x060
    uint64_t unk068;  // +0x068
    uint64_t unk070;  // +0x070
    uint64_t unk078;  // +0x078
    uint64_t unk080;  // +0x080
    uint64_t unk088;  // +0x088
    uint64_t unk090;  // +0x090
    uint64_t unk098;  // +0x098
    uint64_t unk0a0;  // +0x0a0
    uint64_t unk0a8;  // +0x0a8
    uint64_t unk0b0;  // +0x0b0
    uint64_t unk0b8;  // +0x0b8
    uint64_t unk0c0;  // +0x0c0
    uint64_t unk0c8;  // +0x0c8
    uint64_t unk0d0;  // +0x0d0
    uint64_t unk0d8;  // +0x0d8
    uint64_t unk0e0;  // +0x0e0
    uint64_t unk0e8;  // +0x0e8
    uint64_t unk0f0;  // +0x0f0
    uint64_t unk0f8;  // +0x0f8
    uint64_t unk100;  // +0x100
    uint64_t unk108;  // +0x108
    uint64_t unk110;  // +0x110
    uint64_t unk118;  // +0x118
    uint64_t unk120;  // +0x120
    uint8_t unk128;  // +0x128
};

class PipboyDataManager;

extern PlayerControls* DAT_1459da218;
extern PipboyDataManager* DAT_1458d0af0;
extern PipboyManager* DAT_1459d9dd0;

// PipboyDataManager::UnregisterSink(rSink, aeGroup)
void PipboyDataManager_RegisterSink(PipboyDataManager* apManager, PipboySubMenu& rSink, unsigned int aeGroup);
// anonymous-namespace ProcessTutorialEvent(auiPageLeft)
void ProcessTutorialEvent_f(unsigned int auiPageLeft);

class PipboyMenu : public PipboyMenuBases
{
public:
    Scaleform::GFx::Value DataObj;  // +0xf0
    PipboyStatsMenu StatsMenuObj;  // +0x110
    PipboySpecialMenu SpecialMenuObj;  // +0x130
    PipboyPerksMenu PerksMenuObj;  // +0x148
    PipboyInventoryMenu InventoryMenuObj;  // +0x160
    PipboyQuestMenu QuestMenuObj;  // +0x178
    PipboyWorkshopMenu WorkshopMenuObj;  // +0x190
    PipboyLogMenu LogMenuObj;  // +0x1a8
    PipboyMapMenu MapMenuObj;  // +0x1c0
    PipboyRadioMenu RadioMenuObj;  // +0x220
    PipboyPlayerInfoMenu PlayerInfoMenuObj;  // +0x240
    uint8_t DisableInputCounter;  // +0x258
    bool PipboyCursorEnabled;  // +0x259
    bool ShowingModalMessage;  // +0x25a
    bool bPipboyHiddenByAnotherMenu;  // +0x25b
    bool PerformFastTravelCheck;  // +0x25c

private:
    void OnEnterPage(unsigned int aPage);
};

// src: PC_PDB_2019 0x140b95ca0
void PipboyMenu::OnEnterPage(unsigned int aPage)
{
    ProcessTutorialEvent_f(5);
    switch (aPage)
    {
    case 0:
        DAT_1459da218->DoAction(DEFAULT_OBJECT_PIPBOY_STATS, ActionInput::ACTIONPRIORITY_2);
        PipboyDataManager_RegisterSink(DAT_1458d0af0, StatsMenuObj, 0);
        PipboyDataManager_RegisterSink(DAT_1458d0af0, SpecialMenuObj, 1);
        PipboyDataManager_RegisterSink(DAT_1458d0af0, PerksMenuObj, 2);
        break;
    case 1:
        DAT_1459da218->DoAction(DEFAULT_OBJECT_PIPBOY_INVENTORY, ActionInput::ACTIONPRIORITY_2);
        if (DAT_1459d9dd0->unk128)
        {
            --DAT_1459d9dd0->unk128;
        }
        PipboyDataManager_RegisterSink(DAT_1458d0af0, InventoryMenuObj, 3);
        break;
    case 2:
        DAT_1459da218->DoAction(DEFAULT_OBJECT_PIPBOY_DATA, ActionInput::ACTIONPRIORITY_2);
        PipboyDataManager_RegisterSink(DAT_1458d0af0, QuestMenuObj, 4);
        PipboyDataManager_RegisterSink(DAT_1458d0af0, WorkshopMenuObj, 5);
        PipboyDataManager_RegisterSink(DAT_1458d0af0, LogMenuObj, 6);
        break;
    case 3:
        DAT_1459da218->DoAction(DEFAULT_OBJECT_PIPBOY_MAP, ActionInput::ACTIONPRIORITY_2);
        PipboyDataManager_RegisterSink(DAT_1458d0af0, MapMenuObj, 7);
        if (PerformFastTravelCheck)
        {
            MapMenuObj.CheckFastTravel((unsigned int)-1);
            PerformFastTravelCheck = false;
        }
        break;
    case 4:
        if (!RadioMenuObj.unk18)
        {
            RadioMenuObj.ToggleRadioMode();
        }
        PipboyDataManager_RegisterSink(DAT_1458d0af0, RadioMenuObj, 8);
        break;
    }
}
}   // namespace f4m_140b95ca0

// @f4 0x140b95e60
// PipboyMenu::DoInitAnimation   pipboymenu.cpp:916
namespace f4m_140b95e70 {
extern uint32_t DAT_145a68260;
extern void* DAT_1459da218;

void PlayerControls_DoAction(void* object, uint32_t value, uint32_t count);

void PipboyMenu_DoInitAnimation()
{
    uint32_t value;

    switch (DAT_145a68260)
    {
    case 0:
        value = 0x7e;
        break;
    case 1:
        value = 0x7f;
        break;
    case 2:
        value = 0x80;
        break;
    case 3:
        value = 0x81;
        break;
    case 4:
        value = 0x85;
        break;
    default:
        return;
    }

    PlayerControls_DoAction(DAT_1459da218, value, 2);
}
}   // namespace f4m_140b95e70

// @f4 0x140b95f50
// PipboyMenu::RemoveAllDataListeners   pipboymenu.cpp:1359
namespace f4m_140b95f60 {
// The manager the slots are registered with (a global pointer); PipboyDataManager_UnregisterSink hands a slot to its list for an index
// below 11.
struct SlotManager;

extern SlotManager* DAT_1458d0af0;

// A registered slot of three pointers.
struct Slot
{
	void* m_first;   // 00
	void* m_second;  // 08
	void* m_third;   // 10
};

void PipboyDataManager_UnregisterSink(SlotManager* a_manager, Slot* a_slot, int a_index);

// An object with ten slots: indices 0 to 6 at +0x110 to +0x1c0, index 8 at +0x220 and 9 at +0x240.
struct SlotOwner
{
	uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;  // 000-03F
	uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;  // 040-07F
	uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;  // 080-0BF
	uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;  // 0C0-0FF
	uint64_t unk100, unk108;                                                  // 100-10F
	Slot     m_slot0;   // 110
	uint64_t unk128;    // 128
	Slot     m_slot1;   // 130
	Slot     m_slot2;   // 148
	Slot     m_slot3;   // 160
	Slot     m_slot4;   // 178
	Slot     m_slot5;   // 190
	Slot     m_slot6;   // 1A8
	Slot     m_slot7;   // 1C0
	uint64_t unk1D8, unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218;  // 1D8-21F
	Slot     m_slot8;   // 220
	uint64_t unk238;    // 238
	Slot     m_slot9;   // 240

	void PipboyMenu_RemoveAllDataListeners();
};

// Registers the ten slots with the manager, 8 before 7.
void SlotOwner::PipboyMenu_RemoveAllDataListeners()
{
	PipboyDataManager_UnregisterSink(DAT_1458d0af0, &m_slot0, 0);
	PipboyDataManager_UnregisterSink(DAT_1458d0af0, &m_slot1, 1);
	PipboyDataManager_UnregisterSink(DAT_1458d0af0, &m_slot2, 2);
	PipboyDataManager_UnregisterSink(DAT_1458d0af0, &m_slot3, 3);
	PipboyDataManager_UnregisterSink(DAT_1458d0af0, &m_slot4, 4);
	PipboyDataManager_UnregisterSink(DAT_1458d0af0, &m_slot5, 5);
	PipboyDataManager_UnregisterSink(DAT_1458d0af0, &m_slot6, 6);
	PipboyDataManager_UnregisterSink(DAT_1458d0af0, &m_slot8, 8);
	PipboyDataManager_UnregisterSink(DAT_1458d0af0, &m_slot7, 7);
	PipboyDataManager_UnregisterSink(DAT_1458d0af0, &m_slot9, 9);
}
}   // namespace f4m_140b95f60

// @f4 0x140b96060
// PipboyMenu::UpdateSitWaitVisibility   pipboymenu.cpp:867
namespace f4m_140b96070 {
extern "C" void* DAT_1459d9dd0;
extern "C" bool PipboyManager_QPipboyActive(void* self);
extern "C" void IMenu_SetMenuCanBeVisible(void* self, bool flag);

struct Cls_140b96070 {
    uint8_t unk00[0x25B];
    uint8_t unk25B;
};

extern "C" void PipboyMenu_UpdateSitWaitVisibility(Cls_140b96070* self)
{
    if (self->unk25B == 0) {
        if (PipboyManager_QPipboyActive(DAT_1459d9dd0)) {
            IMenu_SetMenuCanBeVisible(self, true);
            return;
        }
    }
    IMenu_SetMenuCanBeVisible(self, false);
}
}   // namespace f4m_140b96070

// @f4 0x140b960b0
// PipboyMenu::SetShowingModalMessage   pipboymenu.cpp:725
namespace f4m_140b960c0 {
void PipboyMenu_RefreshCursor(char*);
void PipboyManager_TriggerScreenEffect(char*, uint32_t);
extern char* DAT_1459d9dd0;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyMenu_SetShowingModalMessage(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0x25A)) = arg1;
    PipboyMenu_RefreshCursor(arg0);
    char* value2 = DAT_1459d9dd0;
    PipboyManager_TriggerScreenEffect(value2, 3);
}
}   // namespace f4m_140b960c0

// @f4 0x140b960e0
// `anonymous namespace'::ProcessTutorialEvent   pipboymenu.cpp:153
namespace f4m_140b960f0 {
struct PageEventEntry {
    unsigned short key;
    const char* eventName;
    PageEventEntry* next;
};

extern void BSCRC32_GenerateCRC(unsigned* hash, unsigned key, unsigned seed);

struct OverwriteExisting {};

struct PageEventMap {
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    PageEventEntry* end;
    void* allocator;
    PageEventEntry* entries;

    bool BSTScatterTableKernel_SetAt(PageEventEntry*, unsigned, const unsigned short&, const char* const&, const OverwriteExisting&);
    void BSTScatterTableBase_Rehash();

    unsigned size() const { return capacity - freeCount; }

    void insert(const unsigned short& key, const char* const& name)
    {
        unsigned hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        const unsigned bucketHash = hash;
        OverwriteExisting overwrite;
        while (!BSTScatterTableKernel_SetAt(entries, bucketHash, key, name, overwrite))
            BSTScatterTableBase_Rehash();
    }

    bool find(unsigned short key, const char*& result) const
    {
        unsigned hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        PageEventEntry* match = 0;
        if (entries) {
            PageEventEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        const bool found = match != 0;
        if (found)
            result = match->eventName;
        return found;
    }
};

struct EventString {
    const char* data;
};
struct PageEvent {
    EventString name;
    void* sender;
};
struct PageEventSource {};
struct MenuManager {
    unsigned char menuState[0x120];
    PageEventSource pageEvents;
};
extern PageEventMap DAT_1437815f8;
extern unsigned DAT_145a68260;
extern unsigned DAT_145a68268[];
extern MenuManager* DAT_1458d0898;
extern EventString* BSFixedString_ctor(EventString*, const char*);
extern void BSFixedString_ctor_2(EventString*, const EventString*);
extern void BSFixedString_dtor(EventString*);
extern void BSTEventSource_Notify(PageEventSource*, const PageEvent*);

void ProcessTutorialEvent_f(unsigned tab)
{
    if (!DAT_1437815f8.size()) {
        DAT_1437815f8.insert(0x000, "OnEnterPipBoyStatusPage");
        DAT_1437815f8.insert(0x100, "OnEnterPipBoyInvWeaponsPage");
        DAT_1437815f8.insert(0x101, "OnEnterPipBoyInvApparelPage");
        DAT_1437815f8.insert(0x102, "OnEnterPipBoyInvAidPage");
        DAT_1437815f8.insert(0x200, "OnEnterPipBoyDataQuestPage");
        DAT_1437815f8.insert(0x300, "OnEnterPipBoyMapPage");
        DAT_1437815f8.insert(0x400, "OnEnterPipBoyRadioPage");
        DAT_1437815f8.insert(0x0ff, "OnExitPipBoyStatTab");
        DAT_1437815f8.insert(0x1ff, "OnExitPipBoyInvTab");
        DAT_1437815f8.insert(0x2ff, "OnExitPipBoyDataTab");
        DAT_1437815f8.insert(0x3ff, "OnExitPipBoyMapTab");
        DAT_1437815f8.insert(0x4ff, "OnExitPipBoyRadioTab");
    }
    const char* eventName = 0;
    {
        EventString name;
        PageEvent event;
        EventString* acquired;
        if (tab < 5) {
            if (!DAT_1437815f8.find(
                    static_cast<unsigned short>((static_cast<unsigned char>(tab) << 8) | 0xff),
                    eventName))
                return;
            acquired = BSFixedString_ctor(&name, eventName);
        } else {
            const unsigned active = DAT_145a68260;
            if (!DAT_1437815f8.find(
                    static_cast<unsigned short>((static_cast<unsigned char>(active) << 8) |
                                                static_cast<unsigned char>(DAT_145a68268[active])),
                    eventName))
                return;
            acquired = BSFixedString_ctor(&name, eventName);
        }
        BSFixedString_ctor_2(&event.name, acquired);
        event.sender = 0;
        BSTEventSource_Notify(&DAT_1458d0898->pageEvents, &event);
        BSFixedString_dtor(&event.name);
        BSFixedString_dtor(&name);
    }
}
}   // namespace f4m_140b960f0

// @f4 0x140b96950
// nsPipboyMenu::ResetPipboyState   pipboymenu.cpp:198
namespace f4m_140b96960 {
extern "C" void* DAT_1458d0af0;
extern "C" uint32_t DAT_145a68260;
extern "C" uint64_t DAT_145a68268;
extern "C" uint64_t DAT_145a68270;
extern "C" uint32_t DAT_145a68278;
extern "C" void PipboyDataManager_Clear(void* self);
extern "C" void PipboyDataManager_Populate(void* self, uint8_t flag);
extern "C" void PipboyInventoryMenu_ClearStoredSelections();

extern "C" void nsPipboyMenu_ResetPipboyState(uint8_t flag)
{
    PipboyDataManager_Clear(DAT_1458d0af0);
    PipboyDataManager_Populate(DAT_1458d0af0, flag);
    DAT_145a68260 = 0;
    DAT_145a68268 = 0;
    DAT_145a68270 = 0;
    DAT_145a68278 = 0;
    PipboyInventoryMenu_ClearStoredSelections();
}
}   // namespace f4m_140b96960

// @f4 0x140b96ae0
// <lambda_08aa2a5fb03995d5639ea50397b2ee94>::operator()   pipboymenu.cpp:1405
namespace f4m_140b96af0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* TESObjectREFR_GetMapMarkerData(void*);
void* TravelMarkerStateChange_NotifyOfChange(void*, void*, int, int);

int lambda_08aa2a5f_op_call(Object* apArg1, void* apArg2)
{
    void* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(apArg2, &tmp);
    void* value8 = tmp;
    if (tmp != 0)
    {
        Object3* value2 = (Object3*)tmp;
        void* result2 = TESObjectREFR_GetMapMarkerData(tmp);
        if (result2 != 0)
        {
            TravelMarkerStateChange_NotifyOfChange(apArg2, result2, apArg1->m0->m0, 0);
        }
        Object4* sub = (Object4*)&value2->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value8 = value2;
    }
    return 1;
}
}   // namespace f4m_140b96af0

// @f4 0x140b96b80
// <lambda_dc7ed4b8dc397311f281a4001bc91c43>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b96b90 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_dc7ed4b8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b96b90

// @f4 0x140b96c00
// <lambda_fc69a33e9dfc8671e0c67b074114aaa3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b96c10 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fc69a33e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b96c10

// @f4 0x140b96c80
// <lambda_84c130ccef5502fd1ac39a283025ba90>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b96c90 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_84c130cc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b96c90

// @f4 0x140b96d00
// <lambda_00bb7fc2560da92b8c3028ed54d78e2f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b96d10 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_00bb7fc2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b96d10

// @f4 0x140b96d80
// <lambda_74acd47f0770730921264bc517b19c10>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b96d90 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_74acd47f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b96d90

// @f4 0x140b96e10
// <lambda_adf36b61dafb502c81ee119cb91b82b5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b96e20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_adf36b61_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b96e20

// @f4 0x140b96e60
// <lambda_adf36b61dafb502c81ee119cb91b82b5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b96e70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_adf36b61(ManagedObject* const& object)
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
}   // namespace f4m_140b96e70

// @f4 0x140b96ee0
// <lambda_ee9bf4be79c9845a866c8e8eaaa8c483>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b96ef0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ee9bf4be_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b96ef0

// @f4 0x140b96f00
// <lambda_ee9bf4be79c9845a866c8e8eaaa8c483>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b96f10 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_ee9bf4be(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b96f10

// @f4 0x140b96f30
// <lambda_75c29e4f17f14910ff3f6554041ef2a5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b96f40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_75c29e4f_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b96f40

// @f4 0x140b96f80
// <lambda_75c29e4f17f14910ff3f6554041ef2a5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b96f90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_75c29e4f(ManagedObject* const& object)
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
}   // namespace f4m_140b96f90

// @f4 0x140b96fe0
// <lambda_11da5daabeed9feb5e24081bc7b8c0a6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b96ff0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_11da5daa_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b96ff0

// @f4 0x140b97000
// <lambda_11da5daabeed9feb5e24081bc7b8c0a6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b97010 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_11da5daa(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b97010

// @f4 0x140b97030
// <lambda_1f3f880762a1dfadf60c315d5fe67f5d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b97040 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_1f3f8807_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b97040

// @f4 0x140b97050
// <lambda_1f3f880762a1dfadf60c315d5fe67f5d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b97060 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_1f3f8807(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b97060

// @f4 0x140b97080
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_08aa2a5fb03995d5639ea50397b2ee94> >   bstarray.h:700
namespace f4m_140b97090 {
// addr: 0x140b97090
// src: Fallout 4 PC_PDB_2019 0x140b97090 (BSTArray of TESObjectREFR handles, ForEach with a PipboyMenu lambda)
// BSTArray of TESObjectREFR handles, ForEach with the PipboyMenu lambda that
// notifies the travel marker state of every reference with map marker data.

struct BSHandleRefObject_140b97090 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class MapMarkerData_140b97090;

struct TESObjectREFR_140b97090 {
    char pad00[0x20];
    BSHandleRefObject_140b97090 handleRef;

};

template <class T>
struct NiPointer_140b97090 {
    T* m_pObject;

    NiPointer_140b97090() throw() : m_pObject(0) {}
    ~NiPointer_140b97090() throw() {
        if (m_pObject) {
            BSHandleRefObject_140b97090* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSPointerHandle_140b97090 {
    uint32_t m_handle;
};

// TESObjectREFR::GetMapMarkerData
MapMarkerData_140b97090* TESObjectREFR_GetMapMarkerData(TESObjectREFR_140b97090* apRef) throw();
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(BSPointerHandle_140b97090& arHandle, TESObjectREFR_140b97090*& arPointer) throw();
// TravelMarkerStateChange::NotifyOfChange
void TravelMarkerStateChange_NotifyOfChange(const BSPointerHandle_140b97090& arHandle, const MapMarkerData_140b97090* apData, unsigned int auiValue, bool abFlag) throw();

struct NotifyLambda_140b97090 {
    unsigned int* m_pValue;

    void operator()(BSPointerHandle_140b97090 aHandle) const throw()
    {
        NiPointer_140b97090<TESObjectREFR_140b97090> spRef;
        {
            TESObjectREFR_140b97090* pRaw = 0;
            BSPointerHandleManagerInterface_GetSmartPointer(aHandle, pRaw);
            spRef.m_pObject = pRaw;
        }
        if (spRef.m_pObject) {
            MapMarkerData_140b97090* pData = TESObjectREFR_GetMapMarkerData(spRef.m_pObject);
            if (pData) {
                TravelMarkerStateChange_NotifyOfChange(aHandle, pData, *m_pValue, false);
            }
        }
    }
};

struct HandleIterator_140b97090 {
    BSPointerHandle_140b97090* pCurrent;

    HandleIterator_140b97090(BSPointerHandle_140b97090* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const HandleIterator_140b97090& arOther) const { return pCurrent != arOther.pCurrent; }
    HandleIterator_140b97090& operator++() { ++pCurrent; return *this; }
    BSPointerHandle_140b97090& operator*() const { return *pCurrent; }
};

struct HandleArray_140b97090 {
    BSPointerHandle_140b97090* pData;
    unsigned int uiCapacity;
    unsigned int uiPad0C;
    unsigned int uiSize;

    HandleIterator_140b97090 begin() const
    {
        BSPointerHandle_140b97090* pResult = 0;
        if (uiSize)
            pResult = pData;
        return HandleIterator_140b97090(pResult);
    }

    HandleIterator_140b97090 end() const
    {
        if (uiSize == 0)
            return HandleIterator_140b97090(0);
        return HandleIterator_140b97090(pData + uiSize);
    }

    int BSTArray_ForEach(const NotifyLambda_140b97090& arFunctor) const;
};

int HandleArray_140b97090::BSTArray_ForEach(const NotifyLambda_140b97090& arFunctor) const
{
    HandleIterator_140b97090 kIter = begin();
    HandleIterator_140b97090 kEnd = end();
    for (; kIter != kEnd; ++kIter) {
        HandleIterator_140b97090& rIter = kIter;
        arFunctor(*rIter.pCurrent);
    }
    return 1;
}
}   // namespace f4m_140b97090

// @f4 0x140b97170
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:342
namespace f4m_140b97180 {
struct HashEntry16_140b97180 {
    uint16_t key;      
    uint16_t unk02;    
    uint32_t unk04;    
    uint64_t value;    
    HashEntry16_140b97180* next; 
};

struct HashTable16_140b97180 {
    uint32_t unk00;       
    uint32_t bucketCount; 
    uint32_t unk08;       
    uint32_t unk0c;       
    HashEntry16_140b97180* end;     
};

bool BSTScatterTableKernel_GetAt(HashTable16_140b97180* table, HashEntry16_140b97180* buckets, uint32_t hash, const uint16_t* key, uint64_t* out)
{
    HashEntry16_140b97180* found = 0;
    if (buckets != 0) {
        HashEntry16_140b97180* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint16_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_140b97180

// @f4 0x140b971e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:962
namespace f4m_140b971f0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140b971f0

// @f4 0x140b972a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:438
namespace f4m_140b972b0 {
struct ScatterEntry_140b972b0 {
    uint16_t key;
    uint64_t value;
    ScatterEntry_140b972b0* next;

    void Set(const uint16_t& newKey, const uint64_t& newValue, ScatterEntry_140b972b0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_140b972b0;
extern ScatterEntry_140b972b0* BSTScatterTableKernel_GetNewEntry(ScatterTable_140b972b0* table, ScatterEntry_140b972b0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_140b972b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140b972b0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_140b972b0* entries, uint32_t hash, const uint16_t* key, const uint64_t* value);
};

bool ScatterTable_140b972b0::InsertEntry(ScatterEntry_140b972b0* entries, uint32_t hash, const uint16_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140b972b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140b972b0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140b972b0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140b972b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140b972b0), entry, sizeof(ScatterEntry_140b972b0));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140b972b0

// @f4 0x140b97410
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1058
namespace f4m_140b97420 {
extern "C" void BSCRC32_GenerateCRC(void* out, uint32_t value, uint32_t zero);
extern "C" bool BSTScatterTableKernel_SetAt(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash(void* self);

extern "C" void BSTScatterTableBase_SetAtImpl(void* self, void* a, void* b, void* c)
{
    uint32_t local;
    BSCRC32_GenerateCRC(&local, *reinterpret_cast<uint16_t*>(a), 0);
    uint32_t r14d = local;
    while (!BSTScatterTableKernel_SetAt(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), r14d, a, b, c)) {
        BSTScatterTableBase_Rehash(self);
    }
}
}   // namespace f4m_140b97420

// @f4 0x140b975c0
// TMenuFactory<PipboyMenu,&g_pPipboyMenuNameA>::TMenuFactory<PipboyMenu,&g_pPipboyMenuNameA>   tmenufactory.h:39
namespace f4m_140b975d0 {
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

// Registers the PipboyMenu creator with the UI, creating the UI on first use.  src: STRING "PipboyMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "PipboyMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140b975d0

// @f4 0x140b976e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1024
namespace f4m_140b976f0 {
// MemoryManager singleton state  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// BSTScatterTableKernel<...>::NoOpFunctor  // src: PDB 1.10.155
extern void BSTScatterTableKernel_NoOpFunctor(unsigned short* key, const char** value);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(unsigned char* buffer, void* block, bool zero);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned int* fence);

// BSTScatterTableEntry<unsigned short, const char*, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterEntry {
    unsigned short Key;      // 0x00
    unsigned char pad02[6];  // 0x02
    const char* Value;       // 0x08
    ScatterEntry* pNext;     // 0x10
};                           // 0x18

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTableBase {
    unsigned char pad00[4];  // 0x00
    unsigned int uiSize;     // 0x04
    unsigned int uiFree;     // 0x08
    unsigned int uiLastFree; // 0x0c
    unsigned char pad10[16]; // 0x10
    ScatterEntry* pTable;    // 0x20
};

// BSTScatterTableBase<...>::~BSTScatterTableBase  // src: PDB 1.10.155
void BSTScatterTableBase_dtor(ScatterTableBase* self)
{
    ScatterEntry* pTable = self->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = self->uiSize;
        while (i != 0)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
            }
            ++pTable;
        }
        pTable = self->pTable;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pTable, false);
        self->uiSize = 0;
        self->uiFree = 0;
        self->pTable = nullptr;
        self->uiLastFree = 0;
    }
    else
    {
        self->uiSize = 0;
        self->uiFree = 0;
        self->uiLastFree = 0;
    }
}
}   // namespace f4m_140b976f0

// @f4 0x140b97870
// BSTEventSink<IdleInputEvent>::`scalar deleting destructor'
namespace f4m_140b97880 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct IdleInputEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UIdleInputEvent@@@@)
template <>
class BSTEventSink<IdleInputEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<IdleInputEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<IdleInputEvent>* object, unsigned int flags)
{
    object->BSTEventSink<IdleInputEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b97880

// @f4 0x140b978c0
// BSTScatterTableEntry<unsigned short,char const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140b978d0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140b978d0

// @f4 0x140b97910
// PipboyMenu::`scalar deleting destructor'
namespace f4m_140b97920 {
extern "C" void PipboyMenu_dtor(void *obj);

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
    void *PipboyMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::PipboyMenu_scalar_deleting_destructor(unsigned int flag)
{
    PipboyMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140b97920

// @f4 0x140b97950
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short,char const *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140b97960 {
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

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140b97960

// @f4 0x140b97a40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short,char const *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140b97a50 {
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
}   // namespace f4m_140b97a50

// @f4 0x140b97ae0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:301
namespace f4m_140b97af0 {
struct BSTScatterTableEntry
{
    uint16_t Key;
    uint8_t pad02[6];
    const char* Value;
    BSTScatterTableEntry* pNext;
};

class BSTScatterTableKernel
{
public:
    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, uint32_t aHashValue,
                                      const uint16_t& aKey) const;

private:
    uint8_t gap00;
    uint32_t uiSize;
    uint8_t pad08[8];
    const BSTScatterTableEntry* pTerminator;
};

// src: PC_PDB_2019 0x140b97af0
const BSTScatterTableEntry* BSTScatterTableKernel::GetAt(const BSTScatterTableEntry* apTable,
                                                         uint32_t aHashValue,
                                                         const uint16_t& aKey) const
{
    const BSTScatterTableEntry* result = nullptr;
    if (apTable != nullptr)
    {
        const BSTScatterTableEntry* entry = &apTable[aHashValue & (uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
            do
            {
                if (entry->Key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry != nullptr && entry != pTerminator);
        }
    }
    return result;
}
}   // namespace f4m_140b97af0

// @f4 0x140b97b40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1133
namespace f4m_140b97b50 {
void BSCRC32_GenerateCRC(uint32_t *hash, uint32_t key, uint32_t seed);

struct HashEntry_140b97b50 {
    uint16_t key;       
    uint16_t unk02;     
    uint32_t unk04;     
    uint64_t value;     
    HashEntry_140b97b50 *next;    
};

struct HashTable_140b97b50 {
    uint32_t unk000;      
    uint32_t mask;        
    uint32_t unk008;      
    uint32_t unk00c;      
    HashEntry_140b97b50 *end;       
    uint64_t unk018;      
    HashEntry_140b97b50 *buckets;   
};

bool BSTScatterTableBase_GetAtImpl(HashTable_140b97b50 *table, const uint16_t *key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry_140b97b50 *found = 0;
    HashEntry_140b97b50 *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry_140b97b50 *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140b97b50

// @f4 0x140b97bf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:236
namespace f4m_140b97c00 {
// BSTScatterTableEntry<ushort, char*>: one slot of the hash table.
struct UshortCharEntry {
    uint16_t key;
    void* value;
    UshortCharEntry* next;
};

// BSTScatterTableKernel for keys ushort and values char*: the counts of a hash table.
struct UshortCharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UshortCharEntry* GetNewEntry(UshortCharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UshortCharEntry* UshortCharEntryKernel::GetNewEntry(UshortCharEntry* entries)
{
    UshortCharEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140b97c00

// @f4 0x140b97cc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:148
namespace f4m_140b97cd0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140b97cd0

// @f4 0x140b97cd0
// PipboyMenu::QInputDisabled   pipboymenu.h:92
namespace f4m_140b97ce0 {
// src: REASONED compares the selected unsigned field with zero.
bool IsByteAt258Positive(const uint8_t* fields) {
    return fields[600] > 0;
}
}   // namespace f4m_140b97ce0

// @f4 0x140b97ce0
// BSTScatterTableDefaultKVStorage<unsigned short,char const *>::QKey   bstscattertable.h:1615
namespace f4m_140b97cf0 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey(void* object)
{
    return object;
}
}   // namespace f4m_140b97cf0

// @f4 0x140b97cf0
// BSTScatterTableEntry<unsigned short,char const *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140b97d00 {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject_140b97d00;

UnkObject_140b97d00* BSTScatterTableEntry_QKey(UnkObject_140b97d00* self)
{
    return self;
}
}   // namespace f4m_140b97d00

// @f4 0x140b97d00
// Interface3D::Renderer::QNativeAspectCamera   interface3drenderer.h:205
namespace f4m_140b97d10 {
struct Obj {
    char m_pad_0x0[0x1b0];
    void* m_value;
};

void* Interface3D_Renderer_QNativeAspectCamera(Obj* self) { return self->m_value; }
}   // namespace f4m_140b97d10

// @f4 0x140b97d10
// PipboyManager::QPipboyExamineMode   pipboymanager.h:90
namespace f4m_140b97d20 {
// movzx eax, byte ptr [rcx + 0x1c4]. // src: reasoned name

unsigned char PipboyManager_QPipboyExamineMode(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x1c4);
}
}   // namespace f4m_140b97d20

// @f4 0x140b97d20
// PipboyManager::QPipboyLowered   pipboymanager.h:88
namespace f4m_140b97d30 {
// PipboyManager_QPipboyLowered: whether the 32-bit value at +0x1A8 is not zero.
// src: reasoned (name unknown)
struct Object_140b97d30 {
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
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint32_t value;  // 1A8

    bool PipboyManager_QPipboyLowered();
};

bool Object_140b97d30::PipboyManager_QPipboyLowered()
{
    return value != 0;
}
}   // namespace f4m_140b97d30

// @f4 0x140b97d30
// UserEvents::QQuickData   usereventdefines.h:164
namespace f4m_140b97d40 {
extern int DAT_145a682d8;
extern unsigned char DAT_145a682d0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickData_2_destroy_QuickDataStr();

void* UserEvents_QQuickData()
{
    if ((DAT_145a682d8 & 1) == 0)
    {
        DAT_145a682d8 = DAT_145a682d8 | 1;
        BSFixedString_ctor(DAT_145a682d0, "QuickData");
        atexit_f(QQuickData_2_destroy_QuickDataStr);
    }
    return DAT_145a682d0;
}
}   // namespace f4m_140b97d40

// @f4 0x140b97d90
// UserEvents::QQuickInventory   usereventdefines.h:165
namespace f4m_140b97da0 {
extern int DAT_145a682e8;
extern unsigned char DAT_145a682e0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickInventory_2_destroy_QuickInventoryStr_2();

void* UserEvents_QQuickInventory()
{
    if ((DAT_145a682e8 & 1) == 0)
    {
        DAT_145a682e8 = DAT_145a682e8 | 1;
        BSFixedString_ctor(DAT_145a682e0, "QuickInventory");
        atexit_f(QQuickInventory_2_destroy_QuickInventoryStr_2);
    }
    return DAT_145a682e0;
}
}   // namespace f4m_140b97da0

// @f4 0x140b97df0
// UserEvents::QQuickMap   usereventdefines.h:184
namespace f4m_140b97e00 {
extern int DAT_145a682f8;
extern unsigned char DAT_145a682f0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickMap_2_destroy_QuickMapStr();

void* UserEvents_QQuickMap()
{
    if ((DAT_145a682f8 & 1) == 0)
    {
        DAT_145a682f8 = DAT_145a682f8 | 1;
        BSFixedString_ctor(DAT_145a682f0, "QuickMap");
        atexit_f(QQuickMap_2_destroy_QuickMapStr);
    }
    return DAT_145a682f0;
}
}   // namespace f4m_140b97e00

// @f4 0x140b97e50
// UserEvents::QQuickRadio   usereventdefines.h:185
namespace f4m_140b97e60 {
extern int DAT_145a68308;
extern unsigned char DAT_145a68300[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickRadio_2_destroy_QuickRadioStr();

void* UserEvents_QQuickRadio()
{
    if ((DAT_145a68308 & 1) == 0)
    {
        DAT_145a68308 = DAT_145a68308 | 1;
        BSFixedString_ctor(DAT_145a68300, "QuickRadio");
        atexit_f(QQuickRadio_2_destroy_QuickRadioStr);
    }
    return DAT_145a68300;
}
}   // namespace f4m_140b97e60

// @f4 0x140b97eb0
// UserEvents::QQuickStats   usereventdefines.h:187
namespace f4m_140b97ec0 {
extern int DAT_145a68318;
extern unsigned char DAT_145a68310[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickStats_2_destroy_QuickStatsStr_2();

void* UserEvents_QQuickStats()
{
    if ((DAT_145a68318 & 1) == 0)
    {
        DAT_145a68318 = DAT_145a68318 | 1;
        BSFixedString_ctor(DAT_145a68310, "QuickStats");
        atexit_f(QQuickStats_2_destroy_QuickStatsStr_2);
    }
    return DAT_145a68310;
}
}   // namespace f4m_140b97ec0

// @f4 0x140b97f20
// UserEvents::QSelect   usereventdefines.h:201
namespace f4m_140b97f30 {
extern int DAT_145a68328;
extern unsigned char DAT_145a68320[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSelect_2_destroy_SelectStr();

void* UserEvents_QSelect()
{
    if ((DAT_145a68328 & 1) == 0)
    {
        DAT_145a68328 = DAT_145a68328 | 1;
        BSFixedString_ctor(DAT_145a68320, "Select");
        atexit_f(QSelect_2_destroy_SelectStr);
    }
    return DAT_145a68320;
}
}   // namespace f4m_140b97f30

// @f4 0x140b97fd0
// BSTEventSource<IdleInputEvent>::RegisterSink   bstevent.h:131
namespace f4m_140b97fe0 {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_RegisterSink_2(EntryQueue* queue, void* item)
{
    if (!item)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == item)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace f4m_140b97fe0

// @f4 0x140b98180
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:916
namespace f4m_140b98190 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint16_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint16_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint16_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint16_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140b98190

// @f4 0x140b982a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEnt   bstscattertable.h:370
namespace f4m_140b982b0 {
struct ScatterEntry_140b982b0 {
    uint16_t key;
    uint8_t valueBytes[0xe];
    ScatterEntry_140b982b0* next;
};

struct ScatterTable_140b982b0;
extern ScatterEntry_140b982b0* BSTScatterTableKernel_GetNewEntry(ScatterTable_140b982b0* table, ScatterEntry_140b982b0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_140b982b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140b982b0* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_140b982b0* entries, uint32_t hash, const ScatterEntry_140b982b0* entry);
};

bool ScatterTable_140b982b0::InsertEntry(ScatterEntry_140b982b0* entries, uint32_t hash, const ScatterEntry_140b982b0* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_140b982b0* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_140b982b0), entry, sizeof(ScatterEntry_140b982b0));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_140b982b0* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            ScatterEntry_140b982b0* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_140b982b0), entry, sizeof(ScatterEntry_140b982b0));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_140b982b0), bucket, sizeof(ScatterEntry_140b982b0));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_140b982b0), entry, sizeof(ScatterEntry_140b982b0));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140b982b0

// @f4 0x140b983f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,char const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:1077
namespace f4m_140b98400 {
void BSCRC32_GenerateCRC(unsigned int* a_hash, unsigned short a_key, unsigned int a_seed);

struct HashTable_140748940_140b98400
{
    void* unk00;    // 0x00
    void* unk08;    // 0x08
    void* unk10;    // 0x10
    void* unk18;    // 0x18
    void* entries;  // 0x20

    bool BSTScatterTableKernel_SetAt(void* a_entries, unsigned int a_hash, const unsigned short* a_key, void* a_value, bool* a_existed);
    void BSTScatterTableBase_Rehash();

    static unsigned int HashKey(unsigned short a_key)
    {
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, a_key, 0);
        return crc;
    }

    void BSTScatterTableBase_SetAtImpl_2(const unsigned short* a_key, void* a_value);
};

void HashTable_140748940_140b98400::BSTScatterTableBase_SetAtImpl_2(const unsigned short* a_key, void* a_value)
{
    const unsigned int hash = HashKey(*a_key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(entries, hash, a_key, a_value, &existed)) {
        BSTScatterTableBase_Rehash();
    }
}
}   // namespace f4m_140b98400

// @f4 0x140b984e0
// BSTEventSource<IdleInputEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140b984f0 {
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
    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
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
}   // namespace f4m_140b984f0

// @f4 0x142a882b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a882c0 {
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
}   // namespace f4m_142a882c0

// @f4 0x142a882e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a882f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a882f0

// @f4 0x142a882f0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a88300 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a88300()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a88300

// @f4 0x142a88340
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a88350 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a88350

// @f4 0x142a88350
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a88360 {
// src: reasoned â€” static-init thunk: hands the object at destroy_MaxKeyValue_2 to atexit_f.
extern "C" char destroy_MaxKeyValue_2;
void atexit_f(void*);

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a88360

// @f4 0x142a88360
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a88370 {
// src: reasoned - static-init thunk: hands the object at destroy_MaxKeyValue_3 to atexit_f.
extern "C" char destroy_MaxKeyValue_3;
void atexit_f(void*);

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a88370

// @f4 0x142a88370
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a88380 {
// src: reasoned - static-init thunk: hands the object at destroy_MaxKeyValue_4 to atexit_f.
extern "C" char destroy_MaxKeyValue_4;
void atexit_f(void*);

void init_MaxKeyValue_4()
{
    atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a88380

// @f4 0x142a88380
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a88390 {
// src: reasoned - static-init thunk: hands the object at destroy_MaxKeyValue_5 to atexit_f.
extern "C" char destroy_MaxKeyValue_5;
void atexit_f(void*);

void init_MaxKeyValue_5()
{
    atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a88390

// @f4 0x142a88390
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a883a0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a883a0

// @f4 0x142a883b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a883c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a883c0

// @f4 0x142a883d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a883e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a883e0

// @f4 0x142a883e0
// `anonymous namespace'::`dynamic initializer for 'PipboyTutorialEventMap''   pipboymenu.cpp:138
namespace f4m_142a883f0 {
// src: reasoned - static-init thunk: hands the object at destroy_PipboyTutorialEventMap to atexit_f.
extern "C" char destroy_PipboyTutorialEventMap;
void atexit_f(void*);

void init_PipboyTutorialEventMap()
{
    atexit_f(&destroy_PipboyTutorialEventMap);
}
}   // namespace f4m_142a883f0

// @f4 0x142a883f0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a88400 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a88400

// @f4 0x142a88480
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a88490 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a88490

// @f4 0x142a88580
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a88590 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a88590

// @f4 0x142a885a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a885b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a885b0

// @f4 0x142a885c0
// `dynamic initializer for 'g_PipboyMenuFactory''   pipboymenu.cpp:56
namespace f4m_142a885d0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_PipboyMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "PipboyMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a885d0

// @f4 0x142a88720
// `anonymous namespace'::`dynamic initializer for 'spInputLayer''   pipboymenu.cpp:1264
namespace f4m_142a88730 {
// src: reasoned - registration thunk: hands the callback destroy_spInputLayer to atexit_f.
void destroy_spInputLayer();
void atexit_f(void (*fn)());

void init_spInputLayer()
{
    atexit_f(destroy_spInputLayer);
}
}   // namespace f4m_142a88730

// @f4 0x142a88730
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a88740 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a682c4;
extern float DAT_145a682c8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a682c4 = fBS2HkScaleSC_f;
    DAT_145a682c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a88740

// @f4 0x142a88760
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a88770 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a682b4;
extern float DAT_145a682b8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a682b4 = fHk2BSScaleSC;
    DAT_145a682b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a88770

// @f4 0x142bcf0a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcf0b0 {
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
void DestroyNiPtrArray_142bcf0b0() {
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
}   // namespace f4m_142bcf0b0

// @f4 0x142bcf100
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcf110 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcf110

// @f4 0x142bcf110
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcf120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bcf120

// @f4 0x142bcf120
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bcf130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bcf130

// @f4 0x142bcf130
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcf140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bcf140

// @f4 0x142bcf140
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bcf150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bcf150

// @f4 0x142bcf150
// `anonymous namespace'::`dynamic atexit destructor for 'PipboyTutorialEventMap''
namespace f4m_142bcf160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437815f8;
void BSTScatterTableBase_dtor(void *object);

void destroy_PipboyTutorialEventMap_2() { BSTScatterTableBase_dtor(&DAT_1437815f8); }
}   // namespace f4m_142bcf160

// @f4 0x142bcf160
// `UserEvents::QQuickData'::`2'::`dynamic atexit destructor for 'QuickDataStr''
namespace f4m_142bcf170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a682d0;
void BSFixedString_dtor(void *object);

void QQuickData_2_destroy_QuickDataStr() { BSFixedString_dtor(&DAT_145a682d0); }
}   // namespace f4m_142bcf170

// @f4 0x142bcf170
// `UserEvents::QQuickInventory'::`2'::`dynamic atexit destructor for 'QuickInventoryStr''
namespace f4m_142bcf180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a682e0;
void BSFixedString_dtor(void *object);

void QQuickInventory_2_destroy_QuickInventoryStr_2() { BSFixedString_dtor(&DAT_145a682e0); }
}   // namespace f4m_142bcf180

// @f4 0x142bcf180
// `UserEvents::QQuickMap'::`2'::`dynamic atexit destructor for 'QuickMapStr''
namespace f4m_142bcf190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a682f0;
void BSFixedString_dtor(void *object);

void QQuickMap_2_destroy_QuickMapStr() { BSFixedString_dtor(&DAT_145a682f0); }
}   // namespace f4m_142bcf190

// @f4 0x142bcf190
// `UserEvents::QQuickRadio'::`2'::`dynamic atexit destructor for 'QuickRadioStr''
namespace f4m_142bcf1a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68300;
void BSFixedString_dtor(void *object);

void QQuickRadio_2_destroy_QuickRadioStr() { BSFixedString_dtor(&DAT_145a68300); }
}   // namespace f4m_142bcf1a0

// @f4 0x142bcf1a0
// `UserEvents::QQuickStats'::`2'::`dynamic atexit destructor for 'QuickStatsStr''
namespace f4m_142bcf1b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68310;
void BSFixedString_dtor(void *object);

void QQuickStats_2_destroy_QuickStatsStr_2() { BSFixedString_dtor(&DAT_145a68310); }
}   // namespace f4m_142bcf1b0

// @f4 0x142bcf1b0
// `UserEvents::QSelect'::`2'::`dynamic atexit destructor for 'SelectStr''
namespace f4m_142bcf1c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68320;
void BSFixedString_dtor(void *object);

void QSelect_2_destroy_SelectStr() { BSFixedString_dtor(&DAT_145a68320); }
}   // namespace f4m_142bcf1c0

// @f4 0x142bcf340
// `anonymous namespace'::`dynamic atexit destructor for 'spInputLayer''
namespace f4m_142bcf350 {
struct MemoryManager;

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_145a682a0;

int BSInputEnableLayer_DecRef(void* a_block);
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);
void MemoryManager_Deallocate(MemoryManager* a_manager, void* a_block, bool a_aligned);

// Frees the block held by DAT_145a682a0 through the memory manager (set up first if needed), unless
// BSInputEnableLayer_DecRef says it must be kept.
void destroy_spInputLayer()
{
	void* block = DAT_145a682a0;
	if (block && !BSInputEnableLayer_DecRef(block)) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, block, false);
	}
}
}   // namespace f4m_142bcf350

// @f4 0x142bcf3a0
// `PipboyMenu::ProcessEvent'::`11'::`dynamic atexit destructor for 'strExamineMenuDisable''
namespace f4m_142bcf3b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strExamineMenuDisable_f;
void BSFixedString_dtor(void *object);

void ProcessEvent_11_destroy_strExamineMenuDisable_2() { BSFixedString_dtor(&strExamineMenuDisable_f); }
}   // namespace f4m_142bcf3b0
