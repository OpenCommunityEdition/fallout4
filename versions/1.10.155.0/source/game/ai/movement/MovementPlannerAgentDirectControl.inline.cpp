// The inline functions and templates of headers that the original's compiler wrote out for MovementPlannerAgentDirectControl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSPathingFaceTarget;
class __declspec(dllexport) MovementVector;

#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementtypes.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/movement/movementplanneragentdirectcontrol.h"

template AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>::BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>();
template AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>::~AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>();
template BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>::~BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>();
template MovementAgent * BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>::Destroy(MovementAgent const *) const;
