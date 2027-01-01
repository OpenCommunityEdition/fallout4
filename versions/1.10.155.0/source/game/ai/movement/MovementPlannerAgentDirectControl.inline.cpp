// The inline functions and templates of headers that the original's compiler wrote out for MovementPlannerAgentDirectControl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMovementQueryState;
class __declspec(dllexport) MovementVector;
struct __declspec(dllexport) BSPathingFaceTarget;

#include "bscore/bscoremath.h"
#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/imovementquerystate.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmodifiers.h"
#include "bspathfinding/movementtypes.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/movement/movementplanneragentdirectcontrol.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>::BSTDerivedCreator();
template WeightedModifier<MovementVector>::WeightedModifier(MovementVector const &, float);
template WeightedModifier<NiPoint3>::WeightedModifier(NiPoint3 const &, float);
template AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>::~BSTDerivedCreator();
template WeightedModifier<MovementVector> const & WeightedModifier<MovementVector>::operator=(WeightedModifier<MovementVector> const &);
template WeightedModifier<NiPoint3> const & WeightedModifier<NiPoint3>::operator=(WeightedModifier<NiPoint3> const &);
template MovementAgent * BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>::Destroy(MovementAgent const *) const;
