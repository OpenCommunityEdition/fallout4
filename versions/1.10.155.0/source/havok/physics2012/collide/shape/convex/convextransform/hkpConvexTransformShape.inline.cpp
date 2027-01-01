// The inline functions and templates of headers that the original's compiler wrote out for hkpConvexTransformShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpConvexTransformShapeBase;
class __declspec(dllexport) hkpSingleShapeContainer;
class __declspec(dllexport) hkpConvexTransformShape;
class __declspec(dllexport) hkSphere;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/physics2012/collide/shape/query/hkpshaperaycastoutput.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template unsigned int hkVector4f::allLess<3>(hkVector4f const &) const;
template void hkVector4f::setDiv<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)1>(hkVector4f const &, hkVector4f const &);
template void hkVector4f::setHorizontalMin<3>(hkVector4f const &);
template void hkVector4f::store<1>(float *) const;
