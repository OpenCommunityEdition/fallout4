// The inline functions and templates of headers that the original's compiler wrote out for hkbKeyframeBonesModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBoneIndexArray;
class __declspec(dllexport) hkbKeyframeBonesModifier;

#include "havok/behavior/behavior/modifier/ragdoll/hkbkeyframebonesmodifier.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithArray<hkbKeyframeBonesModifier::KeyframeInfo>(hkbKeyframeBonesModifier::KeyframeInfo *, int, hkbKeyframeBonesModifier::KeyframeInfo const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbKeyframeBonesModifier::KeyframeInfo>(hkbKeyframeBonesModifier::KeyframeInfo *, int, hkTrait::TraitBool<0>);
template hkArray<hkbKeyframeBonesModifier::KeyframeInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbKeyframeBonesModifier::KeyframeInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::hkArrayBase();
template hkArray<hkbKeyframeBonesModifier::KeyframeInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::~hkArrayBase();
template hkArray<hkbKeyframeBonesModifier::KeyframeInfo, hkContainerHeapAllocator> & hkArray<hkbKeyframeBonesModifier::KeyframeInfo, hkContainerHeapAllocator>::operator=(hkArray<hkbKeyframeBonesModifier::KeyframeInfo, hkContainerHeapAllocator> const &);
template hkbKeyframeBonesModifier::KeyframeInfo & hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::operator[](int);
template hkbKeyframeBonesModifier::KeyframeInfo const & hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::operator[](int) const;
template void hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::clear();
template void hkArray<hkbKeyframeBonesModifier::KeyframeInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::copy(hkbKeyframeBonesModifier::KeyframeInfo *, hkbKeyframeBonesModifier::KeyframeInfo const *, int);
template hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo> & hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::getCapacity() const;
template int hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::getSize() const;
