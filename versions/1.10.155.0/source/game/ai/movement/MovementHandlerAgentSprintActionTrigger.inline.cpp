// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentSprintActionTrigger.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementagent.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/movement/movementhandleragentsprintactiontrigger.h"

template IMovementQueryPathFollowing * IMovementControllerRegisterInterface::GetInterface<IMovementQueryPathFollowing>();
template bool BSPathingStreamRead::ReadEnum<MovementHandlerAgentSprintActionTrigger::SPRINT_AGENT_STATE>(MovementHandlerAgentSprintActionTrigger::SPRINT_AGENT_STATE &);
template AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>::Destroy(MovementAgent const *) const;
