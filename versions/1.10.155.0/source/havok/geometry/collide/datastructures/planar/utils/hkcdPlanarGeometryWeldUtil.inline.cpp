// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometryWeldUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <emmintrin.h>
#include "havok/common/base/algorithm/collide/1axissweep/hk1axissweep.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/largeint/hksimdint.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128d (*phkMath_twoFabs)(const __m128d &) = &hkMath::twoFabs;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
__int64 (*phkMath_abs___int64)(__int64) = &hkMath::abs<__int64>;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template int hkArrayBase<hk1AxisSweep::AabbInt>::getSize() const;
