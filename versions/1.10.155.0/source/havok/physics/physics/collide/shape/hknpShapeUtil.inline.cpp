// The inline functions and templates of headers that the original's compiler wrote out for hknpShapeUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDisplayCapsule;
class __declspec(dllexport) hkDisplayConvex;
class __declspec(dllexport) hkDisplaySphere;
class __declspec(dllexport) hkDisplayWireframe;
struct __declspec(dllexport) hkGeometry;
class __declspec(dllexport) hkDisplayGeometry;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/shape/hkdisplaycapsule.h"
#include "havok/common/visualize/shape/hkdisplayconvex.h"
#include "havok/common/visualize/shape/hkdisplaygeometry.h"
#include "havok/common/visualize/shape/hkdisplaysphere.h"
#include "havok/common/visualize/shape/hkdisplaywireframe.h"
#include "havok/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapeutil.local.h"
#include "havok/physics/physics/hknpglobals.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/visualize/shape/hkdisplaycapsule.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/hknptypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
bool (*phkMath_equal)(float, float) = &hkMath::equal;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &notImplementedClosestPoints>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *), &nopClosestPoints>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &notImplementedShapeCast>;
template struct Emit<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *), &nopShapeCast>;
float (*phkMath_max2_float_double)(float, double) = &hkMath::max2<float, double>;
float (*phkMath_max2_float_hkPadSpu_float)(float, hkPadSpu<float>) = &hkMath::max2<float, hkPadSpu<float> >;
template void hkArrayUtil::construct<hkcdVertex>(hkcdVertex *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkDisplayGeometry *>(hkDisplayGeometry **, int, hkDisplayGeometry *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpConvexShape const *>(hknpConvexShape const **, int, hknpConvexShape const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkTransformf>(hkTransformf *, int, hkTransformf const &, hkTrait::TraitBool<1>);
template hkVector4f const & hkVector4f::getConstant<6>();
template hkVector4f const & hkVector4f::getConstant<18>();
template struct Emit<const hkVector4fComparison (hkVector4fComparison::*)() const, &hkVector4fComparison::horizontalAnd<3>>;
template void hkVector4f::setDiv<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)1>(hkVector4f const &, hkVector4f const &);
template void hkVector4f::setHorizontalMin<3>(hkVector4f const &);
template hkArray<hkVector4f, hkContainerTempAllocator>::hkArray(int);
template hkArray<hkVector4f, hkContainerTempAllocator>::hkArray();
template hkArray<hkcdVertex, hkContainerTempAllocator>::hkArray();
template hkArray<hkVector4f, hkContainerTempAllocator>::~hkArray();
template hkArray<hkcdVertex, hkContainerTempAllocator>::~hkArray();
template void hkArrayBase<hkDisplayGeometry *>::_pushBack(hkMemoryAllocator &, hkDisplayGeometry *const &);
template void hkArrayBase<hknpConvexShape const *>::_pushBack(hkMemoryAllocator &, hknpConvexShape const *const &);
template void hkArrayBase<hkTransformf>::_pushBack(hkMemoryAllocator &, hkTransformf const &);
template hkResult hkArrayBase<hkcdVertex>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkVector4f>::_setData(hkVector4f *, int, int, hkTrait::TraitBool<1>);
template void hkArrayBase<hkcdVertex>::_setSize(hkMemoryAllocator &, int);
template void hkArray<hkVector4f, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkcdVertex, hkContainerTempAllocator>::clearAndDeallocate();
template hkVector4f * hkArray<hkVector4f, hkContainerTempAllocator>::expandBy(int);
template struct Emit<hknpShape::MassConfig (*)(float, float, hknpShape::MassConfig::Quality), &hknpShape::MassConfig::fromMass>;
template int hkArrayBase<hkDisplayGeometry *>::getCapacity() const;
template int hkArrayBase<hknpConvexShape const *>::getCapacity() const;
template int hkArrayBase<hkTransformf>::getCapacity() const;
template struct Emit<float (hknpShape::MassConfig::*)() const, &hknpShape::MassConfig::getMassOrNegativeDensity>;
template void hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::pushBack(hkDisplayGeometry *const &);
template void hkArray<hknpConvexShape const *, hkContainerHeapAllocator>::pushBack(hknpConvexShape const *const &);
template void hkArray<hkTransformf, hkContainerHeapAllocator>::pushBack(hkTransformf const &);
template hkResult hkArray<hkVector4f, hkContainerTempAllocator>::reserve(int);
template void hkArrayBase<hkVector4f>::setDataUserFree(hkVector4f *, int, int);
template void hkArray<hkcdVertex, hkContainerTempAllocator>::setSize(int);

template void hkArrayUtil::destruct<hkcdVertex>(hkcdVertex *, int, hkTrait::TraitBool<1>);
template hkArrayBase<hkcdVertex>::hkArrayBase();
template hkArrayBase<hkcdVertex>::~hkArrayBase();
template hkVector4f const & hkArrayBase<hkVector4f>::operator[](int) const;
template void hkArrayBase<hkcdVertex>::_clearAndDeallocate(hkMemoryAllocator &);
template hkVector4f * hkArrayBase<hkVector4f>::_expandBy(hkMemoryAllocator &, int);
template hkcdVertex * hkArrayBase<hkcdVertex>::begin();
template void hkArrayBase<hkcdVertex>::clear();
template int hkArrayBase<hkcdVertex>::getCapacity() const;
