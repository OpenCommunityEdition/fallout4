#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"

// @f4 0x1412b4c40
// TitleSequenceMenu::TitleSequenceMenu   titlesequencemenu.cpp:26
namespace f4m_1412b4c50 {
class __declspec(novtable) SWFToCodeFunctionHandler {
public:
    virtual void RegisterFunctions() = 0;
private:
    void* handler;
};

class __declspec(novtable) BSInputEventUser {
public:
    virtual void ProcessInput() = 0;
private:
    void* inputControl;
};

class Movie;
class DisplayObject;

class __declspec(novtable) MenuBase_FUN_140b324e0 : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    MenuBase_FUN_140b324e0() throw();

    unsigned char inheritedState[0x20];
    Movie* movie;                       // 0x40
    unsigned char movieState[0x10];
    uint32_t menuFlags;                 // 0x58
    unsigned char pad5c[8];
    uint8_t field64;                    // 0x64
    unsigned char pad65[3];
    uint32_t field68;                   // 0x68
    unsigned char pad6c[4];
    BSTArrayHeapAllocator displaysStorage;
    BSTArrayBase displaysEntries;
    DisplayObject* root;
    unsigned char rootState[0x50];
};

extern void* DAT_1458de410;
void BSScaleformManager_LoadMovie(void* manager, MenuBase_FUN_140b324e0*, Movie**, const char*, const char*, int, float);
extern const char DAT_142c4bb83[];

class TitleSequenceMenu : public MenuBase_FUN_140b324e0 {
public:
    TitleSequenceMenu();
    virtual void RegisterFunctions();
    virtual void ProcessInput();
};

TitleSequenceMenu::TitleSequenceMenu()
{
    BSScaleformManager_LoadMovie(DAT_1458de410, this, &movie, "Titles", DAT_142c4bb83, 1, 0.0f);
    field64 = 10;
}
}   // namespace f4m_1412b4c50

// @f4 0x1412b4ef0
// TitleSequenceMenu::StartSequence   titlesequencemenu.cpp:83
namespace f4m_1412b4f00 {
char* InterfaceStrings_QTitleSequenceMenu();
void BSUIMessageData_SendUIStringMessage(char*, uint32_t, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TitleSequenceMenu_StartSequence(char* arg0)
{
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x42;
    char* result2 = InterfaceStrings_QTitleSequenceMenu();
    BSUIMessageData_SendUIStringMessage(result2, 0, arg0);
    etMemContextS = value1;
}
}   // namespace f4m_1412b4f00

// @f4 0x1412b5030
// TitleSequenceMenuUtils::StartSequence   titlesequencemenu.cpp:21
namespace f4m_1412b5040 {
char* InterfaceStrings_QTitleSequenceMenu();
void BSUIMessageData_SendUIStringMessage(char*, uint32_t, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TitleSequenceMenuUtils_StartSequence(char* arg0)
{
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x42;
    char* result2 = InterfaceStrings_QTitleSequenceMenu();
    BSUIMessageData_SendUIStringMessage(result2, 0, arg0);
    etMemContextS = value1;
}
}   // namespace f4m_1412b5040

// @f4 0x1412b5090
// TMenuFactory<TitleSequenceMenu,&g_pTitleSequenceMenuNameA>::TMenuFactory<TitleSequenceMenu,&g_pTitleSequenceMenuNameA>   tmenufactory.h:39
namespace f4m_1412b50a0 {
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

// Registers the TitleSequenceMenu creator with the UI, creating the UI on first use.  src: STRING "TitleSequenceMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "TitleSequenceMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_1412b50a0

// @f4 0x1412b5100
// TitleSequenceMenu::`scalar deleting destructor'
namespace f4m_1412b5110 {
// Scaleform memory heap: only its Free slot (vtable +0x60) is used here
struct ScaleformMemoryHeapVtbl {
    void* unk00[12];
    void (*Free)(void* heap, void* memory);
};
struct ScaleformMemoryHeap {
    ScaleformMemoryHeapVtbl* vtbl;
};
// Scaleform::Memory::pGlobalHeap
extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// TitleSequenceMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct TitleSequenceMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of TitleSequenceMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const DAT_142d8c698[];
extern const void* const DAT_142d8c748[];
// GameMenuBase destructor
void GameMenuBase_dtor(TitleSequenceMenu* menu);

// src: RTTI: scalar deleting destructor of TitleSequenceMenu (vtable slot 0)
TitleSequenceMenu* TitleSequenceMenu_ScalarDeletingDestructor(TitleSequenceMenu* menu, uint32_t flags)
{
    menu->vtable = DAT_142d8c698;
    menu->inputEventUserVtable = DAT_142d8c748;
    GameMenuBase_dtor(menu);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, menu);
    }
    return menu;
}
}   // namespace f4m_1412b5110

// @f4 0x142acf280
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142acf290 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142acf290()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142acf290

// @f4 0x142acf2d0
// `dynamic initializer for 'g_TitleSequenceMenuFactory''   titlesequencemenu.cpp:16
namespace f4m_142acf2e0 {
// dynamic initializer for 'g_TitleSequenceMenuFactory'  // src: PDB 1.10.155

extern const char g_pTitleSequenceMenuNameA_f[];     // g_pTitleSequenceMenuNameA  // src: STRING "TitleSequenceMenu"
extern void* DAT_1458d0898;            // the shared UI instance (pinstanceS)
extern unsigned char DAT_145a66dd0[];  // static buffer backing the UI instance

// TMenuFactory<TitleSequenceMenu>::CreateMenu  // src: PDB 1.10.155
void* TMenuFactory_CreateMenu(const void* message);

// UI::UI, constructed in place in its static buffer  // src: PDB 1.10.155
void* UI_ctor(void* instanceBuffer);

// UI::RegisterMenu  // src: PDB 1.10.155
typedef void* (*CreateMenuFn)(const void*);
void UI_RegisterMenu(void* ui, const char* menuName, CreateMenuFn factory, void* reserved);

void init_g_TitleSequenceMenuFactory()
{
    void* ui = DAT_1458d0898;
    if (ui == NULL) {
        ui = UI_ctor(DAT_145a66dd0);
        DAT_1458d0898 = ui;
    }
    UI_RegisterMenu(ui, g_pTitleSequenceMenuNameA_f, TMenuFactory_CreateMenu, NULL);
}
}   // namespace f4m_142acf2e0
