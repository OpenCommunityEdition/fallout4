// The inline functions and templates of headers that the original's compiler wrote out for hkaSplineCompressedAnimationCtor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaSplineCompressedAnimation;

#include <xmmintrin.h>
#include "havok/animation/animation/animation/splinecompressed/hkasplinecompressedanimation.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkArrayUtil::constructWithCopy<hkaSplineCompressedAnimation::TrackCompressionParams>(hkaSplineCompressedAnimation::TrackCompressionParams *, int, hkaSplineCompressedAnimation::TrackCompressionParams const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaSplineCompressedAnimation::TrackCompressionParams>(hkaSplineCompressedAnimation::TrackCompressionParams *, int, hkTrait::TraitBool<0>);
template hkaSplineCompressedAnimation::TrackCompressionParams const * hkAddByteOffsetConst<hkaSplineCompressedAnimation::TrackCompressionParams>(hkaSplineCompressedAnimation::TrackCompressionParams const *, __int64);
template hkArray<float, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkaSplineCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::hkArrayBase();
template hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, unsigned char>::hkEnum();
template hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization, unsigned char>::hkEnum();
template hkArray<hkaSplineCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::~hkArrayBase();
template void hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, unsigned char>::operator=(hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization);
template void hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization, unsigned char>::operator=(hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization);
template void hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::_pushBack(hkMemoryAllocator &, hkaSplineCompressedAnimation::TrackCompressionParams const &);
template void hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::clear();
template void hkArray<hkaSplineCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::getCapacity() const;
template void hkArray<hkaSplineCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::pushBack(hkaSplineCompressedAnimation::TrackCompressionParams const &);
