#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x1412afa10
// SafeZoneMenu::SafeZoneMenu   safezonemenu.cpp:17
namespace f4m_1412afa20 {
extern "C" void GameMenuBase_ctor(void* self);
extern "C" void BSScaleformManager_LoadMovie(void* a, void* b, void* c, const char* d, void* e, int f, float g);
extern "C" void* DAT_142d8beb8;
extern "C" void* DAT_142d8bf68;
extern "C" void* DAT_1458de410;
extern "C" char DAT_142c4bb83;

struct SafeZoneMenu_1412afa20 {
    void* vtable;
    uint8_t unk08[8];
    void* vtable10;
    uint8_t unk18[0x28];
    uint8_t unk40[0x24];
    uint8_t unk64;
};

extern "C" SafeZoneMenu_1412afa20* SafeZoneMenu_ctor(SafeZoneMenu_1412afa20* self)
{
    GameMenuBase_ctor(self);
    self->vtable = &DAT_142d8beb8;
    self->vtable10 = &DAT_142d8bf68;
    BSScaleformManager_LoadMovie(DAT_1458de410, self, &self->unk40, "SafeZone", &DAT_142c4bb83, 1, 0.0f);
    self->unk64 = 0x12;
    return self;
}
}   // namespace f4m_1412afa20

// @f4 0x1412afa80
// TMenuFactory<SafeZoneMenu,&g_pSafeZoneMenuNameA>::TMenuFactory<SafeZoneMenu,&g_pSafeZoneMenuNameA>   tmenufactory.h:39
namespace f4m_1412afa90 {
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

// Registers the SafeZoneMenu creator with the UI, creating the UI on first use.  src: STRING "SafeZoneMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "SafeZoneMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_1412afa90

// @f4 0x142ace9c0
// `dynamic initializer for 'g_SafeZoneMenuFactory''   safezonemenu.cpp:14
namespace f4m_142ace9d0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_SafeZoneMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "SafeZoneMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142ace9d0
