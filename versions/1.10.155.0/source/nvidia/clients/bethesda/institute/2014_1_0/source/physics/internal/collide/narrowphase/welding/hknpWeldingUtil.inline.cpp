// The inline functions and templates of headers that the original's compiler wrote out for hknpWeldingUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/physics/internal/collide/narrowphase/welding/hknpweldingutil.h"
#include "havok/source/physics/physics/collide/narrowphase/hknpmanifold.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hknpManifold * hkAddByteOffset<hknpManifold>(hknpManifold *, __int64);
template void hkAlgorithm::quickSort<hknpWeldingUtil::ManifoldData>(hknpWeldingUtil::ManifoldData *, int);
template void hkAlgorithm::quickSort<hknpWeldingUtil::ManifoldData, hkAlgorithm::less<hknpWeldingUtil::ManifoldData>>(hknpWeldingUtil::ManifoldData *, int, hkAlgorithm::less<hknpWeldingUtil::ManifoldData>);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
#endif
