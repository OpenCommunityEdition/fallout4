#include "havok/behavior/behavior/attachment/hkbattachmentmanager.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"

void hkbAttachmentManager::setPhysicsInterface(hkbPhysicsInterface *apHkbPhysicsInterface) {
    m_physicsInterface = apHkbPhysicsInterface;
}

const hkbPhysicsInterface *hkbAttachmentManager::getPhysicsInterface() const {
    return m_physicsInterface;
}
