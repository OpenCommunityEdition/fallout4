#include "havok/behavior/behavior/attachment/hkbattachmentmanager.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"

const hkbPhysicsInterface *hkbAttachmentManager::getPhysicsInterface() const {
    return m_physicsInterface;
}
