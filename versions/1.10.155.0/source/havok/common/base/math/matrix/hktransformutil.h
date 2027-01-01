#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkQTransformf;
class hkQuaternionf;
class hkTransformf;
class hkVector4f;
template <class T> class hkTransformUtilImpl;

template <class T>
class hkTransformUtilImpl {
public:
    typedef hkTransformUtilImpl<T> ThisType;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTransformUtilImpl);
    static void _computeMulInverse(const hkTransformf &, const hkTransformf &, hkTransformf &);
    static void _convert(const hkQuaternionf &, const hkVector4f &, hkTransformf &);
    static void _convert(const hkQTransformf &, hkTransformf &);
    static void _mulTransformTransform(const hkTransformf &aTb, const hkTransformf &bTc, hkTransformf *tOut);
};
