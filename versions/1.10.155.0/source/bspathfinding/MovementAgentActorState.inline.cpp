// The inline functions and templates of headers that the original's compiler wrote out for MovementAgentActorState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMovementSetState;

#include "bscore/bscoremath.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementsetstate.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementagentactorstate.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmodifiers.h"
#include "bspathfinding/movementparameters.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template WeightedModifier<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>::WeightedModifier(BSTSmartPointer<MovementParameters, ::BSTSmartPointerIntrusiveRefCount> const &, float);
template WeightedModifier<NiPoint3>::WeightedModifier(NiPoint3A const &, float);
template bool BSPathingStreamRead::ReadEnum<MovementAgentActorState::FACE_TARGET_PRIORITY>(MovementAgentActorState::FACE_TARGET_PRIORITY &);
template bool BSPathingStreamRead::ReadEnum<MovementAgentActorState::STATE>(MovementAgentActorState::STATE &);
template bool BSPathingStreamWrite::WriteEnum<MovementAgentActorState::STATE>(MovementAgentActorState::STATE);
template AutoRegisterCreator<MovementAgentActorState, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorState, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementAgentActorState>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementAgentActorState, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementAgentActorState, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorState, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementAgentActorState>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementAgentActorState, MovementAgent>::~BSTDerivedCreator();
template WeightedModifier<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>> const & WeightedModifier<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>>::operator=(WeightedModifier<BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>> const &);
template MovementAgent * BSTDerivedCreator<MovementAgentActorState, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementAgentActorState, MovementAgent>::Destroy(MovementAgent const *) const;
