// The inline functions and templates of headers that the original's compiler wrote out for hkVector4f.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkQTransformf;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qtransform/hkqtransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
