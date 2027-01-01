// The inline functions and templates of headers that the original's compiler wrote out for hknpCollision2DFastProcessUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/collide/gsk/hknpgskutil.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshapeutil.h"
#include "havok/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/physics/physics/hknptypes.h"
#ifdef BETAVERSION
#include "havok/common/base/types/hkbasedefs.h"
#endif

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_countBitsSet8)(int) = &hkMath::countBitsSet8;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template unsigned int hkVector4f::allLess<4>(hkVector4f const &) const;
template void hkVector4f::broadcast<0>();
template hkVector4fComparison const * hkAddByteOffsetConst<hkVector4fComparison>(hkVector4fComparison const *, __int64);
template void hkString::memCpy16<16>(void *, void const *);
template void hkVector4f::setConstant<35>();

#ifdef BETAVERSION
template int hkVector4f::getIndexOfMinComponent<4>() const;
#endif
