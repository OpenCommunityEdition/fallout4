#pragma once

__forceinline void hkQsTransformd::setIdentity() {
    m_translation.setZero();
    m_rotation.setIdentity();
    m_scale = hkVector4d::getConstant<HK_QUADREAL_1>();
}

__forceinline void hkQsTransformd::setZero() {
    m_translation.setZero();
    m_rotation.m_vec.setZero();
    m_scale.setZero();
}

__forceinline const hkVector4d &hkQsTransformd::getTranslation() const {
    return m_translation;
}

__forceinline void hkQsTransformd::setTranslation(const hkVector4d &t) {
    m_translation = t;
}

__forceinline const hkQuaterniond &hkQsTransformd::getRotation() const {
    return m_rotation;
}

__forceinline void hkQsTransformd::setRotation(const hkQuaterniond &rotation) {
    m_rotation = rotation;
}

__forceinline const hkVector4d &hkQsTransformd::getScale() const {
    return m_scale;
}

__forceinline void hkQsTransformd::setScale(const hkVector4d &s) {
    m_scale = s;
}

__forceinline hkQsTransformd::hkQsTransformd(const hkQsTransformd &other) : m_translation(other.m_translation), m_rotation(other.m_rotation), m_scale(other.m_scale) {}

__forceinline hkQsTransformd::hkQsTransformd(IdentityInitializer) {
    setIdentity();
}

__forceinline hkQsTransformd::hkQsTransformd(ZeroInitializer) {
    setZero();
}

__forceinline hkQsTransformd::hkQsTransformd(const hkVector4d &translation, const hkQuaterniond &rotation, const hkVector4d &scale) : m_translation(translation), m_rotation(rotation), m_scale(scale) {}

__forceinline hkQsTransformd::hkQsTransformd(const hkVector4d &translation, const hkQuaterniond &rotation) : m_translation(translation), m_rotation(rotation), m_scale(hkVector4d::getConstant<HK_QUADREAL_1>()) {}

__forceinline void hkQsTransformd::set(const hkVector4d &translation, const hkQuaterniond &rotation, const hkVector4d &scale) {
    m_translation = translation;
    m_rotation = rotation;
    m_scale = scale;
}

__forceinline void hkQsTransformd::set(const hkVector4d &translation, const hkQuaterniond &rotation) {
    m_translation = translation;
    m_rotation = rotation;
    m_scale = hkVector4d::getConstant<HK_QUADREAL_1>();
}

extern double hkQsTransformd_identityStorage[];

__forceinline const hkQsTransformd &hkQsTransformd::getIdentity() {
    return reinterpret_cast<const hkQsTransformd &>(hkQsTransformd_identityStorage);
}

__forceinline void hkQsTransformd::blendWeight(const hkSimdDouble64 &weight) {
    m_translation.mul(weight);
    m_scale.mul(weight);
    m_rotation.m_vec.mul(weight);
}

__forceinline void hkVector4d::_setTransformedPos(const hkQsTransformd &a, const hkVector4d &b) {
    hkVector4d temp(b);
    temp.mul(a.m_scale);
    temp._setRotatedDir(a.m_rotation, temp);
    setAdd(temp, a.m_translation);
}

__forceinline void hkVector4d::_setTransformedInversePos(const hkQsTransformd &a, const hkVector4d &b) {
    hkVector4d temp(b);
    temp.sub(a.m_translation);
    temp._setRotatedInverseDir(a.m_rotation, temp);
    hkVector4d invScale;
    invScale.setReciprocal(a.m_scale);
    setMul(temp, invScale);
}

// Exact only for a uniform scale.
__forceinline void hkQsTransformd::setInverse(const hkQsTransformd &t) {
    m_translation.setRotatedInverseDir(t.m_rotation, t.m_translation);
    m_translation.setNeg<4>(m_translation);
    m_rotation.setInverse(t.m_rotation);
    m_scale.setReciprocal(t.m_scale);
    m_scale.zeroComponent<3>();
}

