#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x14126ab00
// CursorMenu::CursorMenu   cursormenu.cpp:28
namespace f4m_14126ab10 {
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

class Movie
{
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
    virtual void Slot13();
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
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void SetPause(int value);   // 0x158
};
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

struct Member_14126ab10
{
    Member_14126ab10() throw() : value(0) {}
    void BSGFxObject_make_unique_ptr(void* source) throw();
    void* value;
};

extern void* DAT_1458de410;
extern void* DAT_145a67210;
extern const char DAT_142d86a20[];
void BSScaleformManager_LoadMovie(void* manager, MenuBase_FUN_140b324e0*, Movie**, const char*, const char*, int, float);
void* InterfaceStrings_QCursorMenu() throw();
const char* BSFixedString_QString(void* string) throw();
void MenuCursor_RegisterCursor(void* object) throw();
void CursorMenu_RefreshInputContext(void* menu) throw();

class CursorMenu : public MenuBase_FUN_140b324e0 {
public:
    CursorMenu();
    virtual void RegisterFunctions();
    virtual void ProcessInput();

    Member_14126ab10 member;
};

CursorMenu::CursorMenu()
{
    const char* name = BSFixedString_QString(InterfaceStrings_QCursorMenu());
    const char* path = DAT_142d86a20;
    BSScaleformManager_LoadMovie(DAT_1458de410, this, &movie, name, path, 1, 0.0f);
    movie->SetPause(1);
    MenuCursor_RegisterCursor(DAT_145a67210);
    menuFlags |= 0x2800800;
    field64 = 0x14;
    CursorMenu_RefreshInputContext(this);
    member.BSGFxObject_make_unique_ptr(inheritedState);
}
}   // namespace f4m_14126ab10

// @f4 0x14126abe0
// CursorMenu::~CursorMenu   cursormenu.cpp:43
namespace f4m_14126abf0 {
void MenuCursor_UnregisterCursor(char*);
void GameMenuBase_dtor(char*);
extern char DAT_142d86928[];
extern char DAT_142d869d8[];
extern char* DAT_145a67210;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CursorMenu_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d86928;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d869d8;
    char* value1 = DAT_145a67210;
    if (value1 != 0) {
        MenuCursor_UnregisterCursor(value1);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0xE0));
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 1);
    }
    GameMenuBase_dtor(arg0);
}
}   // namespace f4m_14126abf0

// @f4 0x14126ac40
// CursorMenu::ProcessMessage   cursormenu.cpp:52
namespace f4m_14126ac50 {
// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString& operator=(const BSFixedString& other);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_PassOn = 2,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class BSString;

// A UI message's data of a string, a name and a value.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4 BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* data;               // +18
    BSFixedString fixedData;      // +20
    union {
        bool b;
        unsigned int u;
        void* p;
    } data2;                      // +28
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QCursorMenu();
}

// The game's input contexts.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
        kContext_Cursor = 4,   // src: reasoned
    };
}

// Maps input to user events.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// The HUD's colour kinds.  src: PC_PDB_2019 (enum name)
enum HUDColorTypes {
    kHUDColor_Cursor = 2,   // src: reasoned
};
// The default alpha of a HUD filter.  src: reasoned
extern const float DAT_142c48d60;

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes colorType, float alpha);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

// What a menu does.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MENU_FLAGS : unsigned int {
    kMenuFlag_CustomRendering = 1 << 15,
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x40];
    BSFixedString customRendererName;   // +48
    uint8_t pad50[8];
    unsigned int menuFlags;             // +58
    uint8_t pad5C[0x14];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name); layout src: reasoned (the shader targets at +70)
class GameMenuBase : public IMenu {
public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;   // +70
    uint8_t pad88[0x58];
};

// The mouse cursor menu.  src: PC_PDB_2019 (class name); layout src: reasoned
class CursorMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    // src: PC_PDB_2019 (bound names)
    void RefreshInputContext();
    void UpdateCustomRenderer(IUIMessageData* data);

public:
    BSGFxShaderFXTarget* pCursor_mc;   // +E0 (a unique_ptr in the game; a plain pointer here, this function never frees it)
};

// Handles a message to the cursor menu: opening or reopening it takes the custom renderer from the message, opening
// also colours the cursor for the HUD; closing removes its input contexts; an update refreshes them and the renderer.
// src: PC_PDB_2019 0x14126ac50
UI_MESSAGE_RESULTS CursorMenu::ProcessMessage(UIMessage& arMessage)
{
    if (arMessage.eType == kMessage_Show) {
        if (BSUIMessageData* data = static_cast<BSUIMessageData*>(arMessage.QData())) {
            unsigned int flags = data->data2.u;
            if (flags & 0x10000) {
                customRendererName = data->fixedData;
                if (flags & 0x8000) {
                    menuFlags |= kMenuFlag_CustomRendering;
                } else {
                    menuFlags &= ~kMenuFlag_CustomRendering;
                }
            }
        }
        pCursor_mc->CreateAndSetFiltersToHUD(kHUDColor_Cursor, DAT_142c48d60);
        shaderFXObjects.push_back(pCursor_mc);
    } else if (arMessage.eType == kMessage_Reshow) {
        if (BSUIMessageData* data = static_cast<BSUIMessageData*>(arMessage.QData())) {
            unsigned int flags = data->data2.u;
            if (flags & 0x10000) {
                customRendererName = data->fixedData;
                if (flags & 0x8000) {
                    menuFlags |= kMenuFlag_CustomRendering;
                } else {
                    menuFlags &= ~kMenuFlag_CustomRendering;
                }
            }
        }
    } else if (arMessage.eType == kMessage_Hide) {
        while (DAT_1459da210->PopInputContext(UserEvents::kContext_Cursor)) {
        }
    } else if (arMessage.eType == kMessage_Update && arMessage.Menu == InterfaceStrings::QCursorMenu()) {
        RefreshInputContext();
        UpdateCustomRenderer(arMessage.QData());
    } else {
        IMenu::ProcessMessage(arMessage);
    }
    return kMessageResult_PassOn;
}
}   // namespace f4m_14126ac50

