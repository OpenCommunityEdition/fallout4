#pragma once
#include "havok/common/base/math/header/hkmathheaderforwarddeclarations.h"
#include "havok/common/base/math/matrix/hkmatrix4d.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/quaternion/hkquaterniond.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"

template <class T>
struct hkQuaternionUtilImpl {
    typedef typename hkRealTypes<T>::Vector Vector;
    typedef typename hkRealTypes<T>::Scalar Scalar;
    typedef typename hkRealTypes<T>::Quaternion Quaternion;
    typedef typename hkRealTypes<T>::Matrix4 Matrix4;

    static void _computeShortestRotation(const Vector &, const Vector &, Quaternion &);
    static void _computeShortestRotationDamped(const Vector &, const Vector &, const Scalar &, Quaternion &);
    static void _computePostMultiplyOperator(const Quaternion &, Matrix4 &);
    static void _computePreMultiplyOperator(const Quaternion &q, Matrix4 &opOut);
    static void _computeInversePostMultiplyOperator(const Quaternion &, Matrix4 &);
    static void _computeInversePreMultiplyOperator(const Quaternion &, Matrix4 &);
    static void _computeTransposeMul(const Matrix4 &, const Quaternion &, Quaternion &);
    static void _computeLog(const Quaternion &, Vector &);
    static void _computeExp(const Vector &, Quaternion &);
    static void _computeExp_Approximate(const Vector &, Quaternion &);
    static void _computeNlerp(const Quaternion &q0, const Quaternion &q1, const Scalar &t, Quaternion &qOut);
    static unsigned int _computeClampedRotation(const Quaternion &, const Scalar &, Quaternion &);
    static const Scalar _computeMaximumAllowedVelocity(const Quaternion &, const Quaternion &, const Vector &, const Scalar &);
    static void _increment(const Quaternion &, const Vector &, Quaternion &);
    static const Scalar _computeCosRotationAngle(const Quaternion &);
};

typedef hkQuaternionUtilImpl<float> hkQuaternionfUtil;
typedef hkQuaternionUtilImpl<double> hkQuaterniondUtil;
typedef hkQuaternionUtilImpl<float> hkQuaternionUtil;

#include "havok/common/base/math/quaternion/hkquaternionutil.inl"
