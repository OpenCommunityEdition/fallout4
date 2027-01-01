// The inline functions and templates of headers that the original's compiler wrote out for hclSkinOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix4f;
class __declspec(dllexport) hkVector4f;

#include "havok/cloth/cloth/operator/skin/hclskinoperator.h"
#include "havok/cloth/cloth/operator/skin/hclskinoperator.local.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"

template void hkArrayUtil::construct<hclDualQuaternion>(hclDualQuaternion *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclDualQuaternion>(hclDualQuaternion *, int, hkTrait::TraitBool<0>);
template hclDualQuaternion * hkAllocateStack<hclDualQuaternion>(int, char const *);
template void hkDeallocateStack<hclDualQuaternion>(hclDualQuaternion *, int);
template hkArray<hclSkinOperator::BoneInfluence, hkContainerHeapAllocator>::hkArray();
template hkArray<hclDualQuaternion, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclSkinOperator::BoneInfluence>::hkArrayBase();
template hkArrayBase<hclDualQuaternion>::hkArrayBase();
template hkLocalArray<hclDualQuaternion>::hkLocalArray(int);
template hkLocalArray<hkMatrix4f>::hkLocalArray(int);
template hkArray<hclDualQuaternion, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclDualQuaternion>::~hkArrayBase();
template hkLocalArray<hclDualQuaternion>::~hkLocalArray();
template hkLocalArray<hkMatrix4f>::~hkLocalArray();
template hclSkinOperator::BoneInfluence const & hkArrayBase<hclSkinOperator::BoneInfluence>::operator[](int) const;
template void hkArrayBase<hclDualQuaternion>::_clearAndDeallocate(hkMemoryAllocator &);
template hclSkinOperator::BoneInfluence const * hkArrayBase<hclSkinOperator::BoneInfluence>::begin() const;
template hclDualQuaternion * hkArrayBase<hclDualQuaternion>::begin();
template void hkArrayBase<hclDualQuaternion>::clear();
template void hkArray<hclDualQuaternion, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclDualQuaternion>::getCapacity() const;
template int hkArrayBase<hclSkinOperator::BoneInfluence>::getSize() const;
template void hkArrayBase<hclDualQuaternion>::setSizeUnchecked(int);
template hkBool hkLocalArray<hclDualQuaternion>::wasReallocated() const;
template hkBool hkLocalArray<hkMatrix4f>::wasReallocated() const;
