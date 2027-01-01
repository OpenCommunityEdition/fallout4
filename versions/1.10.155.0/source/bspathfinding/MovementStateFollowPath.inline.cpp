// The inline functions and templates of headers that the original's compiler wrote out for MovementStateFollowPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementstatefollowpath.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementStateFollowPath, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementStateFollowPath, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementStateFollowPath>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementStateFollowPath, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementStateFollowPath, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementStateFollowPath, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementStateFollowPath>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementStateFollowPath, MovementAgent>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementStateFollowPath, MovementAgent>::Destroy(MovementAgent const *) const;
