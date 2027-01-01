#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkSimdFloat32;
class hkVector4f;
template <int N> class hkMxSinglef;

template <int N>
class hkMxSinglef {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMxSinglef);
    void operator=(const hkMxSinglef<N> &);
    const hkVector4f &getVector() const;
    void setVector(const hkVector4f &r);
    void setSimdReal(const hkSimdFloat32 &r);
    void setZero();
    hkMxSinglefStorage<N> m_single;
};
