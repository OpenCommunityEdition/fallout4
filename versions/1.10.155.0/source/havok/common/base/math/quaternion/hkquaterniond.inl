#pragma once

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
__forceinline hkQuaterniond::hkQuaterniond(double ix, double iy, double iz, double r) : m_vec(ix, iy, iz, r) {}
#endif

__forceinline void hkQuaterniond::setImag(const hkVector4d &i) {
    m_vec.setXYZ(i);
}

__forceinline double hkQuaterniond::getReal() const {
    return m_vec(3);
}

__forceinline void hkQuaterniond::setReal(double r) {
    m_vec(3) = r;
}

__forceinline void hkQuaterniond::setRealPart(const hkSimdDouble64 &r) {
    m_vec.setW(r);
}

__forceinline const hkVector4d &hkQuaterniond::getImag() const {
    return m_vec;
}

__forceinline const hkSimdDouble64 hkQuaterniond::getRealPart() const {
    return m_vec.getW();
}

__forceinline void hkQuaterniond::operator=(const hkQuaterniond &q) {
    m_vec = q.m_vec;
}

__forceinline void hkQuaterniond::set(double x, double y, double z, double w) {
    m_vec.set(x, y, z, w);
}

__forceinline void hkQuaterniond::setIdentity() {
    m_vec.setConstant<HK_QUADREAL_0001>();
}

__forceinline const hkQuaterniond &hkQuaterniond::getIdentity() {
    return reinterpret_cast<const hkQuaterniond &>(g_vectordConstants[HK_QUADREAL_0001]);
}

__forceinline void hkQuaterniond::setInverse(const hkQuaterniond &q) {
    m_vec.setNeg<3>(q.m_vec);
}

__forceinline const double &hkQuaterniond::operator()(int i) const {
    return m_vec(i);
}

// v' = 2 * ((r^2 - 1/2) * v + (i . v) * i + r * (i x v)) for the quaternion (i, r).
__forceinline void hkVector4d::_setRotatedDir(const hkQuaterniond &quat, const hkVector4d &direction) {
    const hkSimdDouble64 qreal = quat.m_vec.getComponent<3>();
    const hkSimdDouble64 q2minus1 = qreal * qreal - hkSimdDouble64::getConstant<HK_QUADREAL_INV_2>();
    hkVector4d ret;
    ret.setMul(direction, q2minus1);
    const hkSimdDouble64 imagDotDir = quat.m_vec.dot<3>(direction);
    ret.addMul(quat.m_vec, imagDotDir);
    hkVector4d imagCrossDir;
    imagCrossDir.setCross(quat.m_vec, direction);
    ret.addMul(imagCrossDir, qreal);
    setAdd(ret, ret);
}

__forceinline void hkVector4d::_setRotatedInverseDir(const hkQuaterniond &quat, const hkVector4d &direction) {
    const hkSimdDouble64 qreal = quat.m_vec.getComponent<3>();
    const hkSimdDouble64 q2minus1 = qreal * qreal - hkSimdDouble64::getConstant<HK_QUADREAL_INV_2>();
    hkVector4d ret;
    ret.setMul(direction, q2minus1);
    const hkSimdDouble64 imagDotDir = quat.m_vec.dot<3>(direction);
    ret.addMul(quat.m_vec, imagDotDir);
    hkVector4d imagCrossDir;
    imagCrossDir.setCross(direction, quat.m_vec);
    ret.addMul(imagCrossDir, qreal);
    setAdd(ret, ret);
}

__forceinline void hkQuaterniond::addMul(const hkSimdDouble64 &r, const hkQuaterniond &q) {
    m_vec.addMul(r, q.m_vec);
}

__forceinline void hkQuaterniond::setMul(const hkQuaterniond &q0, const hkQuaterniond &q1) {
    const hkVector4d q0Imag(q0.getImag());
    const hkVector4d q1Imag(q1.getImag());
    const hkSimdDouble64 q0Real = q0.getRealPart();
    const hkSimdDouble64 q1Real = q1.getRealPart();
    hkVector4d vec;
    vec.setCross(q0Imag, q1Imag);
    vec.addMul(q0Real, q1Imag);
    vec.addMul(q1Real, q0Imag);
    const hkSimdDouble64 w = q0Real * q1Real - q0Imag.dot<3>(q1Imag);
    m_vec.setXYZ_W(vec, w);
}

__forceinline void hkQuaterniond::mul(const hkQuaterniond &q) {
    setMul(*this, q);
}

