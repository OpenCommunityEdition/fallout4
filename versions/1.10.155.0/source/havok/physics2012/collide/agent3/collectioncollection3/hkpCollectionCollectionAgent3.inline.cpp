// The inline functions and templates of headers that the original's compiler wrote out for hkpCollectionCollectionAgent3.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpListShape;

#include <xmmintrin.h>
#include "havok/common/base/algorithm/collide/1axissweep/hk1axissweep.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template hk1AxisSweep::AabbInt * hkAllocateStack<hk1AxisSweep::AabbInt>(int, char const *);

template void hkDeallocateStack<hk1AxisSweep::AabbInt>(hk1AxisSweep::AabbInt *, int);


template void hkAlgorithm::quickSort<hk1AxisSweep::AabbInt>(hk1AxisSweep::AabbInt *, int);
template void hkAlgorithm::quickSort<hk1AxisSweep::AabbInt, hkAlgorithm::less<hk1AxisSweep::AabbInt>>(hk1AxisSweep::AabbInt *, int, hkAlgorithm::less<hk1AxisSweep::AabbInt>);


template struct Emit<unsigned int & (hk1AxisSweep::AabbInt::*)(), &hk1AxisSweep::AabbInt::getKey>;

