// The inline functions and templates of headers that the original's compiler wrote out for hknpCollision2DFastProcessUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkIntVector;
struct __declspec(dllexport) hknpManifoldCollisionCache;
class __declspec(dllexport) hk4xVector2f;
class __declspec(dllexport) hknpModifierManager;
struct __declspec(dllexport) hknpConvexConvexManifoldCollisionCache;
class __declspec(dllexport) hkTransformf;
class __declspec(dllexport) hkVector4fComparison;

#include <xmmintrin.h>
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hk4xvector2f.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/collide/agent/processcollision2dfast/hknpcollision2dfastprocessutil.h"
#include "havok/physics/internal/collide/fullmanifoldutil/hknpfullmanifoldutil.h"
#include "havok/physics/internal/collide/gsk/hknpgskutil.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshapeutil.h"
#include "havok/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/physics/physics/hknptypes.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/common/base/types/hkbasedefs.h"
#include "havok/source/common/base/types/hkbasedefs.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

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
template hknpConvexConvexManifoldCollisionCache * hknpGskCollisionCache::promoteTo<hknpConvexConvexManifoldCollisionCache>(int);
template void hkVector4f::setConstant<35>();
template void hk4xVector2f::setPermutation<(hkVectorPermutation::Permutation)4656>(hk4xVector2f const &);
template void hkIntVector::setPermutation<(hkVectorPermutation::Permutation)8995>(hkIntVector const &);
template void hkVector4f::setReciprocal<(hkMathAccuracyMode)2, (hkMathDivByZeroMode)0>(hkVector4f const &);
template void hk4xVector2f::setSelect<1>(hk4xVector2f const &, hk4xVector2f const &);
template void hkVector4f::setSqrtInverse<(hkMathAccuracyMode)2, (hkMathNegSqrtMode)1>(hkVector4f const &);
template void hkIntVector::splatImmediate32<1>();
template void hkMath::swap<unsigned char>(unsigned char &, unsigned char &);
template struct Emit<void (*)(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &), &hkVector4UtilImpl<float>::dot3_1vs4>;
template void hkVector4UtilImpl<float>::dot4xyz1_1vs4(hkVector4f const &, hkVector4f const &, hkVector4f const &, hkVector4f const &, hkVector4f const &, hkVector4f &);
template void hkVector4UtilImpl<float>::setXAtVectorMax(hkVector4f const &, hkIntVector &, hkVector4f &, hkVector4f &);
template void hkVector4UtilImpl<float>::transformPlaneEquation(hkTransformf const &, hkVector4f const &, hkVector4f &);

template int hkVector4f::getIndexOfMinComponent<4>() const;
template void hkVector4f::setHorizontalMin<4>(hkVector4f const &);
template hkDebugOnlyMember<int>::hkDebugOnlyMember();
template struct Emit<void (*)(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &), &hkVector4UtilImpl<float>::dot4_4vs4>;
