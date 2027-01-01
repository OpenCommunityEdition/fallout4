#include "havok/behavior/behavior/world/hkbworldcinfo.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"

hkbWorldCinfo::~hkbWorldCinfo() {
    if (m_physicsWorld.m_assigned) {
        m_physicsInterface->removeReference();
        m_physicsInterface = 0;
    }
}
