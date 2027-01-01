// The inline functions and templates of headers that the original's compiler wrote out for hkbnpRagdollRigidBodyController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hknpRagdollKeyFrameHierarchyUtility { struct __declspec(dllexport) ControlData; }
class __declspec(dllexport) hknpRagdollKeyFrameHierarchyController;
class __declspec(dllexport) hkbnpRagdollRigidBodyController;

#include "havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpragdollkeyframehierarchycontroller.h"
#include "havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpragdollkeyframehierarchyutility.h"
#include "havok/behavior/physicsbridge/ragdollcontroller/rigidbody/hkbnpragdollrigidbodycontroller.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<hknpRagdollKeyFrameHierarchyUtility::ControlData>(hknpRagdollKeyFrameHierarchyUtility::ControlData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hknpRagdollKeyFrameHierarchyUtility::WorkElem>(hknpRagdollKeyFrameHierarchyUtility::WorkElem *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpRagdollKeyFrameHierarchyUtility::ControlData>(hknpRagdollKeyFrameHierarchyUtility::ControlData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpRagdollKeyFrameHierarchyUtility::Output>(hknpRagdollKeyFrameHierarchyUtility::Output *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpRagdollKeyFrameHierarchyUtility::WorkElem>(hknpRagdollKeyFrameHierarchyUtility::WorkElem *, int, hkTrait::TraitBool<0>);
template hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpRagdollKeyFrameHierarchyUtility::Output, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::~hkArrayBase();
template hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::Output>::~hkArrayBase();
template hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::WorkElem>::~hkArrayBase();
template hknpRagdollKeyFrameHierarchyUtility::ControlData & hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::operator[](int);
template void hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::Output>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::WorkElem>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::WorkElem>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::WorkElem>::_setSize(hkMemoryAllocator &, int);
template hknpRagdollKeyFrameHierarchyUtility::WorkElem * hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::WorkElem>::begin();
template void hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::clear();
template void hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::Output>::clear();
template void hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::WorkElem>::clear();
template void hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpRagdollKeyFrameHierarchyUtility::Output, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::getCapacity() const;
template int hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::Output>::getCapacity() const;
template int hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::WorkElem>::getCapacity() const;
template void hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem, hkContainerHeapAllocator>::setSize(int);
