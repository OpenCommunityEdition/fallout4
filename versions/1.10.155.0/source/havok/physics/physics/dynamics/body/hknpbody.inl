#pragma once
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/math/qtransform/hkqtransform.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"

inline void hknpBody::operator=(const hknpBody &other) {
    hkString::memCpy16NonEmpty(this, &other, sizeof(hknpBody) >> 4);
}

inline unsigned int hknpBody::isValid() const {
    return m_flags.anyIsSet(IS_STATIC | IS_DYNAMIC);
}

inline unsigned int hknpBody::isAddedToWorld() const {
    return m_broadPhaseId + 1;
}

inline unsigned int hknpBody::isStatic() const {
    return m_flags.anyIsSet(IS_STATIC);
}

inline unsigned int hknpBody::isDynamic() const {
    return m_flags.anyIsSet(IS_DYNAMIC);
}

inline unsigned int hknpBody::isKeyframed() const {
    return m_flags.anyIsSet(IS_KEYFRAMED);
}

inline unsigned int hknpBody::isStaticOrKeyframed() const {
    return m_flags.anyIsSet(IS_STATIC | IS_KEYFRAMED);
}

inline unsigned int hknpBody::isActive() const {
    return m_flags.anyIsSet(IS_ACTIVE);
}

inline unsigned int hknpBody::isInactive() const {
    return !m_flags.anyIsSet(IS_ACTIVE | IS_STATIC);
}

// The fourth components of the transform hold the center of mass in the space of the body, and the look ahead distance.
inline void hknpBody::getMotionToBodyTransformEstimate(hkQTransform *transform) const {
    m_motionToBodyRotation.unpack(&transform->m_rotation.m_vec);
    transform->m_translation.set(m_transform.getColumn(0)(3), m_transform.getColumn(1)(3), m_transform.getColumn(2)(3), 0.0f);
}

inline void hknpBody::setTransform(const hkTransformf &transform) {
    hkTransformf t;
    t.getColumn(0).setXYZ_W(transform.getColumn(0), m_transform.getColumn(0));
    t.getColumn(1).setXYZ_W(transform.getColumn(1), m_transform.getColumn(1));
    t.getColumn(2).setXYZ_W(transform.getColumn(2), m_transform.getColumn(2));
    t.getColumn(3).setXYZ_W(transform.getColumn(3), m_transform.getColumn(3));
    m_transform = t;
}

inline void hknpBody::setTransformComAndLookAhead(const hkTransformf &transform) {
    m_transform = transform;
}

inline void hknpBody::getCenterOfMassLocal(hkVector4f &centerOfMass) const {
    const hkSimdFloat32 x = m_transform.getColumn(0).getComponent<3>();
    const hkSimdFloat32 y = m_transform.getColumn(1).getComponent<3>();
    const hkSimdFloat32 z = m_transform.getColumn(2).getComponent<3>();
    centerOfMass.set(x, y, z, z);
}

inline const float &hknpBody::getCollisionLookAheadDistance() const {
    return m_transform.getColumn(3)(3);
}

inline void hknpBody::setCollisionLookAheadDistance(float distance) {
    m_transform.getColumn(3)(3) = distance;
}

inline void hknpBody::setShape(const hknpShape *shape) {
    const hknpShape *oldShape = m_shape;
    m_shape = shape;
    if (shape) {
        if (s_isShapeReferenceCountingEnabled) {
            shape->addReference();
        }
        const int size = shape->calcSize();
        m_shapeSizeDiv16 = static_cast<unsigned char>(size >> 4);
        if (size > 2048 || shape->getFlags().anyIsSet(hknpShape::SHAPE_NOT_SUPPORTED_ON_SPU)) {
            m_spuFlags.orWith(FORCE_NARROW_PHASE_PPU);
        }
    } else {
        m_shapeSizeDiv16 = 0;
    }
    if (oldShape && s_isShapeReferenceCountingEnabled) {
        oldShape->removeReference();
    }
}

inline void hknpBody::destroy() {
    m_flags.clear(IS_STATIC | IS_DYNAMIC | IS_KEYFRAMED | IS_ACTIVE);
    if (m_shape && s_isShapeReferenceCountingEnabled) {
        m_shape->removeReference();
    }
}
