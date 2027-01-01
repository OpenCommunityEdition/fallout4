#pragma once

inline void hkQsTransformf::setIdentity() {
    m_translation.setZero();
    m_rotation.setIdentity();
    m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();
}

inline void hkQsTransformf::setZero() {
    m_translation.setZero();
    m_rotation.m_vec.setZero();
    m_scale.setZero();
}

inline const hkVector4f &hkQsTransformf::getTranslation() const {
    return m_translation;
}

inline void hkQsTransformf::setTranslation(const hkVector4f &t) {
    m_translation = t;
}

inline const hkQuaternionf &hkQsTransformf::getRotation() const {
    return m_rotation;
}

inline void hkQsTransformf::setRotation(const hkQuaternionf &rotation) {
    m_rotation = rotation;
}

inline const hkVector4f &hkQsTransformf::getScale() const {
    return m_scale;
}

inline void hkQsTransformf::setScale(const hkVector4f &s) {
    m_scale = s;
}

inline hkQsTransformf::hkQsTransformf(const hkQsTransformf &other) : m_translation(other.m_translation), m_rotation(other.m_rotation), m_scale(other.m_scale) {}

inline hkQsTransformf::hkQsTransformf(IdentityInitializer) {
    setIdentity();
}

inline hkQsTransformf::hkQsTransformf(ZeroInitializer) {
    setZero();
}

inline hkQsTransformf::hkQsTransformf(const hkVector4f &translation, const hkQuaternionf &rotation, const hkVector4f &scale) : m_translation(translation), m_rotation(rotation), m_scale(scale) {}

inline hkQsTransformf::hkQsTransformf(const hkVector4f &translation, const hkQuaternionf &rotation) : m_translation(translation), m_rotation(rotation), m_scale(hkVector4f::getConstant<HK_QUADREAL_1>()) {}

inline void hkQsTransformf::set(const hkVector4f &translation, const hkQuaternionf &rotation, const hkVector4f &scale) {
    m_translation = translation;
    m_rotation = rotation;
    m_scale = scale;
}

inline void hkQsTransformf::set(const hkVector4f &translation, const hkQuaternionf &rotation) {
    m_translation = translation;
    m_rotation = rotation;
    m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();
}

extern float hkQsTransformf_identityStorage[];

inline const hkQsTransformf &hkQsTransformf::getIdentity() {
    return reinterpret_cast<const hkQsTransformf &>(hkQsTransformf_identityStorage);
}

inline void hkQsTransformf::blendWeight(const hkSimdFloat32 &weight) {
    m_translation.mul(weight);
    m_scale.mul(weight);
    m_rotation.m_vec.mul(weight);
}
