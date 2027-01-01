// The inline functions and templates of headers that the original's compiler wrote out for hkaSplineCompressedAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/animation/animation/animation/splinecompressed/hkasplinecompressedanimation.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template void hkVector4f::load<2>(float const *);
template void hkVector4f::store<1, 1>(float *) const;
template hkaSplineCompressedAnimation::TrackCompressionParams const & hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::operator[](int) const;
template int hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::getSize() const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
#endif
