// The inline functions and templates of headers that the original's compiler wrote out for ConsoleNativeUIMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ConsoleNativeUIMenu;

#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "game/interface/menus/consolenativeuimenu.h"

template TMenuFactory<ConsoleNativeUIMenu, g_pConsoleNativeUIMenuNameA>::TMenuFactory(void (*)());
template IMenu * TMenuFactory<ConsoleNativeUIMenu, g_pConsoleNativeUIMenuNameA>::CreateMenu(UIMessage const &);
