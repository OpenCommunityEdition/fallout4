// The inline functions and templates of headers that the original's compiler wrote out for hkTransformf.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix3f;
class __declspec(dllexport) hkTransformf;

#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template void hkVector4f::load<4>(double const *);
template void hkVector4f::store<4>(float *) const;
template void hkVector4f::store<4>(double *) const;

#ifdef BETAVERSION
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#endif
