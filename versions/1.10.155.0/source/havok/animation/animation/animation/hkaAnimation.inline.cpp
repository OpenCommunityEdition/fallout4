// The inline functions and templates of headers that the original's compiler wrote out for hkaAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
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

template void hkArrayUtil::constructWithArray<hkaAnnotationTrack::Annotation>(hkaAnnotationTrack::Annotation *, int, hkaAnnotationTrack::Annotation const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkaAnnotationTrack>(hkaAnnotationTrack *, int, hkaAnnotationTrack const *, hkTrait::TraitBool<0>);
template hkEnum<hkaAnimation::AnimationType, int>::hkEnum();
template hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator> & hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator>::operator=(hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator> const &);
template hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> & hkArray<hkaAnnotationTrack, hkContainerHeapAllocator>::operator=(hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> const &);
template void hkRefPtr<hkaAnimatedReferenceFrame const>::operator=(hkRefPtr<hkaAnimatedReferenceFrame const> const &);
template hkResult hkArrayBase<hkaAnnotationTrack::Annotation>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkaAnnotationTrack>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkaAnnotationTrack::Annotation>::copy(hkaAnnotationTrack::Annotation *, hkaAnnotationTrack::Annotation const *, int);
template void hkArrayBase<hkaAnnotationTrack>::copy(hkaAnnotationTrack *, hkaAnnotationTrack const *, int);
template hkArrayBase<hkaAnnotationTrack::Annotation> & hkArrayBase<hkaAnnotationTrack::Annotation>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkaAnnotationTrack::Annotation> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkaAnnotationTrack> & hkArrayBase<hkaAnnotationTrack>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkaAnnotationTrack> const &, hkTrait::TraitBool<0>);
