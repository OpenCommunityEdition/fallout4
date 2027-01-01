// The inline functions and templates of headers that the original's compiler wrote out for GenericMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PipboyOpeningSequenceMenu;
namespace Scaleform { class __declspec(dllexport) String; }
class __declspec(dllexport) ConsoleLog;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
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

template struct Emit<void (Script::*)(TESQuest *), &Script::SetParentQuest>;
