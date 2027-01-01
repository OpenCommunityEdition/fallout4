// The inline functions and templates of headers that the original's compiler wrote out for hkaAnimationContainerReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaAnimationContainer;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/deform/skinning/hkameshbinding.h"
#include "havok/source/animation/animation/hkaanimationcontainer.h"
#include "havok/source/animation/animation/rig/hkaboneattachment.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::destruct<hkRefPtr<hkaAnimation>>(hkRefPtr<hkaAnimation> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkaAnimationBinding>>(hkRefPtr<hkaAnimationBinding> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkaBoneAttachment>>(hkRefPtr<hkaBoneAttachment> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkaMeshBinding>>(hkRefPtr<hkaMeshBinding> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkaSkeleton>>(hkRefPtr<hkaSkeleton> *, int, hkTrait::TraitBool<0>);
template hkArray<hkRefPtr<hkaAnimation>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkaAnimationBinding>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkaBoneAttachment>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkaMeshBinding>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkaSkeleton>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkaAnimation>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkaAnimationBinding>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkaBoneAttachment>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkaMeshBinding>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkaSkeleton>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkaAnimation>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkaAnimationBinding>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkaBoneAttachment>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkaMeshBinding>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkaSkeleton>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkRefPtr<hkaAnimation>>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkaAnimationBinding>>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkaBoneAttachment>>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkaMeshBinding>>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkaSkeleton>>::~hkArrayBase();
template hkRefPtr<hkaBoneAttachment>::~hkRefPtr();
template hkRefPtr<hkaMeshBinding>::~hkRefPtr();
template hkRefPtr<hkaSkeleton>::~hkRefPtr();
template void hkRefPtr<hkaAnimation>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkaAnimationBinding>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkaBoneAttachment>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkaMeshBinding>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkaSkeleton>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkRefPtr<hkaAnimation>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkaAnimationBinding>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkaBoneAttachment>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkaMeshBinding>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkaSkeleton>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkaAnimation>>::clear();
template void hkArrayBase<hkRefPtr<hkaAnimationBinding>>::clear();
template void hkArrayBase<hkRefPtr<hkaBoneAttachment>>::clear();
template void hkArrayBase<hkRefPtr<hkaMeshBinding>>::clear();
template void hkArrayBase<hkRefPtr<hkaSkeleton>>::clear();
template void hkArray<hkRefPtr<hkaAnimation>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkaAnimationBinding>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkaBoneAttachment>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkaMeshBinding>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkaSkeleton>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkRefPtr<hkaAnimation>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkaAnimationBinding>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkaBoneAttachment>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkaMeshBinding>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkaSkeleton>>::getCapacity() const;
