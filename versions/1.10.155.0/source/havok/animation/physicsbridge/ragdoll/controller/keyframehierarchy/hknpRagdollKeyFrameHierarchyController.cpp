#include "havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpragdollkeyframehierarchycontroller.h"
#include "havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpragdollkeyframehierarchyutility.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace hknpRagdollKeyFrameHierarchyUtility { void initialize(const RagdollControl &, WorkElem *); }

void hknpRagdollKeyFrameHierarchyController::reinitialize() {
    hknpRagdollKeyFrameHierarchyUtility::initialize(m_ragdollControl,
        const_cast<hknpRagdollKeyFrameHierarchyUtility::WorkElem *>(&m_buffer[0]));
}

void hknpRagdollKeyFrameHierarchyController::updateControlData(const hknpRagdollKeyFrameHierarchyUtility::ControlData &data) {
    m_controlDatas.clear();
    m_controlDatas._pushBack(hkContainerHeapAllocator::s_alloc, data);
    m_ragdollControl.m_boneIndexToDataIndexMap = 0;
}

void hknpRagdollKeyFrameHierarchyController::updateControlData(const hkArrayBase<const hknpRagdollKeyFrameHierarchyUtility::ControlData> &controlData, const int *controlDataIndices) {
    m_controlDatas.clear();
    m_controlDatas._append(hkContainerHeapAllocator::s_alloc, controlData.begin(), controlData.getSize());
    m_ragdollControl.m_boneIndexToDataIndexMap = controlDataIndices;
}
