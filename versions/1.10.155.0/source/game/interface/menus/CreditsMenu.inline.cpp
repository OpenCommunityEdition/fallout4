// The inline functions and templates of headers that the original's compiler wrote out for CreditsMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "game/interface/menus/creditsmenu.h"

template TMenuFactory<CreditsMenu, g_pCreditsMenuNameA>::TMenuFactory(void (*)());
template IMenu * TMenuFactory<CreditsMenu, g_pCreditsMenuNameA>::CreateMenu(UIMessage const &);
