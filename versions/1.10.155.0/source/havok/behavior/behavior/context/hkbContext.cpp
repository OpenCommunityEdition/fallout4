#include "havok/behavior/behavior/attachment/hkbattachmentmanager.h"
#include "havok/behavior/behavior/generator/hkbgeneratoroutputlistener.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"

void hkbContext::setAttachmentManager(hkbAttachmentManager *apHkbAttachmentManager) {
    m_attachmentManager = apHkbAttachmentManager;
    if (apHkbAttachmentManager)
        apHkbAttachmentManager->setPhysicsInterface(m_physicsInterface);
}

void hkbContext::setOutputListener(hkbGeneratorOutputListener *apHkbGeneratorOutputListener) {
    m_generatorOutputListener = apHkbGeneratorOutputListener;
}
