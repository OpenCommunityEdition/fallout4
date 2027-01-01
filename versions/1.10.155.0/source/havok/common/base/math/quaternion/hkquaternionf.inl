#pragma once

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
__forceinline hkQuaternionf::hkQuaternionf(float ix, float iy, float iz, float r) : m_vec(ix, iy, iz, r) {}
#endif

__forceinline void hkQuaternionf::setImag(const hkVector4f &i) {
    m_vec.setXYZ(i);
}

__forceinline float hkQuaternionf::getReal() const {
    return m_vec(3);
}

__forceinline void hkQuaternionf::setReal(float r) {
    m_vec(3) = r;
}

__forceinline void hkQuaternionf::setRealPart(const hkSimdFloat32 &r) {
    m_vec.setW(r);
}

__forceinline const hkVector4f &hkQuaternionf::getImag() const {
    return m_vec;
}

__forceinline const hkSimdFloat32 hkQuaternionf::getRealPart() const {
    return m_vec.getW();
}

__forceinline void hkQuaternionf::operator=(const hkQuaternionf &q) {
    m_vec = q.m_vec;
}

__forceinline void hkQuaternionf::set(float x, float y, float z, float w) {
    m_vec.set(x, y, z, w);
}

__forceinline void hkQuaternionf::setIdentity() {
    m_vec.setConstant<HK_QUADREAL_0001>();
}

__forceinline const hkQuaternionf &hkQuaternionf::getIdentity() {
    return reinterpret_cast<const hkQuaternionf &>(g_vectorfConstants[HK_QUADREAL_0001]);
}

__forceinline void hkQuaternionf::setInverse(const hkQuaternionf &q) {
    m_vec.setNeg<3>(q.m_vec);
}

__forceinline const float &hkQuaternionf::operator()(int i) const {
    return m_vec(i);
}

// v' = 2 * ((r^2 - 1/2) * v + (i . v) * i + r * (i x v)) for the quaternion (i, r).
__forceinline void hkVector4f::_setRotatedDir(const hkQuaternionf &quat, const hkVector4f &direction) {
    const hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
    const hkSimdFloat32 q2minus1 = qreal * qreal - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f ret;
    ret.setMul(direction, q2minus1);
    const hkSimdFloat32 imagDotDir = quat.m_vec.dot<3>(direction);
    ret.addMul(quat.m_vec, imagDotDir);
    hkVector4f imagCrossDir;
    imagCrossDir.setCross(quat.m_vec, direction);
    ret.addMul(imagCrossDir, qreal);
    setAdd(ret, ret);
}

__forceinline void hkVector4f::_setRotatedInverseDir(const hkQuaternionf &quat, const hkVector4f &direction) {
    const hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
    const hkSimdFloat32 q2minus1 = qreal * qreal - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f ret;
    ret.setMul(direction, q2minus1);
    const hkSimdFloat32 imagDotDir = quat.m_vec.dot<3>(direction);
    ret.addMul(quat.m_vec, imagDotDir);
    hkVector4f imagCrossDir;
    imagCrossDir.setCross(direction, quat.m_vec);
    ret.addMul(imagCrossDir, qreal);
    setAdd(ret, ret);
}

__forceinline void hkQuaternionf::addMul(const hkSimdFloat32 &r, const hkQuaternionf &q) {
    m_vec.addMul(r, q.m_vec);
}

__forceinline void hkQuaternionf::setMul(const hkQuaternionf &q0, const hkQuaternionf &q1) {
    const hkVector4f q0Imag(q0.getImag());
    const hkVector4f q1Imag(q1.getImag());
    const hkSimdFloat32 q0Real = q0.getRealPart();
    const hkSimdFloat32 q1Real = q1.getRealPart();
    hkVector4f vec;
    vec.setCross(q0Imag, q1Imag);
    vec.addMul(q0Real, q1Imag);
    vec.addMul(q1Real, q0Imag);
    const hkSimdFloat32 w = q0Real * q1Real - q0Imag.dot<3>(q1Imag);
    m_vec.setXYZ_W(vec, w);
}

__forceinline void hkQuaternionf::mul(const hkQuaternionf &q) {
    setMul(*this, q);
}

