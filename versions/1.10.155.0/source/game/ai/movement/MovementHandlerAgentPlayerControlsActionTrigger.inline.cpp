// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentPlayerControlsActionTrigger.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/movementagent.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/movement/movementhandleragentplayercontrolsactiontrigger.h"

template AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>::BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>();
template AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>::~AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>();
template BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>::~BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>();
template void BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>::Destroy(MovementAgent const *) const;
