// The inline functions and templates of headers that the original's compiler wrote out for hkaSkeletonMapperUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVector4fComparison;

#include <xmmintrin.h>
#include "havok/animation/animation/mapper/hkaskeletonmapperutils.h"
#include "havok/animation/animation/mapper/hkaskeletonmapperutils.local.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapperdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
unsigned int (*phkMath_intInRange)(int, int, int) = &hkMath::intInRange;
template void hkArrayUtil::construct<Match>(Match *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkaSkeletonMapperData::ChainMapping>(hkaSkeletonMapperData::ChainMapping *, int, hkaSkeletonMapperData::ChainMapping const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<hkaSkeletonMapperData::SimpleMapping>(hkaSkeletonMapperData::SimpleMapping *, int, hkaSkeletonMapperData::SimpleMapping const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<hkaSkeletonMapperUtils::UserChain>(hkaSkeletonMapperUtils::UserChain *, int, hkaSkeletonMapperUtils::UserChain const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkaSkeletonMapperUtils::UserMapping>(hkaSkeletonMapperUtils::UserMapping *, int, hkaSkeletonMapperUtils::UserMapping const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkaSkeletonMapperData::ChainMapping>(hkaSkeletonMapperData::ChainMapping *, int, hkaSkeletonMapperData::ChainMapping const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkaSkeletonMapperData::PartitionMappingRange>(hkaSkeletonMapperData::PartitionMappingRange *, int, hkaSkeletonMapperData::PartitionMappingRange const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<Match>(Match *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaSkeletonMapperUtils::UserChain>(hkaSkeletonMapperUtils::UserChain *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaSkeletonMapperUtils::UserMapping>(hkaSkeletonMapperUtils::UserMapping *, int, hkTrait::TraitBool<0>);
template hkArray<short, hkContainerHeapAllocator>::hkArray(int, short const &);
template hkArray<Match, hkContainerHeapAllocator>::hkArray();
template hkArray<hkaSkeletonMapperUtils::UserChain, hkContainerHeapAllocator>::hkArray();
template hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator>::hkArray();
template hkArray<hkQsTransformf, hkContainerHeapAllocator>::hkArray(int);
template hkArrayBase<Match>::hkArrayBase();
template hkArrayBase<hkaSkeletonMapperUtils::UserChain>::hkArrayBase();
template hkArrayBase<hkaSkeletonMapperUtils::UserMapping>::hkArrayBase();
template hkArray<Match, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkaSkeletonMapperUtils::UserChain, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<Match>::~hkArrayBase();
template hkArrayBase<hkaSkeletonMapperUtils::UserChain>::~hkArrayBase();
template hkArrayBase<hkaSkeletonMapperUtils::UserMapping>::~hkArrayBase();
template hkArray<hkaSkeletonMapperUtils::UserChain, hkContainerHeapAllocator> & hkArray<hkaSkeletonMapperUtils::UserChain, hkContainerHeapAllocator>::operator=(hkArray<hkaSkeletonMapperUtils::UserChain, hkContainerHeapAllocator> const &);
template hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator> & hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator>::operator=(hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator> const &);
template hkBool hkEnum<hkaSkeletonMapperUtils::ExtractedMotionParams::ExtractedMotionMode, int>::operator==(hkaSkeletonMapperUtils::ExtractedMotionParams::ExtractedMotionMode) const;
template hkBool hkEnum<hkaSkeletonMapperData::MappingType, int>::operator!=(hkaSkeletonMapperData::MappingType) const;
template hkaSkeletonMapperData::ChainMapping & hkArrayBase<hkaSkeletonMapperData::ChainMapping>::operator[](int);
template Match & hkArrayBase<Match>::operator[](int);
template hkaSkeletonMapperData::PartitionMappingRange & hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::operator[](int);
template hkaSkeletonMapperData::SimpleMapping & hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::operator[](int);
template hkaSkeletonMapperUtils::UserChain & hkArrayBase<hkaSkeletonMapperUtils::UserChain>::operator[](int);
template hkaSkeletonMapperUtils::UserMapping const & hkArrayBase<hkaSkeletonMapperUtils::UserMapping>::operator[](int) const;
template void hkArrayBase<Match>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaSkeletonMapperUtils::UserChain>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaSkeletonMapperUtils::UserMapping>::_clearAndDeallocate(hkMemoryAllocator &);
template Match & hkArrayBase<Match>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_insertAt(hkMemoryAllocator &, int, hkaSkeletonMapperData::ChainMapping const &);
template void hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_insertAt(hkMemoryAllocator &, int, hkaSkeletonMapperData::ChainMapping const *, int);
template void hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_insertAt(hkMemoryAllocator &, int, hkaSkeletonMapperData::SimpleMapping const &);
template void hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_insertAt(hkMemoryAllocator &, int, hkaSkeletonMapperData::SimpleMapping const *, int);
template void hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_pushBack(hkMemoryAllocator &, hkaSkeletonMapperData::ChainMapping const &);
template hkResult hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkaSkeletonMapperUtils::UserChain>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkaSkeletonMapperUtils::UserMapping>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::_setSize(hkMemoryAllocator &, int, hkaSkeletonMapperData::PartitionMappingRange const &);
template void hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_spliceInto(hkMemoryAllocator &, int, int, hkaSkeletonMapperData::ChainMapping const *, int);
template void hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_spliceInto(hkMemoryAllocator &, int, int, hkaSkeletonMapperData::SimpleMapping const *, int);
template hkaSkeletonMapperData::SimpleMapping & hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::back();
template void hkArrayBase<Match>::clear();
template void hkArrayBase<hkaSkeletonMapperUtils::UserChain>::clear();
template void hkArrayBase<hkaSkeletonMapperUtils::UserMapping>::clear();
template void hkArray<Match, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkaSkeletonMapperUtils::UserChain, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkaSkeletonMapperUtils::UserChain>::copy(hkaSkeletonMapperUtils::UserChain *, hkaSkeletonMapperUtils::UserChain const *, int);
template void hkArrayBase<hkaSkeletonMapperUtils::UserMapping>::copy(hkaSkeletonMapperUtils::UserMapping *, hkaSkeletonMapperUtils::UserMapping const *, int);
template hkArrayBase<hkaSkeletonMapperUtils::UserChain> & hkArrayBase<hkaSkeletonMapperUtils::UserChain>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkaSkeletonMapperUtils::UserChain> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkaSkeletonMapperUtils::UserMapping> & hkArrayBase<hkaSkeletonMapperUtils::UserMapping>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkaSkeletonMapperUtils::UserMapping> const &, hkTrait::TraitBool<0>);
template Match & hkArray<Match, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<Match>::getCapacity() const;
template int hkArrayBase<hkaSkeletonMapperUtils::UserChain>::getCapacity() const;
template int hkArrayBase<hkaSkeletonMapperUtils::UserMapping>::getCapacity() const;
template int hkArrayBase<Match>::getSize() const;
template int hkArrayBase<hkaSkeletonMapperUtils::UserChain>::getSize() const;
template int hkArrayBase<hkaSkeletonMapperUtils::UserMapping>::getSize() const;
template void hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator>::pushBack(hkaSkeletonMapperData::ChainMapping const &);
template void hkArray<hkaSkeletonMapperData::PartitionMappingRange, hkContainerHeapAllocator>::setSize(int, hkaSkeletonMapperData::PartitionMappingRange const &);
