#pragma once

template <class T>
__forceinline void hkVector4UtilImpl<T>::setNormalOfTriangle(Vector &result, const Vector &a, const Vector &b, const Vector &c) {
    Vector ab;
    ab.setSub(b, a);
    Vector ac;
    ac.setSub(c, a);
    result.setCross(ab, ac);
}

template <class T>
__forceinline void hkVector4UtilImpl<T>::calculatePerpendicularVector(const Vector &vIn, Vector &vOut) {
    // (-z, 0, x) or (-y, x, 0), the longer one
    Vector v;
    v.setXYZ_0(vIn);
    Vector xz;
    xz.template setPermutation<hkVectorPermutation::ZWXW>(v);
    Vector xy;
    xy.template setPermutation<hkVectorPermutation::YXWW>(v);
    const Scalar lenXY = vIn.template dot<2>(vIn);
    const Scalar lenXZ = xz.template dot<4>(xz);
    const Comparison cmp = lenXY.less(lenXZ);
    xz.template setNeg<1>(xz);
    xy.template setNeg<1>(xy);
    vOut.setSelect(cmp, xz, xy);
}

template <class T>
template <bool IS_NORMALIZED>
__forceinline void hkVector4UtilImpl<T>::calculatePerpendicularNormalizedVectors(const Vector &vIn, Vector &v1Out, Vector &v2Out) {
    Vector v;
    v.setXYZ_0(vIn);
    Vector xz;
    xz.template setPermutation<hkVectorPermutation::ZWXW>(v);
    Vector xy;
    xy.template setPermutation<hkVectorPermutation::YXWW>(v);
    const Scalar lenXY = vIn.template dot<2>(vIn);
    const Scalar lenXZ = xz.template dot<4>(xz);
    const Comparison cmp = lenXY.less(lenXZ);
    Scalar maxLen;
    maxLen.setMax(lenXY, lenXZ);
    xz.template setNeg<1>(xz);
    xy.template setNeg<1>(xy);
    Vector v1;
    v1.setSelect(cmp, xz, xy);
    Vector v2;
    v2.setCross(vIn, v1);
    const Scalar invLen = maxLen.template sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    v1Out.setMul(v1, invLen);
    v2Out.setMul(v2, invLen);
}

template <class T>
__forceinline hkResult hkVector4UtilImpl<T>::invert2x2Matrix(const Vector &m, const Scalar &tolerance, Vector &out) {
    Vector v;
    v.template setPermutation<hkVectorPermutation::WZWZ>(m);
    v.mul(m);
    const Scalar D = v.template getComponent<0>() - v.template getComponent<1>();
    Scalar absD;
    absD.setAbs(D);
    if (absD.isLessEqual(tolerance)) {
        return HK_FAILURE;
    }
    Scalar invD;
    invD.template setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(D);
    v.template setPermutation<hkVectorPermutation::YZWX>(m);
    v.template setNeg<2>(v);
    v.mul(invD);
    out.template setPermutation<hkVectorPermutation::ZYXW>(v);
    return HK_SUCCESS;
}

template <class T>
__forceinline void hkVector4UtilImpl<T>::transformPoints(const Transform &t, const Vector *vectorsIn, int numVectors, Vector *vectorsOut) {
    const Transform unaliased = t;
    int i = numVectors - 1;
    do {
        const Vector &v = vectorsIn[i];
        Vector sum;
        sum.setMul(unaliased.template getColumn<0>(), v.template getComponent<0>());
        sum.addMul(unaliased.template getColumn<1>(), v.template getComponent<1>());
        sum.addMul(unaliased.template getColumn<2>(), v.template getComponent<2>());
        vectorsOut[i].setAdd(sum, unaliased.template getColumn<3>());
        i--;
    } while (i >= 0);
}

template <class T>
__forceinline void hkVector4UtilImpl<T>::rotatePoints(const Matrix3 &t, const Vector *vectorsIn, int numVectors, Vector *vectorsOut) {
    const Matrix3 unaliased = t;
    int i = numVectors - 1;
    do {
        vectorsOut[i]._setRotatedDir(unaliased, vectorsIn[i]);
        i--;
    } while (i >= 0);
}

template <class T>
__forceinline void hkVector4UtilImpl<T>::rotateInversePoints(const Rotation &t, const Vector *vectorsIn, int numVectors, Vector *vectorsOut) {
    Rotation transposed;
    transposed._setTranspose(t);
    for (int i = 0; i < numVectors; i++) {
        Vector v;
        v._setRotatedDir(transposed, vectorsIn[i]);
        vectorsOut[i] = v;
    }
}

