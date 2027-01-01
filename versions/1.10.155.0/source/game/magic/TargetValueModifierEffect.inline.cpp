// The inline functions and templates of headers that the original's compiler wrote out for TargetValueModifierEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BanishEffect;
class __declspec(dllexport) CalmEffect;
class __declspec(dllexport) DemoralizeEffect;
class __declspec(dllexport) FrenzyEffect;
class __declspec(dllexport) RallyEffect;
class __declspec(dllexport) TargetValueModifierEffect;
class __declspec(dllexport) TurnUndeadEffect;

#include "bsanimation/animationspeedinformation.h"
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
#include "game/ai/aiprocess.h"
#include "game/magic/targetvaluemodifiereffect.h"
#include "game/magic/targetvaluemodifiereffect.local.h"
#include "shared/misc/lipsynchanimdb.h"
#ifdef BETAVERSION
#include "game/ai/processlists.h"
#endif

#ifdef BETAVERSION
template void ProcessLists::ForHighProcessArray<FinishFrenzyFunctor>(FinishFrenzyFunctor &) const;
#endif
