// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometryPlanesCollection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::append<hkcdPlanarGeometryPrimitives::Plane>(hkArrayBase<hkcdPlanarGeometryPrimitives::Plane> const &);
template void hkArrayUtil::constructWithArray<hkcdPlanarGeometryPrimitives::Plane>(hkcdPlanarGeometryPrimitives::Plane *, int, hkcdPlanarGeometryPrimitives::Plane const *, hkTrait::TraitBool<0>);
template struct Emit<int (*)(unsigned __int64), &hkMath::countTrailingZeros<unsigned __int64>>;
template void hkArrayUtil::destruct<hkcdPlanarGeometryPrimitives::Plane>(hkcdPlanarGeometryPrimitives::Plane *, int, hkTrait::TraitBool<0>);
template void hkIntVector::setComponent<1>(int);
template void hkIntVector::setComponent<0>(int);

#ifdef BETAVERSION
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
__int64 (*phkMath_abs___int64)(__int64) = &hkMath::abs<__int64>;
int (*phkMath_max2_int_hkcdPlanarGeometryPlanesCollection_Bounds)(int, hkcdPlanarGeometryPlanesCollection::Bounds) = &hkMath::max2<int, hkcdPlanarGeometryPlanesCollection::Bounds>;
#endif
