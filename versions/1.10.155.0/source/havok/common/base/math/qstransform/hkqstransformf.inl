#pragma once

__forceinline void hkQsTransformf::setIdentity() {
    m_translation.setZero();
    m_rotation.setIdentity();
    m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();
}

__forceinline void hkQsTransformf::setZero() {
    m_translation.setZero();
    m_rotation.m_vec.setZero();
    m_scale.setZero();
}

__forceinline const hkVector4f &hkQsTransformf::getTranslation() const {
    return m_translation;
}

__forceinline void hkQsTransformf::setTranslation(const hkVector4f &t) {
    m_translation = t;
}

__forceinline const hkQuaternionf &hkQsTransformf::getRotation() const {
    return m_rotation;
}

__forceinline void hkQsTransformf::setRotation(const hkQuaternionf &rotation) {
    m_rotation = rotation;
}

__forceinline const hkVector4f &hkQsTransformf::getScale() const {
    return m_scale;
}

__forceinline void hkQsTransformf::setScale(const hkVector4f &s) {
    m_scale = s;
}

__forceinline hkQsTransformf::hkQsTransformf(const hkQsTransformf &other) : m_translation(other.m_translation), m_rotation(other.m_rotation), m_scale(other.m_scale) {}

__forceinline hkQsTransformf::hkQsTransformf(IdentityInitializer) {
    setIdentity();
}

__forceinline hkQsTransformf::hkQsTransformf(ZeroInitializer) {
    setZero();
}

__forceinline hkQsTransformf::hkQsTransformf(const hkVector4f &translation, const hkQuaternionf &rotation, const hkVector4f &scale) : m_translation(translation), m_rotation(rotation), m_scale(scale) {}

__forceinline hkQsTransformf::hkQsTransformf(const hkVector4f &translation, const hkQuaternionf &rotation) : m_translation(translation), m_rotation(rotation), m_scale(hkVector4f::getConstant<HK_QUADREAL_1>()) {}

__forceinline void hkQsTransformf::set(const hkVector4f &translation, const hkQuaternionf &rotation, const hkVector4f &scale) {
    m_translation = translation;
    m_rotation = rotation;
    m_scale = scale;
}

__forceinline void hkQsTransformf::set(const hkVector4f &translation, const hkQuaternionf &rotation) {
    m_translation = translation;
    m_rotation = rotation;
    m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();
}

extern float hkQsTransformf_identityStorage[];

__forceinline const hkQsTransformf &hkQsTransformf::getIdentity() {
    return reinterpret_cast<const hkQsTransformf &>(hkQsTransformf_identityStorage);
}

__forceinline void hkQsTransformf::blendWeight(const hkSimdFloat32 &weight) {
    m_translation.mul(weight);
    m_scale.mul(weight);
    m_rotation.m_vec.mul(weight);
}

__forceinline void hkVector4f::_setTransformedPos(const hkQsTransformf &a, const hkVector4f &b) {
    hkVector4f temp(b);
    temp.mul(a.m_scale);
    temp._setRotatedDir(a.m_rotation, temp);
    setAdd(temp, a.m_translation);
}

__forceinline void hkVector4f::_setTransformedInversePos(const hkQsTransformf &a, const hkVector4f &b) {
    hkVector4f temp(b);
    temp.sub(a.m_translation);
    temp._setRotatedInverseDir(a.m_rotation, temp);
    hkVector4f invScale;
    invScale.setReciprocal(a.m_scale);
    setMul(temp, invScale);
}

// Exact only for a uniform scale.
__forceinline void hkQsTransformf::setInverse(const hkQsTransformf &t) {
    m_translation.setRotatedInverseDir(t.m_rotation, t.m_translation);
    m_translation.setNeg<4>(m_translation);
    m_rotation.setInverse(t.m_rotation);
    m_scale.setReciprocal(t.m_scale);
    m_scale.zeroComponent<3>();
}

