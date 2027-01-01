// The inline functions and templates of headers that the original's compiler wrote out for MovementControllerNPCSetDescriptions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingStreamWrite;

#include <new>
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bspathingstreamsimplebuffer.h"
#include "bspathfinding/movementagentactoravoider.h"
#include "bspathfinding/movementagentactorstate.h"
#include "bspathfinding/movementagentpathfollowerstandard.h"
#include "bspathfinding/movementcontrollerdescription.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/movement/movementcontrollernpcsetdescriptions.h"
#include "game/ai/movement/movementhandleragentsprintactiontrigger.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template MovementControllerActiveSetDescription::Description::Description(BSFixedString const &, BSFixedString const &, char const (&)[4]);
template BSPathingStreamSimpleBufferWrite::BSPathingStreamSimpleBufferWrite(char (&)[8]);
template MovementControllerActiveSetDescription::Description::Description(BSFixedString const &, BSFixedString const &, char const (&)[8]);
template BSPathingStreamSimpleBufferWrite::BSPathingStreamSimpleBufferWrite(char (&)[256]);
template MovementControllerActiveSetDescription::Description::Description(BSFixedString const &, BSFixedString const &, char const (&)[256]);
template void MovementControllerActiveSetDescription::AddAgent<4>(BSFixedString const &, BSFixedString const &, char const (&)[4]);
template void MovementControllerActiveSetDescription::AddAgent<8>(BSFixedString const &, BSFixedString const &, char const (&)[8]);
template void MovementControllerActiveSetDescription::AddArbiter<4>(BSFixedString const &, BSFixedString const &, char const (&)[4]);
template void MovementControllerActiveSetDescription::AddArbiter<256>(BSFixedString const &, BSFixedString const &, char const (&)[256]);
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
template bool BSPathingStreamWrite::WriteEnum<MovementAgentPathFollowerStandard::CANNED_TURN_STATE>(MovementAgentPathFollowerStandard::CANNED_TURN_STATE);
template bool BSPathingStreamWrite::WriteEnum<MovementAgentActorState::FACE_TARGET_PRIORITY>(MovementAgentActorState::FACE_TARGET_PRIORITY);
template bool BSPathingStreamWrite::WriteEnum<MovementHandlerAgentSprintActionTrigger::SPRINT_AGENT_STATE>(MovementHandlerAgentSprintActionTrigger::SPRINT_AGENT_STATE);
template bool BSPathingStreamWrite::WriteEnum<MovementAgentActorAvoider::STATE>(MovementAgentActorAvoider::STATE);
template MovementControllerActiveSetDescription::Description && std::move<MovementControllerActiveSetDescription::Description &>(MovementControllerActiveSetDescription::Description &);
template BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256>>::BSTArray();
template BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024>>::BSTArray();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::BSTArray();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<256>>::BSTArray();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::BSTArray();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::BSTArray();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<64>>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<256> *);
template BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForDirectControlActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForMotionDrivenActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForMotionDrivenFlightLowActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForMotionDrivenLandLowActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForNodeFollowingActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForPlannerDirectControlActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<ActiveSetForStaticPathDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<LoadedSetForHighActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<LoadedSetForHighActorWithFlightDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<LoadedSetForLowActorDescription>::BSTSingletonExplicit();
template BSTSingletonExplicit<LoadedSetForLowActorWithFlightDescription>::BSTSingletonExplicit();
template BSTSmallArray<MovementControllerActiveSetDescription::Description, 8>::BSTSmallArray();
template BSTSmallArray<MovementControllerActiveSetDescription::Description, 32>::BSTSmallArray();
template BSTSmallArray<BSFixedString, 2>::BSTSmallArray();
template BSTSmallArray<BSFixedString, 3>::BSTSmallArray();
template BSTSmallArray<BSFixedString, 5>::BSTSmallArray();
template BSTSmallArray<BSFixedString, 8>::BSTSmallArray();
template BSTSmallArray<BSFixedString, 32>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<256>::BSTSmallArrayHeapAllocator();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::~BSTArray();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::~BSTArray();
template BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>::~BSTArrayAllocatorFunctor();
template BSFixedString const & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<16>>::operator[](unsigned int) const;
template BSFixedString const & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<24>>::operator[](unsigned int) const;
template BSFixedString const & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32>>::operator[](unsigned int) const;
template BSFixedString const & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<40>>::operator[](unsigned int) const;
template unsigned int BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256>>::Add(MovementControllerActiveSetDescription::Description &&);
template unsigned int BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024>>::Add(MovementControllerActiveSetDescription::Description &&);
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
template struct Emit<bool (*)(BSPathingStreamWrite &, const BSFixedString &), &BSPathingStream::Trait<BSFixedString>::Write>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const MovementControllerActiveSetDescription::Description & a0) { ::new (p) MovementControllerActiveSetDescription::Description(a0); }
#pragma inline_depth()
