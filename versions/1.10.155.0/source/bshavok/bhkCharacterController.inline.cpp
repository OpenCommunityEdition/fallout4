// The inline functions and templates of headers that the original's compiler wrote out for bhkCharacterController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) bhkCharacterState;
class __declspec(dllexport) bhkCharacterStateClimbing;
class __declspec(dllexport) bhkCharacterStateFlying;
struct __declspec(dllexport) DamageImpactData;
class __declspec(dllexport) bhkQuadOrientationController;
class __declspec(dllexport) hknpBSMoveLimitModifier;
class __declspec(dllexport) hknpCharacterState;
class __declspec(dllexport) hknpCharacterStateManager;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) bhkCharacterControllerCinfo;
class __declspec(dllexport) bhkICharOrientationController;
class __declspec(dllexport) bhkWorld;
class __declspec(dllexport) hknpCharacterContext;
#ifdef BETAVERSION
class __declspec(dllexport) hknpConvexPolytopeShape;
#endif

#include <xmmintrin.h>
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkbipedorientationcontroller.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcharactercontroller.local.h"
#include "bshavok/bhkcharacterstate.h"
#include "bshavok/bhkcharacterstateclimbing.h"
#include "bshavok/bhkcharacterstateflying.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkicharorientationcontroller.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkquadorientationcontroller.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsnodevisitation.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/custom/collide/shape/material/hknpbsmaterial.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/convex/capsule/hknpcapsuleshape.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharactercontext.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstatemanager.h"
#include "havok/source/physics/physics/hknptypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &notImplementedClosestPoints>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &nopClosestPoints>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &notImplementedShapeCast>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &nopShapeCast>;
template unsigned int BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::Add<bhkNPCollisionObject *>(bhkNPCollisionObject *);
template unsigned int BSCRC32::CRC<bhkNPCollisionObject *>(bhkNPCollisionObject *const &, unsigned int);
template unsigned int BSCRC32::CRC<bhkNPCollisionObject *>(bhkNPCollisionObject *const &, unsigned int, BSIntToType<8>);
template void BSTHashMapBase<BSTHashMapTraits<bhkNPCollisionObject *, DamageImpactData *, BSTDefaultScatterTable<bhkNPCollisionObject *, DamageImpactData *>>>::ClearEach<BSContainer::HashMapDeleter<bhkNPCollisionObject *, DamageImpactData *>>(BSContainer::HashMapDeleter<bhkNPCollisionObject *, DamageImpactData *> &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<BSContainer::HashMapDeleter<bhkNPCollisionObject *, DamageImpactData *>>(BSContainer::HashMapDeleter<bhkNPCollisionObject *, DamageImpactData *> &, bool);
template void BSContainer::ClearHashMap<BSTHashMapTraits<bhkNPCollisionObject *, DamageImpactData *, BSTDefaultScatterTable<bhkNPCollisionObject *, DamageImpactData *>>>(BSTHashMapBase<BSTHashMapTraits<bhkNPCollisionObject *, DamageImpactData *, BSTDefaultScatterTable<bhkNPCollisionObject *, DamageImpactData *>>> &, bool);
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::ConstructItems<NiPointer<bhkNPCollisionObject> const &>(unsigned int, unsigned int, NiPointer<bhkNPCollisionObject> const &);
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::ConstructItems<bhkNPCollisionObject *>(unsigned int, unsigned int, bhkNPCollisionObject *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<DamageImpactData *>(BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, bhkNPCollisionObject *const &, DamageImpactData *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (bhkNPCollisionObject *const &, DamageImpactData *const &)>(void (&)(bhkNPCollisionObject *const &, DamageImpactData *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<BSContainer::HashMapDeleter<bhkNPCollisionObject *, DamageImpactData *>>(BSContainer::HashMapDeleter<bhkNPCollisionObject *, DamageImpactData *> &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, bhkNPCollisionObject *const &, DamageImpactData *const &, BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(bhkNPCollisionObject *const &, DamageImpactData *const &, BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphNPCollision<FindCharacterWorldObjFunctor>(NiAVObject *, FindCharacterWorldObjFunctor &);
template void hkArrayUtil::constructWithCopy<hknpBSMaterial>(hknpBSMaterial *, int, hknpBSMaterial const &, hkTrait::TraitBool<0>);
template hknpBSMaterial const * hkAddByteOffsetConst<hknpBSMaterial>(hknpBSMaterial const *, __int64);
template void hknpWorld::setBodyProperty<void *>(hknpBodyId, unsigned short, void *const &);
template BSScrapArray<hknpBody const *>::BSScrapArray(unsigned int);
template BSScrapArray<NiPointer<bhkNPCollisionObject>>::BSScrapArray();
template BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<bhkCharacterStateChangeEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<hknpBody const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::BSTArray();
template BSTDefaultScatterTable<bhkNPCollisionObject *, DamageImpactData *>::BSTDefaultScatterTable();
template BSTEventSource<bhkCharacterMoveFinishEvent>::BSTEventSource();
template BSTEventSource<bhkCharacterStateChangeEvent>::BSTEventSource();
template BSTEventSource<bhkNonSupportContactEvent>::BSTEventSource();
template BSTHashMap<bhkNPCollisionObject *, DamageImpactData *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<bhkNPCollisionObject *, DamageImpactData *, BSTDefaultScatterTable<bhkNPCollisionObject *, DamageImpactData *>>>::BSTHashMapBase();
template BSTScatterTable<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<bhkNPCollisionObject *, DamageImpactData *>::BSTScatterTableDefaultKVStorage(bhkNPCollisionObject *const &, DamageImpactData *const &);
template BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> *, bhkNPCollisionObject *const &, DamageImpactData *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonSDM<bhkCharacterControllerShapeManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDM<hknpBSMoveLimitModifier, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<hknpBSMoveLimitModifier, BSTSingletonSDMOpStaticBuffer<hknpBSMoveLimitModifier>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<hknpBSMoveLimitModifier>::BSTSingletonSDMOpStaticBuffer();
template hkRefPtr<bhkCharacterState>::hkRefPtr();
template hkRefPtr<hknpCapsuleShape>::hkRefPtr();
template hkRefPtr<hknpCharacterStateManager>::hkRefPtr(hknpCharacterStateManager *);
template hkRefPtr<hknpConvexShape>::hkRefPtr();
template BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<bhkCharacterStateChangeEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<hknpBody const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::~BSTArray();
template BSTDefaultScatterTable<bhkNPCollisionObject *, DamageImpactData *>::~BSTDefaultScatterTable();
template BSTEventSource<bhkCharacterMoveFinishEvent>::~BSTEventSource();
template BSTEventSource<bhkCharacterStateChangeEvent>::~BSTEventSource();
template BSTEventSource<bhkNonSupportContactEvent>::~BSTEventSource();
template BSTHashMap<bhkNPCollisionObject *, DamageImpactData *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<bhkNPCollisionObject *, DamageImpactData *, BSTDefaultScatterTable<bhkNPCollisionObject *, DamageImpactData *>>>::~BSTHashMapBase();
template BSTScatterTable<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonSDM<bhkCharacterControllerShapeManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDM<hknpBSMoveLimitModifier, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMBase<BSTSDMTraits<hknpBSMoveLimitModifier, BSTSingletonSDMOpStaticBuffer<hknpBSMoveLimitModifier>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::~BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDMOpStaticBuffer<hknpBSMoveLimitModifier>::~BSTSingletonSDMOpStaticBuffer();
template hkRefPtr<bhkCharacterState>::~hkRefPtr();
template hkRefPtr<hknpCapsuleShape>::~hkRefPtr();
template hkRefPtr<hknpCharacterStateManager>::~hkRefPtr();
template hkRefPtr<hknpConvexShape>::~hkRefPtr();
template void hkRefPtr<hknpCapsuleShape>::operator=(hknpCapsuleShape *);
template void hkRefPtr<hknpCharacterStateManager>::operator=(hknpCharacterStateManager *);
template void hkRefPtr<hknpConvexShape>::operator=(hknpConvexShape *);
template void hkRefPtr<hknpShape>::operator=(hkRefPtr<hknpShape> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(DamageImpactData *const &);
template hknpBody const *& BSTArray<hknpBody const *, BSScrapArrayAllocator>::operator[](unsigned int);
template NiPointer<NiAVObject> & BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>::operator[](unsigned int);
template NiPointer<bhkNPCollisionObject> & BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::operator[](unsigned int);
template hknpShapeInstance & hkArrayBase<hknpShapeInstance>::operator[](int);
template unsigned char & hkRelArray<unsigned char>::operator[](int);
template hknpConvexPolytopeShape::Face & hkRelArray<hknpConvexPolytopeShape::Face>::operator[](int);
template hkVector4f & hkRelArray<hkVector4f>::operator[](int);
template struct EmitConversion<hkRefPtr<bhkCharacterState>, bhkCharacterState *>;
template struct EmitConversion<hkRefPtr<hknpCapsuleShape>, hknpCapsuleShape *>;
template struct EmitConversion<hkRefPtr<hknpCharacterStateManager>, hknpCharacterStateManager *>;
template struct EmitConversion<hkRefPtr<hknpConvexShape>, hknpConvexShape *>;
template hknpShape const * hkRefPtr<hknpShape const>::operator->() const;
template BSContainer::ForEachResult BSContainer::HashMapDeleter<bhkNPCollisionObject *, DamageImpactData *>::operator()(bhkNPCollisionObject *const &, DamageImpactData *);
template unsigned int BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::Add(NiPointer<bhkNPCollisionObject> const &);
template unsigned int BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScatterTable<unsigned int, float>>>::Begin();
template void BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<hknpBody const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> *, bhkNPCollisionObject *const &, DamageImpactData *const &);
template bhkCharacterControllerShapeManager * BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::Create();
template hknpBSMoveLimitModifier * BSTSingletonSDMOpStaticBuffer<hknpBSMoveLimitModifier>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::Destroy(bhkCharacterControllerShapeManager *);
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hknpBody const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScatterTable<unsigned int, float>>>::End();
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScatterTable<unsigned int, float>>>::GetAt(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, unsigned int &, float &) const;
template bool BSTHashMapBase<BSTHashMapTraits<bhkNPCollisionObject *, DamageImpactData *, BSTDefaultScatterTable<bhkNPCollisionObject *, DamageImpactData *>>>::GetAt(bhkNPCollisionObject *const &, DamageImpactData *&) const;
template BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, bhkNPCollisionObject *const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, unsigned int &, float &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(bhkNPCollisionObject *const &, DamageImpactData *&) const;
template BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>::Hash(bhkNPCollisionObject *const &) const;
template BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<bhkCharacterControllerShapeManager, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<hknpBSMoveLimitModifier, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<hknpBSMoveLimitModifier, BSTSingletonSDMOpStaticBuffer<hknpBSMoveLimitModifier>>>::InitSDM();
template bool BSTArray<hknpBody const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTSingletonSDM<bhkCharacterControllerShapeManager, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>>>::KillSDM();
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(bhkNPCollisionObject *const &, DamageImpactData *const &);
template void * BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<hknpBSMoveLimitModifier>::QBuffer();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScatterTable<unsigned int, float>>>::QContainsKey(unsigned int const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(unsigned int const &) const;
template bhkBipedOrientationController & BSTSingletonSDM<bhkBipedOrientationController, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template bhkCharacterControllerShapeManager & BSTSingletonSDM<bhkCharacterControllerShapeManager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template bhkBipedOrientationController & BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController, BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>::QInstance();
template bhkCharacterControllerShapeManager & BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>>>::QInstance();
template bhkCharacterControllerShapeManager *& BSTSingletonSDMBase<BSTSDMTraits<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer<bhkCharacterControllerShapeManager>>>::QInstancePtr();
template BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScatterTable<unsigned int, float>>>::RemoveAt(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template bool BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<bhkNPCollisionObject *, DamageImpactData *, BSTDefaultScatterTable<bhkNPCollisionObject *, DamageImpactData *>>>::SetAt(bhkNPCollisionObject *const &, DamageImpactData *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(bhkNPCollisionObject *const &, DamageImpactData *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScatterTable<unsigned int, float>>>::SetValue(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &, float const &);
template void BSTScatterTableDefaultKVStorage<bhkNPCollisionObject *, DamageImpactData *>::SetValue(DamageImpactData *const &);
template void BSTScatterTableEntry<bhkNPCollisionObject *, DamageImpactData *, ::BSTScatterTableDefaultKVStorage>::SetValue(DamageImpactData *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetValueImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &, float const &);
template void hkArrayBase<hknpBSMaterial>::_pushBack(hkMemoryAllocator &, hknpBSMaterial const &);
template hkResult hkArrayBase<hknpShapeInstance>::_reserve(hkMemoryAllocator &, int);
template struct Emit<void (hknpWorld::*)(hknpBodyId), &hknpWorld::clearAllPropertiesFromBody>;
template bhkNPCollisionObject * NiPointer<bhkNPCollisionObject>::getPtr() const;
template void hkArray<hknpBSMaterial, hkContainerHeapAllocator>::pushBack(hknpBSMaterial const &);
template void hkRefPtr<bhkCharacterState>::setAndDontIncrementRefCount(bhkCharacterState *);
template bhkCharacterState * hkRefPtr<bhkCharacterState>::val() const;
template hknpCapsuleShape * hkRefPtr<hknpCapsuleShape>::val() const;
template hknpCharacterStateManager * hkRefPtr<hknpCharacterStateManager>::val() const;
template hknpConvexShape * hkRefPtr<hknpConvexShape>::val() const;