template <class T>
__forceinline void hkVector4UtilImpl<T>::transformPlaneEquation(const Transform &transform, const Vector &plane, Vector &planeOut) {
    Vector normal;
    normal._setRotatedDir(transform.getRotation(), plane);
    const Scalar dist = plane.template getComponent<3>() - transform.getTranslation().template dot<3>(normal);
    planeOut.setXYZ_W(normal, dist);
}

template <class T>
__forceinline void hkVector4UtilImpl<T>::transformPlaneEquations(const Transform &transform, const Vector *planesIn, int numPlanes, Vector *planesOut) {
    const Rotation rotation = transform.getRotation();
    Vector translation;
    translation.template setNeg<4>(transform.getTranslation());
    translation._setRotatedInverseDir(rotation, translation);
    int i = numPlanes - 1;
    do {
        const Vector &plane = *planesIn;
        const Scalar dist = plane.dot4xyz1(translation);
        Vector normal;
        normal._setRotatedDir(rotation, plane);
        planesOut->setXYZ_W(normal, dist);
        planesIn++;
        planesOut++;
        i--;
    } while (i >= 0);
}

template <class T>
__forceinline void hkVector4UtilImpl<T>::scalePlane(const Vector &scale, Vector &planeInOut) {
    Vector invScale;
    invScale.setReciprocal(scale);
    Vector plane = planeInOut;
    const Scalar dist = plane.template getComponent<3>();
    plane.mul(invScale);
    const Scalar invLen = plane.template lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    plane.setW(dist);
    planeInOut.setMul(plane, invLen);
}

template <class T>
__forceinline void hkVector4UtilImpl<T>::translatePlane(const Vector &translation, Vector &planeInOut) {
    const Scalar dist = planeInOut.template getComponent<3>() - translation.template dot<3>(planeInOut);
    planeInOut.setW(dist);
}

template <>
__forceinline void hkVector4UtilImpl<float>::transpose(hkVector4f &v0, hkVector4f &v1, hkVector4f &v2, hkVector4f &v3) {
    HK_TRANSPOSE4f(v0, v1, v2, v3);
}

template <>
__forceinline void hkVector4UtilImpl<float>::transpose(hkVector4f &v0, hkVector4f &v1, hkVector4f &v2) {
    HK_TRANSPOSE3f(v0, v1, v2);
}

template <>
__forceinline void hkVector4UtilImpl<double>::transpose(hkVector4d &v0, hkVector4d &v1, hkVector4d &v2, hkVector4d &v3) {
    HK_TRANSPOSE4d(v0, v1, v2, v3);
}

template <>
__forceinline void hkVector4UtilImpl<double>::transpose(hkVector4d &v0, hkVector4d &v1, hkVector4d &v2) {
    HK_TRANSPOSE3d(v0, v1, v2);
}

template <>
__forceinline void hkVector4UtilImpl<float>::dot3_3vs3(const hkVector4f &a0, const hkVector4f &b0, const hkVector4f &a1, const hkVector4f &b1, const hkVector4f &a2, const hkVector4f &b2, hkVector4f &dotsOut) {
    hkVector4f c0;
    c0.setMul(a0, b0);
    hkVector4f c1;
    c1.setMul(a1, b1);
    hkVector4f c2;
    c2.setMul(a2, b2);
    HK_TRANSPOSE3f(c0, c1, c2);
    hkVector4f dots;
    dots.setAdd(c0, c1);
    dotsOut.setAdd(dots, c2);
}

template <>
__forceinline void hkVector4UtilImpl<double>::dot3_3vs3(const hkVector4d &a0, const hkVector4d &b0, const hkVector4d &a1, const hkVector4d &b1, const hkVector4d &a2, const hkVector4d &b2, hkVector4d &dotsOut) {
    hkVector4d c0;
    c0.setMul(a0, b0);
    hkVector4d c1;
    c1.setMul(a1, b1);
    hkVector4d c2;
    c2.setMul(a2, b2);
    HK_TRANSPOSE3d(c0, c1, c2);
    hkVector4d dots;
    dots.setAdd(c0, c1);
    dotsOut.setAdd(dots, c2);
}

template <>
__forceinline void hkVector4UtilImpl<float>::dot3_4vs4(const hkVector4f &a0, const hkVector4f &b0, const hkVector4f &a1, const hkVector4f &b1, const hkVector4f &a2, const hkVector4f &b2, const hkVector4f &a3, const hkVector4f &b3, hkVector4f &dotsOut) {
    hkVector4f c0;
    c0.setMul(a0, b0);
    hkVector4f c1;
    c1.setMul(a1, b1);
    hkVector4f c2;
    c2.setMul(a2, b2);
    hkVector4f c3;
    c3.setMul(a3, b3);
    HK_TRANSPOSE4f(c0, c1, c2, c3);
    hkVector4f dots;
    dots.setAdd(c0, c1);
    dotsOut.setAdd(dots, c2);
}

