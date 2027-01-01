// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentSpeedPassThrough.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementhandleragentspeedpassthrough.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementHandlerAgentSpeedPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentSpeedPassThrough>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>::BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>();
template AutoRegisterCreator<MovementHandlerAgentSpeedPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementHandlerAgentSpeedPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentSpeedPassThrough>::~AutoRegisterMovementAgentCreator<MovementHandlerAgentSpeedPassThrough>();
template BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>::~BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>();
template void BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>::Destroy(MovementAgent const *) const;
