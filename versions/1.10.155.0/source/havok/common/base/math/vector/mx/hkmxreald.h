#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkSimdDouble64;
class hkVector4d;
template <int N> class hkMxMaskd;
template <int N> class hkMxSingled;
template <int N> class hkMxReald;
template <int N> class hkMxVectord;

namespace hkCompileError {

template <int N>
struct MXR_NOT_IMPLEMENTEDd_FOR_THIS_VECTOR_LENGTH {
};

}  // namespace hkCompileError

template <int N>
class hkMxReald {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMxReald);
    void operator=(const hkMxReald<N> &);
    void setBroadcast(const hkSimdDouble64 &);
    void setBroadcast(const hkVector4d &);
    void load(const double *);
    void loadNotAligned(const double *);
    void loadNotCached(const double *);
    void store(double *) const;
    void storeNotAligned(double *) const;
    void storeNotCached(double *) const;
    void less(const hkMxReald<N> &, hkMxMaskd<N> &) const;
    void less(const hkMxSingled<N> &, hkMxMaskd<N> &) const;
    void less(const hkMxVectord<N> &, hkMxMaskd<N> &) const;
    void lessEqual(const hkMxReald<N> &, hkMxMaskd<N> &) const;
    void lessEqual(const hkMxSingled<N> &, hkMxMaskd<N> &) const;
    void lessEqual(const hkMxVectord<N> &, hkMxMaskd<N> &) const;
    void greater(const hkMxReald<N> &, hkMxMaskd<N> &) const;
    void greater(const hkMxSingled<N> &, hkMxMaskd<N> &) const;
    void greater(const hkMxVectord<N> &, hkMxMaskd<N> &) const;
    void greaterEqual(const hkMxReald<N> &, hkMxMaskd<N> &) const;
    void greaterEqual(const hkMxSingled<N> &, hkMxMaskd<N> &) const;
    void greaterEqual(const hkMxVectord<N> &, hkMxMaskd<N> &) const;
    void setSelect(const hkMxMaskd<N> &, const hkMxReald<N> &, const hkMxSingled<N> &);
    void setSelect(const hkMxMaskd<N> &, const hkMxSingled<N> &, const hkMxReald<N> &);
    void setSelect(const hkMxMaskd<N> &, const hkMxReald<N> &, const hkMxReald<N> &);
    void sqrt();
    void add(const hkMxReald<N> &);
    void sub(const hkMxReald<N> &);
    void mul(const hkMxReald<N> &);
    void div(const hkMxReald<N> &);
    void setNeg(const hkMxReald<N> &);
    void setReciprocal(const hkMxReald<N> &);
    void zeroIfTrue(const hkMxMaskd<N> &);
    void zeroIfFalse(const hkMxMaskd<N> &);
    void setAdd(const hkMxReald<N> &, const hkMxReald<N> &);
    void setSub(const hkMxReald<N> &, const hkMxReald<N> &);
    void setMul(const hkMxReald<N> &, const hkMxReald<N> &);
    void setDiv(const hkMxReald<N> &, const hkMxReald<N> &);
    void setMax(const hkMxReald<N> &, const hkMxReald<N> &);
    void setMin(const hkMxReald<N> &, const hkMxReald<N> &);
    void setDot4xyz1(const hkMxSingled<N> &, const hkMxVectord<N> &);
    void setDot4xyz1(const hkMxVectord<N> &, const hkMxVectord<N> &);
    void storePacked(hkVector4d &) const;
    hkMxRealdStorage<N> m_real;
};
