// The inline functions and templates of headers that the original's compiler wrote out for hkaReferencePoseAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaAnimation;
class __declspec(dllexport) hkaAnnotationTrack;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaannotationtrack.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::destruct<hkaAnnotationTrack::Annotation>(hkaAnnotationTrack::Annotation *, int, hkTrait::TraitBool<0>);
template hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>::hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>();
template hkArrayBase<hkaAnnotationTrack>::hkArrayBase<hkaAnnotationTrack>();
template hkEnum<hkaAnimation::AnimationType, int>::hkEnum(hkaAnimation::AnimationType);
template hkRefPtr<hkaAnimatedReferenceFrame const>::hkRefPtr<hkaAnimatedReferenceFrame const>();
template hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator>::~hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator>();
template hkArrayBase<hkaAnnotationTrack::Annotation>::~hkArrayBase<hkaAnnotationTrack::Annotation>();
template hkArrayBase<hkaAnnotationTrack>::~hkArrayBase<hkaAnnotationTrack>();
template hkRefPtr<hkaAnimatedReferenceFrame const>::~hkRefPtr<hkaAnimatedReferenceFrame const>();
template void hkEnum<hkaAnimation::AnimationType, int>::operator=(hkaAnimation::AnimationType);
template void hkRefPtr<hkaAnimatedReferenceFrame const>::operator=(hkaAnimatedReferenceFrame const *);
template hkaAnimatedReferenceFrame const * hkRefPtr<hkaAnimatedReferenceFrame const>::operator->() const;
template void hkArrayBase<hkaAnnotationTrack::Annotation>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaAnnotationTrack::Annotation>::clear();
template void hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkaAnnotationTrack::Annotation>::getCapacity() const;
template int hkArrayBase<hkaAnnotationTrack>::getCapacity() const;
