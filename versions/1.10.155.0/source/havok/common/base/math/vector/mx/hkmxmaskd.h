#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"

class hkVector4dComparison;
template <int T> class hkMxMaskd;

template <int T>
class hkMxMaskd {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void setAnd(const hkMxMaskd<T> &, const hkMxMaskd<T> &);
    void setOr(const hkMxMaskd<T> &, const hkMxMaskd<T> &);
    unsigned int anyIsSet() const;
    void horizontalAnd4(hkVector4dComparison &) const;
    hkMxMaskdStorage<T> m_comp;
};
