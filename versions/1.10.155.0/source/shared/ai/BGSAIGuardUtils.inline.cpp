// The inline functions and templates of headers that the original's compiler wrote out for BGSAIGuardUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) DetectionLevels;
class __declspec(dllexport) DetectionState;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectiondefs.h"
#include "game/ai/detection/detectionstate.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<short (*)(short, short), &BSMAX>;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (ActorKnowledge::*)() const, &ActorKnowledge::QTarget>;
