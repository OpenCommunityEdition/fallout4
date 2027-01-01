// The inline functions and templates of headers that the original's compiler wrote out for hkpStorageSampledHeightFieldShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpHeightFieldShape;
class __declspec(dllexport) hkpSampledHeightFieldShape;
class __declspec(dllexport) hkpStorageSampledHeightFieldShape;
class __declspec(dllexport) hkSphere;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics2012/collide/shape/heightfield/sampledheightfield/hkpsampledheightfieldshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template float * hkMemoryAllocator::_bufAlloc<float>(int &);
template void hkMemoryAllocator::_bufFree<float>(void *, int);
template void hkArrayUtil::destruct<hkpSampledHeightFieldShape::CoarseMinMaxLevel>(hkpSampledHeightFieldShape::CoarseMinMaxLevel *, int, hkTrait::TraitBool<0>);
template hkArray<hkpSampledHeightFieldShape::CoarseMinMaxLevel, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkpSampledHeightFieldShape::CoarseMinMaxLevel>::hkArrayBase();
template hkEnum<hkpSampledHeightFieldShape::HeightFieldType, unsigned char>::hkEnum();
template hkArray<hkpSampledHeightFieldShape::CoarseMinMaxLevel, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkpSampledHeightFieldShape::CoarseMinMaxLevel>::~hkArrayBase();
template hkArray<float, hkContainerHeapAllocator> & hkArray<float, hkContainerHeapAllocator>::operator=(hkArray<float, hkContainerHeapAllocator> const &);
template hkArray<hkpSampledHeightFieldShape::CoarseMinMaxLevel, hkContainerHeapAllocator> & hkArray<hkpSampledHeightFieldShape::CoarseMinMaxLevel, hkContainerHeapAllocator>::operator=(hkArray<hkpSampledHeightFieldShape::CoarseMinMaxLevel, hkContainerHeapAllocator> const &);
template void hkEnum<hkpSampledHeightFieldShape::HeightFieldType, unsigned char>::operator=(hkpSampledHeightFieldShape::HeightFieldType);
template float & hkArrayBase<float>::operator[](int);
template void hkArrayBase<hkpSampledHeightFieldShape::CoarseMinMaxLevel>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkpSampledHeightFieldShape::CoarseMinMaxLevel>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<float>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkpSampledHeightFieldShape::CoarseMinMaxLevel>::clear();
template void hkArray<hkpSampledHeightFieldShape::CoarseMinMaxLevel, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<float>::copy(float *, float const *, int);
template void hkArrayBase<hkpSampledHeightFieldShape::CoarseMinMaxLevel>::copy(hkpSampledHeightFieldShape::CoarseMinMaxLevel *, hkpSampledHeightFieldShape::CoarseMinMaxLevel const *, int);
template hkArrayBase<float> & hkArrayBase<float>::copyFromArray(hkMemoryAllocator &, hkArrayBase<float> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hkpSampledHeightFieldShape::CoarseMinMaxLevel> & hkArrayBase<hkpSampledHeightFieldShape::CoarseMinMaxLevel>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkpSampledHeightFieldShape::CoarseMinMaxLevel> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkpSampledHeightFieldShape::CoarseMinMaxLevel>::getCapacity() const;
template int hkArrayBase<float>::getSize() const;
template int hkArrayBase<hkpSampledHeightFieldShape::CoarseMinMaxLevel>::getSize() const;
template void hkArray<float, hkContainerHeapAllocator>::setSize(int);
