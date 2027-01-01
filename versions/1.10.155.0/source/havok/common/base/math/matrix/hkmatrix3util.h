#pragma once
#include "havok/common/base/math/header/hkmathheaderforwarddeclarations.h"
#include "havok/common/base/math/matrix/hkrotationd.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

template <class T>
class hkMatrix3UtilImpl {
public:
    typedef hkMatrix3UtilImpl<T> ThisType;
    typedef typename hkRealTypes<T>::Vector Vector;
    typedef typename hkRealTypes<T>::Scalar Scalar;
    typedef typename hkRealTypes<T>::Quaternion Quaternion;
    typedef typename hkRealTypes<T>::Matrix3 Matrix3;
    typedef typename hkRealTypes<T>::Rotation Rotation;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMatrix3UtilImpl);
    static void _computeReflectedDiagonal(const Matrix3 &, const Vector &, Matrix3 &);
    static void computeReflectedDiagonal(const Matrix3 &, const Vector &, Matrix3 &);
    static void _changeBasis(const Rotation &, const Vector &, Matrix3 &);
    static void _changeBasis(const Quaternion &, const Vector &, Matrix3 &);
    static void changeBasis(const Rotation &, const Vector &, Matrix3 &);
    static void changeBasis(const Quaternion &, const Vector &, Matrix3 &);
    static void _computeInertiaDisplacement(const Vector &, Matrix3 &);
    static void computeInertiaDisplacement(const Vector &, Matrix3 &);
    static void _getDiagonal(const Matrix3 &, Vector &);
    static void getDiagonal(const Matrix3 &, Vector &);
    static void _getSymmetricOffDiagonal(const Matrix3 &, Vector &);
    static void getSymmetricOffDiagonal(const Matrix3 &, Vector &);
    static const Scalar _computeMaxAbsElement(const Matrix3 &);
    static const Scalar computeMaxAbsElement(const Matrix3 &);
    static void _computeCrossProduct(const Matrix3 &matrixIn, const Vector &v, Matrix3 &matrixOut);
    static void _computeTransposeMul(const Matrix3 &a, const Matrix3 &b, Matrix3 &aTb);
    static void _computeCrossMul(const Vector &v, const Matrix3 &src, Matrix3 &mtxOut);
    static unsigned int _isApproximatelyIdentity(const Matrix3 &, const Scalar &);
    static void _setDiagonal(const Scalar &, Matrix3 &);
    static void _setDiagonal(const Vector &, Matrix3 &);
    static void _setDiagonal(const Scalar &, const Scalar &, const Scalar &, Matrix3 &);
    static void _setDiagonal(T, T, T, Matrix3 &);
    static void _setDiagonalOnly(const Scalar &, Matrix3 &);
    static void _setDiagonalOnly(const Vector &, Matrix3 &);
    static void _computeMulInverse(const Matrix3 &, const Rotation &, Matrix3 &);
    static void _computeOuterProduct(const Vector &, const Vector &, Matrix3 &);
    static void _computeDisplacement(const Vector &, const Vector &, Matrix3 &);
};

typedef hkMatrix3UtilImpl<float> hkMatrix3fUtil;
typedef hkMatrix3UtilImpl<double> hkMatrix3dUtil;
typedef hkMatrix3UtilImpl<float> hkMatrix3Util;

#include "havok/common/base/math/matrix/hkmatrix3util.inl"
