#pragma once

inline void hknpEmptyCommand::executeCommand(hknpWorld *) const {}

inline void hknpCreateBodyCommand::executeCommand(hknpWorld *) const {}

inline void hknpDestroyBodyCommand::executeCommand(hknpWorld *world) const {
    world->destroyBodies(&m_bodyId, 1, hknpActivationMode::ACTIVATE);
}

inline void hknpAddBodyCommand::executeCommand(hknpWorld *world) const {
    world->addBodies(&m_bodyId, 1, m_additionMode, m_additionFlags);
}

inline void hknpRemoveBodyCommand::executeCommand(hknpWorld *world) const {
    world->removeBodies(&m_bodyId, 1, hknpActivationMode::ACTIVATE);
}

inline void hknpDetachBodyCommand::executeCommand(hknpWorld *world) const {
    world->detachBodies(&m_bodyId, 1, static_cast<hknpWorld::UpdateMassPropertiesMode>(m_updateInertia));
}

inline void hknpAttachBodyCommand::executeCommand(hknpWorld *world) const {
    world->attachBodies(m_compoundBodyId, &m_bodyId, 1, static_cast<hknpWorld::UpdateMassPropertiesMode>(m_updateInertia));
}

inline void hknpSetBodyTransformCommand::executeCommand(hknpWorld *world) const {
    world->setBodyTransform(m_bodyId, m_transform, m_activationBehavior);
}

inline void hknpSetBodyPositionCommand::executeCommand(hknpWorld *world) const {
    world->setBodyPosition(m_bodyId, m_position, m_activationBehavior);
}

inline void hknpSetBodyOrientationCommand::executeCommand(hknpWorld *world) const {
    world->setBodyOrientation(m_bodyId, m_orientation, m_pivot, m_activationBehavior);
}

inline void hknpSetBodyVelocityCommand::executeCommand(hknpWorld *world) const {
    world->setBodyVelocity(m_bodyId, m_linVelocity, m_angVelocity);
}

inline void hknpSetBodyLinearVelocityCommand::executeCommand(hknpWorld *world) const {
    world->setBodyLinearVelocity(m_bodyId, m_linearVelocity);
}

inline void hknpSetBodyAngularVelocityCommand::executeCommand(hknpWorld *world) const {
    world->setBodyAngularVelocity(m_bodyId, m_angularVelocity);
}

inline void hknpReintegrateBodyCommand::executeCommand(hknpWorld *world) const {
    world->reintegrateBody(m_bodyId, m_t);
}

inline void hknpApplyLinearImpulseCommand::executeCommand(hknpWorld *world) const {
    world->applyBodyLinearImpulse(m_bodyId, m_impulse);
}

inline void hknpApplyAngularImpulseCommand::executeCommand(hknpWorld *world) const {
    world->applyBodyAngularImpulse(m_bodyId, m_impulse);
}

inline void hknpApplyPointImpulseCommand::executeCommand(hknpWorld *world) const {
    world->applyBodyImpulseAt(m_bodyId, m_impulse, m_position);
}

inline void hknpSetPointVelocityCommand::executeCommand(hknpWorld *world) const {
    world->setBodyVelocityAt(m_bodyId, m_velocity, m_position);
}

inline void hknpSetBodyMassCommand::executeCommand(hknpWorld *world) const {
    world->setBodyMass(m_bodyId, m_massOrNegativeDensity);
}

inline void hknpSetBodyMotionCommand::executeCommand(hknpWorld *world) const {
    world->setBodyMotion(m_bodyId, m_motionId, static_cast<hknpWorld::RebuildCachesMode>(m_cacheBehavior));
}

inline void hknpSetBodyCenterOfMassCommand::executeCommand(hknpWorld *world) const {
    world->setBodyCenterOfMass(m_bodyId, m_com);
}

inline void hknpSetBodyShapeCommand::executeCommand(hknpWorld *world) const {
    world->setBodyShape(m_bodyId, m_shape);
}

inline void hknpSetBodyMotionPropertiesCommand::executeCommand(hknpWorld *world) const {
    world->setBodyMotionProperties(m_bodyId, m_motionProperties);
}

inline void hknpSetBodyMaterialCommand::executeCommand(hknpWorld *world) const {
    world->setBodyMaterial(m_bodyId, m_material, static_cast<hknpWorld::RebuildCachesMode>(m_collisionCacheBehavior));
}

inline void hknpSetBodyQualityCommand::executeCommand(hknpWorld *world) const {
    world->setBodyQuality(m_bodyId, m_qualityId, static_cast<hknpWorld::RebuildCachesMode>(m_collisionCacheBehavior));
}

inline void hknpActivateBodyCommand::executeCommand(hknpWorld *world) const {
    if (m_active) {
        world->activateBody(m_bodyId);
    } else {
        world->m_deactivationManager->forceIslandOfBodyToDeactivate(m_bodyId);
    }
}