template <>
__forceinline void hkVector4UtilImpl<double>::dot3_4vs4(const hkVector4d &a0, const hkVector4d &b0, const hkVector4d &a1, const hkVector4d &b1, const hkVector4d &a2, const hkVector4d &b2, const hkVector4d &a3, const hkVector4d &b3, hkVector4d &dotsOut) {
    hkVector4d c0;
    c0.setMul(a0, b0);
    hkVector4d c1;
    c1.setMul(a1, b1);
    hkVector4d c2;
    c2.setMul(a2, b2);
    hkVector4d c3;
    c3.setMul(a3, b3);
    HK_TRANSPOSE4d(c0, c1, c2, c3);
    hkVector4d dots;
    dots.setAdd(c0, c1);
    dotsOut.setAdd(dots, c2);
}

template <>
__forceinline void hkVector4UtilImpl<float>::dot4_4vs4(const hkVector4f &a0, const hkVector4f &b0, const hkVector4f &a1, const hkVector4f &b1, const hkVector4f &a2, const hkVector4f &b2, const hkVector4f &a3, const hkVector4f &b3, hkVector4f &dotsOut) {
    hkVector4f c0;
    c0.setMul(a0, b0);
    hkVector4f c1;
    c1.setMul(a1, b1);
    hkVector4f c2;
    c2.setMul(a2, b2);
    hkVector4f c3;
    c3.setMul(a3, b3);
    HK_TRANSPOSE4f(c0, c1, c2, c3);
    c0.add(c1);
    c2.add(c3);
    dotsOut.setAdd(c0, c2);
}

template <>
__forceinline void hkVector4UtilImpl<double>::dot4_4vs4(const hkVector4d &a0, const hkVector4d &b0, const hkVector4d &a1, const hkVector4d &b1, const hkVector4d &a2, const hkVector4d &b2, const hkVector4d &a3, const hkVector4d &b3, hkVector4d &dotsOut) {
    hkVector4d c0;
    c0.setMul(a0, b0);
    hkVector4d c1;
    c1.setMul(a1, b1);
    hkVector4d c2;
    c2.setMul(a2, b2);
    hkVector4d c3;
    c3.setMul(a3, b3);
    HK_TRANSPOSE4d(c0, c1, c2, c3);
    c0.add(c1);
    c2.add(c3);
    dotsOut.setAdd(c0, c2);
}

template <>
__forceinline void hkVector4UtilImpl<float>::dot3_1vs3(const hkVector4f &vectorIn, const hkVector4f &a0, const hkVector4f &a1, const hkVector4f &a2, hkVector4f &dotsOut) {
    hkVector4f c0;
    c0.setMul(vectorIn, a0);
    hkVector4f c1;
    c1.setMul(vectorIn, a1);
    hkVector4f c2;
    c2.setMul(vectorIn, a2);
    HK_TRANSPOSE3f(c0, c1, c2);
    hkVector4f dots;
    dots.setAdd(c0, c1);
    dotsOut.setAdd(dots, c2);
}

template <>
__forceinline void hkVector4UtilImpl<double>::dot3_1vs3(const hkVector4d &vectorIn, const hkVector4d &a0, const hkVector4d &a1, const hkVector4d &a2, hkVector4d &dotsOut) {
    hkVector4d c0;
    c0.setMul(vectorIn, a0);
    hkVector4d c1;
    c1.setMul(vectorIn, a1);
    hkVector4d c2;
    c2.setMul(vectorIn, a2);
    HK_TRANSPOSE3d(c0, c1, c2);
    hkVector4d dots;
    dots.setAdd(c0, c1);
    dotsOut.setAdd(dots, c2);
}

template <>
__forceinline void hkVector4UtilImpl<float>::dot3_1vs4(const hkVector4f &vectorIn, const hkVector4f &a0, const hkVector4f &a1, const hkVector4f &a2, const hkVector4f &a3, hkVector4f &dotsOut) {
    hkVector4f c0;
    c0.setMul(vectorIn, a0);
    hkVector4f c1;
    c1.setMul(vectorIn, a1);
    hkVector4f c2;
    c2.setMul(vectorIn, a2);
    hkVector4f c3;
    c3.setMul(vectorIn, a3);
    HK_TRANSPOSE4f(c0, c1, c2, c3);
    hkVector4f dots;
    dots.setAdd(c0, c1);
    dotsOut.setAdd(dots, c2);
}

