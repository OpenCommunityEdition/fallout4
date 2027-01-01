#pragma once

inline const hkVector4f &hkContactPoint::getPosition() const {
    return m_position;
}

inline const hkVector4f &hkContactPoint::getNormal() const {
    return m_separatingNormal;
}

inline void hkContactPoint::setPosition(const hkVector4f &position) {
    m_position = position;
}

inline const hkVector4f &hkContactPoint::getSeparatingNormal() const {
    return m_separatingNormal;
}

inline void hkContactPoint::setSeparatingNormal(const hkVector4f &normal, float dist) {
    m_separatingNormal = normal;
    m_separatingNormal.m_quad.m128_f32[3] = dist;
}

inline void hkContactPoint::setSeparatingNormal(const hkVector4f &normal, const hkSimdFloat32 &dist) {
    m_separatingNormal.setXYZ_W(normal, dist);
}

inline void hkContactPoint::setSeparatingNormal(const hkVector4f &normal) {
    m_separatingNormal = normal;
}

inline float hkContactPoint::getDistance() const {
    return m_separatingNormal.m_quad.m128_f32[3];
}

inline hkSimdFloat32 hkContactPoint::getDistanceSimdReal() const {
    return m_separatingNormal.getW();
}

inline void hkContactPoint::setDistance(float newValue) {
    m_separatingNormal.m_quad.m128_f32[3] = newValue;
}

inline void hkContactPoint::setDistanceSimdReal(const hkSimdFloat32 &newValue) {
    m_separatingNormal.setW(newValue);
}

inline void hkContactPoint::set(const hkVector4f &position, const hkVector4f &normal, float dist) {
    m_position = position;
    m_separatingNormal = normal;
    m_separatingNormal.m_quad.m128_f32[3] = dist;
}

inline void hkContactPoint::setPositionNormalAndDistance(const hkVector4f &position, const hkVector4f &normal, const hkSimdFloat32 &dist) {
    m_position = position;
    m_separatingNormal.setXYZ_W(normal, dist);
}

inline void hkContactPoint::setNormalOnly(const hkVector4f &normal) {
    m_separatingNormal.setXYZ(normal);
}

// The same contact seen from the other body: the point moves to its surface, the normal turns round.
inline void hkContactPoint::setFlipped(const hkContactPoint &cp) {
    m_position.setAddMul(cp.m_position, cp.m_separatingNormal, cp.m_separatingNormal.getW());
    m_separatingNormal.setNeg<3>(cp.m_separatingNormal);
}

inline void hkContactPoint::flip() {
    setFlipped(*this);
}
