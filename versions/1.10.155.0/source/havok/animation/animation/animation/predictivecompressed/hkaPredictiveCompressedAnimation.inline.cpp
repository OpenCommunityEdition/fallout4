// The inline functions and templates of headers that the original's compiler wrote out for hkaPredictiveCompressedAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaPredictiveCompressedAnimation;
class __declspec(dllexport) hkIntVector;

#include <xmmintrin.h>
#include "havok/animation/animation/animation/predictivecompressed/hkapredictivecompressedanimation.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkArrayUtil::constructWithCopy<hkaPredictiveCompressedAnimation::TrackCompressionParams>(hkaPredictiveCompressedAnimation::TrackCompressionParams *, int, hkaPredictiveCompressedAnimation::TrackCompressionParams const &, hkTrait::TraitBool<0>);
template void hkaAnimation::DataChunk::getArray<unsigned short>(hkArray<unsigned short, hkContainerHeapAllocator> &) const;
template void hkaAnimation::DataChunk::getArray<float>(hkArray<float, hkContainerHeapAllocator> &) const;
template unsigned char const * hkaAnimation::DataChunk::getPtr<unsigned char const>() const;
template hkaPredictiveCompressedAnimation const * hkaAnimation::DataChunk::getPtr<hkaPredictiveCompressedAnimation>() const;
template hkaPredictiveCompressedAnimation::TrackCompressionParams const * hkAddByteOffsetConst<hkaPredictiveCompressedAnimation::TrackCompressionParams>(hkaPredictiveCompressedAnimation::TrackCompressionParams const *, __int64);
template void hkaAnimation::DataChunk::setArray<unsigned short>(hkArray<unsigned short, hkContainerHeapAllocator> const &);
template void hkaAnimation::DataChunk::setArray<float>(hkArray<float, hkContainerHeapAllocator> const &);
template void hkaAnimation::DataChunk::setObject<hkaPredictiveCompressedAnimation>(hkaPredictiveCompressedAnimation const *);
template hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkaPredictiveCompressedAnimation::TrackCompressionParams>::hkArrayBase();
template hkFixedArray<unsigned char>::hkFixedArray();
template hkLocalBuffer<unsigned char>::hkLocalBuffer(int, char const *);
template hkLocalBuffer<unsigned char>::~hkLocalBuffer();
template unsigned char & hkFixedArray<unsigned char>::operator[](int);
template void hkArrayBase<hkaPredictiveCompressedAnimation::TrackCompressionParams>::_pushBack(hkMemoryAllocator &, hkaPredictiveCompressedAnimation::TrackCompressionParams const &);
template void hkArrayBase<unsigned short>::_setData(unsigned short *, int, int, hkTrait::TraitBool<1>);
template unsigned char * hkFixedArray<unsigned char>::begin();
template void hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::pushBack(hkaPredictiveCompressedAnimation::TrackCompressionParams const &);
template void hkArrayBase<unsigned short>::setDataUserFree(unsigned short *, int, int);
template struct Emit<void (*)(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &), &hkVector4UtilImpl<float>::transpose>;
template unsigned char * hkPadSpu<unsigned char *>::val() const;
