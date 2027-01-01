#include "bscore/bsspinlock.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bshavok/bhkcharacterrigidbody.h"
#include "bshavok/bhkworld.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodylistener.h"

#undef BS_FILE
#define BS_FILE "bhkCharacterRigidBody.cpp"
namespace { extern BSSpinLock CloneCrit; }

namespace {

BSSpinLock CloneCrit;

void CloneCritUnlock() {
    CloneCrit.Unlock();
}

}  // namespace

void bhkCharacterRigidBody::Init(const bhkCharacterRigidBodyCinfo &arInfo) {
    AutoMemContext tempMemContext(MC_HAVOK_CONTROLLER, true, BS_FILE, 55);
    hknpBSCharacterRigidBody *pnprigidBody = new hknpBSCharacterRigidBody(arInfo);
    pnprigidBody->setUserData(this);
    spCharRigidObject.setAndDontIncrementRefCount(pnprigidBody);
}

void hknpBSCharacterRigidBody::setWorld(hknpBSWorld *apWorld) {
    if (m_world != apWorld) {
        if (m_world) {
            if (m_subscribedToWorld)
                removeWorldSubscriptions();
            m_world->removeReference();
        }
        m_world = apWorld;
        if (apWorld)
            apWorld->addReference();
    }
}
