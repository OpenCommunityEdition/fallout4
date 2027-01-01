// The inline functions and templates of headers that the original's compiler wrote out for CombatPathingPolicy.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingAvoidNode;
class __declspec(dllexport) CombatPathBuilderStandard;
class __declspec(dllexport) CombatPathingSearchPolicy;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequest.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(CombatPathingRequest *);
