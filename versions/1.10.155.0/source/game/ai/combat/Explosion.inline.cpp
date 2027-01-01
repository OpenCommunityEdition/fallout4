// The inline functions and templates of headers that the original's compiler wrote out for Explosion.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESImageSpaceModifier;
class __declspec(dllexport) BGSExplosion;
class __declspec(dllexport) Explosion;
class __declspec(dllexport) NiControllerSequence;
struct __declspec(dllexport) hknpClosestPointsQueryResult;
class __declspec(dllexport) hkVector4f;

#include <new>
#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/explosion.h"
#include "game/ai/combat/explosion.local.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/hknptypes.h"
#include "shared/ai/actorcause.h"
#include "shared/ai/actorvalue.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/world/tesimagespacemodifier.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &notImplementedClosestPoints>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &nopClosestPoints>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &notImplementedShapeCast>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &nopShapeCast>;
#endif
template unsigned int BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::Add<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float);
template ActorCause * BSAtomicCompareExchange<ActorCause *>(ActorCause *volatile *, ActorCause *, ActorCause *);
template ActorCause * BSAtomicCompareExchange<ActorCause *>(ActorCause *volatile *, ActorCause *, ActorCause *, BSIntToType<8>);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>::ConstructItems<Explosion::ExplodedLimb const &>(unsigned int, unsigned int, Explosion::ExplodedLimb const &);
template void BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const &>(unsigned int, unsigned int, BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const &);
template void BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::ConstructItems<BSSoundHandle const &>(unsigned int, unsigned int, BSSoundHandle const &);
template void BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::ConstructItems<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>(unsigned int, unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float);
template unsigned int Find<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, Explosion *>, BSTArrayHeapAllocator, Explosion *>(BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, Explosion *const &, unsigned int, ArrayEqualFunctor<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, Explosion *> const &);
template unsigned int Find<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const &, unsigned int, ArrayEqualFunctor<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>> const &);
template unsigned int Find<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator, Explosion *>(BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, Explosion *const &);
template unsigned int FindFirstGreaterEqualSorted<Explosion::ExplodedLimb, int (Explosion::ExplodedLimb const &, Explosion::ExplodedLimb const &), BSTArrayHeapAllocator, Explosion::ExplodedLimb>(BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator> const &, Explosion::ExplodedLimb const &, int (&)(Explosion::ExplodedLimb const &, Explosion::ExplodedLimb const &));
template unsigned int FindFirstGreaterEqualSorted<Explosion::ExplodedLimb, int (Explosion::ExplodedLimb const &, Explosion::ExplodedLimb const &), BSTArrayHeapAllocator, Explosion::ExplodedLimb>(BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator> const &, Explosion::ExplodedLimb const &, int (&)(Explosion::ExplodedLimb const &, Explosion::ExplodedLimb const &), bool &);
template bool BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, hknpBodyId const &, hknpBodyId const &, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hknpBodyId const &, hknpBodyId const &, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool IsInArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const &, ArrayEqualFunctor<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>> const &);
template bool IsInArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator, BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const &);
template bool BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Search<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node const *, hknpBodyId const &, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hknpBodyId const &, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &) const;
template bool BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hknpBodyId const &, hknpBodyId const &, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template unsigned int SortedInsert<Explosion::ExplodedLimb, int (Explosion::ExplodedLimb const &, Explosion::ExplodedLimb const &), BSTArrayHeapAllocator>(BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator> &, Explosion::ExplodedLimb const &, int (&)(Explosion::ExplodedLimb const &, Explosion::ExplodedLimb const &));
template bool TryAtomicUpdate<ActorCause>(BSTSmartPointer<ActorCause, ::BSTSmartPointerGamebryoRefCount> &, BSTSmartPointer<ActorCause, ::BSTSmartPointerGamebryoRefCount> const &, BSTSmartPointer<ActorCause, ::BSTSmartPointerGamebryoRefCount> &);
template void hkVector4f::setClampedToMaxLength<3, (hkMathAccuracyMode)1>(hkVector4f const &, hkSimdFloat32 const &);
template BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>::BSPointerHandle(BSUntypedPointerHandle<21, 5> const &);
template BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>::BSPointerHandle();
template BSSimpleList<Explosion::ExplosionTarget *>::BSSimpleList(Explosion::ExplosionTarget *const &);
template BSSimpleList<Explosion::ExplosionTarget *>::BSSimpleList();
template BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::BSTArray();
template BSTBTree<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree(unsigned int);
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<hknpBodyId, hknpBodyId, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase(unsigned int);
template BSTScrapSet<hknpBodyId>::BSTScrapSet(unsigned int);
template BSTSmallArray<BSSoundHandle, 4>::BSTSmallArray();
template BSTSmartPointer<ActorCause, ::BSTSmartPointerGamebryoRefCount>::BSTSmartPointer(BSTSmartPointer<ActorCause, ::BSTSmartPointerGamebryoRefCount> const &);
template BSTSmartPointer<ActorCause, ::BSTSmartPointerGamebryoRefCount>::BSTSmartPointer(ActorCause *);
template BSTSmartPointer<ActorCause, ::BSTSmartPointerGamebryoRefCount>::BSTSmartPointer();
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScrapSet<hknpBodyId>::Entry::Entry(BSTScrapSet<hknpBodyId>::Entry const &);
template BSTScrapSet<hknpBodyId>::Entry::Entry();
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSSimpleList<Explosion::ExplosionTarget *>::~BSSimpleList();
template BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::~BSTArray();
template BSTBTree<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<hknpBodyId, hknpBodyId, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTScrapSet<hknpBodyId>::~BSTScrapSet();
template BSTSmartPointer<ActorCause, ::BSTSmartPointerGamebryoRefCount>::~BSTSmartPointer();
template BSTScrapSet<hknpBodyId>::Entry::~Entry();
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const & BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>::operator=(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const &);
template BSTSmartPointer<ActorCause, ::BSTSmartPointerGamebryoRefCount> const & BSTSmartPointer<ActorCause, ::BSTSmartPointerGamebryoRefCount>::operator=(ActorCause *);
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(hknpBodyId const &);
template BSTScrapSet<hknpBodyId>::Entry const & BSTScrapSet<hknpBodyId>::Entry::operator=(BSTScrapSet<hknpBodyId>::Entry const &);
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(hknpBodyId const &);
template bool BSTSmartPointer<ActorCause, ::BSTSmartPointerGamebryoRefCount>::operator!() const;
template bool BSTSmartPointer<ActorCause, ::BSTSmartPointerGamebryoRefCount>::operator==(ActorCause const *) const;
template Explosion::ExplodedLimb & BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>::operator[](unsigned int);
template Explosion::ExplodedLimb const & BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template Explosion::Manager::TransientRefData & BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> & BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const & BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template ActorCause * BSTSmartPointer<ActorCause, ::BSTSmartPointerGamebryoRefCount>::operator->() const;
template bool hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>::operator<=(hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>) const;
template bool ArrayEqualFunctor<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, Explosion *>::operator()(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const &, Explosion *const &) const;
template bool ArrayEqualFunctor<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>>::operator()(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const &) const;
template BSContainer::ForEachResult BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(hknpBodyId const &, hknpBodyId const &);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(hknpBodyId const &);
template ActorCause * BSTSmartPointerGamebryoRefCount<ActorCause>::Acquire(ActorCause *);
template unsigned int BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Add(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> const &);
template unsigned int BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::Add(BSSoundHandle const &);
template bool BSTScrapSet<hknpBodyId>::AddElement(hknpBodyId const &);
template void BSSimpleList<Explosion::ExplosionTarget *>::AddHead(Explosion::ExplosionTarget *const &, BSSimpleList<Explosion::ExplosionTarget *> * (*)(Explosion::ExplosionTarget *, void *), void *);
template unsigned int BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template ActorCause * BSTSmartPointerGamebryoRefCount<ActorCause>::CAS(ActorCause **, ActorCause *, ActorCause *);
template void BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::Clear(bool);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template Explosion * ConcreteExplosionFactory<Explosion, 0>::Create(SpawnExplosionData &);
template BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Explosion, HandleManager>::CreateHandle(Explosion *);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSPointerHandleManagerInterface<Explosion, HandleManager>::Destroy(BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> &);
template void BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);
template BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Explosion, HandleManager>::GetCurrentHandle(Explosion const *);
template BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>> BSPointerHandleManagerInterface<Explosion, HandleManager>::GetHandle(Explosion *);
template bool BSTScrapSet<hknpBodyId>::GetIsElement(hknpBodyId const &) const;
template Explosion::ExplosionTarget *const & BSSimpleList<Explosion::ExplosionTarget *>::GetItem() const;
template Explosion::ExplodedLimb & BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>::GetLast();
template BSSimpleList<Explosion::ExplosionTarget *> * BSSimpleList<Explosion::ExplosionTarget *>::GetNext() const;
template ActorCause * BSTSmartPointer<ActorCause, ::BSTSmartPointerGamebryoRefCount>::GetPtr() const;
template bool BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>::Insert(unsigned int, Explosion::ExplodedLimb const &);
template bool BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template bool BSSimpleList<Explosion::ExplosionTarget *>::IsEmpty() const;
template void BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template bool BSTHashMapBase<BSTHashMapTraits<hknpBodyId, hknpBodyId, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QContainsKey(hknpBodyId const &) const;
template bool BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(hknpBodyId const &) const;
template struct Emit<float (Explosion::ExplosionTarget::*)() const, &Explosion::ExplosionTarget::QHitFromExplosionSqrLen>;
template struct Emit<bool (Explosion::ExplosionTarget::*)() const, &Explosion::ExplosionTarget::QHitWeakPoint>;
template hknpBodyId const & BSTScrapSet<hknpBodyId>::Entry::QKey() const;
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template struct Emit<bool (Explosion::ExplosionTarget::*)() const, &Explosion::ExplosionTarget::QMobile>;
template struct Emit<bool (Explosion::ExplosionTarget::*)() const, &Explosion::ExplosionTarget::QProcessed>;
template struct Emit<bool (Explosion::ExplosionTarget::*)() const, &Explosion::ExplosionTarget::QProcessedLimbs>;
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template hknpBodyId const & BSTScrapSet<hknpBodyId>::Entry::QValue() const;
template void BSTSmartPointerGamebryoRefCount<ActorCause>::Release(ActorCause *);
template struct Emit<void (Explosion::Manager::*)(unsigned int), &Explosion::Manager::RemoveAt>;
template void BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSPointerHandle<Explosion, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>::RemoveLast();
template void BSTScrapSet<hknpBodyId>::Entry::Set(hknpBodyId const &, hknpBodyId const &);
template bool BSTHashMapBase<BSTHashMapTraits<hknpBodyId, hknpBodyId, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(hknpBodyId const &, hknpBodyId const &);
template bool BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(hknpBodyId const &, hknpBodyId const &);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template struct Emit<void (Explosion::ExplosionTarget::*)(float), &Explosion::ExplosionTarget::SetHitFromExplosionSqrLen>;
template struct Emit<void (Explosion::ExplosionTarget::*)(bool), &Explosion::ExplosionTarget::SetHitWeakPoint>;
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template struct Emit<void (Explosion::ExplosionTarget::*)(bool), &Explosion::ExplosionTarget::SetMobile>;
template struct Emit<void (Explosion::ExplosionTarget::*)(bool), &Explosion::ExplosionTarget::SetProcessed>;
template struct Emit<void (Explosion::ExplosionTarget::*)(bool), &Explosion::ExplosionTarget::SetProcessedLimbs>;
template struct Emit<void (Explosion::ExplosionTarget::*)(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >), &Explosion::ExplosionTarget::SetReference>;
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template bool BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScrapSet<hknpBodyId>::Entry::SetValue(hknpBodyId const &);
template void BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTArrayIterator<BSSoundHandle> BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::begin();
template BSTArrayIterator<BSSoundHandle> BSTArray<BSSoundHandle, BSTSmallArrayHeapAllocator<32>>::end();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, BGSBodyPartDefs::LIMB_ENUM a0, const ActorValueInfo * a1, float a2) { ::new (p) Explosion::ExplodedLimb(a0, a1, a2); }
void EmitCall2(void *p) { ::new (p) Explosion::ExplosionTarget(); }
void EmitCall3(void *p, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > a0, float a1) { ::new (p) Explosion::Manager::TransientRefData(a0, a1); }
void EmitCall4(void *p) { ::new (p) Explosion::Manager::TransientRefData(); }
#pragma inline_depth()