__forceinline void hkQsTransformf::setInterpolate4(const hkQsTransformf &a, const hkQsTransformf &b, const hkSimdFloat32 &t) {
    m_scale.setInterpolate(a.m_scale, b.m_scale, t);
    m_translation.setInterpolate(a.m_translation, b.m_translation, t);
    const hkSimdFloat32 tInv = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - t;
    const hkSimdFloat32 cosTheta = a.m_rotation.m_vec.dot<4>(b.m_rotation.m_vec);
    hkSimdFloat32 tSigned;
    tSigned.setFlipSign(t, cosTheta.lessZero());
    hkVector4f rotation;
    rotation.setMul(b.m_rotation.m_vec, tSigned);
    rotation.addMul(tInv, a.m_rotation.m_vec);
    rotation.normalize<4, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    m_rotation.m_vec = rotation;
}

// The quaternion is added with the sign that makes it point the same way.
__forceinline void hkQsTransformf::blendAddMul(const hkQsTransformf &other, const hkSimdFloat32 &weight) {
    m_translation.addMul(weight, other.m_translation);
    m_scale.addMul(weight, other.m_scale);
    const hkVector4fComparison isNegative = m_rotation.m_vec.dot<4>(other.m_rotation.m_vec).lessZero();
    hkVector4f polarityRotation;
    polarityRotation.setFlipSign(other.m_rotation.m_vec, isNegative);
    m_rotation.m_vec.addMul(weight, polarityRotation);
}

__forceinline void hkQsTransformf::blendNormalize(const hkSimdFloat32 &totalWeight) {
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    hkSimdFloat32 absWeight;
    absWeight.setAbs(totalWeight);
    if (absWeight < eps) {
        setIdentity();
        return;
    }
    hkSimdFloat32 invWeight;
    invWeight.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO_AND_ONE>(totalWeight);
    m_translation.mul(invWeight);
    m_scale.mul(invWeight);
    blendNormalize();
}

__forceinline void hkQsTransformf::blendNormalize() {
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    const hkSimdFloat32 quatNorm = m_rotation.m_vec.lengthSquared<4>();
    hkQuaternionf normRotation = m_rotation;
    normRotation.normalize();
    m_rotation.m_vec.setSelect(quatNorm.less(eps), hkQuaternionf::getIdentity().m_vec, normRotation.m_vec);

    const hkVector4fComparison smallScale = m_scale.lengthSquared<3>().less(eps);
    m_scale.setSelect(smallScale, hkVector4f::getConstant<HK_QUADREAL_1>(), m_scale);
}

__forceinline void hkQsTransformf::fastRenormalize(const hkSimdFloat32 &totalWeight) {
    const hkSimdFloat32 invWeight = totalWeight.reciprocal();
    m_translation.mul(invWeight);
    m_scale.mul(invWeight);
    m_rotation.normalize();
}

__forceinline void hkQsTransformf::setMul(const hkQsTransformf &aTb, const hkQsTransformf &bTc) {
    hkVector4f extraTrans;
    extraTrans._setRotatedDir(aTb.m_rotation, bTc.m_translation);
    m_translation.setAdd(aTb.m_translation, extraTrans);
    m_rotation.setMul(aTb.m_rotation, bTc.m_rotation);
    m_scale.setMul(aTb.m_scale, bTc.m_scale);
}

__forceinline void hkQsTransformf::setMulInverseMul(const hkQsTransformf &a, const hkQsTransformf &b) {
    hkQsTransformf h;
    h.setInverse(a);
    setMul(h, b);
}

__forceinline void hkQsTransformf::setMulMulInverse(const hkQsTransformf &a, const hkQsTransformf &b) {
    hkQsTransformf h;
    h.setInverse(b);
    setMul(a, h);
}

__forceinline void hkQsTransformf::setMulEq(const hkQsTransformf &b) {
    setMul(*this, b);
}
