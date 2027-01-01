// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentDirectionPassThrough.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementhandleragentdirectionpassthrough.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectionPassThrough>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementHandlerAgentDirectionPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectionPassThrough>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementHandlerAgentDirectionPassThrough, MovementAgent>::Destroy(MovementAgent const *) const;