// @f4 0x14126ae00
// CursorMenu::RefreshInputContext   cursormenu.cpp:84
namespace f4m_14126ae10 {
uint8_t ControlMap_PopInputContext(char*, uint32_t);
void BSFixedString_ctor(char*, const char*);
void atexit_f(char*);
uint8_t ControlMap_IsEventDefined(char*, char*);
void ControlMap_PushInputContext(char*, uint32_t);
extern char QCursor_2_destroy_CursorStr[];
extern char DAT_145a69010[];
extern char* DAT_1459da210;
extern uint32_t DAT_145a69018;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void CursorMenu_RefreshInputContext()
{
    for (;;) {
        char* value1 = DAT_1459da210;
        uint8_t result2 = ControlMap_PopInputContext(value1, 4);
        if (result2 == 0) {
            break;
        }
        continue;
    }
    uint32_t value3 = DAT_145a69018;
    if ((value3 & 1) == 0) {
        uint32_t value4 = value3 | 1;
        DAT_145a69018 = value4;
        BSFixedString_ctor(DAT_145a69010, "Cursor");
        atexit_f(QCursor_2_destroy_CursorStr);
    }
    char* value8 = DAT_1459da210;
    uint8_t result9 = ControlMap_IsEventDefined(value8, DAT_145a69010);
    if (result9 == 0) {
        char* value10 = DAT_1459da210;
        ControlMap_PushInputContext(value10, 4);
    }
}
}   // namespace f4m_14126ae10

// @f4 0x14126ae90
// CursorMenu::UpdateCustomRenderer   cursormenu.cpp:94
namespace f4m_14126aea0 {
uint64_t BSFixedString_op_assign(uint64_t, uint64_t);

void CursorMenu_UpdateCustomRenderer(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
        if (!((value151 & (1u << 16)) == 0)) {
            BSFixedString_op_assign((arg1 + 0x48), (arg2 + 0x20));
            if (!((value151 & (1u << 15)) == 0)) {
                *reinterpret_cast<uint32_t*>(arg1 + 0x58) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x58) | 0x8000);
            } else {
                *reinterpret_cast<uint32_t*>(arg1 + 0x58) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x58) & 0xffff7fffu);
            }
        }
    }
}
}   // namespace f4m_14126aea0

// @f4 0x14126aef0
// TMenuFactory<CursorMenu,&g_pCursorMenuNameA>::TMenuFactory<CursorMenu,&g_pCursorMenuNameA>   tmenufactory.h:39
namespace f4m_14126af00 {
extern unsigned char g_pCursorMenuNameA_f[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void TMenuFactory_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_ctor(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = UI_ctor(DAT_145a66dd0);
    }
    UI_RegisterMenu(DAT_1458d0898, g_pCursorMenuNameA_f, TMenuFactory_CreateMenu, object2);
    return object;
}
}   // namespace f4m_14126af00

// @f4 0x14126af60
// CursorMenu::`scalar deleting destructor'
namespace f4m_14126af70 {
// vftables of CursorMenu (src: RTTI): primary, and the one at +0x10.
extern const void* const DAT_142d86928[];
extern const void* const DAT_142d869d8[];

struct OwnedObject14126af70 {
    virtual void DeleteThis(uint32_t flags);
};

// The menu allocator; slot 12 frees a menu.
struct MenuAllocator14126af70 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* menu);
};
extern MenuAllocator14126af70* Scaleform_Memory_pGlobalHeap;
extern void* DAT_145a67210;
void MenuCursor_UnregisterCursor(void* object);

// Stand-in for CursorMenu.
struct CursorMenu14126af70 {
    const void* const* vftable;        // 00
    char pad08[8];
    const void* const* secondVftable;  // 10
    char pad18[0xc8];
    OwnedObject14126af70* cursor;      // E0

    CursorMenu14126af70* CursorMenu_scalar_deleting_destructor(uint32_t flags);
};
// IMenu destructor.
void GameMenuBase_dtor(CursorMenu14126af70* menu);

// src: RTTI - CursorMenu, virtual function slot 0: scalar deleting destructor.
CursorMenu14126af70* CursorMenu14126af70::CursorMenu_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142d86928;
    secondVftable = DAT_142d869d8;
    if (DAT_145a67210 != NULL)
    {
        MenuCursor_UnregisterCursor(DAT_145a67210);
    }
    if (cursor != NULL)
    {
        cursor->DeleteThis(1);
    }
    GameMenuBase_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_14126af70

// @f4 0x142ac7d70
// `dynamic initializer for 'g_CursorMenuFactory''   cursormenu.cpp:24
namespace f4m_142ac7d80 {
struct MenuRegistry;
struct MenuRegistryStorage;
struct CursorMenu;

extern MenuRegistry* DAT_1458d0898;
extern MenuRegistryStorage DAT_145a66dd0;

MenuRegistry* UI_ctor(MenuRegistryStorage* storage);
CursorMenu* TMenuFactory_CreateMenu();
void UI_RegisterMenu(MenuRegistry* registry, const char* name, CursorMenu* (*create)(), void* context);

void init_g_CursorMenuFactory()
{
    MenuRegistry* registry = DAT_1458d0898;
    if (!registry)
        DAT_1458d0898 = registry = UI_ctor(&DAT_145a66dd0);

    UI_RegisterMenu(registry, "CursorMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142ac7d80
