#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"

class hkSimdDouble64;
class hkVector4d;
template <int T> class hkMxMaskd;
template <int T> class hkMxReald;
template <int T> class hkMxVectord;

namespace hkCompileError {

template <int T>
struct MXR_NOT_IMPLEMENTEDd_FOR_THIS_VECTOR_LENGTH {
};

}  // namespace hkCompileError

template <int T>
class hkMxReald {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void operator=(const hkMxReald<T> &);
    void setBroadcast(const hkSimdDouble64 &);
    void setBroadcast(const hkVector4d &);
    void load(const double *);
    void loadNotAligned(const double *);
    void loadNotCached(const double *);
    void store(double *) const;
    void storeNotAligned(double *) const;
    void storeNotCached(double *) const;
    void less(const hkMxReald<T> &, hkMxMaskd<T> &) const;
    void less(const hkMxSingled<T> &, hkMxMaskd<T> &) const;
    void less(const hkMxVectord<T> &, hkMxMaskd<T> &) const;
    void lessEqual(const hkMxReald<T> &, hkMxMaskd<T> &) const;
    void lessEqual(const hkMxSingled<T> &, hkMxMaskd<T> &) const;
    void lessEqual(const hkMxVectord<T> &, hkMxMaskd<T> &) const;
    void greater(const hkMxReald<T> &, hkMxMaskd<T> &) const;
    void greater(const hkMxSingled<T> &, hkMxMaskd<T> &) const;
    void greater(const hkMxVectord<T> &, hkMxMaskd<T> &) const;
    void greaterEqual(const hkMxReald<T> &, hkMxMaskd<T> &) const;
    void greaterEqual(const hkMxSingled<T> &, hkMxMaskd<T> &) const;
    void greaterEqual(const hkMxVectord<T> &, hkMxMaskd<T> &) const;
    void setSelect(const hkMxMaskd<T> &, const hkMxReald<T> &, const hkMxSingled<T> &);
    void setSelect(const hkMxMaskd<T> &, const hkMxSingled<T> &, const hkMxReald<T> &);
    void setSelect(const hkMxMaskd<T> &, const hkMxReald<T> &, const hkMxReald<T> &);
    void sqrt();
    void add(const hkMxReald<T> &);
    void sub(const hkMxReald<T> &);
    void mul(const hkMxReald<T> &);
    void div(const hkMxReald<T> &);
    void setNeg(const hkMxReald<T> &);
    void setReciprocal(const hkMxReald<T> &);
    void zeroIfTrue(const hkMxMaskd<T> &);
    void zeroIfFalse(const hkMxMaskd<T> &);
    void setAdd(const hkMxReald<T> &, const hkMxReald<T> &);
    void setSub(const hkMxReald<T> &, const hkMxReald<T> &);
    void setMul(const hkMxReald<T> &, const hkMxReald<T> &);
    void setDiv(const hkMxReald<T> &, const hkMxReald<T> &);
    void setMax(const hkMxReald<T> &, const hkMxReald<T> &);
    void setMin(const hkMxReald<T> &, const hkMxReald<T> &);
    void setDot4xyz1(const hkMxSingled<T> &, const hkMxVectord<T> &);
    void setDot4xyz1(const hkMxVectord<T> &, const hkMxVectord<T> &);
    void storePacked(hkVector4d &) const;
    hkMxRealdStorage<T> m_real;
};
