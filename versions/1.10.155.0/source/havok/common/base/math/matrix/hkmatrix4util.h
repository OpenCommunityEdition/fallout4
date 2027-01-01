#pragma once
#include "havok/common/base/math/header/hkmathheaderforwarddeclarations.h"
#include "havok/common/base/math/matrix/hkmatrix4d.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

struct hkResult;

template <class T>
class hkMatrix4UtilImpl {
public:
    typedef hkMatrix4UtilImpl<T> ThisType;
    typedef typename hkRealTypes<T>::Vector Vector;
    typedef typename hkRealTypes<T>::Scalar Scalar;
    typedef typename hkRealTypes<T>::Matrix4 Matrix4;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMatrix4UtilImpl);
    static void _computeTransposeMul(const Matrix4 &, const Matrix4 &, Matrix4 &);
    static void _setMulInverseAffine(const Matrix4 &, const Matrix4 &, Matrix4 &);
    static void _setMulInverse(const Matrix4 &, const Matrix4 &, Matrix4 &);
    static hkResult invert(Matrix4 &m, const Scalar &epsilon);
    static hkResult setInverse(const Matrix4 &, Matrix4 &, const Scalar &);
    static void _setDiagonal(const Scalar &, Matrix4 &);
    static void _setDiagonal(const Vector &, Matrix4 &);
    static void _setDiagonal3x3(const Scalar &, Matrix4 &);
    static void _setDiagonal3x3(const Vector &, Matrix4 &);
};

typedef hkMatrix4UtilImpl<float> hkMatrix4fUtil;
typedef hkMatrix4UtilImpl<double> hkMatrix4dUtil;
typedef hkMatrix4UtilImpl<float> hkMatrix4Util;

#include "havok/common/base/math/matrix/hkmatrix4util.inl"
