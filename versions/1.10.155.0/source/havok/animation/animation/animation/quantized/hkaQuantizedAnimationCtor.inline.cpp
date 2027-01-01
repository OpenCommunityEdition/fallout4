// The inline functions and templates of headers that the original's compiler wrote out for hkaQuantizedAnimationCtor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaQuantizedAnimation;

#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/quantized/hkaquantizedanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkaQuantizedAnimationBuilder::Range * hkMemoryAllocator::_bufAlloc<hkaQuantizedAnimationBuilder::Range>(int &);
template hkaQuantizedAnimation::TrackCompressionParams * hkMemoryAllocator::_bufAlloc<hkaQuantizedAnimation::TrackCompressionParams>(int &);
template void hkArrayUtil::construct<hkaQuantizedAnimationBuilder::Range>(hkaQuantizedAnimationBuilder::Range *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkaQuantizedAnimation::TrackCompressionParams>(hkaQuantizedAnimation::TrackCompressionParams *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkaQuantizedAnimationBuilder::DynamicRotation>(hkaQuantizedAnimationBuilder::DynamicRotation *, int, hkaQuantizedAnimationBuilder::DynamicRotation const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkaQuantizedAnimationBuilder::DynamicScalar>(hkaQuantizedAnimationBuilder::DynamicScalar *, int, hkaQuantizedAnimationBuilder::DynamicScalar const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkaQuantizedAnimationBuilder::StaticRotation>(hkaQuantizedAnimationBuilder::StaticRotation *, int, hkaQuantizedAnimationBuilder::StaticRotation const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkaQuantizedAnimationBuilder::StaticScalar>(hkaQuantizedAnimationBuilder::StaticScalar *, int, hkaQuantizedAnimationBuilder::StaticScalar const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkaQuantizedAnimation::TrackCompressionParams>(hkaQuantizedAnimation::TrackCompressionParams *, int, hkaQuantizedAnimation::TrackCompressionParams const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaQuantizedAnimationBuilder::DynamicRotation>(hkaQuantizedAnimationBuilder::DynamicRotation *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaQuantizedAnimationBuilder::DynamicScalar>(hkaQuantizedAnimationBuilder::DynamicScalar *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaQuantizedAnimationBuilder::Range>(hkaQuantizedAnimationBuilder::Range *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaQuantizedAnimationBuilder::StaticRotation>(hkaQuantizedAnimationBuilder::StaticRotation *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaQuantizedAnimationBuilder::StaticScalar>(hkaQuantizedAnimationBuilder::StaticScalar *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaQuantizedAnimation::TrackCompressionParams>(hkaQuantizedAnimation::TrackCompressionParams *, int, hkTrait::TraitBool<0>);
template hkaQuantizedAnimationBuilder::DynamicRotation const * hkAddByteOffsetConst<hkaQuantizedAnimationBuilder::DynamicRotation>(hkaQuantizedAnimationBuilder::DynamicRotation const *, __int64);
template hkaQuantizedAnimationBuilder::DynamicScalar const * hkAddByteOffsetConst<hkaQuantizedAnimationBuilder::DynamicScalar>(hkaQuantizedAnimationBuilder::DynamicScalar const *, __int64);
template hkaQuantizedAnimationBuilder::StaticRotation const * hkAddByteOffsetConst<hkaQuantizedAnimationBuilder::StaticRotation>(hkaQuantizedAnimationBuilder::StaticRotation const *, __int64);
template hkaQuantizedAnimationBuilder::StaticScalar const * hkAddByteOffsetConst<hkaQuantizedAnimationBuilder::StaticScalar>(hkaQuantizedAnimationBuilder::StaticScalar const *, __int64);
template hkaQuantizedAnimation::TrackCompressionParams const * hkAddByteOffsetConst<hkaQuantizedAnimation::TrackCompressionParams>(hkaQuantizedAnimation::TrackCompressionParams const *, __int64);
template void hkAlgorithm::swap<signed char>(signed char &, signed char &);
template hkArray<hkaQuantizedAnimationBuilder::DynamicRotation, hkContainerHeapAllocator>::hkArray();
template hkArray<hkaQuantizedAnimationBuilder::DynamicScalar, hkContainerHeapAllocator>::hkArray();
template hkArray<hkaQuantizedAnimationBuilder::Range, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkaQuantizedAnimationBuilder::StaticRotation, hkContainerHeapAllocator>::hkArray();
template hkArray<hkaQuantizedAnimationBuilder::StaticScalar, hkContainerHeapAllocator>::hkArray();
template hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::hkArray(int, hkaQuantizedAnimation::TrackCompressionParams const &);
template hkArrayBase<hkaQuantizedAnimationBuilder::DynamicRotation>::hkArrayBase();
template hkArrayBase<hkaQuantizedAnimationBuilder::DynamicScalar>::hkArrayBase();
template hkArrayBase<hkaQuantizedAnimationBuilder::Range>::hkArrayBase();
template hkArrayBase<hkaQuantizedAnimationBuilder::StaticRotation>::hkArrayBase();
template hkArrayBase<hkaQuantizedAnimationBuilder::StaticScalar>::hkArrayBase();
template hkArrayBase<hkaQuantizedAnimation::TrackCompressionParams>::hkArrayBase();
template hkArray<hkaQuantizedAnimationBuilder::DynamicRotation, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkaQuantizedAnimationBuilder::DynamicScalar, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkaQuantizedAnimationBuilder::Range, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkaQuantizedAnimationBuilder::StaticRotation, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkaQuantizedAnimationBuilder::StaticScalar, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkaQuantizedAnimationBuilder::DynamicRotation>::~hkArrayBase();
template hkArrayBase<hkaQuantizedAnimationBuilder::DynamicScalar>::~hkArrayBase();
template hkArrayBase<hkaQuantizedAnimationBuilder::Range>::~hkArrayBase();
template hkArrayBase<hkaQuantizedAnimationBuilder::StaticRotation>::~hkArrayBase();
template hkArrayBase<hkaQuantizedAnimationBuilder::StaticScalar>::~hkArrayBase();
template hkArrayBase<hkaQuantizedAnimation::TrackCompressionParams>::~hkArrayBase();
template hkaQuantizedAnimationBuilder::DynamicRotation const & hkArrayBase<hkaQuantizedAnimationBuilder::DynamicRotation>::operator[](int) const;
template hkaQuantizedAnimationBuilder::DynamicScalar const & hkArrayBase<hkaQuantizedAnimationBuilder::DynamicScalar>::operator[](int) const;
template hkaQuantizedAnimationBuilder::Range & hkArrayBase<hkaQuantizedAnimationBuilder::Range>::operator[](int);
template hkaQuantizedAnimationBuilder::StaticRotation const & hkArrayBase<hkaQuantizedAnimationBuilder::StaticRotation>::operator[](int) const;
template hkaQuantizedAnimationBuilder::StaticScalar const & hkArrayBase<hkaQuantizedAnimationBuilder::StaticScalar>::operator[](int) const;
template hkaQuantizedAnimation::TrackCompressionParams & hkArrayBase<hkaQuantizedAnimation::TrackCompressionParams>::operator[](int);
template hkaQuantizedAnimation::TrackCompressionParams const & hkArrayBase<hkaQuantizedAnimation::TrackCompressionParams>::operator[](int) const;
template void hkArrayBase<hkaQuantizedAnimationBuilder::DynamicRotation>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaQuantizedAnimationBuilder::DynamicScalar>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaQuantizedAnimationBuilder::Range>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaQuantizedAnimationBuilder::StaticRotation>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaQuantizedAnimationBuilder::StaticScalar>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaQuantizedAnimation::TrackCompressionParams>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaQuantizedAnimationBuilder::DynamicRotation>::_pushBack(hkMemoryAllocator &, hkaQuantizedAnimationBuilder::DynamicRotation const &);
template void hkArrayBase<hkaQuantizedAnimationBuilder::DynamicScalar>::_pushBack(hkMemoryAllocator &, hkaQuantizedAnimationBuilder::DynamicScalar const &);
template void hkArrayBase<hkaQuantizedAnimationBuilder::StaticRotation>::_pushBack(hkMemoryAllocator &, hkaQuantizedAnimationBuilder::StaticRotation const &);
template void hkArrayBase<hkaQuantizedAnimationBuilder::StaticScalar>::_pushBack(hkMemoryAllocator &, hkaQuantizedAnimationBuilder::StaticScalar const &);
template void hkArrayBase<hkaQuantizedAnimationBuilder::Range>::_setDataUnchecked(hkaQuantizedAnimationBuilder::Range *, int, int);
template void hkArrayBase<hkaQuantizedAnimation::TrackCompressionParams>::_setDataUnchecked(hkaQuantizedAnimation::TrackCompressionParams *, int, int);
template hkaQuantizedAnimationBuilder::Range * hkArrayBase<hkaQuantizedAnimationBuilder::Range>::begin();
template void hkArrayBase<hkaQuantizedAnimationBuilder::DynamicRotation>::clear();
template void hkArrayBase<hkaQuantizedAnimationBuilder::DynamicScalar>::clear();
template void hkArrayBase<hkaQuantizedAnimationBuilder::Range>::clear();
template void hkArrayBase<hkaQuantizedAnimationBuilder::StaticRotation>::clear();
template void hkArrayBase<hkaQuantizedAnimationBuilder::StaticScalar>::clear();
template void hkArrayBase<hkaQuantizedAnimation::TrackCompressionParams>::clear();
template void hkArray<hkaQuantizedAnimationBuilder::DynamicRotation, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkaQuantizedAnimationBuilder::DynamicScalar, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkaQuantizedAnimationBuilder::Range, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkaQuantizedAnimationBuilder::StaticRotation, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkaQuantizedAnimationBuilder::StaticScalar, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkaQuantizedAnimationBuilder::DynamicRotation>::getCapacity() const;
template int hkArrayBase<hkaQuantizedAnimationBuilder::DynamicScalar>::getCapacity() const;
template int hkArrayBase<hkaQuantizedAnimationBuilder::Range>::getCapacity() const;
template int hkArrayBase<hkaQuantizedAnimationBuilder::StaticRotation>::getCapacity() const;
template int hkArrayBase<hkaQuantizedAnimationBuilder::StaticScalar>::getCapacity() const;
template int hkArrayBase<hkaQuantizedAnimation::TrackCompressionParams>::getCapacity() const;
template int hkArrayBase<hkaQuantizedAnimationBuilder::DynamicRotation>::getSize() const;
template int hkArrayBase<hkaQuantizedAnimationBuilder::DynamicScalar>::getSize() const;
template int hkArrayBase<hkaQuantizedAnimationBuilder::StaticRotation>::getSize() const;
template int hkArrayBase<hkaQuantizedAnimationBuilder::StaticScalar>::getSize() const;
template int hkArrayBase<hkaQuantizedAnimation::TrackCompressionParams>::getSize() const;
template void hkArray<hkaQuantizedAnimationBuilder::DynamicRotation, hkContainerHeapAllocator>::pushBack(hkaQuantizedAnimationBuilder::DynamicRotation const &);
template void hkArray<hkaQuantizedAnimationBuilder::DynamicScalar, hkContainerHeapAllocator>::pushBack(hkaQuantizedAnimationBuilder::DynamicScalar const &);
template void hkArray<hkaQuantizedAnimationBuilder::StaticRotation, hkContainerHeapAllocator>::pushBack(hkaQuantizedAnimationBuilder::StaticRotation const &);
template void hkArray<hkaQuantizedAnimationBuilder::StaticScalar, hkContainerHeapAllocator>::pushBack(hkaQuantizedAnimationBuilder::StaticScalar const &);
