#pragma once

class hkSimdFloat32;
class hkVector4f;
struct hkResult;
template <class T> class hkSymmetricMatrix3Impl;
template <class T> class hkSymmetricMatrixUtilImpl;

template <class T>
class hkSymmetricMatrixUtilImpl {
public:
    typedef hkSymmetricMatrixUtilImpl<T> ThisType;
    // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
    // TODO operator new: DEPENDENT * operator new(DEPENDENT)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
    // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
    // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
    // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
    // TODO _computeOuterProduct: DEPENDENT _computeOuterProduct(const hkVector4f &, hkSymmetricMatrix3Impl<T> &)
    static const hkSimdFloat32 _computeProjection(const hkSymmetricMatrix3Impl<T> &, const hkVector4f &);
    // TODO _computeInverseBasisTransform: DEPENDENT _computeInverseBasisTransform(const hkMatrix3f &, const hkVector4f &, hkSymmetricMatrix3Impl<T> &)
    // TODO _solve: DEPENDENT _solve(const hkSymmetricMatrix3Impl<T> &, const hkVector4f &, hkVector4f &)
    // TODO _computeInverse: DEPENDENT _computeInverse(const hkSymmetricMatrix3Impl<T> &, hkSymmetricMatrix3Impl<T> &)
    // TODO _multiply: DEPENDENT _multiply(const hkSymmetricMatrix3Impl<T> &, const hkVector4f &, hkVector4f &)
    // TODO _computeBasisTransform: DEPENDENT _computeBasisTransform(const hkQuaternionf &, const hkVector4f &, hkSymmetricMatrix3Impl<T> &)
    // TODO _computeBasisTransform: DEPENDENT _computeBasisTransform(const hkQuaternionf &, const hkSymmetricMatrix3Impl<T> &, hkSymmetricMatrix3Impl<T> &)
    // TODO _computeBasisTransform: DEPENDENT _computeBasisTransform(const hkRotationf &, const hkVector4f &, hkSymmetricMatrix3Impl<T> &)
    // TODO _computeBasisTransform: DEPENDENT _computeBasisTransform(const hkRotationf &, const hkSymmetricMatrix3Impl<T> &, hkSymmetricMatrix3Impl<T> &)
    // TODO _computeDisplacedTensor: DEPENDENT _computeDisplacedTensor(const hkVector4f &, const hkVector4f &, hkSymmetricMatrix3Impl<T> &)
    // TODO _computeDisplacedTensor: DEPENDENT _computeDisplacedTensor(const hkVector4f &, const hkSymmetricMatrix3Impl<T> &, hkSymmetricMatrix3Impl<T> &)
    // TODO _computeDisplacement: DEPENDENT _computeDisplacement(const hkVector4f &, hkSymmetricMatrix3Impl<T> &)
    static const hkSimdFloat32 _getMaxAbsElement(const hkSymmetricMatrix3Impl<T> & t);
    // TODO _computeSvd: DEPENDENT _computeSvd(const hkSymmetricMatrix3Impl<T> &, hkRotationf &, hkVector4f &)
    // TODO _computeCharacteristicPolynomial: DEPENDENT _computeCharacteristicPolynomial(const hkSymmetricMatrix3Impl<T> &, hkVector4f &)
    static hkResult _computeEigenValues(const hkSymmetricMatrix3Impl<T> &, hkVector4f &);
    // TODO _computeColumnCrossProducts: DEPENDENT _computeColumnCrossProducts(const hkSymmetricMatrix3Impl<T> &, hkSymmetricMatrix3Impl<T> &)
    // TODO _computeEigenVector: DEPENDENT _computeEigenVector(const hkSymmetricMatrix3Impl<T> &, const hkSimdFloat32 &, hkVector4f &)
    // TODO _computeColumnLengthsSq: DEPENDENT _computeColumnLengthsSq(const hkSymmetricMatrix3Impl<T> &, hkVector4f &)
};
