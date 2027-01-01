#pragma once

template <class T>
__forceinline void hkMatrix3UtilImpl<T>::_getDiagonal(const Matrix3 &m, Vector &diagOut) {
    diagOut = m.template getColumn<0>();
    diagOut.template setSelect<hkVector4ComparisonMask::MASK_Y>(m.template getColumn<1>(), diagOut);
    diagOut.template setSelect<hkVector4ComparisonMask::MASK_Z>(m.template getColumn<2>(), diagOut);
}

template <class T>
__forceinline void hkMatrix3UtilImpl<T>::_computeCrossProduct(const Matrix3 &matrixIn, const Vector &v, Matrix3 &matrixOut) {
    const Vector c0 = matrixIn.template getColumn<0>();
    const Vector c1 = matrixIn.template getColumn<1>();
    const Vector c2 = matrixIn.template getColumn<2>();
    const Scalar x = v.template getComponent<0>();
    const Scalar y = v.template getComponent<1>();
    const Scalar z = v.template getComponent<2>();
    Vector m0;
    m0.setMul(c1, z);
    m0.subMul(c2, y);
    Vector m1;
    m1.setMul(c2, x);
    m1.subMul(c0, z);
    Vector m2;
    m2.setMul(c0, y);
    m2.subMul(c1, x);
    matrixOut.setCols(m0, m1, m2);
}

template <class T>
__forceinline void hkMatrix3UtilImpl<T>::_computeTransposeMul(const Matrix3 &a, const Matrix3 &b, Matrix3 &aTb) {
    const Vector a0 = a.template getColumn<0>();
    const Vector a1 = a.template getColumn<1>();
    const Vector a2 = a.template getColumn<2>();
    const Vector b0 = b.template getColumn<0>();
    const Vector b1 = b.template getColumn<1>();
    const Vector b2 = b.template getColumn<2>();
    Vector c0;
    hkVector4UtilImpl<T>::dot3_3vs3(a0, b0, a1, b0, a2, b0, c0);
    aTb.template setColumn<0>(c0);
    Vector c1;
    hkVector4UtilImpl<T>::dot3_3vs3(a0, b1, a1, b1, a2, b1, c1);
    aTb.template setColumn<1>(c1);
    Vector c2;
    hkVector4UtilImpl<T>::dot3_3vs3(a0, b2, a1, b2, a2, b2, c2);
    aTb.template setColumn<2>(c2);
}

template <class T>
__forceinline void hkMatrix3UtilImpl<T>::_computeCrossMul(const Vector &v, const Matrix3 &src, Matrix3 &mtxOut) {
    Vector c0;
    c0.setCross(v, src.template getColumn<0>());
    Vector c1;
    c1.setCross(v, src.template getColumn<1>());
    Vector c2;
    c2.setCross(v, src.template getColumn<2>());
    mtxOut.setCols(c0, c1, c2);
}

template <class T>
__forceinline void hkMatrix3UtilImpl<T>::_setDiagonal(const Scalar &diag, Matrix3 &mtxOut) {
    Vector c0;
    c0.setMul(Vector::template getConstant<HK_QUADREAL_1000>(), diag);
    Vector c1;
    c1.setMul(Vector::template getConstant<HK_QUADREAL_0100>(), diag);
    Vector c2;
    c2.setMul(Vector::template getConstant<HK_QUADREAL_0010>(), diag);
    mtxOut.setCols(c0, c1, c2);
}

template <class T>
__forceinline void hkMatrix3UtilImpl<T>::_setDiagonal(const Vector &diag, Matrix3 &mtxOut) {
    Vector c0;
    c0.setMul(diag, Vector::template getConstant<HK_QUADREAL_1000>());
    Vector c1;
    c1.setMul(diag, Vector::template getConstant<HK_QUADREAL_0100>());
    Vector c2;
    c2.setMul(diag, Vector::template getConstant<HK_QUADREAL_0010>());
    mtxOut.setCols(c0, c1, c2);
}

template <class T>
__forceinline void hkMatrix3UtilImpl<T>::_setDiagonal(const Scalar &m00, const Scalar &m11, const Scalar &m22, Matrix3 &mtxOut) {
    mtxOut.setZero();
    mtxOut.template setElement<0, 0>(m00);
    mtxOut.template setElement<1, 1>(m11);
    mtxOut.template setElement<2, 2>(m22);
}

template <class T>
__forceinline void hkMatrix3UtilImpl<T>::_setDiagonal(T m00, T m11, T m22, Matrix3 &mtxOut) {
    mtxOut.setZero();
    mtxOut(0, 0) = m00;
    mtxOut(1, 1) = m11;
    mtxOut(2, 2) = m22;
}

template <class T>
__forceinline void hkMatrix3UtilImpl<T>::_setDiagonalOnly(const Vector &diag, Matrix3 &mtxInOut) {
    Vector c0;
    c0.template setSelect<hkVector4ComparisonMask::MASK_X>(diag, mtxInOut.template getColumn<0>());
    Vector c1;
    c1.template setSelect<hkVector4ComparisonMask::MASK_Y>(diag, mtxInOut.template getColumn<1>());
    Vector c2;
    c2.template setSelect<hkVector4ComparisonMask::MASK_Z>(diag, mtxInOut.template getColumn<2>());
    mtxInOut.setCols(c0, c1, c2);
}

template <class T>
__forceinline void hkMatrix3UtilImpl<T>::_computeMulInverse(const Matrix3 &a, const Rotation &b, Matrix3 &mtxOut) {
    Rotation bInv;
    bInv._setTranspose(b);
    Matrix3 m;
    hkVector4UtilImpl<T>::rotatePoints(a, reinterpret_cast<const Vector *>(&bInv), 3, reinterpret_cast<Vector *>(&m));
    mtxOut = m;
}
