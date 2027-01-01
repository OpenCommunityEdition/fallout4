// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentGraphDrivenAnimationDriven.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/movementagent.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/movement/movementhandleragentgraphdrivenanimationdriven.h"

template bool BSPathingStreamRead::ReadEnum<MovementHandlerAgentGraphDrivenAnimationDriven::StateData::TRANSITION_STATE>(MovementHandlerAgentGraphDrivenAnimationDriven::StateData::TRANSITION_STATE &);
template bool BSPathingStreamWrite::WriteEnum<MovementHandlerAgentGraphDrivenAnimationDriven::StateData::TRANSITION_STATE>(MovementHandlerAgentGraphDrivenAnimationDriven::StateData::TRANSITION_STATE);
template AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentGraphDrivenAnimationDriven>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentGraphDrivenAnimationDriven>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>::Destroy(MovementAgent const *) const;
