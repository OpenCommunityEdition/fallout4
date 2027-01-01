// The inline functions and templates of headers that the original's compiler wrote out for MovementTweenerAgentFixedDelta.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementtweeneragentfixeddelta.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementTweenerAgentFixedDelta, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator<MovementTweenerAgentFixedDelta, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementTweenerAgentFixedDelta>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementTweenerAgentFixedDelta, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementTweenerAgentFixedDelta, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementTweenerAgentFixedDelta>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>::~BSTDerivedCreator();
template MovementAgent * BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>::Destroy(MovementAgent const *) const;
