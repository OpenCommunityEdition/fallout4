// The inline functions and templates of headers that the original's compiler wrote out for hkDisplaySphere.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDisplaySphere;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/visualize/shape/hkdisplaygeometry.h"
#include "havok/common/visualize/shape/hkdisplaysphere.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
