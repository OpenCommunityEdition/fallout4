// The inline functions and templates of headers that the original's compiler wrote out for BSComputeAddBoneAnimModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSComputeAddBoneAnimModifier;

#include <xmmintrin.h>
#include "havok/behavior/custom/modifier/bscomputeaddboneanim/bscomputeaddboneanimmodifier.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
