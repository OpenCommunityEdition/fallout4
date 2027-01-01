// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentAngleGain.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementhandleragentanglegain.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementHandlerAgentAngleGain, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentAngleGain>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentAngleGain, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentAngleGain>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent>::Destroy(MovementAgent const *) const;
