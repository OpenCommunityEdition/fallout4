// The inline functions and templates of headers that the original's compiler wrote out for hkbComputeWorldFromModelModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbComputeWorldFromModelModifier;

#include <xmmintrin.h>
#include "havok/behavior/utilities/modifier/computeworldfrommodel/hkbcomputeworldfrommodelmodifier.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
