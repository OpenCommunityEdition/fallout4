// The inline functions and templates of headers that the original's compiler wrote out for hkpWorldOperationUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/common/base/math/swepttransform/hkswepttransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkDeallocateStack<signed char>(signed char *, int);
#endif
