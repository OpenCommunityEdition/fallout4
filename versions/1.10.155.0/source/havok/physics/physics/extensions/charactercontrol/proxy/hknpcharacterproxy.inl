#pragma once
#include "havok/physics/physics/collide/query/collector/hknpallhitscollector.h"
#include "havok/physics/physics/collide/query/hknpcollisionresult.h"

inline void hknpCharacterProxy::Contact::set(const hknpClosestPointsQueryResult &result) {
    m_position = result.getClosestPointOnHitShape();
    m_normal = result.getSeparatingDirection();
    m_bodyB = result.getHitBodyId();
    m_shapeKeyA = result.getQueryShapeKey();
    m_shapeKeyB = result.getHitShapeKey();
    m_fraction = 0.0f;
    m_distance = result.getDistance();
    m_collisionFilterInfoB = result.getHitShapeCollisionFilterInfo();
}

inline void hknpCharacterProxy::Contact::set(const hknpShapeCastQueryResult &result, const hkVector4f &path) {
    m_position = result.getContactPosition();
    m_normal = result.getHitShapeContactNormal();
    m_bodyB = result.getHitBodyId();
    m_shapeKeyB = result.getHitShapeKey();
    m_shapeKeyA = result.getQueryShapeKey();
    m_collisionFilterInfoB = result.getHitShapeCollisionFilterInfo();
    m_fraction = result.getFractionRaw();
    m_distance = -(path.dot<3>(m_normal).getReal() * m_fraction);
}

inline void hknpCharacterProxy::checkSupport(const hkVector4f &direction, hknpCharacterSurfaceInfo &ground) {
    hknpAllHitsCollector collector;
    checkSupportWithCollector(direction, ground, collector);
}

inline void hknpCharacterProxy::integrate(const hkStepInfo &stepInfo, const hkVector4f &gravity) {
    hknpAllHitsCollector startPointCollector;
    hknpAllHitsCollector castCollector;
    integrateWithCollectors(stepInfo, gravity, startPointCollector, castCollector, 0);
}

inline const hkVector4f &hknpCharacterProxy::getPosition() const {
    return m_transform.getTranslation();
}

inline void hknpCharacterProxy::setPosition(const hkVector4f &position) {
    m_transform.setTranslation(position);
}

inline void hknpCharacterProxy::setLinearVelocity(const hkVector4f &velocity) {
    m_velocity = velocity;
}

inline const hknpWorld *hknpCharacterProxy::getWorld() const {
    return m_world;
}

inline hknpBodyId hknpCharacterProxy::getPhantom() const {
    return m_bodyId;
}
