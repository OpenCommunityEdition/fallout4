#pragma once

template <class T>
__forceinline void hkQuaternionUtilImpl<T>::_computePreMultiplyOperator(const Quaternion &q, Matrix4 &opOut) {
    const Vector v = q.m_vec;
    typename hkRealTypes<T>::Comparison mask;
    Vector c1;
    c1.template setPermutation<hkVectorPermutation::ZWXY>(v);
    mask.template set<hkVector4ComparisonMask::MASK_ZW>();
    c1.setFlipSign(c1, mask);
    Vector c2;
    c2.template setPermutation<hkVectorPermutation::YXWZ>(v);
    mask.template set<hkVector4ComparisonMask::MASK_XW>();
    c2.setFlipSign(c2, mask);
    Vector c0;
    c0.template setPermutation<hkVectorPermutation::WZYX>(v);
    mask.template set<hkVector4ComparisonMask::MASK_YW>();
    c0.setFlipSign(c0, mask);
    opOut.template setColumn<1>(c1);
    opOut.template setColumn<2>(c2);
    opOut.template setColumn<0>(c0);
    opOut.template setColumn<3>(q.m_vec);
}

template <class T>
__forceinline void hkQuaternionUtilImpl<T>::_computeNlerp(const Quaternion &q0, const Quaternion &q1, const Scalar &t, Quaternion &qOut) {
    Vector v;
    v.setInterpolate(q0.m_vec, q1.m_vec, t);
    v.template normalize<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
    qOut.m_vec = v;
}

template <class T>
__forceinline void hkQuaternionUtilImpl<T>::_computeShortestRotation(const Vector &from, const Vector &to, Quaternion &qOut) {
    const Scalar cosTheta = from.template dot<3>(to);
    const Scalar nearlyOne = Scalar::fromFloat(T(0.99999));
    if (cosTheta.isGreater(nearlyOne)) {
        qOut.setIdentity();
        return;
    }
    if (cosTheta.isLess(-nearlyOne)) {
        qOut.setFlippedRotation(from);
        return;
    }

    // sin(theta / 2) * cos(theta / 2) * 2 = sin(theta), the length of the cross product
    const Scalar half = Scalar::template getConstant<HK_QUADREAL_INV_2>();
    const Scalar cosHalfSq = half * cosTheta + half;
    const Scalar invCosHalf = cosHalfSq.template sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
    Vector axis;
    axis.setCross(from, to);
    Scalar scale = invCosHalf * half;
    if (cosTheta.isLess(Scalar::fromFloat(T(-0.999)))) {
        const Scalar sinHalfSq = cosHalfSq - cosTheta;
        scale = sinHalfSq.template sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() * sinHalfSq * axis.template lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
    }
    axis.mul(scale);
    qOut.m_vec.setXYZ_W(axis, invCosHalf * cosHalfSq);
}

template <class T>
__forceinline void hkQuaternionUtilImpl<T>::_computeShortestRotationDamped(const Vector &from, const Vector &to, const Scalar &gain, Quaternion &qOut) {
    const Scalar one = Scalar::template getConstant<HK_QUADREAL_1>();
    const Scalar half = Scalar::template getConstant<HK_QUADREAL_INV_2>();
    const Scalar cosTheta = from.template dot<3>(to);
    const Scalar nearlyOne = Scalar::fromFloat(T(0.999999));
    const Scalar dampedDot = gain * cosTheta + (one - gain);
    const Scalar cosHalfSq = (dampedDot + one) * half;
    if (cosTheta.isLess(-nearlyOne) | cosHalfSq.isLessEqualZero()) {
        qOut.setFlippedRotation(from);
    } else if (cosTheta.isGreater(nearlyOne)) {
        qOut.setIdentity();
    } else {
        const Scalar cosHalf = cosHalfSq.template sqrt<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
        Scalar scale;
        scale.template setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(cosHalf);
        scale.mul(gain * half);
        Vector v;
        v.setCross(from, to);
        v.mul(scale);
        v.setW(cosHalf);
        v.template normalize<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        qOut.m_vec = v;
    }
}
