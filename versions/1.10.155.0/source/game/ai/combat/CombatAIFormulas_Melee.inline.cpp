// The inline functions and templates of headers that the original's compiler wrote out for CombatAIFormulas_Melee.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatState;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatthreatmap.h"
#ifdef BETAVERSION
#include "game/ai/aitimer.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template struct Emit<AITimeStamp (CombatState::*)(), &CombatState::GetLastIncapacitatedTimeStamp>;
#endif
