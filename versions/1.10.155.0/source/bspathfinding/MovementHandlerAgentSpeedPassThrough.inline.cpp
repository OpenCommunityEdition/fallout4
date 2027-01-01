// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentSpeedPassThrough.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementhandleragentspeedpassthrough.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementHandlerAgentSpeedPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentSpeedPassThrough>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentSpeedPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentSpeedPassThrough>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>::Destroy(MovementAgent const *) const;
