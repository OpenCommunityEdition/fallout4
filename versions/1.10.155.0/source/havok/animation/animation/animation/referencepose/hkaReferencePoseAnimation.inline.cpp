// The inline functions and templates of headers that the original's compiler wrote out for hkaReferencePoseAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaAnimation;
class __declspec(dllexport) hkaAnnotationTrack;
class __declspec(dllexport) hkaReferencePoseAnimation;

#include "havok/animation/animation/animation/referencepose/hkareferenceposeanimation.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaannotationtrack.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkArrayUtil::destruct<hkaAnnotationTrack::Annotation>(hkaAnnotationTrack::Annotation *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaAnnotationTrack>(hkaAnnotationTrack *, int, hkTrait::TraitBool<0>);
template hkaReferencePoseAnimation const * hkaAnimation::DataChunk::getPtr<hkaReferencePoseAnimation>() const;
template void hkaAnimation::DataChunk::setObject<hkaReferencePoseAnimation>(hkaReferencePoseAnimation const *);
template hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkaAnnotationTrack>::hkArrayBase();
template hkEnum<hkaAnimation::AnimationType, int>::hkEnum(hkaAnimation::AnimationType);
template hkRefPtr<hkaAnimatedReferenceFrame const>::hkRefPtr();
template hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkaAnnotationTrack::Annotation>::~hkArrayBase();
template hkArrayBase<hkaAnnotationTrack>::~hkArrayBase();
template hkRefPtr<hkaAnimatedReferenceFrame const>::~hkRefPtr();
template void hkEnum<hkaAnimation::AnimationType, int>::operator=(hkaAnimation::AnimationType);
template void hkRefPtr<hkaAnimatedReferenceFrame const>::operator=(hkaAnimatedReferenceFrame const *);
template hkaAnimatedReferenceFrame const * hkRefPtr<hkaAnimatedReferenceFrame const>::operator->() const;
template void hkArrayBase<hkaAnnotationTrack::Annotation>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaAnnotationTrack>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaAnnotationTrack::Annotation>::clear();
template void hkArrayBase<hkaAnnotationTrack>::clear();
template void hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkaAnnotationTrack::Annotation>::getCapacity() const;
template int hkArrayBase<hkaAnnotationTrack>::getCapacity() const;