__forceinline void hkQuaterniond::setMulInverse(const hkQuaterniond &q0, const hkQuaterniond &q1) {
    const hkVector4d q0Imag(q0.getImag());
    const hkVector4d q1Imag(q1.getImag());
    hkVector4d xyz;
    xyz.setCross(q1Imag, q0Imag);
    xyz.subMul(q0.getRealPart(), q1Imag);
    xyz.addMul(q1.getRealPart(), q0Imag);
    const hkSimdDouble64 w = q0.m_vec.dot<4>(q1.m_vec);
    m_vec.setXYZ_W(xyz, w);
}

__forceinline void hkQuaterniond::setInverseMul(const hkQuaterniond &q0, const hkQuaterniond &q1) {
    const hkVector4d q0Imag(q0.getImag());
    const hkVector4d q1Imag(q1.getImag());
    hkVector4d xyz;
    xyz.setCross(q1Imag, q0Imag);
    xyz.addMul(q0.getRealPart(), q1Imag);
    xyz.subMul(q1.getRealPart(), q0Imag);
    const hkSimdDouble64 w = q0.m_vec.dot<4>(q1.m_vec);
    m_vec.setXYZ_W(xyz, w);
}

// For small angles the sine is the angle, so that the imaginary part is half of it.
__forceinline void hkQuaterniond::estimateAngleTo(const hkQuaterniond &to, hkVector4d &angleOut) const {
    const hkVector4d fromImag(getImag());
    const hkVector4d toImag(to.getImag());
    hkVector4d angle;
    angle.setCross(fromImag, toImag);
    angle.subMul(to.getRealPart(), fromImag);
    angle.addMul(getRealPart(), toImag);
    angle.add(angle);
    angleOut.setFlipSign(angle, m_vec.dot<4>(to.m_vec));
}

__forceinline double hkQuaterniond::getAngle() const {
    return getAngleSr().getReal();
}

__forceinline unsigned int hkQuaterniond::hasValidAxis() const {
    return m_vec.lengthSquared<3>().isGreater(hkSimdDouble64::getConstant<HK_QUADREAL_EPS_SQRD>());
}

__forceinline void hkQuaterniond::getAxis(hkVector4d &axisOut) const {
    hkVector4d axis(getImag());
    axis.normalize<3>();
    axisOut.setFlipSign(axis, getRealPart().lessZero());
}

__forceinline void hkQuaterniond::setClosest(const hkQuaterniond &q, const hkQuaterniond &qReference) {
    m_vec.setFlipSign(q.m_vec, q.m_vec.dot<4>(qReference.m_vec));
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline void hkQuaterniond::normalize() {
    m_vec.normalize<4, A, S>();
}

__forceinline void hkQuaterniond::normalize() {
    m_vec.normalize<4, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
}

__forceinline void hkMatrix3d::setMul(const hkQuaterniond &qa, const hkMatrix3d &b) {
    m_col0._setRotatedDir(qa, b.m_col0);
    m_col1._setRotatedDir(qa, b.m_col1);
    m_col2._setRotatedDir(qa, b.m_col2);
}

// The largest of the trace and the three elements of the diagonal gives the component that is divided by.
__forceinline void hkQuaternion_setFromRotationFpu(const hkRotationd &r, hkVector4d &vec) {
    const double trace = r(0, 0) + r(1, 1) + r(2, 2);
    hkVector4d qa;
    if (trace > 0.0) {
        const double s = hkMath::sqrt(trace + 1.0);
        const double t = 0.5 / s;
        qa(0) = (r(2, 1) - r(1, 2)) * t;
        qa(1) = (r(0, 2) - r(2, 0)) * t;
        qa(2) = (r(1, 0) - r(0, 1)) * t;
        qa(3) = 0.5 * s;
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
        const double s = hkMath::sqrt(r(i, i) - (r(j, j) + r(k, k)) + 1.0);
        const double t = 0.5 / s;
        qa(i) = 0.5 * s;
        qa(3) = (r(k, j) - r(j, k)) * t;
        qa(j) = (r(j, i) + r(i, j)) * t;
        qa(k) = (r(k, i) + r(i, k)) * t;
    }
    vec = qa;
}

__forceinline void hkQuaterniond::_set(const hkRotationd &r) {
    hkQuaternion_setFromRotationFpu(r, m_vec);
}

__forceinline void hkQuaterniond::setAndNormalize(const hkRotationd &r) {
    _set(r);
    normalize();
}
