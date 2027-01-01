// The inline functions and templates of headers that the original's compiler wrote out for TitleSequenceMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }

#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "game/interface/menus/titlesequencemenu.h"
#include "scaleform/gfx/gfx_player.h"

template TMenuFactory<TitleSequenceMenu, g_pTitleSequenceMenuNameA>::TMenuFactory(void (*)());
template IMenu * TMenuFactory<TitleSequenceMenu, g_pTitleSequenceMenuNameA>::CreateMenu(UIMessage const &);
