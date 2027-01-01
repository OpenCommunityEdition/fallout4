#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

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
