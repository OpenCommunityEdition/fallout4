// The inline functions and templates of headers that the original's compiler wrote out for MovementTweenerAgentNodeFollower.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ITweenerNodeFollowerSetup;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/movement/itweenernodefollowersetup.h"
#include "game/ai/movement/movementtweeneragentnodefollower.h"

template AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>::Destroy(MovementAgent const *) const;

#ifdef BETAVERSION
template MovementAgent * BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>::Create() const;
#endif
