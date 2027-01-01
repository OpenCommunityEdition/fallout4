// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentStandard.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementquerydeltas.h"
#include "bspathfinding/imovementquerypathingstate.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementhandleragentstandard.h"
#include "bspathfinding/velocityobstacle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template IMovementQueryDeltas * IMovementControllerRegisterInterface::GetInterface<IMovementQueryDeltas>();
template IMovementQueryPathingState * IMovementControllerRegisterInterface::GetInterface<IMovementQueryPathingState>();
template bool BSPathingStreamRead::ReadEnum<MovementHandlerAgentStandard::STATE>(MovementHandlerAgentStandard::STATE &);
template bool BSPathingStreamWrite::WriteEnum<MovementHandlerAgentStandard::STATE>(MovementHandlerAgentStandard::STATE);
template AutoRegisterCreator<MovementHandlerAgentStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator<MovementHandlerAgentStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentStandard>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementHandlerAgentStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentStandard>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent>::~BSTDerivedCreator();
template MovementAgent * BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent>::Destroy(MovementAgent const *) const;
