// The inline functions and templates of headers that the original's compiler wrote out for hkpHingeLimitsData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpHingeLimitsData;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/physics/constraint/data/hingelimits/hkphingelimitsdata.h"
#include "havok/source/physics/constraint/data/hingelimits/hkphingelimitsdata.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
