#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/dynamics/phantom/hkpphantomoverlaplistener.h"
#include "havok/physics2012/dynamics/world/broadphaseborder/hkpbroadphaseborder.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"

void hkpBroadPhaseBorder::collidableRemovedCallback(const hkpCollidableRemovedEvent &arCollidableRemovedEvent) {}

void hkpBroadPhaseBorder::worldDeletedCallback(hkpWorld *apWorld) {
    m_world->removeWorldDeletionListener(this);
    m_world->removeWorldPostSimulationListener(this);
    removeReference();
}
