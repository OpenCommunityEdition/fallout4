#pragma once

__forceinline hkQTransformf::hkQTransformf() {}

__forceinline hkQTransformf::hkQTransformf(hkFinishLoadedObjectFlag) {}

__forceinline hkQTransformf::hkQTransformf(const hkQTransformf &other) : m_rotation(other.m_rotation), m_translation(other.m_translation) {}

__forceinline hkQTransformf::hkQTransformf(const hkQuaternionf &q, const hkVector4f &t) : m_rotation(q), m_translation(t) {}

__forceinline void hkQTransformf::set(const hkQuaternionf &q, const hkVector4f &t) {
    m_rotation = q;
    m_translation = t;
}

__forceinline void hkQTransformf::set(const hkTransformf &t) {
    m_rotation.set(t.getRotation());
    m_translation = t.getTranslation();
}

__forceinline void hkQTransformf::setIdentity() {
    m_rotation.setIdentity();
    m_translation.setZero();
}

__forceinline const hkVector4f &hkQTransformf::getTranslation() const {
    return m_translation;
}

__forceinline void hkQTransformf::setTranslation(const hkVector4f &t) {
    m_translation = t;
}

__forceinline const hkQuaternionf &hkQTransformf::getRotation() const {
    return m_rotation;
}

__forceinline void hkQTransformf::setRotation(const hkQuaternionf &q) {
    m_rotation = q;
}

__forceinline void hkQTransformf::_setMulInverseMul(const hkQTransformf &bTa, const hkQTransformf &bTc) {
    hkQuaternionf aRb;
    aRb.setInverse(bTa.m_rotation);
    m_rotation.setMul(aRb, bTc.m_rotation);
    hkVector4f extraTrans;
    extraTrans.setSub(bTc.m_translation, bTa.m_translation);
    m_translation._setRotatedDir(aRb, extraTrans);
}

__forceinline void hkQTransformf::_setMulMulInverse(const hkQTransformf &aTb, const hkQTransformf &cTb) {
    hkQuaternionf bRc;
    bRc.setInverse(cTb.m_rotation);
    m_rotation.setMul(aTb.m_rotation, bRc);
    hkVector4f extraTrans;
    extraTrans._setRotatedDir(m_rotation, cTb.m_translation);
    m_translation.setSub(aTb.m_translation, extraTrans);
}

__forceinline void hkQTransformf::_setMul(const hkQTransformf &aTb, const hkQTransformf &bTc) {
    hkVector4f extraTrans;
    extraTrans._setRotatedDir(aTb.m_rotation, bTc.m_translation);
    m_translation.setAdd(aTb.m_translation, extraTrans);
    m_rotation.setMul(aTb.m_rotation, bTc.m_rotation);
}

__forceinline void hkQTransformf::_setInverse(const hkQTransformf &t) {
    m_rotation.setInverse(t.m_rotation);
    hkVector4f translation;
    translation._setRotatedDir(m_rotation, t.m_translation);
    m_translation.setNeg<4>(translation);
}

__forceinline bool hkQTransformf::_isApproximatelyEqual(const hkQTransformf &t, const hkSimdFloat32 &epsilon) const {
    hkQuaternionf closest;
    closest.setClosest(t.m_rotation, m_rotation);
    return m_rotation.m_vec.allEqual<4>(closest.m_vec, epsilon) && m_translation.allEqual<3>(t.m_translation, epsilon);
}

__forceinline void hkVector4f::_setTransformedPos(const hkQTransformf &a, const hkVector4f &b) {
    hkVector4f temp;
    temp._setRotatedDir(a.getRotation(), b);
    setAdd(temp, a.getTranslation());
}

__forceinline void hkVector4f::_setTransformedInversePos(const hkQTransformf &a, const hkVector4f &b) {
    hkVector4f temp;
    temp.setSub(b, a.getTranslation());
    _setRotatedInverseDir(a.getRotation(), temp);
}