template <>
__forceinline void hkVector4UtilImpl<double>::dot3_1vs4(const hkVector4d &vectorIn, const hkVector4d &a0, const hkVector4d &a1, const hkVector4d &a2, const hkVector4d &a3, hkVector4d &dotsOut) {
    hkVector4d c0;
    c0.setMul(vectorIn, a0);
    hkVector4d c1;
    c1.setMul(vectorIn, a1);
    hkVector4d c2;
    c2.setMul(vectorIn, a2);
    hkVector4d c3;
    c3.setMul(vectorIn, a3);
    HK_TRANSPOSE4d(c0, c1, c2, c3);
    hkVector4d dots;
    dots.setAdd(c0, c1);
    dotsOut.setAdd(dots, c2);
}

template <>
__forceinline void hkVector4UtilImpl<float>::dot4_1vs4(const hkVector4f &vectorIn, const hkVector4f &a0, const hkVector4f &a1, const hkVector4f &a2, const hkVector4f &a3, hkVector4f &dotsOut) {
    hkVector4f c0;
    c0.setMul(vectorIn, a0);
    hkVector4f c1;
    c1.setMul(vectorIn, a1);
    hkVector4f c2;
    c2.setMul(vectorIn, a2);
    hkVector4f c3;
    c3.setMul(vectorIn, a3);
    HK_TRANSPOSE4f(c0, c1, c2, c3);
    c0.add(c1);
    c2.add(c3);
    dotsOut.setAdd(c0, c2);
}

template <>
__forceinline void hkVector4UtilImpl<double>::dot4_1vs4(const hkVector4d &vectorIn, const hkVector4d &a0, const hkVector4d &a1, const hkVector4d &a2, const hkVector4d &a3, hkVector4d &dotsOut) {
    hkVector4d c0;
    c0.setMul(vectorIn, a0);
    hkVector4d c1;
    c1.setMul(vectorIn, a1);
    hkVector4d c2;
    c2.setMul(vectorIn, a2);
    hkVector4d c3;
    c3.setMul(vectorIn, a3);
    HK_TRANSPOSE4d(c0, c1, c2, c3);
    c0.add(c1);
    c2.add(c3);
    dotsOut.setAdd(c0, c2);
}

template <class T>
__forceinline void hkVector4UtilImpl<T>::dot4xyz1_1vs4(const Vector &vectorIn, const Vector &a0, const Vector &a1, const Vector &a2, const Vector &a3, Vector &dotsOut) {
    Vector dots3;
    dot3_1vs4(vectorIn, a0, a1, a2, a3, dots3);
    dotsOut.setAdd(dots3, vectorIn.template getComponent<3>());
}

template <class T>
__forceinline void hkVector4UtilImpl<T>::cross_3vs1(const Vector &a, const Vector &b, const Vector &c, const Vector &n, Vector &an, Vector &bn, Vector &cn) {
    Vector n0;
    n0.template setPermutation<hkVectorPermutation::ZXYW>(n);
    Vector n1;
    n1.template setPermutation<hkVectorPermutation::YZXW>(n);

    Vector a0;
    a0.template setPermutation<hkVectorPermutation::YZXW>(a);
    Vector a1;
    a1.template setPermutation<hkVectorPermutation::ZXYW>(a);
    Vector b0;
    b0.template setPermutation<hkVectorPermutation::YZXW>(b);
    Vector b1;
    b1.template setPermutation<hkVectorPermutation::ZXYW>(b);
    Vector c0;
    c0.template setPermutation<hkVectorPermutation::YZXW>(c);
    Vector c1;
    c1.template setPermutation<hkVectorPermutation::ZXYW>(c);

    a0.mul(n0);
    a1.mul(n1);
    an.setSub(a0, a1);
    b0.mul(n0);
    b1.mul(n1);
    bn.setSub(b0, b1);
    c0.mul(n0);
    c1.mul(n1);
    cn.setSub(c0, c1);
}

