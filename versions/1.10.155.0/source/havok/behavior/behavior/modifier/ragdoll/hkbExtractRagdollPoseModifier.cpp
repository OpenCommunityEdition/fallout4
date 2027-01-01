#include "havok/behavior/behavior/modifier/ragdoll/hkbextractragdollposemodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbExtractRagdollPoseModifier::hkbExtractRagdollPoseModifier(const hkbExtractRagdollPoseModifier &arHkbExtractRagdollPoseModifier) :
                                                             hkbModifier(arHkbExtractRagdollPoseModifier),
                                                             m_poseMatchingBone0(arHkbExtractRagdollPoseModifier.m_poseMatchingBone0),
                                                             m_poseMatchingBone1(arHkbExtractRagdollPoseModifier.m_poseMatchingBone1),
                                                             m_poseMatchingBone2(arHkbExtractRagdollPoseModifier.m_poseMatchingBone2),
                                                             m_enableComputeWorldFromModel(arHkbExtractRagdollPoseModifier.m_enableComputeWorldFromModel) {}

hkbNode *hkbExtractRagdollPoseModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbExtractRagdollPoseModifier(*this);
}
