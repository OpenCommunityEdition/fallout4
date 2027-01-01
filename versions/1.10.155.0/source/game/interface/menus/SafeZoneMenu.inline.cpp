// The inline functions and templates of headers that the original's compiler wrote out for SafeZoneMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) SafeZoneMenu;

#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "game/interface/menus/safezonemenu.h"

template TMenuFactory<SafeZoneMenu, g_pSafeZoneMenuNameA>::TMenuFactory(void (*)());
template IMenu * TMenuFactory<SafeZoneMenu, g_pSafeZoneMenuNameA>::CreateMenu(UIMessage const &);
