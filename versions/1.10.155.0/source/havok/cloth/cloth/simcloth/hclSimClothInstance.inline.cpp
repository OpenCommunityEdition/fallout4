// The inline functions and templates of headers that the original's compiler wrote out for hclSimClothInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclPointContactPlanesShape;

#include "havok/cloth/cloth/collide/shape/pointcontactplanes/hclpointcontactplanesshape.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/havokenums.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclActionSpuDispatchId>(hclActionSpuDispatchId *, int, hkTrait::TraitBool<0>);
template hkArray<hclActionSpuDispatchId, hkContainerHeapAllocator>::hkArray<hclActionSpuDispatchId, hkContainerHeapAllocator>();
template hkArrayBase<hclActionSpuDispatchId>::hkArrayBase<hclActionSpuDispatchId>();
template hkArray<hclActionSpuDispatchId, hkContainerHeapAllocator>::~hkArray<hclActionSpuDispatchId, hkContainerHeapAllocator>();
template hkArrayBase<hclActionSpuDispatchId>::~hkArrayBase<hclActionSpuDispatchId>();
template void hkArrayBase<hclActionSpuDispatchId>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclActionSpuDispatchId>::clear();
template void hkArray<hclActionSpuDispatchId, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclActionSpuDispatchId>::getCapacity() const;