inline void hknpSetBodyCollisionFilterInfoCommand::executeCommand(hknpWorld *world) const {
    world->setBodyCollisionFilterInfo(m_bodyId, m_collisionFilterInfo, hknpWorld::REBUILD_COLLISION_CACHES);
}

inline void hknpUpdateBodyFlagsCommand::executeCommand(hknpWorld *world) const {
    if (m_enable) {
        world->enableBodyFlags(m_bodyId, m_flags, hknpWorld::REBUILD_COLLISION_CACHES);
    } else {
        world->disableBodyFlags(m_bodyId, m_flags, hknpWorld::REBUILD_COLLISION_CACHES);
    }
}

inline void hknpRebuildBodyCollisionCachesCommand::executeCommand(hknpWorld *world) const {
    world->rebuildBodyCollisionCaches(m_bodyId);
}

inline void hknpUpdateBodyCollisionCachesCommand::executeCommand(hknpWorld *world) const {
    world->updateBodyCollisionCaches(m_bodyId);
}

inline void hknpEnableBodyDeactivationCommand::executeCommand(hknpWorld *world) const {
    world->setBodyDeactivationEnabled(m_bodyId, m_enableDeactivation);
}

inline void hknpSetWorldGravityCommand::executeCommand(hknpWorld *world) const {
    world->setGravity(m_gravity);
}

inline void hknpSetMaterialFrictionCommand::executeCommand(hknpWorld *world) const {
    hknpMaterial material = world->getMaterialLibrary()->getEntry(m_materialId);
    material.m_dynamicFriction = m_dynamicFriction;
    world->accessMaterialLibrary()->updateEntry(m_materialId, material);
}

inline void hknpSetMaterialRestitutionCommand::executeCommand(hknpWorld *world) const {
    hknpMaterial material = world->getMaterialLibrary()->getEntry(m_materialId);
    material.m_restitution = m_restitution;
    world->accessMaterialLibrary()->updateEntry(m_materialId, material);
}

inline void hknpSetBodyCollisionLookAheadDistanceCommand::executeCommand(hknpWorld *world) const {
    world->setBodyCollisionLookAheadDistance(m_bodyId, m_distance, m_tempExpansionVelocity);
}

inline void hknpReserved1VelocityCommand::executeCommand(hknpWorld *) const {}

inline void hknpReserved2VelocityCommand::executeCommand(hknpWorld *) const {}

inline void hknpReserved3VelocityCommand::executeCommand(hknpWorld *) const {}

inline void hknpReserved4VelocityCommand::executeCommand(hknpWorld *) const {}

inline void hknpReserved5VelocityCommand::executeCommand(hknpWorld *) const {}

inline void hknpReserved6VelocityCommand::executeCommand(hknpWorld *) const {}

inline void hknpReserved7VelocityCommand::executeCommand(hknpWorld *) const {}

inline void hknpReserved8VelocityCommand::executeCommand(hknpWorld *) const {}

inline void hknpReserved9VelocityCommand::executeCommand(hknpWorld *) const {}

inline void hknpEmptyCommand::printCommand(hknpWorld *, hkOstream &) const {}

inline void hknpCreateBodyCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "createBody Id=" << m_bodyId.value() << " motionId=" << m_motionId.value();
}

inline void hknpDestroyBodyCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "destroyBody Id=" << m_bodyId.value();
}

inline void hknpAddBodyCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "addBody Id=" << m_bodyId.value() << " additionMode=" << static_cast<int>(m_additionMode)
            << " additionFlags=" << m_additionFlags.get() << " isLastInBatch=" << m_isLastInBatch;
}

inline void hknpRemoveBodyCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "removeBody Id=" << m_bodyId.value() << " isLastInBatch=" << m_isLastInBatch;
}

inline void hknpDetachBodyCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "detachBody Id=" << m_bodyId.value() << " updateInertia=" << m_updateInertia;
}

inline void hknpAttachBodyCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "atachBody Id=" << m_bodyId.value() << " to " << m_compoundBodyId.value() << " updateInertia=" << m_updateInertia;
}

inline void hknpSetBodyTransformCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyTransform Id=" << m_bodyId.value() << " transform=" << m_transform
            << " activationBehavior=" << static_cast<int>(m_activationBehavior);
}

inline void hknpSetBodyPositionCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyPosition Id=" << m_bodyId.value() << " position=" << m_position
            << " activationBehavior=" << static_cast<int>(m_activationBehavior);
}

inline void hknpSetBodyOrientationCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyOrientation Id=" << m_bodyId.value() << " orientation=" << m_orientation
            << " pivot=" << static_cast<int>(m_pivot) << " activationBehavior=" << static_cast<int>(m_activationBehavior);
}

