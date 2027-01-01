#include "havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpragdollkeyframehierarchycontroller.h"
#include "havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpragdollkeyframehierarchyutility.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace hknpRagdollKeyFrameHierarchyUtility { void initialize(const RagdollControl &, WorkElem *); }

void hknpRagdollKeyFrameHierarchyController::reinitialize() {
    hknpRagdollKeyFrameHierarchyUtility::initialize(m_ragdollControl,
        const_cast<hknpRagdollKeyFrameHierarchyUtility::WorkElem *>(&m_buffer[0]));
}
