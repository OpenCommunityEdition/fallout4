#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"

class hkSimdFloat32;
class hkVector4f;
template <int T> class hkMxMaskf;
template <int T> class hkMxRealf;
template <int T> class hkMxSinglef;
template <int T> class hkMxVectorf;

namespace hkCompileError {

template <int T>
struct MXR_NOT_IMPLEMENTEDf_FOR_THIS_VECTOR_LENGTH {
};

}  // namespace hkCompileError

template <int T>
class hkMxRealf {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void operator=(const hkMxRealf<T> &);
    void setBroadcast(const hkSimdFloat32 & r);
    void setBroadcast(const hkVector4f & r);
    void load(const float *);
    void loadNotAligned(const float *);
    void loadNotCached(const float *);
    void store(float *) const;
    void storeNotAligned(float *) const;
    void storeNotCached(float *) const;
    void less(const hkMxRealf<T> & v, hkMxMaskf<T> & mask) const;
    void less(const hkMxSinglef<T> & v, hkMxMaskf<T> & mask) const;
    void less(const hkMxVectorf<T> & v, hkMxMaskf<T> & mask) const;
    void lessEqual(const hkMxRealf<T> &, hkMxMaskf<T> &) const;
    void lessEqual(const hkMxSinglef<T> &, hkMxMaskf<T> &) const;
    void lessEqual(const hkMxVectorf<T> &, hkMxMaskf<T> &) const;
    void greater(const hkMxRealf<T> & v, hkMxMaskf<T> & mask) const;
    void greater(const hkMxSinglef<T> & v, hkMxMaskf<T> & mask) const;
    void greater(const hkMxVectorf<T> & v, hkMxMaskf<T> & mask) const;
    void greaterEqual(const hkMxRealf<T> &, hkMxMaskf<T> &) const;
    void greaterEqual(const hkMxSinglef<T> &, hkMxMaskf<T> &) const;
    void greaterEqual(const hkMxVectorf<T> &, hkMxMaskf<T> &) const;
    void setSelect(const hkMxMaskf<T> & mask, const hkMxRealf<T> & trueValue, const hkMxSinglef<T> & falseValue);
    void setSelect(const hkMxMaskf<T> & mask, const hkMxSinglef<T> & trueValue, const hkMxRealf<T> & falseValue);
    void setSelect(const hkMxMaskf<T> & mask, const hkMxRealf<T> & trueValue, const hkMxRealf<T> & falseValue);
    void sqrt();
    void add(const hkMxRealf<T> &);
    void sub(const hkMxRealf<T> &);
    void mul(const hkMxRealf<T> & r);
    void div(const hkMxRealf<T> &);
    void setNeg(const hkMxRealf<T> &);
    void setReciprocal(const hkMxRealf<T> &);
    void zeroIfTrue(const hkMxMaskf<T> &);
    void zeroIfFalse(const hkMxMaskf<T> &);
    void setAdd(const hkMxRealf<T> &, const hkMxRealf<T> &);
    void setSub(const hkMxRealf<T> & v0, const hkMxRealf<T> & v1);
    void setMul(const hkMxRealf<T> & v0, const hkMxRealf<T> & v1);
    void setDiv(const hkMxRealf<T> &, const hkMxRealf<T> &);
    void setMax(const hkMxRealf<T> &, const hkMxRealf<T> &);
    void setMin(const hkMxRealf<T> & r0, const hkMxRealf<T> & r1);
    void setDot4xyz1(const hkMxSinglef<T> &, const hkMxVectorf<T> &);
    void setDot4xyz1(const hkMxVectorf<T> &, const hkMxVectorf<T> &);
    void storePacked(hkVector4f & vOut) const;
    hkMxRealfStorage<T> m_real;
};
