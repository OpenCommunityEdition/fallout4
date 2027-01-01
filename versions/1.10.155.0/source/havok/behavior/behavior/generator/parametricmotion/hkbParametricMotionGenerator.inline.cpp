// The inline functions and templates of headers that the original's compiler wrote out for hkbParametricMotionGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::constructWithArray<hkSimdFloat32>(hkSimdFloat32 *, int, hkSimdFloat32 const *, hkTrait::TraitBool<0>);
template hkBool hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum, signed char>::operator==(hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum) const;
template hkBool hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum, signed char>::operator!=(hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum) const;
template hkSimdFloat32 * hkArrayBase<hkSimdFloat32>::_expandBy(hkMemoryAllocator &, int);
template hkSimdFloat32 const * hkArrayBase<hkSimdFloat32>::begin() const;
template void hkArrayBase<hkSimdFloat32>::copy(hkSimdFloat32 *, hkSimdFloat32 const *, int);
template hkArrayBase<hkSimdFloat32> & hkArrayBase<hkSimdFloat32>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkSimdFloat32> const &, hkTrait::TraitBool<0>);
template hkSimdFloat32 * hkArray<hkSimdFloat32, hkContainerHeapAllocator>::expandBy(int);
template int hkArrayBase<hkSimdFloat32>::getSize() const;
