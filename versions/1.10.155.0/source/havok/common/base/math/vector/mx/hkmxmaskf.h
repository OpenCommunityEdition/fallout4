#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"

class hkVector4fComparison;
template <int T> class hkMxMaskf;

template <int T>
class hkMxMaskf {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void setAnd(const hkMxMaskf<T> &, const hkMxMaskf<T> &);
    void setOr(const hkMxMaskf<T> &, const hkMxMaskf<T> &);
    unsigned int anyIsSet() const;
    void horizontalAnd4(hkVector4fComparison &) const;
    hkMxMaskfStorage<T> m_comp;
};
