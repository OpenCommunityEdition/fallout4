// The inline functions and templates of headers that the original's compiler wrote out for hkpBoxShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkVector4f;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template int hkVector4f::findComponent<3>(hkSimdFloat32 const &) const;
#endif
