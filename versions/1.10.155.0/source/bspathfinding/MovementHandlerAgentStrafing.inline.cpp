// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentStrafing.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementhandleragentstrafing.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementHandlerAgentStrafing, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentStrafing>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent>::BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent>();
template AutoRegisterCreator<MovementHandlerAgentStrafing, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementHandlerAgentStrafing, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentStrafing>::~AutoRegisterMovementAgentCreator<MovementHandlerAgentStrafing>();
template BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent>::~BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent>();
template void BSTDerivedCreator<MovementHandlerAgentStrafing, MovementAgent>::Destroy(MovementAgent const *) const;