inline void hknpSetBodyVelocityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyVelocity Id=" << m_bodyId.value() << " linearVelocity=" << m_linVelocity
            << " angularVelocity=" << m_angVelocity;
}

inline void hknpSetBodyLinearVelocityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyLinearVelocity Id=" << m_bodyId.value() << " linearVelocity=" << m_linearVelocity;
}

inline void hknpSetBodyAngularVelocityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyAngularVelocity Id=" << m_bodyId.value() << " angularVelocity=" << m_angularVelocity;
}

inline void hknpReintegrateBodyCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "reintegrateBody Id=" << m_bodyId.value() << " t=" << m_t;
}

inline void hknpApplyLinearImpulseCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "applyLinearImpulse Id=" << m_bodyId.value() << " impulse=" << m_impulse;
}

inline void hknpApplyAngularImpulseCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "applyAngularImpulse Id=" << m_bodyId.value() << " impulse=" << m_impulse;
}

inline void hknpApplyPointImpulseCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "applyPointImpulse Id=" << m_bodyId.value() << " impulse=" << m_impulse << " position=" << m_position;
}

inline void hknpSetPointVelocityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setPointVelocity Id=" << m_bodyId.value() << " velocity=" << m_velocity << " position=" << m_position;
}

inline void hknpSetBodyMassCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyMass Id=" << m_bodyId.value() << " massOrNegativeDensity=" << m_massOrNegativeDensity;
}

inline void hknpSetBodyMotionCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyMotion Id=" << m_bodyId.value() << " motionId=" << m_motionId.value();
}

inline void hknpSetBodyCenterOfMassCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyCenterOfMass Id=" << m_bodyId.value() << " com=" << m_com;
}

inline void hknpSetBodyShapeCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyShape Id=" << m_bodyId.value() << " shape=" << m_shape;
}

inline void hknpSetBodyMotionPropertiesCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyMotionProperties Id=" << m_bodyId.value() << " propertiesId=" << m_motionProperties.value();
}

inline void hknpSetBodyMaterialCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyMaterial Id=" << m_bodyId.value() << " materialId=" << m_material.value()
            << " cacheBehavior=" << m_collisionCacheBehavior;
}

inline void hknpSetBodyQualityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyQuality Id=" << m_bodyId.value() << " qualityId=" << m_qualityId.value()
            << " cacheBehavior=" << m_collisionCacheBehavior;
}

inline void hknpActivateBodyCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    if (m_active) {
        stream << "activateBody Id=" << m_bodyId.value();
    } else {
        stream << "deactivateBody Id=" << m_bodyId.value();
    }
}

inline void hknpSetBodyCollisionFilterInfoCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyCollisionFilterInfo Id=" << m_bodyId.value() << " filterInfo=" << m_collisionFilterInfo;
}

inline void hknpUpdateBodyFlagsCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    const char *enable = m_enable ? "enable" : "disable";
    stream << "updateBodyFlagsCommand Id=" << m_bodyId.value() << enable << " flags=" << m_flags;
}

inline void hknpRebuildBodyCollisionCachesCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "rebuildBodyCollisionCaches Id=" << m_bodyId.value();
}

inline void hknpUpdateBodyCollisionCachesCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "updateBodyCollisionCaches Id=" << m_bodyId.value();
}

inline void hknpEnableBodyDeactivationCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "enableBodyDeactivationCommand Id=" << m_bodyId.value() << "value=" << m_enableDeactivation;
}

inline void hknpSetWorldGravityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setGravity " << m_gravity;
}

inline void hknpSetMaterialFrictionCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setMaterialFriction Id=" << m_materialId.value() << " dynamicFriction=" << m_dynamicFriction.getReal();
}

inline void hknpSetMaterialRestitutionCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setMaterialRestitution Id=" << m_materialId.value() << " restitution=" << m_restitution.getReal();
}

inline void hknpSetBodyCollisionLookAheadDistanceCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "setBodyCollisionLookAheadDistance Id=" << m_bodyId.value() << " distance=" << m_distance
            << " tempExpansionVelocity=" << m_tempExpansionVelocity;
}

inline void hknpReserved1VelocityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "Reserved " << m_bodyId.value();
}

inline void hknpReserved2VelocityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "Reserved " << m_bodyId.value();
}

inline void hknpReserved3VelocityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "Reserved " << m_bodyId.value();
}

inline void hknpReserved4VelocityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "Reserved " << m_bodyId.value();
}

inline void hknpReserved5VelocityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "Reserved " << m_bodyId.value();
}

inline void hknpReserved6VelocityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "Reserved " << m_bodyId.value();
}

inline void hknpReserved7VelocityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "Reserved " << m_bodyId.value();
}

inline void hknpReserved8VelocityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "Reserved " << m_bodyId.value();
}

inline void hknpReserved9VelocityCommand::printCommand(hknpWorld *, hkOstream &stream) const {
    stream << "Reserved " << m_bodyId.value();
}
