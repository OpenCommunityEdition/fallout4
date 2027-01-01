// The inline functions and templates of headers that the original's compiler wrote out for hkpTriangleShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkSimdFloat32;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkSimdFloat32 const hkSimdFloat32::getConstant<19>();
template hkVector4f const * hkAddByteOffsetConst<hkVector4f>(hkVector4f const *, __int64);
template void hkVector4UtilImpl<float>::dot3_1vs4(hkVector4f const &, hkVector4f const &, hkVector4f const &, hkVector4f const &, hkVector4f const &, hkVector4f &);
#endif
