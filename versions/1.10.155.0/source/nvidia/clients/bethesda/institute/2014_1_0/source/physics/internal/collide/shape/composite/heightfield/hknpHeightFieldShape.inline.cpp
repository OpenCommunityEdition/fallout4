// The inline functions and templates of headers that the original's compiler wrote out for hknpHeightFieldShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/geometry/internal/types/hkcdray.h"
#include "havok/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshapeutil.h"
#include "havok/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/physics/physics/collide/shape/hknpshapecollector.h"
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hktrait.h"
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
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;

#ifdef BETAVERSION
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template void hkArrayUtil::construct<hkGeometry::Triangle>(hkGeometry::Triangle *, int, hkTrait::TraitBool<1>);
template struct Emit<int (*)(int), &hkMath::countLeadingZeros<int>>;
template struct Emit<int (*)(unsigned int), &hkMath::countLeadingZeros<unsigned int>>;
template int hkIntVector::getComponent<2>() const;
#endif
