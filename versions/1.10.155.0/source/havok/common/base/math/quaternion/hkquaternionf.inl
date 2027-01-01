#pragma once

inline hkQuaternionf::hkQuaternionf(float ix, float iy, float iz, float r) : m_vec(ix, iy, iz, r) {}

inline void hkQuaternionf::setImag(const hkVector4f &i) {
    m_vec.setXYZ(i);
}

inline float hkQuaternionf::getReal() const {
    return m_vec(3);
}

inline void hkQuaternionf::setReal(float r) {
    m_vec(3) = r;
}

inline void hkQuaternionf::setRealPart(const hkSimdFloat32 &r) {
    m_vec.setW(r);
}

inline const hkVector4f &hkQuaternionf::getImag() const {
    return m_vec;
}

inline const hkSimdFloat32 hkQuaternionf::getRealPart() const {
    return m_vec.getW();
}

inline void hkQuaternionf::operator=(const hkQuaternionf &q) {
    m_vec = q.m_vec;
}

inline void hkQuaternionf::set(float x, float y, float z, float w) {
    m_vec.set(x, y, z, w);
}

inline void hkQuaternionf::setIdentity() {
    m_vec.setConstant<HK_QUADREAL_0001>();
}

inline const hkQuaternionf &hkQuaternionf::getIdentity() {
    return reinterpret_cast<const hkQuaternionf &>(g_vectorfConstants[HK_QUADREAL_0001]);
}

inline void hkQuaternionf::setInverse(const hkQuaternionf &q) {
    m_vec.setNeg<3>(q.m_vec);
}

inline const float &hkQuaternionf::operator()(int i) const {
    return m_vec(i);
}
