#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/dynamics/action/hkpaction.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/physics2012/dynamics/entity/hkprigidbody.h"
#include "havok/physics2012/dynamics/phantom/hkpphantom.h"
#include "havok/physics2012/dynamics/world/hkpphysicssystem.h"
#include "havok/physics2012/dynamics/world/hkpworldobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkpPhysicsSystem::addRigidBody(hkpRigidBody *apRigidBody) {
    if (apRigidBody) {
        apRigidBody->addReference();
        m_rigidBodies.pushBack(apRigidBody);
    }
}

void hkpPhysicsSystem::addPhantom(hkpPhantom *apPhantom) {
    if (apPhantom) {
        apPhantom->addReference();
        m_phantoms.pushBack(apPhantom);
    }
}

void hkpPhysicsSystem::addConstraint(hkpConstraintInstance *apConstraintInstance) {
    if (apConstraintInstance) {
        apConstraintInstance->addReference();
        m_constraints.pushBack(apConstraintInstance);
    }
}

void hkpPhysicsSystem::addAction(hkpAction *apAction) {
    if (apAction) {
        apAction->addReference();
        m_actions.pushBack(apAction);
    }
}
