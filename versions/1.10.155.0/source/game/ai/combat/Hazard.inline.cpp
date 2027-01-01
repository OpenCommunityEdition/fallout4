// The inline functions and templates of headers that the original's compiler wrote out for Hazard.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSHazard;
class __declspec(dllexport) Hazard;

#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actor.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/combat/hazard.local.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/objects/bgshazard.h"
#ifdef BETAVERSION
#include "game/ai/processlists.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template void BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &>(unsigned int, unsigned int, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int Find<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, Hazard *>, BSTArrayHeapAllocator, Hazard *>(BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, Hazard *const &, unsigned int, ArrayEqualFunctor<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, Hazard *> const &);
template unsigned int Find<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &, unsigned int, ArrayEqualFunctor<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> const &);
template unsigned int Find<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator, Hazard *>(BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, Hazard *const &);
template BSContainer::ForEachResult BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ForEach<CheckHazardLimitVisitor>(CheckHazardLimitVisitor &);
template void Hazard::Manager::ForEach<CheckHazardLimitVisitor>(CheckHazardLimitVisitor &);
template BSContainer::ForEachResult BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ForEach<RadiusCheckVisitor>(RadiusCheckVisitor &);
template void Hazard::Manager::ForEach<RadiusCheckVisitor>(RadiusCheckVisitor &);
template bool IsInArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &, ArrayEqualFunctor<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> const &);
template bool IsInArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &);
template bool BGSLoadGameBuffer::LoadFormID<BGSHazard>(BGSHazard *&);
template BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::BSTArrayConstIterator(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const *);
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::BSTArrayIterator(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> *);
template BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::operator!=(BSTArrayConstIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> const &) const;
template BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> & BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::operator*() const;
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> & BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::operator++();
template bool ArrayEqualFunctor<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, Hazard *>::operator()(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &, Hazard *const &) const;
template bool ArrayEqualFunctor<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>>::operator()(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &) const;
template unsigned int BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Add(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> const &);
template void BSPointerHandleManagerInterface<Hazard, HandleManager>::Destroy(BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>> &);
template void BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (Hazard::*)() const, &Hazard::QOwnerActor>;
template struct Emit<void (Hazard::Manager::*)(unsigned int), &Hazard::Manager::RemoveAt>;
template void BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>> BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template void ProcessLists::ForHighProcessArray<FindTargetsHighProcessVisitor>(FindTargetsHighProcessVisitor &) const;
#endif
