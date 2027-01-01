#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"

class hkSimdFloat32;
class hkVector4f;
template <int T> class hkMxSinglef;

template <int T>
class hkMxSinglef {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void operator=(const hkMxSinglef<T> &);
    const hkVector4f & getVector() const;
    void setVector(const hkVector4f & r);
    void setSimdReal(const hkSimdFloat32 & r);
    void setZero();
    hkMxSinglefStorage<T> m_single;
};