template <class T>
__forceinline void hkVector4UtilImpl<T>::cross_4vs1(const Vector &a, const Vector &b, const Vector &c, const Vector &d, const Vector &n, Vector &an, Vector &bn, Vector &cn, Vector &dn) {
    Vector n0;
    n0.template setPermutation<hkVectorPermutation::ZXYW>(n);
    Vector n1;
    n1.template setPermutation<hkVectorPermutation::YZXW>(n);

    Vector a0;
    a0.template setPermutation<hkVectorPermutation::YZXW>(a);
    Vector a1;
    a1.template setPermutation<hkVectorPermutation::ZXYW>(a);
    Vector b0;
    b0.template setPermutation<hkVectorPermutation::YZXW>(b);
    Vector b1;
    b1.template setPermutation<hkVectorPermutation::ZXYW>(b);
    Vector c0;
    c0.template setPermutation<hkVectorPermutation::YZXW>(c);
    Vector c1;
    c1.template setPermutation<hkVectorPermutation::ZXYW>(c);
    Vector d0;
    d0.template setPermutation<hkVectorPermutation::YZXW>(d);
    Vector d1;
    d1.template setPermutation<hkVectorPermutation::ZXYW>(d);

    a0.mul(n0);
    a1.mul(n1);
    an.setSub(a0, a1);
    b0.mul(n0);
    b1.mul(n1);
    bn.setSub(b0, b1);
    c0.mul(n0);
    c1.mul(n1);
    cn.setSub(c0, c1);
    d0.mul(n0);
    d1.mul(n1);
    dn.setSub(d0, d1);
}

template <class T>
template <int N>
__forceinline typename hkRealTypes<T>::Scalar hkVector4UtilImpl<T>::dot3X(const Vector &a0, const Vector &b0, const Vector &a1, const Vector &b1, const Vector &a2, const Vector &b2) {
    Vector sum;
    sum.setMul(a0, b0);
    Vector ab1;
    ab1.setMul(a1, b1);
    Vector ab2;
    ab2.setMul(a2, b2);
    sum.add(ab2);
    sum.add(ab1);
    return sum.template horizontalAdd<N>();
}

template <class T>
template <int N>
__forceinline typename hkRealTypes<T>::Scalar hkVector4UtilImpl<T>::dot2X(const Vector &a0, const Vector &b0, const Vector &a1, const Vector &b1) {
    Vector sum;
    sum.setMul(a0, b0);
    Vector ab1;
    ab1.setMul(a1, b1);
    sum.add(ab1);
    return sum.template horizontalAdd<N>();
}

template <class T>
__forceinline void hkVector4UtilImpl<T>::setXAtVectorMax(const Vector &check, hkIntVector &iVinOut, Vector &v0InOut, Vector &v1InOut) {
    // The greater half, then the greater one of its two.
    Vector zw;
    zw.template setPermutation<hkVectorPermutation::ZWZW>(check);
    const Comparison zwGreater = zw.greater(check);
    hkIntVector ivZW;
    ivZW.template setPermutation<hkVectorPermutation::ZWZW>(iVinOut);
    Vector v0ZW;
    v0ZW.template setPermutation<hkVectorPermutation::ZWZW>(v0InOut);
    Vector v1ZW;
    v1ZW.template setPermutation<hkVectorPermutation::ZWZW>(v1InOut);
    Vector xy;
    xy.setMax(zw, check);
    hkIntVector ivXY;
    ivXY.setSelect(zwGreater, ivZW, iVinOut);
    Vector v0XY;
    v0XY.setSelect(zwGreater, v0ZW, v0InOut);
    Vector v1XY;
    v1XY.setSelect(zwGreater, v1ZW, v1InOut);

    Vector y;
    y.template setBroadcast<1>(xy);
    const Comparison yGreater = y.greater(xy);
    hkIntVector ivY;
    ivY.template setBroadcast<1>(ivXY);
    y.template setBroadcast<1>(v0XY);
    iVinOut.setSelect(yGreater, ivY, ivXY);
    v0InOut.setSelect(yGreater, y, v0XY);
    y.template setBroadcast<1>(v1XY);
    v1InOut.setSelect(yGreater, y, v1XY);
}

template <class T>
__forceinline const typename hkRealTypes<T>::Scalar hkVector4UtilImpl<T>::toRange(const Scalar &v, const Scalar &radius, const Scalar &diameter, const Scalar &diameterReciprocal, Scalar &k) {
    k.setZero();
    const Scalar mradius = -radius;
    Scalar cvc = v;
    Scalar clamped;
    do {
        Scalar kf;
        kf.setAdd(cvc, radius);
        kf.mul(diameterReciprocal);
        kf.setFloor(kf);
        cvc.subMul(diameter, kf);
        k.add(kf);
        clamped.setClamped(cvc, mradius, radius);
    } while (clamped.isNotEqual(cvc));
    return cvc;
}

template <class T>
__forceinline const typename hkRealTypes<T>::Scalar hkVector4UtilImpl<T>::toRange(const Scalar &v, const Scalar &radius, const Scalar &diameter, Scalar &k) {
    Scalar diameterReciprocal;
    diameterReciprocal.template setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(diameter);
    return toRange(v, radius, diameter, diameterReciprocal, k);
}
