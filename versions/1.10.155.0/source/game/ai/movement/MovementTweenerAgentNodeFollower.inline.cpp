// The inline functions and templates of headers that the original's compiler wrote out for MovementTweenerAgentNodeFollower.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/movementagent.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/movement/movementtweeneragentnodefollower.h"

template AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>::BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>();
template AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>::~AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>();
template BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>::~BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>();
template void BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>::Destroy(MovementAgent const *) const;

#ifdef BETAVERSION
template MovementAgent * BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>::Create() const;
#endif
