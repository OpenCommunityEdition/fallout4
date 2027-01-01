#include "havok/behavior/behavior/attachment/hkbattachmentsetup.h"
#include "havok/behavior/behavior/modifier/attachment/hkbattachmentmodifier.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/types/hkbasetypes.h"

void hkbAttachmentModifier::update(const hkbContext &arHkbContext, float afValue) {
    if (!m_attachment)
        attach(arHkbContext);
}

bool hkbAttachmentModifier::isValid(const hkbCharacter *apHkbCharacter, hkStringPtr &arStringPtr) const {
    if (!m_attachmentSetup) {
        arStringPtr = "You must provide an Attachment Setup";
        return false;
    }
    if (m_attachmentSetup->m_attachmentType.val() == 3 && 0.0f == m_attachmentSetup->m_gain && 0.0f == m_attachmentSetup->m_fixUpGain) {
        arStringPtr = "When using ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL both the gain and fixUpGain cannot be zero.";
        return false;
    }
    return true;
}

hkbNode *hkbAttachmentModifier::cloneNode(hkbBehaviorGraph &arHkbBehaviorGraph) const {
    return new hkbAttachmentModifier(*this);
}
