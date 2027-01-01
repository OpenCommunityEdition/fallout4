// The inline functions and templates of headers that the original's compiler wrote out for hkpMoppDefaultSplitter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpMoppSplitter;
class __declspec(dllexport) hkpMoppDefaultSplitter;
class __declspec(dllexport) hkpMoppNodeMgr;
class __declspec(dllexport) hkpMoppBasicNode;

#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

int (*phkMath_hkToIntFast)(const float) = &hkMath::hkToIntFast;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
unsigned int (*phkMath_max2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::max2<unsigned int, unsigned int>;









