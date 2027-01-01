#pragma once
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"

template <int T> class hkMxQuaternionf;

template <int T>
class hkMxQuaternionf : public hkMxVectorf<T> {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void setInverse(const hkMxQuaternionf<T> &);
    void setMulQ(const hkMxQuaternionf<T> & p, const hkMxQuaternionf<T> & q);
    void setMulInverseQ(const hkMxQuaternionf<T> & p, const hkMxQuaternionf<T> & q);
    void setInverseMulQ(const hkMxQuaternionf<T> &, const hkMxQuaternionf<T> &);
};
