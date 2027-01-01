// The inline functions and templates of headers that the original's compiler wrote out for CameraCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) bhkCollisionQueryResult;
struct __declspec(dllexport) bhkCollisionQueryResultHandle;
class __declspec(dllexport) bhkCollisionQueryRequest;
class __declspec(dllexport) bhkCharacterController;
struct __declspec(dllexport) hknpShapeCastQueryResult;

#include <xmmintrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcollisionquery.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsspring.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/dialoguecamerastate.h"
#include "game/ai/combat/vats.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"
#include "havok/source/physics/physics/hknptypes.h"
#include "shared/camera/cameracaster.local.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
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
template BSSpring::SpringState<NiPoint2>::SpringState();
template hkRefPtr<hknpShape>::hkRefPtr(hknpShape *);
template struct Emit<const NiPointer<TESObjectREFR> & (DialogueCameraState::*)() const, &DialogueCameraState::QTarget>;
template struct Emit<const NiPointer<TESObjectREFR> & (VATS::*)() const, &VATS::QTarget>;
template struct Emit<void (BSSpring::SpringState<NiPoint2>::*)(), &BSSpring::SpringState<NiPoint2>::Reset>;
template void BSSpring::SpringState<NiPoint2>::Simulate(float, NiPoint2 const &);
#ifdef BETAVERSION
// template struct Emit<hknpCollisionQueryDispatcherBase::BaseType (*)(hknpShapeType::Enum), &_getDefaultBaseType>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(unsigned int, hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *)> &), &_initializeGetClosestPoints>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(unsigned int, hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *)> &), &_initializeShapeCast>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(unsigned int, hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *)> &), &_initializeUnwrapClosestPointsFunctions>;
#endif
#ifdef BETAVERSION
// template struct Emit<void (*)(unsigned int, hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *)> &), &_initializeUnwrapShapeCastFunctions>;
#endif

#ifdef BETAVERSION
template void hkArrayUtil::constructWithCopy<hkDisplayGeometry *>(hkDisplayGeometry **, int, hkDisplayGeometry *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkDisplayGeometry *>(hkDisplayGeometry **, int, hkTrait::TraitBool<1>);
template hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::hkArray(hkDisplayGeometry **, int, int);
template hkArrayBase<hkDisplayGeometry *>::hkArrayBase(hkDisplayGeometry **, int, int);
template hkInplaceArray<hkDisplayGeometry *, 8, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkDisplayGeometry *>::~hkArrayBase();
template hkInplaceArray<hkDisplayGeometry *, 8, hkContainerHeapAllocator>::~hkInplaceArray();
template void hkArrayBase<hkDisplayGeometry *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkDisplayGeometry *>::_pushBack(hkMemoryAllocator &, hkDisplayGeometry *const &);
template void hkArrayBase<hkDisplayGeometry *>::clear();
template void hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkDisplayGeometry *>::getCapacity() const;
template void hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::pushBack(hkDisplayGeometry *const &);
#endif
