// The inline functions and templates of headers that the original's compiler wrote out for AimModelPlayerComponent.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) AimModel;

#include <new>
#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/aimmodel.h"
#include "game/ai/combat/aimmodelplayercomponent.h"
#include "game/ai/processlists.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template void BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::ConstructItems<AimModelPlayerComponent::ActorTarget const &>(unsigned int, unsigned int, AimModelPlayerComponent::ActorTarget const &);
template unsigned int FindFirstGreaterEqualSorted<AimModelPlayerComponent::ActorTarget, int (AimModelPlayerComponent::ActorTarget const &, AimModelPlayerComponent::ActorTarget const &), BSTSmallArrayHeapAllocator<96>, AimModelPlayerComponent::ActorTarget>(BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>> const &, AimModelPlayerComponent::ActorTarget const &, int (&)(AimModelPlayerComponent::ActorTarget const &, AimModelPlayerComponent::ActorTarget const &));
template unsigned int FindFirstGreaterEqualSorted<AimModelPlayerComponent::ActorTarget, int (AimModelPlayerComponent::ActorTarget const &, AimModelPlayerComponent::ActorTarget const &), BSTSmallArrayHeapAllocator<96>, AimModelPlayerComponent::ActorTarget>(BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>> const &, AimModelPlayerComponent::ActorTarget const &, int (&)(AimModelPlayerComponent::ActorTarget const &, AimModelPlayerComponent::ActorTarget const &), bool &);
template void ProcessLists::ForHighProcessArray<AimModelPlayerComponent::ActorTargetCollector>(AimModelPlayerComponent::ActorTargetCollector &) const;
template unsigned int SortedInsert<AimModelPlayerComponent::ActorTarget, int (AimModelPlayerComponent::ActorTarget const &, AimModelPlayerComponent::ActorTarget const &), BSTSmallArrayHeapAllocator<96>>(BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>> &, AimModelPlayerComponent::ActorTarget const &, int (&)(AimModelPlayerComponent::ActorTarget const &, AimModelPlayerComponent::ActorTarget const &));
template BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::BSTArray(unsigned int);
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<96> *);
template BSTSmallArray<AimModelPlayerComponent::ActorTarget, 4>::BSTSmallArray(unsigned int);
template BSTSmallArrayHeapAllocator<96>::BSTSmallArrayHeapAllocator();
template BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::~BSTArrayAllocatorFunctor();
template AimModelPlayerComponent::ActorTarget & BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::operator[](unsigned int);
template AimModelPlayerComponent::ActorTarget const & BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::operator[](unsigned int) const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<96>::Allocate(unsigned int, unsigned int);
template void BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::Clear(bool);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<96>::Deallocate();
template void BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::DestructItems(unsigned int, unsigned int);
template AimModelPlayerComponent::ActorTarget & BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::GetLast();
template bool BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::InitialReserve(unsigned int);
template bool BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::Insert(unsigned int, AimModelPlayerComponent::ActorTarget const &);
template bool BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::InsertUninitialized(unsigned int);
template struct Emit<BSTSmallArray<AimModelPlayerComponent::ActorTarget, 4> & (AimModelPlayerComponent::ActorTargetCollector::*)(), &AimModelPlayerComponent::ActorTargetCollector::QActors>;
template struct Emit<const NiPoint3A & (AimModelPlayerComponent::ActorTargetCollector::*)() const, &AimModelPlayerComponent::ActorTargetCollector::QAimingPos>;
template unsigned int BSTSmallArrayHeapAllocator<96>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<96>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<96>::QBuffer() const;
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<96>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<96>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::RemoveLast();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > & a0, float a1) { ::new (p) AimModelPlayerComponent::ActorTarget(a0, a1); }
#pragma inline_depth()
