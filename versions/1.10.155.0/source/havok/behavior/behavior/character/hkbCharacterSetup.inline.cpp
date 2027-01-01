// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacterSetup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaMirroredSkeleton;
class __declspec(dllexport) hkbCharacterSetup;
class __declspec(dllexport) hkbCharacterData;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/mirrored/hkamirroredskeleton.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapper.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/character/hkbcharacterdata.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/character/hkbmirroredskeletoninfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::destruct<hkRefPtr<hkaSkeletonMapper const>>(hkRefPtr<hkaSkeletonMapper const> *, int, hkTrait::TraitBool<0>);
template hkArray<hkRefPtr<hkaSkeletonMapper const>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkaSkeletonMapper const>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkRefPtr<hkaSkeletonMapper const>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkaSkeletonMapper const>>::hkArrayBase();
template hkRefPtr<hkaSkeleton const>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkaSkeleton const>::hkRefPtr();
template hkRefPtr<hkaSkeletonMapper const>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkaSkeletonMapper const>::hkRefPtr();
template hkRefPtr<hkaMirroredSkeleton>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkaMirroredSkeleton>::hkRefPtr();
template hkRefPtr<hkbAnimationBindingSet>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbCharacterData>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbCharacterData>::hkRefPtr();
template hkArray<hkRefPtr<hkaSkeletonMapper const>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkRefPtr<hkaSkeletonMapper const>>::~hkArrayBase();
template hkRefPtr<hkaSkeletonMapper const>::~hkRefPtr();
template hkRefPtr<hkaMirroredSkeleton>::~hkRefPtr();
template hkRefPtr<hkbCharacterData>::~hkRefPtr();
template void hkRefPtr<hkaSkeletonMapper const>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkaMirroredSkeleton>::operator=(hkaMirroredSkeleton *);
template void hkRefPtr<hkbCharacterData>::operator=(hkbCharacterData *);
template hkRefPtr<hkaSkeletonMapper const> const & hkArrayBase<hkRefPtr<hkaSkeletonMapper const>>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkaMirroredSkeleton>, hkaMirroredSkeleton *>;
template struct EmitConversion<hkRefPtr<hkbMirroredSkeletonInfo>, hkbMirroredSkeletonInfo *>;
template hkaMirroredSkeleton * hkRefPtr<hkaMirroredSkeleton>::operator->() const;
template hkbCharacterData * hkRefPtr<hkbCharacterData>::operator->() const;
template void hkArrayBase<hkRefPtr<hkaSkeletonMapper const>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkaSkeletonMapper const>>::clear();
template void hkArray<hkRefPtr<hkaSkeletonMapper const>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkRefPtr<hkaSkeletonMapper const>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkaSkeletonMapper const>>::getSize() const;
template void hkRefPtr<hkaMirroredSkeleton>::setAndDontIncrementRefCount(hkaMirroredSkeleton *);
template hkaMirroredSkeleton * hkRefPtr<hkaMirroredSkeleton>::val() const;
template hkbMirroredSkeletonInfo * hkRefPtr<hkbMirroredSkeletonInfo>::val() const;
