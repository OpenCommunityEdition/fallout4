#pragma once
#include "havok/common/base/math/header/hkmathheaderforwarddeclarations.h"
#include "havok/common/base/math/matrix/hkrotationd.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/symmetricmatrix/hksymmetricmatrix3.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

struct hkResult;

template <class T>
class hkSymmetricMatrixUtilImpl {
public:
    typedef hkSymmetricMatrixUtilImpl<T> ThisType;
    typedef typename hkRealTypes<T>::Vector Vector;
    typedef typename hkRealTypes<T>::Scalar Scalar;
    typedef typename hkRealTypes<T>::Quaternion Quaternion;
    typedef typename hkRealTypes<T>::Matrix3 Matrix3;
    typedef typename hkRealTypes<T>::Rotation Rotation;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSymmetricMatrixUtilImpl);
    static void _computeOuterProduct(const Vector &, hkSymmetricMatrix3Impl<T> &);
    static const Scalar _computeProjection(const hkSymmetricMatrix3Impl<T> &, const Vector &);
    static void _computeInverseBasisTransform(const Matrix3 &R, const Vector &vD, hkSymmetricMatrix3Impl<T> &mtxOut);
    static void _solve(const hkSymmetricMatrix3Impl<T> &mtx, const Vector &b, Vector &solutionOut);
    static void _computeInverse(const hkSymmetricMatrix3Impl<T> &origT, hkSymmetricMatrix3Impl<T> &inverseOut);
    static void _multiply(const hkSymmetricMatrix3Impl<T> &t, const Vector &vIn, Vector &vOut);
    static void _computeBasisTransform(const Quaternion &, const Vector &, hkSymmetricMatrix3Impl<T> &);
    static void _computeBasisTransform(const Quaternion &, const hkSymmetricMatrix3Impl<T> &, hkSymmetricMatrix3Impl<T> &);
    static void _computeBasisTransform(const Rotation &, const Vector &, hkSymmetricMatrix3Impl<T> &);
    static void _computeBasisTransform(const Rotation &, const hkSymmetricMatrix3Impl<T> &, hkSymmetricMatrix3Impl<T> &);
    static void _computeDisplacedTensor(const Vector &, const Vector &, hkSymmetricMatrix3Impl<T> &);
    static void _computeDisplacedTensor(const Vector &, const hkSymmetricMatrix3Impl<T> &, hkSymmetricMatrix3Impl<T> &);
    static void _computeDisplacement(const Vector &, hkSymmetricMatrix3Impl<T> &);
    static const Scalar _getMaxAbsElement(const hkSymmetricMatrix3Impl<T> &t);
    static void _computeSvd(const hkSymmetricMatrix3Impl<T> &, Rotation &, Vector &);
    static void _computeCharacteristicPolynomial(const hkSymmetricMatrix3Impl<T> &, Vector &);
    static hkResult _computeEigenValues(const hkSymmetricMatrix3Impl<T> &, Vector &);
    static void _computeColumnCrossProducts(const hkSymmetricMatrix3Impl<T> &, hkSymmetricMatrix3Impl<T> &);
    static void _computeEigenVector(const hkSymmetricMatrix3Impl<T> &, const Scalar &, Vector &);
    static void _computeColumnLengthsSq(const hkSymmetricMatrix3Impl<T> &, Vector &);
};

typedef hkSymmetricMatrixUtilImpl<float> hkSymmetricMatrixfUtil;
typedef hkSymmetricMatrixUtilImpl<double> hkSymmetricMatrixdUtil;
typedef hkSymmetricMatrixUtilImpl<float> hkSymmetricMatrixUtil;

#include "havok/common/base/math/symmetricmatrix/hksymmetricmatrix3util.inl"
