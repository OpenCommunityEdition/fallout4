// The inline functions and templates of headers that the original's compiler wrote out for hkaAnimationContainerReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::destruct<hkRefPtr<hkaAnimation>>(hkRefPtr<hkaAnimation> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkaAnimationBinding>>(hkRefPtr<hkaAnimationBinding> *, int, hkTrait::TraitBool<0>);
template hkArray<hkRefPtr<hkaAnimation>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkaAnimationBinding>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkaAnimation>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkaAnimationBinding>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkaAnimation>, hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkaAnimation>, hkContainerHeapAllocator>();
template hkArray<hkRefPtr<hkaAnimationBinding>, hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkaAnimationBinding>, hkContainerHeapAllocator>();
template hkArrayBase<hkRefPtr<hkaAnimation>>::~hkArrayBase<hkRefPtr<hkaAnimation>>();
template hkArrayBase<hkRefPtr<hkaAnimationBinding>>::~hkArrayBase<hkRefPtr<hkaAnimationBinding>>();
template void hkRefPtr<hkaAnimation>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkaAnimationBinding>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkRefPtr<hkaAnimation>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkaAnimationBinding>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkaAnimation>>::clear();
template void hkArrayBase<hkRefPtr<hkaAnimationBinding>>::clear();
template void hkArray<hkRefPtr<hkaAnimation>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkaAnimationBinding>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkRefPtr<hkaAnimation>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkaAnimationBinding>>::getCapacity() const;
