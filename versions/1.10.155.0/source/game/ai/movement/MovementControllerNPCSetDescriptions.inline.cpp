// The inline functions and templates of headers that the original's compiler wrote out for MovementControllerNPCSetDescriptions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingStreamWrite;

#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/movementagentactoravoider.h"
#include "bspathfinding/movementagentactorstate.h"
#include "bspathfinding/movementcontrollerdescription.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/movement/movementcontrollernpcsetdescriptions.h"
#include "game/ai/movement/movementhandleragentsprintactiontrigger.h"

template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::ConstructItems<BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::ConstructItems<BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::ConstructItems<BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::ConstructItems<BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::ConstructItems<BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &);
template bool BSPathingStreamWrite::Write<BSTSmallArray<BSFixedString, 1>>(BSTSmallArray<BSFixedString, 1> const &);
template bool BSPathingStreamWrite::Write<BSTSmallArray<BSFixedString, 2>>(BSTSmallArray<BSFixedString, 2> const &);
template bool BSPathingStreamWrite::Write<BSTSmallArray<BSFixedString, 3>>(BSTSmallArray<BSFixedString, 3> const &);
template bool BSPathingStreamWrite::Write<BSTSmallArray<BSFixedString, 4>>(BSTSmallArray<BSFixedString, 4> const &);
template bool BSPathingStreamWrite::Write<BSTSmallArray<BSFixedString, 5>>(BSTSmallArray<BSFixedString, 5> const &);
template bool BSPathingStreamWrite::WriteEnum<MovementAgentActorState::FACE_TARGET_PRIORITY>(MovementAgentActorState::FACE_TARGET_PRIORITY);
template bool BSPathingStreamWrite::WriteEnum<MovementHandlerAgentSprintActionTrigger::SPRINT_AGENT_STATE>(MovementHandlerAgentSprintActionTrigger::SPRINT_AGENT_STATE);
template bool BSPathingStreamWrite::WriteEnum<MovementAgentActorAvoider::STATE>(MovementAgentActorAvoider::STATE);
template MovementControllerActiveSetDescription::Description && std::move<MovementControllerActiveSetDescription::Description &>(MovementControllerActiveSetDescription::Description &);
template BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256>>::BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256>>();
template BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024>>::BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024>>();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<256> *);
template BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription>::BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription>();
template BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription>::BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription>();
template BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription>::BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription>();
template BSTSingletonExplicit<ActiveSetForDirectControlActorDescription>::BSTSingletonExplicit<ActiveSetForDirectControlActorDescription>();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription>::BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription>();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription>::BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription>();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription>::BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription>();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription>::BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription>();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription>::BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription>();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription>::BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription>();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription>::BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription>();
template BSTSingletonExplicit<ActiveSetForMotionDrivenActorDescription>::BSTSingletonExplicit<ActiveSetForMotionDrivenActorDescription>();
template BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription>::BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription>();
template BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription>::BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription>();
template BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription>::BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription>();
template BSTSingletonExplicit<ActiveSetForMotionDrivenFlightLowActorDescription>::BSTSingletonExplicit<ActiveSetForMotionDrivenFlightLowActorDescription>();
template BSTSingletonExplicit<ActiveSetForMotionDrivenLandLowActorDescription>::BSTSingletonExplicit<ActiveSetForMotionDrivenLandLowActorDescription>();
template BSTSingletonExplicit<ActiveSetForNodeFollowingActorDescription>::BSTSingletonExplicit<ActiveSetForNodeFollowingActorDescription>();
template BSTSingletonExplicit<ActiveSetForPlannerDirectControlActorDescription>::BSTSingletonExplicit<ActiveSetForPlannerDirectControlActorDescription>();
template BSTSingletonExplicit<ActiveSetForStaticPathDescription>::BSTSingletonExplicit<ActiveSetForStaticPathDescription>();
template BSTSingletonExplicit<LoadedSetForHighActorDescription>::BSTSingletonExplicit<LoadedSetForHighActorDescription>();
template BSTSingletonExplicit<LoadedSetForHighActorWithFlightDescription>::BSTSingletonExplicit<LoadedSetForHighActorWithFlightDescription>();
template BSTSingletonExplicit<LoadedSetForLowActorDescription>::BSTSingletonExplicit<LoadedSetForLowActorDescription>();
template BSTSingletonExplicit<LoadedSetForLowActorWithFlightDescription>::BSTSingletonExplicit<LoadedSetForLowActorWithFlightDescription>();
template BSTSmallArray<MovementControllerActiveSetDescription::Description, 8>::BSTSmallArray<MovementControllerActiveSetDescription::Description, 8>();
template BSTSmallArray<MovementControllerActiveSetDescription::Description, 32>::BSTSmallArray<MovementControllerActiveSetDescription::Description, 32>();
template BSTSmallArray<BSFixedString, 2>::BSTSmallArray<BSFixedString, 2>();
template BSTSmallArray<BSFixedString, 3>::BSTSmallArray<BSFixedString, 3>();
template BSTSmallArray<BSFixedString, 5>::BSTSmallArray<BSFixedString, 5>();
template BSTSmallArray<BSFixedString, 8>::BSTSmallArray<BSFixedString, 8>();
template BSTSmallArray<BSFixedString, 32>::BSTSmallArray<BSFixedString, 32>();
template BSTSmallArrayHeapAllocator<256>::BSTSmallArrayHeapAllocator<256>();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::~BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::~BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::~BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>::~BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>();
template BSFixedString const & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int) const;
template BSFixedString const & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::operator[](unsigned int) const;
template BSFixedString const & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>::operator[](unsigned int) const;
template BSFixedString const & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::operator[](unsigned int) const;
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::Add(BSFixedString const &);
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::Add(BSFixedString const &);
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::Add(BSFixedString const &);
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::Add(BSFixedString const &);
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::Add(BSFixedString const &);
template unsigned int BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256>>::AddUninitialized();
template unsigned int BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024>>::AddUninitialized();
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::AddUninitialized();
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::AddUninitialized();
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::AddUninitialized();
template unsigned int BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<256>::Allocate(unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::Clear(bool);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::Clear(bool);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::Clear(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>::Deallocate() const;
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTSmallArrayHeapAllocator<256>::QAllocSize() const;
template void const * BSTSmallArrayHeapAllocator<40>::QBuffer() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<256>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template bool BSPathingStream::Trait<BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>>::Write(BSPathingStreamWrite &, BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>> const &);
template bool BSPathingStream::Trait<BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>>::Write(BSPathingStreamWrite &, BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>> const &);
template bool BSPathingStream::Trait<BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>>::Write(BSPathingStreamWrite &, BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>> const &);
template bool BSPathingStream::Trait<BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>>::Write(BSPathingStreamWrite &, BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>> const &);
template bool BSPathingStream::Trait<BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>>::Write(BSPathingStreamWrite &, BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>> const &);
template bool BSPathingStream::Trait<BSTSmallArray<BSFixedString, 1>>::Write(BSPathingStreamWrite &, BSTSmallArray<BSFixedString, 1> const &);
template bool BSPathingStream::Trait<BSTSmallArray<BSFixedString, 2>>::Write(BSPathingStreamWrite &, BSTSmallArray<BSFixedString, 2> const &);
template bool BSPathingStream::Trait<BSTSmallArray<BSFixedString, 3>>::Write(BSPathingStreamWrite &, BSTSmallArray<BSFixedString, 3> const &);
template bool BSPathingStream::Trait<BSTSmallArray<BSFixedString, 4>>::Write(BSPathingStreamWrite &, BSTSmallArray<BSFixedString, 4> const &);
template bool BSPathingStream::Trait<BSTSmallArray<BSFixedString, 5>>::Write(BSPathingStreamWrite &, BSTSmallArray<BSFixedString, 5> const &);
