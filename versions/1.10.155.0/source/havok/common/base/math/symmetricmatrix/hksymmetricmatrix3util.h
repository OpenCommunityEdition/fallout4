#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMatrix3f;
class hkQuaternionf;
class hkRotationf;
class hkSimdFloat32;
class hkVector4f;
struct hkResult;
template <class T> class hkSymmetricMatrix3Impl;
template <class T> class hkSymmetricMatrixUtilImpl;

template <class T>
class hkSymmetricMatrixUtilImpl {
public:
    typedef hkSymmetricMatrixUtilImpl<T> ThisType;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSymmetricMatrixUtilImpl);
    static void _computeOuterProduct(const hkVector4f &, hkSymmetricMatrix3Impl<T> &);
    static const hkSimdFloat32 _computeProjection(const hkSymmetricMatrix3Impl<T> &, const hkVector4f &);
    static void _computeInverseBasisTransform(const hkMatrix3f &R, const hkVector4f &vD, hkSymmetricMatrix3Impl<T> &mtxOut);
    static void _solve(const hkSymmetricMatrix3Impl<T> &mtx, const hkVector4f &b, hkVector4f &solutionOut);
    static void _computeInverse(const hkSymmetricMatrix3Impl<T> &origT, hkSymmetricMatrix3Impl<T> &inverseOut);
    static void _multiply(const hkSymmetricMatrix3Impl<T> &t, const hkVector4f &vIn, hkVector4f &vOut);
    static void _computeBasisTransform(const hkQuaternionf &, const hkVector4f &, hkSymmetricMatrix3Impl<T> &);
    static void _computeBasisTransform(const hkQuaternionf &, const hkSymmetricMatrix3Impl<T> &, hkSymmetricMatrix3Impl<T> &);
    static void _computeBasisTransform(const hkRotationf &, const hkVector4f &, hkSymmetricMatrix3Impl<T> &);
    static void _computeBasisTransform(const hkRotationf &, const hkSymmetricMatrix3Impl<T> &, hkSymmetricMatrix3Impl<T> &);
    static void _computeDisplacedTensor(const hkVector4f &, const hkVector4f &, hkSymmetricMatrix3Impl<T> &);
    static void _computeDisplacedTensor(const hkVector4f &, const hkSymmetricMatrix3Impl<T> &, hkSymmetricMatrix3Impl<T> &);
    static void _computeDisplacement(const hkVector4f &, hkSymmetricMatrix3Impl<T> &);
    static const hkSimdFloat32 _getMaxAbsElement(const hkSymmetricMatrix3Impl<T> &t);
    static void _computeSvd(const hkSymmetricMatrix3Impl<T> &, hkRotationf &, hkVector4f &);
    static void _computeCharacteristicPolynomial(const hkSymmetricMatrix3Impl<T> &, hkVector4f &);
    static hkResult _computeEigenValues(const hkSymmetricMatrix3Impl<T> &, hkVector4f &);
    static void _computeColumnCrossProducts(const hkSymmetricMatrix3Impl<T> &, hkSymmetricMatrix3Impl<T> &);
    static void _computeEigenVector(const hkSymmetricMatrix3Impl<T> &, const hkSimdFloat32 &, hkVector4f &);
    static void _computeColumnLengthsSq(const hkSymmetricMatrix3Impl<T> &, hkVector4f &);
};
