#pragma once
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"

inline hkBool hknpCharacterRigidBody::isActive() const {
    const hknpBody &body = getSimulatedBody();
    return body.isActive() || m_world->m_deactivationManager->m_deactivatedIslands[body.getDeactivatedIslandIndex()]->m_isMarkedForActivation;
}

inline const hkVector4f &hknpCharacterRigidBody::getLinearVelocity() const {
    return m_world->getMotion(getSimulatedBody().m_motionId).getLinearVelocity();
}

inline const hkVector4f &hknpCharacterRigidBody::getPosition() const {
    return getSimulatedBody().getTransform().getTranslation();
}

inline hknpBodyId hknpCharacterRigidBody::getBodyId() const {
    return m_bodyId;
}

inline const hknpBody &hknpCharacterRigidBody::getSimulatedBody() const {
    return m_world->getSimulatedBody(m_bodyId);
}
