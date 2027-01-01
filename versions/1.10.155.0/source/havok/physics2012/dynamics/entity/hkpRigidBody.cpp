#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/collide/agent/collidable/hkpcdbody.h"
#include "havok/physics2012/collide/agent/collidable/hkpcollidable.h"
#include "havok/physics2012/collide/agent3/machine/nn/hkplinkedcollidable.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/physics2012/dynamics/entity/hkprigidbody.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"
#include "havok/physics2012/dynamics/motion/rigid/hkpkeyframedrigidmotion.h"
#include "havok/physics2012/dynamics/world/hkpworldobject.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/physics/motionstate/hkmotionstate.h"

hkpRigidBody::hkpRigidBody(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkpEntity(aFinishLoadedObjectFlag) {}

hkpRigidBody::~hkpRigidBody() {}

hkMotionState *hkpRigidBody::getMotionState() {
    return &m_motion.m_motionState;
}

void hkpRigidBody::setCenterOfMassLocal(const hkVector4f &arVector4f) {
    m_motion.setCenterOfMassInLocal(arVector4f);
    hkVector4f kVector4f;
    updateCachedShapeInfo(m_collidable.m_shape, kVector4f);
}

bool hkpRigidBody::isDeactivationEnabled() const {
    return m_motion.m_deactivationIntegrateCounter != 255;
}

hkpMotion *hkpRigidBody::getStoredDynamicMotion() {
    if (static_cast<unsigned char>(m_motion.m_type.val() - 4) > 1)
        return 0;
    return m_motion.m_savedMotion;
}

const hkpMotion *hkpRigidBody::getStoredDynamicMotion() const {
    if (static_cast<unsigned char>(m_motion.m_type.val() - 4) > 1)
        return 0;
    return m_motion.m_savedMotion;
}

void hkpRigidBody::setPosition(const hkVector4f &arVector4f) {
    m_motion.setPosition(arVector4f);
    updateBroadphaseAndResetCollisionInformationOfWarpedBody(this);
}

void hkpRigidBody::setRotation(const hkQuaternionf &arQuaternionf) {
    m_motion.setRotation(arQuaternionf);
    updateBroadphaseAndResetCollisionInformationOfWarpedBody(this);
}

void hkpRigidBody::setPositionAndRotation(const hkVector4f &arVector4f, const hkQuaternionf &arQuaternionf) {
    m_motion.setPositionAndRotation(arVector4f, arQuaternionf);
    updateBroadphaseAndResetCollisionInformationOfWarpedBody(this);
}

void hkpRigidBody::setTransform(const hkTransformf &arTransformf) {
    m_motion.setTransform(arTransformf);
    updateBroadphaseAndResetCollisionInformationOfWarpedBody(this);
}

void hkpRigidBody::setMass(float afValue) {
    m_motion.setMass(afValue);
}

void hkpRigidBody::setMassInv(float afValue) {
    m_motion.setMassInv(afValue);
}

void hkpRigidBody::setInertiaLocal(const hkMatrix3f &arMatrix3f) {
    m_motion.setInertiaLocal(arMatrix3f);
}

void hkpRigidBody::setInertiaInvLocal(const hkMatrix3f &arMatrix3f) {
    m_motion.setInertiaInvLocal(arMatrix3f);
}
