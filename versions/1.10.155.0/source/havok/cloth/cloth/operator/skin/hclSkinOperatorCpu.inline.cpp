// The inline functions and templates of headers that the original's compiler wrote out for hclSkinOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix4f;
class __declspec(dllexport) hclBufferUtils;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "havok/cloth/cloth/buffer/utils/hclbufferutils.h"
#include "havok/cloth/cloth/operator/skin/hclskinoperator.h"
#include "havok/cloth/cloth/operator/skin/hclskinoperator.local.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
void (*phkMath_forcePrefetch_512)(const void *) = &hkMath::forcePrefetch<512>;
void (*phkMath_forcePrefetch_64)(const void *) = &hkMath::forcePrefetch<64>;
void (*phkMath_forcePrefetch_16)(const void *) = &hkMath::forcePrefetch<16>;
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
