// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentStairsHelper.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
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
#include "game/ai/movement/movementhandleragentstairshelper.h"

template AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>::Destroy(MovementAgent const *) const;
