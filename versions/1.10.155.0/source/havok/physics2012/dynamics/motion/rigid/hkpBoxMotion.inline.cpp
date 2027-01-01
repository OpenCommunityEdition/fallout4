// The inline functions and templates of headers that the original's compiler wrote out for hkpBoxMotion.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkmatrix3util.h"
#include "havok/common/base/math/vector/hkvector4f.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template void hkMatrix3UtilImpl<float>::_setDiagonal(hkVector4f const &, hkMatrix3f &);
