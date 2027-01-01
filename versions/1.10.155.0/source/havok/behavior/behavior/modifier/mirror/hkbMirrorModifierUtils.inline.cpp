// The inline functions and templates of headers that the original's compiler wrote out for hkbMirrorModifierUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbGeneratorPartitionInfo;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