__forceinline void hkQsTransformd::setInterpolate4(const hkQsTransformd &a, const hkQsTransformd &b, const hkSimdDouble64 &t) {
    m_scale.setInterpolate(a.m_scale, b.m_scale, t);
    m_translation.setInterpolate(a.m_translation, b.m_translation, t);
    const hkSimdDouble64 tInv = hkSimdDouble64::getConstant<HK_QUADREAL_1>() - t;
    const hkSimdDouble64 cosTheta = a.m_rotation.m_vec.dot<4>(b.m_rotation.m_vec);
    hkSimdDouble64 tSigned;
    tSigned.setFlipSign(t, cosTheta.lessZero());
    hkVector4d rotation;
    rotation.setMul(b.m_rotation.m_vec, tSigned);
    rotation.addMul(tInv, a.m_rotation.m_vec);
    rotation.normalize<4, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    m_rotation.m_vec = rotation;
}

// The quaternion is added with the sign that makes it point the same way.
__forceinline void hkQsTransformd::blendAddMul(const hkQsTransformd &other, const hkSimdDouble64 &weight) {
    m_translation.addMul(weight, other.m_translation);
    m_scale.addMul(weight, other.m_scale);
    const hkVector4dComparison isNegative = m_rotation.m_vec.dot<4>(other.m_rotation.m_vec).lessZero();
    hkVector4d polarityRotation;
    polarityRotation.setFlipSign(other.m_rotation.m_vec, isNegative);
    m_rotation.m_vec.addMul(weight, polarityRotation);
}

__forceinline void hkQsTransformd::blendNormalize(const hkSimdDouble64 &totalWeight) {
    const hkSimdDouble64 eps = hkSimdDouble64::getConstant<HK_QUADREAL_EPS>();
    hkSimdDouble64 absWeight;
    absWeight.setAbs(totalWeight);
    if (absWeight < eps) {
        setIdentity();
        return;
    }
    hkSimdDouble64 invWeight;
    invWeight.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO_AND_ONE>(totalWeight);
    m_translation.mul(invWeight);
    m_scale.mul(invWeight);
    blendNormalize();
}

__forceinline void hkQsTransformd::blendNormalize() {
    const hkSimdDouble64 eps = hkSimdDouble64::getConstant<HK_QUADREAL_EPS>();
    const hkSimdDouble64 quatNorm = m_rotation.m_vec.lengthSquared<4>();
    hkQuaterniond normRotation = m_rotation;
    normRotation.normalize();
    m_rotation.m_vec.setSelect(quatNorm.less(eps), hkQuaterniond::getIdentity().m_vec, normRotation.m_vec);

    const hkVector4dComparison smallScale = m_scale.lengthSquared<3>().less(eps);
    m_scale.setSelect(smallScale, hkVector4d::getConstant<HK_QUADREAL_1>(), m_scale);
}

__forceinline void hkQsTransformd::fastRenormalize(const hkSimdDouble64 &totalWeight) {
    const hkSimdDouble64 invWeight = totalWeight.reciprocal();
    m_translation.mul(invWeight);
    m_scale.mul(invWeight);
    m_rotation.normalize();
}

__forceinline void hkQsTransformd::setMul(const hkQsTransformd &aTb, const hkQsTransformd &bTc) {
    hkVector4d extraTrans;
    extraTrans._setRotatedDir(aTb.m_rotation, bTc.m_translation);
    m_translation.setAdd(aTb.m_translation, extraTrans);
    m_rotation.setMul(aTb.m_rotation, bTc.m_rotation);
    m_scale.setMul(aTb.m_scale, bTc.m_scale);
}

__forceinline void hkQsTransformd::setMulInverseMul(const hkQsTransformd &a, const hkQsTransformd &b) {
    hkQsTransformd h;
    h.setInverse(a);
    setMul(h, b);
}

__forceinline void hkQsTransformd::setMulMulInverse(const hkQsTransformd &a, const hkQsTransformd &b) {
    hkQsTransformd h;
    h.setInverse(b);
    setMul(a, h);
}

__forceinline void hkQsTransformd::setMulEq(const hkQsTransformd &b) {
    setMul(*this, b);
}
