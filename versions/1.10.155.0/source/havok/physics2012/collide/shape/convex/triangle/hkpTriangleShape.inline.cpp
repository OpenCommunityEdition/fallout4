// The inline functions and templates of headers that the original's compiler wrote out for hkpTriangleShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkSphere;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/common/base/types/hkbasetypes.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkSimdFloat32 const hkSimdFloat32::getConstant<19>();
template hkVector4f const * hkAddByteOffsetConst<hkVector4f>(hkVector4f const *, __int64);
template struct Emit<void (*)(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &), &hkVector4UtilImpl<float>::dot3_1vs4>;
#endif
