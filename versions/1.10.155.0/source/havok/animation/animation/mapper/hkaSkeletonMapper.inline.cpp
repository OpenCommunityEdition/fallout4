// The inline functions and templates of headers that the original's compiler wrote out for hkaSkeletonMapper.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaSkeletonMapper;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapper.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapperdata.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
short (*phkMath_max2_short_short)(short, short) = &hkMath::max2<short, short>;
template hkaSkeletonMapperData::ChainMapping * hkMemoryAllocator::_bufAlloc<hkaSkeletonMapperData::ChainMapping>(int &);
template hkaSkeletonMapperData::PartitionMappingRange * hkMemoryAllocator::_bufAlloc<hkaSkeletonMapperData::PartitionMappingRange>(int &);
template hkaSkeletonMapperData::SimpleMapping * hkMemoryAllocator::_bufAlloc<hkaSkeletonMapperData::SimpleMapping>(int &);
template void hkMemoryAllocator::_bufFree<hkaSkeletonMapperData::ChainMapping>(void *, int);
template void hkMemoryAllocator::_bufFree<hkaSkeletonMapperData::PartitionMappingRange>(void *, int);
template void hkMemoryAllocator::_bufFree<hkaSkeletonMapperData::SimpleMapping>(void *, int);
template void hkArrayUtil::constructWithCopy<hkaSkeleton::Partition>(hkaSkeleton::Partition *, int, hkaSkeleton::Partition const &, hkTrait::TraitBool<0>);
template hkaSkeleton::Partition const * hkAddByteOffsetConst<hkaSkeleton::Partition>(hkaSkeleton::Partition const *, __int64);
template hkaSkeletonMapperData::SimpleMapping const * hkAddByteOffsetConst<hkaSkeletonMapperData::SimpleMapping>(hkaSkeletonMapperData::SimpleMapping const *, __int64);
template hkQsTransformf const * hkAddByteOffsetConst<hkQsTransformf>(hkQsTransformf const *, __int64);
template hkaSkeleton::Partition * hkAllocateStack<hkaSkeleton::Partition>(int, char const *);
template void hkDeallocateStack<hkaSkeleton::Partition>(hkaSkeleton::Partition *, int);
template hkLocalArray<hkaSkeleton::Partition>::hkLocalArray(int);
template hkLocalArray<hkaSkeleton::Partition>::~hkLocalArray();
template hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator> & hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator>::operator=(hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator> const &);
template hkArray<hkaSkeletonMapperData::PartitionMappingRange, hkContainerHeapAllocator> & hkArray<hkaSkeletonMapperData::PartitionMappingRange, hkContainerHeapAllocator>::operator=(hkArray<hkaSkeletonMapperData::PartitionMappingRange, hkContainerHeapAllocator> const &);
template hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator> & hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator>::operator=(hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator> const &);
template void hkRefPtr<hkaSkeleton const>::operator=(hkRefPtr<hkaSkeleton const> const &);
template hkBool hkEnum<hkaSkeletonMapperData::MappingType, int>::operator==(hkaSkeletonMapperData::MappingType) const;
template hkaSkeletonMapperData::ChainMapping const & hkArrayBase<hkaSkeletonMapperData::ChainMapping>::operator[](int) const;
template hkaSkeletonMapperData::PartitionMappingRange const & hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::operator[](int) const;
template struct EmitConversion<hkEnum<hkaSkeletonMapperData::MappingType, int>, hkaSkeletonMapperData::MappingType>;
template void hkArrayBase<hkaSkeleton::Partition>::_pushBack(hkMemoryAllocator &, hkaSkeleton::Partition const &);
template void hkArrayBase<short>::_setSize(hkMemoryAllocator &, int, short const &);
template void hkArrayBase<hkaSkeletonMapperData::ChainMapping>::copy(hkaSkeletonMapperData::ChainMapping *, hkaSkeletonMapperData::ChainMapping const *, int);
template void hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::copy(hkaSkeletonMapperData::PartitionMappingRange *, hkaSkeletonMapperData::PartitionMappingRange const *, int);
template void hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::copy(hkaSkeletonMapperData::SimpleMapping *, hkaSkeletonMapperData::SimpleMapping const *, int);
template hkArrayBase<hkaSkeletonMapperData::ChainMapping> & hkArrayBase<hkaSkeletonMapperData::ChainMapping>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkaSkeletonMapperData::ChainMapping> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange> & hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hkaSkeletonMapperData::SimpleMapping> & hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkaSkeletonMapperData::SimpleMapping> const &, hkTrait::TraitBool<1>);
template int hkArrayBase<hkaSkeletonMapperData::ChainMapping>::getCapacity() const;
template int hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::getCapacity() const;
template int hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::getCapacity() const;
template int hkArrayBase<hkaSkeletonMapperData::ChainMapping>::getSize() const;
template int hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::getSize() const;
template int hkLocalBuffer<short>::getSize() const;
template void hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator>::pushBack(hkaSkeleton::Partition const &);
template void hkArray<short, hkContainerHeapAllocator>::setSize(int, short const &);
template void hkArrayBase<int>::setSizeUnchecked(int);
template hkBool hkLocalArray<hkaSkeleton::Partition>::wasReallocated() const;
