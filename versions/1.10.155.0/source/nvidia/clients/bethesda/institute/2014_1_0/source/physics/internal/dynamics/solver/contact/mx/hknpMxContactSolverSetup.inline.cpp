// The inline functions and templates of headers that the original's compiler wrote out for hknpMxContactSolverSetup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkhalf8util.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxvectorutil.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkHalf8Util_unpackFirstInterleaved)(const hkVector4f &, hkVector4f &) = &hkHalf8Util::unpackFirstInterleaved;
void (*phkHalf8Util_unpackSecondInterleaved)(const hkVector4f &, hkVector4f &) = &hkHalf8Util::unpackSecondInterleaved;
unsigned char (*phkMath_max2_unsigned_char_unsigned_char)(unsigned char, unsigned char) = &hkMath::max2<unsigned char, unsigned char>;
