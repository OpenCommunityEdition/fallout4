#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMatrix4f;
class hkSimdFloat32;
class hkVector4f;
struct hkResult;
template <class T> class hkMatrix4UtilImpl;

template <class T>
class hkMatrix4UtilImpl {
public:
    typedef hkMatrix4UtilImpl<T> ThisType;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMatrix4UtilImpl);
    static void _computeTransposeMul(const hkMatrix4f &, const hkMatrix4f &, hkMatrix4f &);
    static void _setMulInverseAffine(const hkMatrix4f &, const hkMatrix4f &, hkMatrix4f &);
    static void _setMulInverse(const hkMatrix4f &, const hkMatrix4f &, hkMatrix4f &);
    static hkResult invert(hkMatrix4f &m, const hkSimdFloat32 &epsilon);
    static hkResult setInverse(const hkMatrix4f &, hkMatrix4f &, const hkSimdFloat32 &);
    static void _setDiagonal(const hkSimdFloat32 &, hkMatrix4f &);
    static void _setDiagonal(const hkVector4f &, hkMatrix4f &);
    static void _setDiagonal3x3(const hkSimdFloat32 &, hkMatrix4f &);
    static void _setDiagonal3x3(const hkVector4f &, hkMatrix4f &);
};
