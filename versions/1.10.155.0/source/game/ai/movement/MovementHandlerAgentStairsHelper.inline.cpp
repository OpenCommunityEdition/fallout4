// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentStairsHelper.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/movementagent.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/movement/movementhandleragentstairshelper.h"

template AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>::BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>();
template AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>::~AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>();
template BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>::~BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>();
template void BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>::Destroy(MovementAgent const *) const;
