// The inline functions and templates of headers that the original's compiler wrote out for hknpRagdollKeyFrameHierarchyController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hknpRagdollKeyFrameHierarchyUtility { struct __declspec(dllexport) RagdollControl; }

#include "havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpragdollkeyframehierarchyutility.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData, hkContainerHeapAllocator>::append<hknpRagdollKeyFrameHierarchyUtility::ControlData const>(hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData const> const &);
template void hkArrayUtil::construct<hknpRagdollKeyFrameHierarchyUtility::Output>(hknpRagdollKeyFrameHierarchyUtility::Output *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hknpRagdollKeyFrameHierarchyUtility::ControlData>(hknpRagdollKeyFrameHierarchyUtility::ControlData *, int, hknpRagdollKeyFrameHierarchyUtility::ControlData const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpRagdollKeyFrameHierarchyUtility::ControlData>(hknpRagdollKeyFrameHierarchyUtility::ControlData *, int, hknpRagdollKeyFrameHierarchyUtility::ControlData const &, hkTrait::TraitBool<0>);
template hknpRagdollKeyFrameHierarchyUtility::ControlData const * hkAddByteOffsetConst<hknpRagdollKeyFrameHierarchyUtility::ControlData>(hknpRagdollKeyFrameHierarchyUtility::ControlData const *, __int64);
template hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpRagdollKeyFrameHierarchyUtility::Output, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::hkArrayBase();
template hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::Output>::hkArrayBase();
template hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::WorkElem>::hkArrayBase();
template hknpRagdollKeyFrameHierarchyUtility::Output & hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::Output>::operator[](int);
template hknpRagdollKeyFrameHierarchyUtility::Output const & hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::Output>::operator[](int) const;
template hknpRagdollKeyFrameHierarchyUtility::WorkElem & hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::WorkElem>::operator[](int);
template void hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::_append(hkMemoryAllocator &, hknpRagdollKeyFrameHierarchyUtility::ControlData const *, int);
template void hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::_pushBack(hkMemoryAllocator &, hknpRagdollKeyFrameHierarchyUtility::ControlData const &);
template hkResult hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::Output>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::Output>::_setSize(hkMemoryAllocator &, int);
template void hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData, hkContainerHeapAllocator>::append(hknpRagdollKeyFrameHierarchyUtility::ControlData const *, int);
template hknpRagdollKeyFrameHierarchyUtility::ControlData const * hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData const>::begin() const;
template hknpRagdollKeyFrameHierarchyUtility::ControlData * hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData>::begin();
template hknpRagdollKeyFrameHierarchyUtility::Output * hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::Output>::begin();
template int hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::ControlData const>::getSize() const;
template int hkArrayBase<hknpRagdollKeyFrameHierarchyUtility::Output>::getSize() const;
template void hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData, hkContainerHeapAllocator>::pushBack(hknpRagdollKeyFrameHierarchyUtility::ControlData const &);
template void hkArray<hknpRagdollKeyFrameHierarchyUtility::Output, hkContainerHeapAllocator>::setSize(int);
