#pragma once

template <class T>
__forceinline void hkSymmetricMatrixUtilImpl<T>::_computeInverseBasisTransform(const Matrix3 &R, const Vector &vD, hkSymmetricMatrix3Impl<T> &mtxOut) {
    // R * diag(vD), and its products with the columns of R
    const Vector c0 = R.template getColumn<0>();
    const Vector c1 = R.template getColumn<1>();
    const Vector c2 = R.template getColumn<2>();
    Vector d0;
    d0.setMul(vD, c0);
    Vector d1;
    d1.setMul(vD, c1);
    Vector d2;
    d2.setMul(vD, c2);
    Vector diag;
    hkVector4UtilImpl<T>::dot3_3vs3(d0, c0, d1, c1, d2, c2, diag);
    Vector offDiag;
    hkVector4UtilImpl<T>::dot3_3vs3(c1, d0, c2, d1, d2, c0, offDiag);
    mtxOut.m_diag = diag;
    mtxOut.m_offDiag = offDiag;
}

template <class T>
__forceinline const typename hkRealTypes<T>::Scalar hkSymmetricMatrixUtilImpl<T>::_getMaxAbsElement(const hkSymmetricMatrix3Impl<T> &t) {
    Vector absDiag;
    absDiag.setAbs(t.m_diag);
    Vector absOffDiag;
    absOffDiag.setAbs(t.m_offDiag);
    absDiag.setMax(absDiag, absOffDiag);
    return absDiag.template horizontalMax<3>();
}

template <class T>
__forceinline void hkSymmetricMatrixUtilImpl<T>::_computeInverse(const hkSymmetricMatrix3Impl<T> &origT, hkSymmetricMatrix3Impl<T> &inverseOut) {
    // scaled so that the greatest element is 1
    Scalar scale;
    scale.template setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(_getMaxAbsElement(origT));
    Vector diag;
    diag.setMul(origT.m_diag, scale);
    Vector offDiag;
    offDiag.setMul(origT.m_offDiag, scale);

    Vector diagYZX;
    diagYZX.template setPermutation<hkVectorPermutation::YZXW>(diag);
    Vector diagZXY;
    diagZXY.template setPermutation<hkVectorPermutation::ZXYW>(diag);
    Vector offDiagYZX;
    offDiagYZX.template setPermutation<hkVectorPermutation::YZXW>(offDiag);
    Vector offDiagZXY;
    offDiagZXY.template setPermutation<hkVectorPermutation::ZXYW>(offDiag);

    // the cofactors, and the parts of the determinant
    Vector offDiagSq;
    offDiagSq.setMul(offDiagYZX, offDiagYZX);
    Vector invDiag;
    invDiag.setMul(diagYZX, diagZXY);
    Vector invOffDiag;
    invOffDiag.setMul(offDiagZXY, offDiagYZX);
    Vector xyz;
    xyz.setMul(invOffDiag, offDiag);
    xyz.add(xyz);
    Vector detParts;
    detParts.setMul(invDiag, diag);
    detParts.add(xyz);
    invDiag.sub(offDiagSq);
    diagZXY.mul(offDiag);
    invOffDiag.sub(diagZXY);
    offDiagSq.mul(diag);
    const Scalar det = detParts.template getComponent<0>() - offDiagSq.template horizontalAdd<3>();

    Scalar invDet;
    invDet.template setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(det);
    Scalar absDet;
    absDet.setAbs(det);
    invDet.zeroIfFalse(Scalar::template getConstant<HK_QUADREAL_EPS>().less(absDet));
    invDet.mul(scale);
    inverseOut.m_diag.setMul(invDiag, invDet);
    inverseOut.m_offDiag.setMul(invOffDiag, invDet);
}

template <class T>
__forceinline void hkSymmetricMatrixUtilImpl<T>::_multiply(const hkSymmetricMatrix3Impl<T> &t, const Vector &vIn, Vector &vOut) {
    Vector v0;
    v0.setMul(t.m_diag, vIn);
    Vector v1;
    v1.template setPermutation<hkVectorPermutation::YZXW>(vIn);
    v1.mul(t.m_offDiag);
    Vector v2;
    v2.setMul(vIn, t.m_offDiag);
    v2.template setPermutation<hkVectorPermutation::ZXYW>(v2);
    v1.add(v0);
    vOut.setAdd(v1, v2);
}

template <class T>
__forceinline void hkSymmetricMatrixUtilImpl<T>::_solve(const hkSymmetricMatrix3Impl<T> &mtx, const Vector &b, Vector &solutionOut) {
    hkSymmetricMatrix3Impl<T> inverse;
    _computeInverse(mtx, inverse);
    _multiply(inverse, b, solutionOut);
}
