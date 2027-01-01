// The inline functions and templates of headers that the original's compiler wrote out for GenericMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PipboyOpeningSequenceMenu;
namespace Scaleform { class __declspec(dllexport) String; }
class __declspec(dllexport) ConsoleLog;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsmenu/imenu.h"
#include "bsmenu/tmenufactory.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/menus/consolelog.h"
#include "game/interface/menus/genericmenu.h"
#include "scaleform/kernel/sf_string.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesscript.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template TMenuFactory<GenericMenu, g_pGenericMenuNameA>::TMenuFactory(void (*)());
template TMenuFactory<PipboyOpeningSequenceMenu, g_pPipboyOpeningSequenceMenuNameA>::TMenuFactory(void (*)());
template IMenu * TMenuFactory<GenericMenu, g_pGenericMenuNameA>::CreateMenu(UIMessage const &);
template IMenu * TMenuFactory<PipboyOpeningSequenceMenu, g_pPipboyOpeningSequenceMenuNameA>::CreateMenu(UIMessage const &);
template struct Emit<void (Script::*)(TESQuest *), &Script::SetParentQuest>;
