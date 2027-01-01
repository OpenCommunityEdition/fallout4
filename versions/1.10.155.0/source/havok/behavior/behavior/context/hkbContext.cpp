#include "havok/behavior/behavior/attachment/hkbattachmentmanager.h"
#include "havok/behavior/behavior/generator/hkbgeneratoroutputlistener.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/project/hkbprojectdata.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"
#include "havok/source/common/base/types/hkrefptr.h"

hkbContext::hkbContext(hkbCharacter *character, hkbPhysicsInterface *physicsInterface,
    hkbAttachmentManager *attachmentManager) : m_character(character), m_rootBehavior(0), m_behavior(0), m_nodeToIndexMap(0),
    m_eventQueue(0), m_sharedEventQueue(0), m_generatorOutputListener(0), m_syncVariableSetup(0), m_eventTriggeredTransition(false),
    m_nodeIdToInternalState(0), m_physicsInterface(physicsInterface), m_attachmentManager(attachmentManager) {
    if (m_attachmentManager)
        m_attachmentManager->setPhysicsInterface(m_physicsInterface.val());
}

hkbContext::~hkbContext() {}

void hkbContext::setPhysicsInterface(hkbPhysicsInterface *apHkbPhysicsInterface) {
    m_physicsInterface = apHkbPhysicsInterface;
    if (m_attachmentManager)
        m_attachmentManager->setPhysicsInterface(apHkbPhysicsInterface);
}

hkbPhysicsInterface *hkbContext::getPhysicsInterface() const {
    if (!m_physicsInterface) {
        if (m_character->getWorld())
            return m_character->getWorld()->getPhysicsInterface();
        return 0;
    }
    return m_physicsInterface;
}

const hkVector4f &hkbContext::getWorldUpWS() const {
    if (m_character->getWorld())
        return m_character->getWorld()->getUp();
    return m_character->getProjectData()->m_worldUpWS;
}

void hkbContext::setAttachmentManager(hkbAttachmentManager *apHkbAttachmentManager) {
    m_attachmentManager = apHkbAttachmentManager;
    if (apHkbAttachmentManager)
        apHkbAttachmentManager->setPhysicsInterface(m_physicsInterface);
}

hkbAttachmentManager *hkbContext::getAttachmentManager() const {
    if (!m_attachmentManager) {
        if (m_character->getWorld())
            return m_character->getWorld()->getAttachmentManager();
        return 0;
    }
    return m_attachmentManager;
}

void hkbContext::setOutputListener(hkbGeneratorOutputListener *apHkbGeneratorOutputListener) {
    m_generatorOutputListener = apHkbGeneratorOutputListener;
}

void hkbContext::markPhysicsForWrite() const {}

void hkbContext::unmarkPhysicsForWrite() const {}

void hkbContext::assertNotMultithreading() const {}
