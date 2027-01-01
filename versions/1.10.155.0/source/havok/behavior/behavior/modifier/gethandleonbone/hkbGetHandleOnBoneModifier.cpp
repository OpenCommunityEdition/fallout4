#include "havok/behavior/behavior/modifier/gethandleonbone/hkbgethandleonbonemodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"

hkbGetHandleOnBoneModifier::hkbGetHandleOnBoneModifier() : hkbModifier(HKB_NODE_TYPE_GET_HANDLE_ON_BONE_MODIFIER), m_ragdollBoneIndex(-1),
                                                       m_animationBoneIndex(-1) {}

hkbGetHandleOnBoneModifier::hkbGetHandleOnBoneModifier(const hkbGetHandleOnBoneModifier &arHkbGetHandleOnBoneModifier) :
                                                       hkbModifier(arHkbGetHandleOnBoneModifier),
                                                       m_localFrameName(arHkbGetHandleOnBoneModifier.m_localFrameName),
                                                       m_ragdollBoneIndex(arHkbGetHandleOnBoneModifier.m_ragdollBoneIndex),
                                                       m_animationBoneIndex(arHkbGetHandleOnBoneModifier.m_animationBoneIndex) {}

hkbNode *hkbGetHandleOnBoneModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbGetHandleOnBoneModifier(*this);
}
