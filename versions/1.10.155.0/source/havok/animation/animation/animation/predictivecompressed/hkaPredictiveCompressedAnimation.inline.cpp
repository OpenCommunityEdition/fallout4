// The inline functions and templates of headers that the original's compiler wrote out for hkaPredictiveCompressedAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/animation/animation/animation/predictivecompressed/hkapredictivecompressedanimation.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::constructWithCopy<hkaPredictiveCompressedAnimation::TrackCompressionParams>(hkaPredictiveCompressedAnimation::TrackCompressionParams *, int, hkaPredictiveCompressedAnimation::TrackCompressionParams const &, hkTrait::TraitBool<0>);
template hkaPredictiveCompressedAnimation::TrackCompressionParams const * hkAddByteOffsetConst<hkaPredictiveCompressedAnimation::TrackCompressionParams>(hkaPredictiveCompressedAnimation::TrackCompressionParams const *, __int64);
template hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>();
template hkArrayBase<hkaPredictiveCompressedAnimation::TrackCompressionParams>::hkArrayBase<hkaPredictiveCompressedAnimation::TrackCompressionParams>();
template hkFixedArray<unsigned char>::hkFixedArray<unsigned char>();
template hkLocalBuffer<unsigned char>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<unsigned char>::~hkLocalBuffer<unsigned char>();
template unsigned char & hkFixedArray<unsigned char>::operator[](int);
template void hkArrayBase<hkaPredictiveCompressedAnimation::TrackCompressionParams>::_pushBack(hkMemoryAllocator &, hkaPredictiveCompressedAnimation::TrackCompressionParams const &);
template void hkArrayBase<unsigned short>::_setData(unsigned short *, int, int, hkTrait::TraitBool<1>);
template unsigned char * hkFixedArray<unsigned char>::begin();
template void hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::pushBack(hkaPredictiveCompressedAnimation::TrackCompressionParams const &);
template void hkArrayBase<unsigned short>::setDataUserFree(unsigned short *, int, int);
template unsigned char * hkPadSpu<unsigned char *>::val() const;
