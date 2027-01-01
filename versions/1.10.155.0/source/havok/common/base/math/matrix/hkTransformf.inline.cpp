// The inline functions and templates of headers that the original's compiler wrote out for hkTransformf.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix3f;
class __declspec(dllexport) hkTransformf;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkmatrix3util.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/matrix/hktransformutil.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/math/matrix/hktransformutil.h"

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkVector4f::load<4>(double const *);
template void hkVector4f::store<4>(float *) const;
template void hkVector4f::store<4>(double *) const;
template void hkMatrix3UtilImpl<float>::_computeMulInverse(hkMatrix3f const &, hkRotationf const &, hkMatrix3f &);
template void hkTransformUtilImpl<float>::_computeMulInverse(hkTransformf const &, hkTransformf const &, hkTransformf &);
template void hkMatrix3UtilImpl<float>::_setDiagonal(hkVector4f const &, hkMatrix3f &);
