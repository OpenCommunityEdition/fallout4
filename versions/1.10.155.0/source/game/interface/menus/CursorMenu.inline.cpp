// The inline functions and templates of headers that the original's compiler wrote out for CursorMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "game/interface/menus/cursormenu.h"

template TMenuFactory<CursorMenu, g_pCursorMenuNameA>::TMenuFactory(void (*)());
template IMenu * TMenuFactory<CursorMenu, g_pCursorMenuNameA>::CreateMenu(UIMessage const &);
