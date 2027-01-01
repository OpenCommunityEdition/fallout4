#include "havok/behavior/behavior/attachment/hkbattachmentmanager.h"
#include "havok/behavior/behavior/utils/hkbgenerateutils.h"
#include "havok/behavior/behavior/utils/hkbscenemodifierutils.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbAttachmentSceneModifier::hkbAttachmentSceneModifier() : m_attachmentManager(0) {}

void hkbAttachmentSceneModifier::modify(hkbSceneCharacters &arHkbSceneCharacters, float afValue) {
    if (m_attachmentManager && afValue > 0.0f && arHkbSceneCharacters.m_characterInfos.getSize() > 0)
        m_attachmentManager->update(afValue, arHkbSceneCharacters, false);
}

hkbAttachmentFixupSceneModifier::hkbAttachmentFixupSceneModifier() : m_attachmentManager(0) {}

void hkbAttachmentFixupSceneModifier::modify(hkbSceneCharacters &arHkbSceneCharacters, float afValue) {
    if (m_attachmentManager && afValue > 0.0f && arHkbSceneCharacters.m_characterInfos.getSize() > 0)
        m_attachmentManager->update(afValue, arHkbSceneCharacters, true);
}

hkbRagdollSceneModifier::hkbRagdollSceneModifier() : m_physicsInterface(0) {}

hkbCharacterControllerSceneModifier::hkbCharacterControllerSceneModifier() : m_physicsInterface(0), m_stepPhysicsOnlyIfNecessary(false) {}

void hkbSceneModifierUtils::applySceneModifiers(hkbSceneCharacters &sceneCharacters, hkbSceneModifier **sceneModifiers,
    int numSceneModifiers, float timestep) {
    for (int i = 0; i < numSceneModifiers; ++i) {
        if (sceneModifiers[i])
            sceneModifiers[i]->modify(sceneCharacters, timestep);
    }
}
