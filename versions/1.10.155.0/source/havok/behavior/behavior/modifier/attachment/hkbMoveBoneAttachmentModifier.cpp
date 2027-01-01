#include "havok/behavior/behavior/modifier/attachment/hkbmoveboneattachmentmodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

hkbMoveBoneAttachmentModifier::hkbMoveBoneAttachmentModifier() : hkbModifier(HKB_NODE_TYPE_MOVE_BONE_ATTACHMENT_MODIFIER),
                                                             m_activateEventId(-1) {}

hkbMoveBoneAttachmentModifier::hkbMoveBoneAttachmentModifier(const hkbMoveBoneAttachmentModifier &arHkbMoveBoneAttachmentModifier) :
                                                             hkbModifier(arHkbMoveBoneAttachmentModifier),
                                                             m_activateEventId(arHkbMoveBoneAttachmentModifier.m_activateEventId),
                                                             m_attachment(arHkbMoveBoneAttachmentModifier.m_attachment),
                                                             m_localFrame(arHkbMoveBoneAttachmentModifier.m_localFrame) {}

hkbNode *hkbMoveBoneAttachmentModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbMoveBoneAttachmentModifier(*this);
}
