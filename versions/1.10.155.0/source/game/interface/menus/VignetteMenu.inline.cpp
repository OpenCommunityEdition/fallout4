// The inline functions and templates of headers that the original's compiler wrote out for VignetteMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "game/interface/menus/vignettemenu.h"

template TMenuFactory<VignetteMenu, g_pVignetteMenuNameA>::TMenuFactory(void (*)());
template IMenu * TMenuFactory<VignetteMenu, g_pVignetteMenuNameA>::CreateMenu(UIMessage const &);
