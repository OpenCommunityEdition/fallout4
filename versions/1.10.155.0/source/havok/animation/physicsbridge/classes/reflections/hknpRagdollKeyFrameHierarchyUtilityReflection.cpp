#include "havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpragdollkeyframehierarchyutility.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hknpRagdollKeyFrameHierarchyUtilityControlDataClass;

namespace hknpRagdollKeyFrameHierarchyUtility {

const hkClass &ControlData::staticClass() {
    return hknpRagdollKeyFrameHierarchyUtilityControlDataClass;
}

}  // namespace hknpRagdollKeyFrameHierarchyUtility
