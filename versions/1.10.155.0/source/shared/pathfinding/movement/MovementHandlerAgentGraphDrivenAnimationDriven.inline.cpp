// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentGraphDrivenAnimationDriven.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) IMovementState;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/movement/movementhandleragentgraphdrivenanimationdriven.h"

template bool BSPathingStreamRead::ReadEnum<MovementHandlerAgentGraphDrivenAnimationDriven::StateData::TRANSITION_STATE>(MovementHandlerAgentGraphDrivenAnimationDriven::StateData::TRANSITION_STATE &);
template bool BSPathingStreamWrite::WriteEnum<MovementHandlerAgentGraphDrivenAnimationDriven::StateData::TRANSITION_STATE>(MovementHandlerAgentGraphDrivenAnimationDriven::StateData::TRANSITION_STATE);
template AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentGraphDrivenAnimationDriven>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentGraphDrivenAnimationDriven>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>::Destroy(MovementAgent const *) const;
