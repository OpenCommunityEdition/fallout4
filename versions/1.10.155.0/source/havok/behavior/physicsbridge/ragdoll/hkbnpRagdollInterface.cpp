#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"
#include "havok/source/behavior/physicsbridge/hkbnpphysicsinterface.h"
#include "havok/source/behavior/physicsbridge/ragdoll/hkbnpragdollinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"

bool hkbnpRagdollInterface::isInWorld() const {
    return m_addedToWorld;
}

hkbnpPhysicsInterface *hkbnpRagdollInterface::getPhysicsInterface() const {
    return m_physicsInterface;
}

hkReferencedObject *hkbnpRagdollInterface::getRigidBodyOfBone(int aiValue) const {
    return m_rigidBodyHandles[aiValue];
}

const hkaSkeleton *hkbnpRagdollInterface::getSkeleton() const {
    return m_ragdoll->getSkeleton();
}

void hkbnpRagdollInterface::getPoseWorldSpace(hkQsTransformf *apQsTransformf) const {
    m_ragdoll->getPoseWorldSpace(apQsTransformf);
}

void hkbnpRagdollInterface::setPoseWorldSpace(const hkQsTransformf *apQsTransformf) {
    m_ragdoll->setPoseWorldSpace(apQsTransformf);
}

bool hkbnpRagdollInterface::isBoneDisabled(int aiValue) const {
    return ((m_disabledRigidBodies.getWords()[static_cast<__int64>(aiValue) >> 5] >> (aiValue & 0x1F)) & 1) != 0;
}

int hkbnpRagdollInterface::getDisabledRigidBodySize() const {
    return m_disabledRigidBodies.getSize();
}

void hkbnpRagdollInterface::setAddedToWorld(bool abValue) {
    m_addedToWorld = abValue;
}
