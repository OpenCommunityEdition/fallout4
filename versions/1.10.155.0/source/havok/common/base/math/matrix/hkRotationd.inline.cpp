// The inline functions and templates of headers that the original's compiler wrote out for hkRotationd.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#ifdef BETAVERSION
#include <emmintrin.h>
#include <xmmintrin.h>
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int hkVector4d::allEqual<3>(hkVector4d const &, hkSimdDouble64 const &) const;
template struct Emit<const hkSimdDouble64 (hkVector4d::*)(const hkVector4d &) const, &hkVector4d::dot<3>>;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128d (*phkMath_twoFabs)(const __m128d &) = &hkMath::twoFabs;
#endif
