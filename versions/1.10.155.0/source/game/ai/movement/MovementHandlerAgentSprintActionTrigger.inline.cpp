// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentSprintActionTrigger.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMovementSetSprinting;
class __declspec(dllexport) IMovementQueryPathFollowing;
struct __declspec(dllexport) IMovementState;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/movement/movementhandleragentsprintactiontrigger.h"

template IMovementQueryPathFollowing * IMovementControllerRegisterInterface::GetInterface<IMovementQueryPathFollowing>();
template bool BSPathingStreamRead::ReadEnum<MovementHandlerAgentSprintActionTrigger::SPRINT_AGENT_STATE>(MovementHandlerAgentSprintActionTrigger::SPRINT_AGENT_STATE &);
template AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>::Destroy(MovementAgent const *) const;