__forceinline void hkQuaternionf::setMulInverse(const hkQuaternionf &q0, const hkQuaternionf &q1) {
    const hkVector4f q0Imag(q0.getImag());
    const hkVector4f q1Imag(q1.getImag());
    hkVector4f xyz;
    xyz.setCross(q1Imag, q0Imag);
    xyz.subMul(q0.getRealPart(), q1Imag);
    xyz.addMul(q1.getRealPart(), q0Imag);
    const hkSimdFloat32 w = q0.m_vec.dot<4>(q1.m_vec);
    m_vec.setXYZ_W(xyz, w);
}

__forceinline void hkQuaternionf::setInverseMul(const hkQuaternionf &q0, const hkQuaternionf &q1) {
    const hkVector4f q0Imag(q0.getImag());
    const hkVector4f q1Imag(q1.getImag());
    hkVector4f xyz;
    xyz.setCross(q1Imag, q0Imag);
    xyz.addMul(q0.getRealPart(), q1Imag);
    xyz.subMul(q1.getRealPart(), q0Imag);
    const hkSimdFloat32 w = q0.m_vec.dot<4>(q1.m_vec);
    m_vec.setXYZ_W(xyz, w);
}

// For small angles the sine is the angle, so that the imaginary part is half of it.
__forceinline void hkQuaternionf::estimateAngleTo(const hkQuaternionf &to, hkVector4f &angleOut) const {
    const hkVector4f fromImag(getImag());
    const hkVector4f toImag(to.getImag());
    hkVector4f angle;
    angle.setCross(fromImag, toImag);
    angle.subMul(to.getRealPart(), fromImag);
    angle.addMul(getRealPart(), toImag);
    angle.add(angle);
    angleOut.setFlipSign(angle, m_vec.dot<4>(to.m_vec));
}

__forceinline float hkQuaternionf::getAngle() const {
    return getAngleSr().getReal();
}

__forceinline unsigned int hkQuaternionf::hasValidAxis() const {
    return m_vec.lengthSquared<3>().isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>());
}

__forceinline void hkQuaternionf::getAxis(hkVector4f &axisOut) const {
    hkVector4f axis(getImag());
    axis.normalize<3>();
    axisOut.setFlipSign(axis, getRealPart().lessZero());
}

__forceinline void hkQuaternionf::setClosest(const hkQuaternionf &q, const hkQuaternionf &qReference) {
    m_vec.setFlipSign(q.m_vec, q.m_vec.dot<4>(qReference.m_vec));
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline void hkQuaternionf::normalize() {
    m_vec.normalize<4, A, S>();
}

__forceinline void hkQuaternionf::normalize() {
    m_vec.normalize<4, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
}

__forceinline void hkMatrix3f::setMul(const hkQuaternionf &qa, const hkMatrix3f &b) {
    m_col0._setRotatedDir(qa, b.m_col0);
    m_col1._setRotatedDir(qa, b.m_col1);
    m_col2._setRotatedDir(qa, b.m_col2);
}

// The largest of the trace and the three elements of the diagonal gives the component that is divided by.
__forceinline void hkQuaternion_setFromRotationFpu(const hkRotationf &r, hkVector4f &vec) {
    const float trace = r(0, 0) + r(1, 1) + r(2, 2);
    hkVector4f qa;
    if (trace > 0.0f) {
        const float s = hkMath::sqrt(trace + 1.0f);
        const float t = 0.5f / s;
        qa(0) = (r(2, 1) - r(1, 2)) * t;
        qa(1) = (r(0, 2) - r(2, 0)) * t;
        qa(2) = (r(1, 0) - r(0, 1)) * t;
        qa(3) = 0.5f * s;
    } else {
        const int next[] = {1, 2, 0};
        int i = 0;
        if (r(1, 1) > r(0, 0)) {
            i = 1;
        }
        if (r(2, 2) > r(i, i)) {
            i = 2;
        }
        const int j = next[i];
        const int k = next[j];
        const float s = hkMath::sqrt(r(i, i) - (r(j, j) + r(k, k)) + 1.0f);
        const float t = 0.5f / s;
        qa(i) = 0.5f * s;
        qa(3) = (r(k, j) - r(j, k)) * t;
        qa(j) = (r(j, i) + r(i, j)) * t;
        qa(k) = (r(k, i) + r(i, k)) * t;
    }
    vec = qa;
}

__forceinline void hkQuaternionf::_set(const hkRotationf &r) {
    hkQuaternion_setFromRotationFpu(r, m_vec);
}

__forceinline void hkQuaternionf::setAndNormalize(const hkRotationf &r) {
    _set(r);
    normalize();
}
