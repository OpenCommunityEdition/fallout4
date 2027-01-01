// The inline functions and templates of headers that the original's compiler wrote out for hkaSplineCompressedAnimationCtor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/animation/animation/animation/splinecompressed/hkasplinecompressedanimation.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::constructWithCopy<hkaSplineCompressedAnimation::TrackCompressionParams>(hkaSplineCompressedAnimation::TrackCompressionParams *, int, hkaSplineCompressedAnimation::TrackCompressionParams const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaSplineCompressedAnimation::TrackCompressionParams>(hkaSplineCompressedAnimation::TrackCompressionParams *, int, hkTrait::TraitBool<0>);
template hkaSplineCompressedAnimation::TrackCompressionParams const * hkAddByteOffsetConst<hkaSplineCompressedAnimation::TrackCompressionParams>(hkaSplineCompressedAnimation::TrackCompressionParams const *, __int64);
template hkArray<hkaSplineCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::hkArray<hkaSplineCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>();
template hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>();
template hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, unsigned char>::hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, unsigned char>();
template hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization, unsigned char>::hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization, unsigned char>();
template hkArray<hkaSplineCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::~hkArray<hkaSplineCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>();
template hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::~hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>();
template void hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, unsigned char>::operator=(hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization);
template void hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization, unsigned char>::operator=(hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization);
template void hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::_pushBack(hkMemoryAllocator &, hkaSplineCompressedAnimation::TrackCompressionParams const &);
template void hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::clear();
template void hkArray<hkaSplineCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::getCapacity() const;
template void hkArray<hkaSplineCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::pushBack(hkaSplineCompressedAnimation::TrackCompressionParams const &);
