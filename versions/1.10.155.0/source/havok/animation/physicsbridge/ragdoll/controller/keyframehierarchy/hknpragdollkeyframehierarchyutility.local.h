#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"

namespace hknpRagdollKeyFrameHierarchyUtility {

namespace `anonymous-namespace' {

struct MatrixCache {
    hkQsTransformf m_desiredPose;  // 0x0
    hkQsTransformf m_zeroHierarchyGainPose;  // 0x30
};

}  // namespace `anonymous-namespace'

}  // namespace hknpRagdollKeyFrameHierarchyUtility
