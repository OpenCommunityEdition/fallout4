#include "f4_common.h"


// @f4 0x141263310
// ConsoleNativeUIMenu::ConsoleNativeUIMenu   consolenativeuimenu.cpp:22
namespace f4m_141263320 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x40];
	unsigned int u58;
	char pad5c[0x84];
	unsigned char ue0;
};

extern void* DAT_142d861b8[];
extern void* DAT_142d86268[];
void GameMenuBase_ctor();

Object* ConsoleNativeUIMenu_ctor(Object* apThis)
{
	GameMenuBase_ctor();
	apThis->u58 = apThis->u58 | 1;
	apThis->ue0 = 0;
	apThis->pVtable = DAT_142d861b8;
	apThis->pVtable10 = DAT_142d86268;
	return apThis;
}
}   // namespace f4m_141263320

// @f4 0x141263350
// ConsoleNativeUIMenu::ProcessMessage   consolenativeuimenu.cpp:31
namespace f4m_141263360 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ConsoleNativeUIMenu_ProcessMessage(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x10));
    if (value1 == 5) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0xE0));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(arg1);
            char* result4 = (*reinterpret_cast<char* (***)(char*)>(arg1))[2](arg1);
            char* value5 = *reinterpret_cast<char**>((result4 + 0x18));
            uint32_t value6 = *reinterpret_cast<uint32_t*>(value5);
            if (value6 == 6) {
                uint32_t value7 = *reinterpret_cast<uint32_t*>((value5 + 0x8));
                if (value7 == 0x10) {
                    *reinterpret_cast<uint8_t*>((arg0 + 0xE0)) = 1;
                    return 2;
                }
                return 0;
            }
        }
    }
    return 0;
}
}   // namespace f4m_141263360

// @f4 0x1412633a0
// TMenuFactory<ConsoleNativeUIMenu,&g_pConsoleNativeUIMenuNameA>::TMenuFactory<ConsoleNativeUIMenu,&g_pConsoleNativeUIMenuNameA>   tmenufactory.h:39
namespace f4m_1412633b0 {
extern char DAT_145a66dd0;
extern void* DAT_1458d0898;

void* UI_ctor(void* arg);
void UI_RegisterMenu(void* registry, const char* name, void* callback, void* userData);
void TMenuFactory_CreateMenu();

struct Registrar_FUN_1412633b0 { void* pad; };

Registrar_FUN_1412633b0* TMenuFactory_ctor(Registrar_FUN_1412633b0* self, void* userData)
{
    void* registry = DAT_1458d0898;
    if (!registry)
    {
        registry = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = registry;
    }
    UI_RegisterMenu(registry, "ConsoleNativeUIMenu", (void*)&TMenuFactory_CreateMenu, userData);
    return self;
}
}   // namespace f4m_1412633b0

// @f4 0x141263430
// ConsoleNativeUIMenu::`scalar deleting destructor'
namespace f4m_141263440 {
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

// ConsoleNativeUIMenu: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct ConsoleNativeUIMenu {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of ConsoleNativeUIMenu and of its BSInputEventUser subobject (src: RTTI)
extern const void* const DAT_142d861b8[];
extern const void* const DAT_142d86268[];
// GameMenuBase destructor
void GameMenuBase_dtor(ConsoleNativeUIMenu* menu);

// src: RTTI: scalar deleting destructor of ConsoleNativeUIMenu (vtable slot 0)
ConsoleNativeUIMenu* ConsoleNativeUIMenu_ScalarDeletingDestructor(ConsoleNativeUIMenu* menu, uint32_t flags)
{
    menu->vtable = DAT_142d861b8;
    menu->inputEventUserVtable = DAT_142d86268;
    GameMenuBase_dtor(menu);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, menu);
    }
    return menu;
}
}   // namespace f4m_141263440

// @f4 0x142ac7750
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142ac7760 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac7760()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ac7760

// @f4 0x142ac77a0
// `dynamic initializer for 'g_ConsoleNativeUIMenuFactory''   consolenativeuimenu.cpp:17
namespace f4m_142ac77b0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_ConsoleNativeUIMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "ConsoleNativeUIMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142ac77b0
