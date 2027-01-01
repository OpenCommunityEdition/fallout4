// The inline functions and templates of headers that the original's compiler wrote out for TEShavokUtilities.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSMaterialType;
class __declspec(dllexport) bhkNPCollisionObjectBase;
class __declspec(dllexport) hknpShape;
class __declspec(dllexport) hknpMotion;
struct __declspec(dllexport) hknpClosestPointsQueryResult;
class __declspec(dllexport) hkSphere;

#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkphysicssystem.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeyiterator.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/hknptypes.h"
#include "shared/havok/teshavokutilities.local.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &notImplementedClosestPoints>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &nopClosestPoints>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &notImplementedShapeCast>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &nopShapeCast>;
template void hknpWorld::setBodyProperty<unsigned int>(hknpBodyId, unsigned short, unsigned int const &);
template void hknpWorld::setBodyProperty<float>(hknpBodyId, unsigned short, float const &);
template void hknpWorld::setBodyProperty<bool>(hknpBodyId, unsigned short, bool const &);
template unsigned int & hkArrayBase<unsigned int>::operator[](int);
template unsigned int const & hkArrayBase<unsigned int>::operator[](int) const;
template bhkPhysicsSystem * NiPointer<bhkPhysicsSystem>::operator->() const;
template int hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::get(int) const;
template int hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::getOffset() const;
template unsigned int const & hknpShapeKeyIterator<64>::getShapeKey() const;
template int hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::getSize() const;
template int hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::getSize() const;
template unsigned int hkMap<unsigned short, hknpBodyManager::PropertyBuffer *, hkMapOperations<unsigned short>, hkContainerHeapAllocator>::insert(unsigned short, hknpBodyManager::PropertyBuffer *);
template bool hknpShapeKeyIterator<64>::isValid() const;
template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::set(int);
