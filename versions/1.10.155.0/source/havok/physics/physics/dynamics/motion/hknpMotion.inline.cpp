// The inline functions and templates of headers that the original's compiler wrote out for hknpMotion.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix3f;

#include "havok/common/base/math/matrix/hkmatrix3f.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
