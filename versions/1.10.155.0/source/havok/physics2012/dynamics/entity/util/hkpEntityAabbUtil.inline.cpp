// The inline functions and templates of headers that the original's compiler wrote out for hkpEntityAabbUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
template void hkIntVector::setComponent<3>(int);
template void hkIntVector::setPermutation<4131>(hkIntVector const &);
#endif
