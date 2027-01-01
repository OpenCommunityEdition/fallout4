#pragma once

__forceinline hkQTransformd::hkQTransformd() {}

__forceinline hkQTransformd::hkQTransformd(hkFinishLoadedObjectFlag) {}

__forceinline hkQTransformd::hkQTransformd(const hkQTransformd &other) : m_rotation(other.m_rotation), m_translation(other.m_translation) {}

__forceinline hkQTransformd::hkQTransformd(const hkQuaterniond &q, const hkVector4d &t) : m_rotation(q), m_translation(t) {}

__forceinline void hkQTransformd::set(const hkQuaterniond &q, const hkVector4d &t) {
    m_rotation = q;
    m_translation = t;
}

__forceinline void hkQTransformd::set(const hkTransformd &t) {
    m_rotation.set(t.getRotation());
    m_translation = t.getTranslation();
}

__forceinline void hkQTransformd::setIdentity() {
    m_rotation.setIdentity();
    m_translation.setZero();
}

__forceinline const hkVector4d &hkQTransformd::getTranslation() const {
    return m_translation;
}

__forceinline void hkQTransformd::setTranslation(const hkVector4d &t) {
    m_translation = t;
}

__forceinline const hkQuaterniond &hkQTransformd::getRotation() const {
    return m_rotation;
}

__forceinline void hkQTransformd::setRotation(const hkQuaterniond &q) {
    m_rotation = q;
}

__forceinline void hkQTransformd::_setMulInverseMul(const hkQTransformd &bTa, const hkQTransformd &bTc) {
    hkQuaterniond aRb;
    aRb.setInverse(bTa.m_rotation);
    m_rotation.setMul(aRb, bTc.m_rotation);
    hkVector4d extraTrans;
    extraTrans.setSub(bTc.m_translation, bTa.m_translation);
    m_translation._setRotatedDir(aRb, extraTrans);
}

__forceinline void hkQTransformd::_setMulMulInverse(const hkQTransformd &aTb, const hkQTransformd &cTb) {
    hkQuaterniond bRc;
    bRc.setInverse(cTb.m_rotation);
    m_rotation.setMul(aTb.m_rotation, bRc);
    hkVector4d extraTrans;
    extraTrans._setRotatedDir(m_rotation, cTb.m_translation);
    m_translation.setSub(aTb.m_translation, extraTrans);
}

__forceinline void hkQTransformd::_setMul(const hkQTransformd &aTb, const hkQTransformd &bTc) {
    hkVector4d extraTrans;
    extraTrans._setRotatedDir(aTb.m_rotation, bTc.m_translation);
    m_translation.setAdd(aTb.m_translation, extraTrans);
    m_rotation.setMul(aTb.m_rotation, bTc.m_rotation);
}

__forceinline void hkQTransformd::_setInverse(const hkQTransformd &t) {
    m_rotation.setInverse(t.m_rotation);
    hkVector4d translation;
    translation._setRotatedDir(m_rotation, t.m_translation);
    m_translation.setNeg<4>(translation);
}

__forceinline bool hkQTransformd::_isApproximatelyEqual(const hkQTransformd &t, const hkSimdDouble64 &epsilon) const {
    hkQuaterniond closest;
    closest.setClosest(t.m_rotation, m_rotation);
    return m_rotation.m_vec.allEqual<4>(closest.m_vec, epsilon) && m_translation.allEqual<3>(t.m_translation, epsilon);
}

__forceinline void hkVector4d::_setTransformedPos(const hkQTransformd &a, const hkVector4d &b) {
    hkVector4d tb;
    tb._setRotatedDir(a.getRotation(), b);
    setAdd(tb, a.getTranslation());
}

__forceinline void hkVector4d::_setTransformedInversePos(const hkQTransformd &a, const hkVector4d &b) {
    hkVector4d temp;
    temp.setSub(b, a.getTranslation());
    _setRotatedInverseDir(a.getRotation(), temp);
}
