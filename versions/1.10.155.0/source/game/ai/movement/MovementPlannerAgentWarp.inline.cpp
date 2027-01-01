// The inline functions and templates of headers that the original's compiler wrote out for MovementPlannerAgentWarp.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "bspathfinding/movementagent.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/movement/movementplanneragentwarp.h"

template bool BSPathingStreamRead::ReadEnum<MovementPlannerAgentWarp::STATE>(MovementPlannerAgentWarp::STATE &);
template bool BSPathingStreamWrite::WriteEnum<MovementPlannerAgentWarp::STATE>(MovementPlannerAgentWarp::STATE);
template AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>();
template AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>::~AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>();
template BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::~BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>();
template BSVirtualPathingNode const & BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::operator[](unsigned int) const;
template MovementAgent * BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::Destroy(MovementAgent const *) const;
