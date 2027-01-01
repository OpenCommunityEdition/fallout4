// The inline functions and templates of headers that the original's compiler wrote out for hkaPredictiveCompressedAnimationCtor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/animation/animation/animation/predictivecompressed/hkapredictivecompressedanimation.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> * hkMemoryAllocator::_bufAlloc<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>(int &);
template void hkArrayUtil::construct<hkArray<short, hkContainerTempAllocator>>(hkArray<short, hkContainerTempAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>(hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> *, int, hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaPredictiveCompressedAnimation::TrackCompressionParams>(hkaPredictiveCompressedAnimation::TrackCompressionParams *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<short, hkContainerTempAllocator>>(hkArray<short, hkContainerTempAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>(hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> *, int, hkTrait::TraitBool<0>);
template hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> const * hkAddByteOffsetConst<hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int>>(hkEnum<hkaPredictiveCompressedAnimation::StorageClass, int> const *, __int64);
