// The inline functions and templates of headers that the original's compiler wrote out for hclSkinOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclSkinOperator;

#include "havok/cloth/cloth/operator/skin/hclskinoperator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclSkinOperator::BoneInfluence>(hclSkinOperator::BoneInfluence *, int, hkTrait::TraitBool<0>);
template hkArray<hclSkinOperator::BoneInfluence, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclSkinOperator::BoneInfluence>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclSkinOperator::BoneInfluence, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclSkinOperator::BoneInfluence>::~hkArrayBase();
template void hkArrayBase<hclSkinOperator::BoneInfluence>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclSkinOperator::BoneInfluence>::clear();
template void hkArray<hclSkinOperator::BoneInfluence, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclSkinOperator::BoneInfluence>::getCapacity() const;
