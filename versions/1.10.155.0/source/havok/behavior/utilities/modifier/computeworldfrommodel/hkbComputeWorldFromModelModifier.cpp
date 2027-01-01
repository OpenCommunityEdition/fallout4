#include "havok/behavior/utilities/modifier/computeworldfrommodel/hkbcomputeworldfrommodelmodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbComputeWorldFromModelModifier::hkbComputeWorldFromModelModifier() : hkbModifier(HKB_NODE_TYPE_OTHER_MODIFIER),
                                                                   m_poseMatchingRootBoneIndex(-1), m_poseMatchingOtherBoneIndex(-1),
                                                                   m_poseMatchingAnotherBoneIndex(-1) {}

hkbNode *hkbComputeWorldFromModelModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return hkbNode::cloneNode(arHkbBehaviorGraph);
}
