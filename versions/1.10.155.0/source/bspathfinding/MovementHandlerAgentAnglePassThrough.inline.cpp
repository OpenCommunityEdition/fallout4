// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentAnglePassThrough.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementhandleragentanglepassthrough.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementHandlerAgentAnglePassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentAnglePassThrough>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentAnglePassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentAnglePassThrough>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent>::Destroy(MovementAgent const *) const;
