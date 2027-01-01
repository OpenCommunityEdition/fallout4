#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkSimdFloat32;
class hkVector4f;
template <int N> class hkMxMaskf;
template <int N> class hkMxRealf;
template <int N> class hkMxSinglef;
template <int N> class hkMxVectorf;

namespace hkCompileError {

template <int N>
struct MXR_NOT_IMPLEMENTEDf_FOR_THIS_VECTOR_LENGTH {
};

}  // namespace hkCompileError

template <int N>
class hkMxRealf {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMxRealf);
    hkMxRealf() {}
    template <int I> const hkSimdFloat32 getReal() const;
    template <int C> void setConstant();
    template <int L> void setDot(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1);
    template <int L> void setDot(const hkMxSinglef<N> &v0, const hkMxVectorf<N> &v1);
    template <int BYTE_OFFSET> void gatherWithOffset(const void **const base);
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S> void setSqrtInverse(const hkMxRealf<N> &r);
    void operator=(const hkMxRealf<N> &r);
    void setBroadcast(const hkSimdFloat32 &r);
    void setBroadcast(const hkVector4f &r);
    void load(const float *);
    void loadNotAligned(const float *);
    void loadNotCached(const float *);
    void store(float *) const;
    void storeNotAligned(float *) const;
    void storeNotCached(float *) const;
    void less(const hkMxRealf<N> &v, hkMxMaskf<N> &mask) const;
    void less(const hkMxSinglef<N> &v, hkMxMaskf<N> &mask) const;
    void less(const hkMxVectorf<N> &v, hkMxMaskf<N> &mask) const;
    void lessEqual(const hkMxRealf<N> &, hkMxMaskf<N> &) const;
    void lessEqual(const hkMxSinglef<N> &, hkMxMaskf<N> &) const;
    void lessEqual(const hkMxVectorf<N> &, hkMxMaskf<N> &) const;
    void greater(const hkMxRealf<N> &v, hkMxMaskf<N> &mask) const;
    void greater(const hkMxSinglef<N> &v, hkMxMaskf<N> &mask) const;
    void greater(const hkMxVectorf<N> &v, hkMxMaskf<N> &mask) const;
    void greaterEqual(const hkMxRealf<N> &, hkMxMaskf<N> &) const;
    void greaterEqual(const hkMxSinglef<N> &, hkMxMaskf<N> &) const;
    void greaterEqual(const hkMxVectorf<N> &, hkMxMaskf<N> &) const;
    void setSelect(const hkMxMaskf<N> &mask, const hkMxRealf<N> &trueValue, const hkMxSinglef<N> &falseValue);
    void setSelect(const hkMxMaskf<N> &mask, const hkMxSinglef<N> &trueValue, const hkMxRealf<N> &falseValue);
    void setSelect(const hkMxMaskf<N> &mask, const hkMxRealf<N> &trueValue, const hkMxRealf<N> &falseValue);
    void sqrt();
    void add(const hkMxRealf<N> &);
    void sub(const hkMxRealf<N> &);
    void mul(const hkMxRealf<N> &r);
    void div(const hkMxRealf<N> &);
    void setNeg(const hkMxRealf<N> &);
    void setReciprocal(const hkMxRealf<N> &);
    void zeroIfTrue(const hkMxMaskf<N> &);
    void zeroIfFalse(const hkMxMaskf<N> &);
    void setAdd(const hkMxRealf<N> &, const hkMxRealf<N> &);
    void setSub(const hkMxRealf<N> &v0, const hkMxRealf<N> &v1);
    void setMul(const hkMxRealf<N> &v0, const hkMxRealf<N> &v1);
    void setDiv(const hkMxRealf<N> &, const hkMxRealf<N> &);
    void setMax(const hkMxRealf<N> &, const hkMxRealf<N> &);
    void setMin(const hkMxRealf<N> &r0, const hkMxRealf<N> &r1);
    void setDot4xyz1(const hkMxSinglef<N> &, const hkMxVectorf<N> &);
    void setDot4xyz1(const hkMxVectorf<N> &, const hkMxVectorf<N> &);
    void storePacked(hkVector4f &vOut) const;
    hkMxRealfStorage<N> m_real;
};

#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.inl"
