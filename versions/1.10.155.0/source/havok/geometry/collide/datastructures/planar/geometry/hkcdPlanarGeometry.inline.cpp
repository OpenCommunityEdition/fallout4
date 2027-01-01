// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/utils/finduniquepositionsutil/hkfinduniquepositionsutil.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/predicates/hkcdplanargeometrypredicates.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#ifdef BETAVERSION
#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArray<hkVector4d, hkContainerHeapAllocator>::append<hkVector4d>(hkArrayBase<hkVector4d> const &);
template void hkArrayUtil::construct<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>(hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkVector4d>(hkVector4d *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdPlanarGeometryPredicates::Orientation>(hkcdPlanarGeometryPredicates::Orientation *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkVector4d>(hkVector4d *, int, hkVector4d const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkcdPlanarGeometryPrimitives::Plane>(hkcdPlanarGeometryPrimitives::Plane *, int, hkcdPlanarGeometryPrimitives::Plane const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkIntVector>(hkIntVector *, int, hkIntVector const &, hkTrait::TraitBool<0>);
template struct Emit<int (*)(unsigned __int64), &hkMath::countLeadingZeros<unsigned __int64>>;
template void hkArrayUtil::destruct<hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant>>(hkHandle<unsigned int, 536870911, hkcdPlanarGeometryPolygonCollection::VertexIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkFindUniquePositionsUtil::Entry>(hkFindUniquePositionsUtil::Entry *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkIntVector>(hkIntVector *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkVector4d>(hkVector4d *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdPlanarGeometryPredicates::Orientation>(hkcdPlanarGeometryPredicates::Orientation *, int, hkTrait::TraitBool<0>);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128d (*phkMath_twoFabs)(const __m128d &) = &hkMath::twoFabs;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
__int64 (*phkMath_abs___int64)(__int64) = &hkMath::abs<__int64>;
unsigned int (*phkMath_max2_unsigned_int_unsigned___int64)(unsigned int, unsigned __int64) = &hkMath::max2<unsigned int, unsigned __int64>;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
#endif
