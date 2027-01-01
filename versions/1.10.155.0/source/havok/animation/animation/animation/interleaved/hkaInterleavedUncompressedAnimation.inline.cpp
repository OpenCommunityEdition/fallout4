// The inline functions and templates of headers that the original's compiler wrote out for hkaInterleavedUncompressedAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/interleaved/hkainterleaveduncompressedanimation.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
template float const * hkaAnimation::DataChunk::getPtr<float>() const;
template hkQsTransformf const * hkaAnimation::DataChunk::getPtr<hkQsTransformf>() const;
template hkaInterleavedUncompressedAnimation const * hkaAnimation::DataChunk::getPtr<hkaInterleavedUncompressedAnimation>() const;
template void hkaAnimation::DataChunk::setArray<float>(float const *, unsigned int);
template void hkaAnimation::DataChunk::setArray<hkQsTransformf>(hkQsTransformf const *, unsigned int);
template void hkaAnimation::DataChunk::setObject<hkaInterleavedUncompressedAnimation>(hkaInterleavedUncompressedAnimation const *);
