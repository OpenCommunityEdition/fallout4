#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMatrix3f;
class hkQuaternionf;
class hkRotationf;
class hkSimdFloat32;
class hkVector4f;
template <class T> class hkMatrix3UtilImpl;

template <class T>
class hkMatrix3UtilImpl {
public:
    typedef hkMatrix3UtilImpl<T> ThisType;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMatrix3UtilImpl);
    static void _computeReflectedDiagonal(const hkMatrix3f &, const hkVector4f &, hkMatrix3f &);
    static void computeReflectedDiagonal(const hkMatrix3f &, const hkVector4f &, hkMatrix3f &);
    static void _changeBasis(const hkRotationf &, const hkVector4f &, hkMatrix3f &);
    static void _changeBasis(const hkQuaternionf &, const hkVector4f &, hkMatrix3f &);
    static void changeBasis(const hkRotationf &, const hkVector4f &, hkMatrix3f &);
    static void changeBasis(const hkQuaternionf &, const hkVector4f &, hkMatrix3f &);
    static void _computeInertiaDisplacement(const hkVector4f &, hkMatrix3f &);
    static void computeInertiaDisplacement(const hkVector4f &, hkMatrix3f &);
    static void _getDiagonal(const hkMatrix3f &, hkVector4f &);
    static void getDiagonal(const hkMatrix3f &, hkVector4f &);
    static void _getSymmetricOffDiagonal(const hkMatrix3f &, hkVector4f &);
    static void getSymmetricOffDiagonal(const hkMatrix3f &, hkVector4f &);
    static const hkSimdFloat32 _computeMaxAbsElement(const hkMatrix3f &);
    static const hkSimdFloat32 computeMaxAbsElement(const hkMatrix3f &);
    static void _computeCrossProduct(const hkMatrix3f &matrixIn, const hkVector4f &v, hkMatrix3f &matrixOut);
    static void _computeTransposeMul(const hkMatrix3f &a, const hkMatrix3f &b, hkMatrix3f &aTb);
    static void _computeCrossMul(const hkVector4f &v, const hkMatrix3f &src, hkMatrix3f &mtxOut);
    static unsigned int _isApproximatelyIdentity(const hkMatrix3f &, const hkSimdFloat32 &);
    static void _setDiagonal(const hkSimdFloat32 &, hkMatrix3f &);
    static void _setDiagonal(const hkVector4f &, hkMatrix3f &);
    static void _setDiagonal(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &, hkMatrix3f &);
    static void _setDiagonal(T, T, T, hkMatrix3f &);
    static void _setDiagonalOnly(const hkSimdFloat32 &, hkMatrix3f &);
    static void _setDiagonalOnly(const hkVector4f &, hkMatrix3f &);
    static void _computeMulInverse(const hkMatrix3f &, const hkRotationf &, hkMatrix3f &);
    static void _computeOuterProduct(const hkVector4f &, const hkVector4f &, hkMatrix3f &);
    static void _computeDisplacement(const hkVector4f &, const hkVector4f &, hkMatrix3f &);
};
