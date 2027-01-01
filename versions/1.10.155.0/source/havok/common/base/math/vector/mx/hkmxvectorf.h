#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMatrix4f;
class hkPackedRealf;
class hkSimdFloat32;
class hkVector4f;
template <int N> class hkMxMaskf;
template <int N> class hkMxQuaternionf;
template <int N> class hkMxRealf;
template <int N> class hkMxSinglef;
template <int N> class hkMxVectorf;

class hkPackedRealf : public hkVector4f {
};

namespace hkCompileError {

template <int N>
struct MX_SUBVECTORf_INDEX_OUT_OF_RANGE {
};

template <int N>
struct MX_VECTOR4f_SUBVECTOR_INDEX_OUT_OF_RANGE {
};

template <int N>
struct MX_UNKNOWNf_PERMUTATION {
};

template <int N>
struct MX_NOT_IMPLEMENTEDf_FOR_THIS_VECTOR_LENGTH {
};

template <int N>
struct MX_VECTOR4f_UNSUPPORTED_VECTOR_LENGTH {
};

}  // namespace hkCompileError

template <int N>
class hkMxVectorf {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMxVectorf);
    hkMxVectorf() {}
    template <int I> const hkVector4f &getVector() const;
    template <int I> void getVector(hkVector4f &v) const;
    template <int I> void setVector(const hkVector4f &v);
    template <int I> void setScalarBroadcast(const hkMxVectorf<N> &v);
    template <int C> void setConstant();
    template <int L> void load(const float *r);
    template <int L, hkMathAccuracyMode A, hkMathNegSqrtMode S> void normalize();
    template <int L> void setNeg(const hkMxVectorf<N> &v);
    template <hkMathAccuracyMode A, hkMathDivByZeroMode D> void setDiv(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1);
    template <int I> void zeroComponent();
    template <int L> void horizontalAdd(hkVector4f &addsOut) const;
    template <int L> void horizontalAdd(hkSimdFloat32 &addsOut) const;
    template <int L> void horizontalMin(hkVector4f &minsOut) const;
    template <int L> void horizontalMax(hkVector4f &maxsOut) const;
    template <int L> void dot(const hkMxVectorf<N> &v, hkMxRealf<N> &dotsOut) const;
    template <int L> void dot(const hkMxSinglef<N> &v, hkMxRealf<N> &dotsOut) const;
    template <int L, hkMathAccuracyMode A, hkMathNegSqrtMode S> void length(hkMxRealf<N> &lensOut) const;
    template <int BYTE_ADDRESS_INCREMENT> void gather(const hkVector4f *__restrict base);
    template <int BYTE_ADDRESS_INCREMENT> void gather(const hkVector4f *__restrict base, const unsigned short *indices);
    template <int BYTE_OFFSET> void gatherWithOffset(const void **const base);
    template <int BYTE_ADDRESS_INCREMENT> void scatter(hkVector4f *base) const;
    template <int BYTE_ADDRESS_INCREMENT> void scatter(hkVector4f *base, const unsigned short *indices) const;
    template <int BYTE_ADDRESS_INCREMENT> void scatter(hkVector4f *base, const int *indices) const;
    template <int BYTE_OFFSET> void scatterWithOffset(void **const base) const;
    template <hkMxVectorPermutation::Permutation P> void setVectorPermutation(const hkMxVectorf<N> &m);
    void operator=(const hkMxVectorf<N> &v);
    void setBroadcast(const hkMxRealf<N> &r);
    void setAll(const hkPackedRealf &r);
    void setAll(const hkSimdFloat32 &r);
    void moveLoad(const hkVector4f *__restrict v);
    void loadNotAligned(const float *);
    void loadNotCached(const float *);
    void moveStore(hkVector4f *) const;
    void store(float *r) const;
    void storeNotAligned(float *) const;
    void storeNotCached(float *) const;
    void setZero();
    void add(const hkMxSinglef<N> &m);
    void add(const hkMxVectorf<N> &m);
    void sub(const hkMxSinglef<N> &);
    void sub(const hkMxVectorf<N> &);
    void mul(const hkMxRealf<N> &s);
    void mul(const hkMxSinglef<N> &s);
    void mul(const hkMxVectorf<N> &s);
    void setXYZ(const hkMxVectorf<N> &);
    void setW(const hkMxSinglef<N> &s);
    void setW(const hkMxRealf<N> &s);
    void setW(const hkMxVectorf<N> &s);
    void setAbs(const hkMxVectorf<N> &m);
    void setSqrtInverse(const hkMxVectorf<N> &);
    void setAdd(const hkMxVectorf<N> &v0, const hkMxSinglef<N> &v1);
    void setAdd(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1);
    void setSub(const hkMxSinglef<N> &v0, const hkMxVectorf<N> &v1);
    void setSub(const hkMxVectorf<N> &v0, const hkMxSinglef<N> &v1);
    void setSub(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1);
    void setMul(const hkMxRealf<N> &v0, const hkMxVectorf<N> &v1);
    void setMul(const hkMxRealf<N> &v0, const hkMxSinglef<N> &v1);
    void setMul(const hkMxVectorf<N> &v0, const hkMxSinglef<N> &v1);
    void setMul(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1);
    void setDiv(const hkMxVectorf<N> &, const hkMxVectorf<N> &);
    void setRotatedDir(const hkMxQuaternionf<N> &, const hkMxVectorf<N> &);
    void setRotatedInverseDir(const hkMxQuaternionf<N> &, const hkMxVectorf<N> &);
    void setCross(const hkMxSinglef<N> &v0, const hkMxVectorf<N> &v1);
    void setCross(const hkMxVectorf<N> &v0, const hkMxSinglef<N> &v1);
    void setCross(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1);
    void setXYZ_W(const hkMxVectorf<N> &, const hkMxRealf<N> &);
    void setXYZ_W(const hkMxVectorf<N> &, const hkMxVectorf<N> &);
    void setMax(const hkMxVectorf<N> &v, const hkMxSinglef<N> &s);
    void setMax(const hkMxVectorf<N> &v, const hkMxVectorf<N> &s);
    void setMin(const hkMxVectorf<N> &v0, const hkMxSinglef<N> &v1);
    void setMin(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1);
    void addMul(const hkMxRealf<N> &v0, const hkMxVectorf<N> &v1);
    void addMul(const hkMxSinglef<N> &v0, const hkMxSinglef<N> &v1);
    void addMul(const hkMxVectorf<N> &v0, const hkMxSinglef<N> &v1);
    void addMul(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1);
    void subMul(const hkMxRealf<N> &, const hkMxVectorf<N> &);
    void subMul(const hkMxSinglef<N> &, const hkMxSinglef<N> &);
    void subMul(const hkMxVectorf<N> &, const hkMxSinglef<N> &);
    void subMul(const hkMxVectorf<N> &, const hkMxVectorf<N> &);
    void setAddMul(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1, const hkVector4f &v2);
    void setAddMul(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1, const hkMxSinglef<N> &v2);
    void setAddMul(const hkMxVectorf<N> &v0, const hkMxVectorf<N> &v1, const hkMxVectorf<N> &v2);
    void setSubMul(const hkMxVectorf<N> &, const hkMxSinglef<N> &, const hkMxRealf<N> &);
    void setSubMul(const hkMxVectorf<N> &, const hkMxVectorf<N> &, const hkMxRealf<N> &);
    void setSubMul(const hkMxVectorf<N> &, const hkMxVectorf<N> &, const hkMxSinglef<N> &);
    void setSubMul(const hkMxVectorf<N> &, const hkMxVectorf<N> &, const hkMxVectorf<N> &);
    void setInterpolate(const hkMxVectorf<N> &, const hkMxVectorf<N> &, const hkMxRealf<N> &);
    void greater(const hkMxSinglef<N> &, hkMxMaskf<N> &) const;
    void greater(const hkMxVectorf<N> &, hkMxMaskf<N> &) const;
    void less(const hkMxSinglef<N> &, hkMxMaskf<N> &) const;
    void less(const hkMxVectorf<N> &, hkMxMaskf<N> &) const;
    void lessEqual(const hkMxSinglef<N> &, hkMxMaskf<N> &) const;
    void lessEqual(const hkMxVectorf<N> &, hkMxMaskf<N> &) const;
    void greaterEqual(const hkMxSinglef<N> &, hkMxMaskf<N> &) const;
    void greaterEqual(const hkMxVectorf<N> &, hkMxMaskf<N> &) const;
    void equal(const hkMxSinglef<N> &, hkMxMaskf<N> &) const;
    void equal(const hkMxVectorf<N> &, hkMxMaskf<N> &) const;
    void notEqual(const hkMxSinglef<N> &v1, hkMxMaskf<N> &mask) const;
    void notEqual(const hkMxVectorf<N> &v1, hkMxMaskf<N> &mask) const;
    void setSelect(const hkMxMaskf<N> &mask, const hkMxVectorf<N> &trueValue, const hkMxSinglef<N> &falseValue);
    void setSelect(const hkMxMaskf<N> &mask, const hkMxSinglef<N> &trueValue, const hkMxVectorf<N> &falseValue);
    void setSelect(const hkMxMaskf<N> &mask, const hkMxVectorf<N> &trueValue, const hkMxVectorf<N> &falseValue);
    void reduceAdd(hkVector4f &addOut) const;
    void storeTransposed4(hkMatrix4f &matrix4) const;
    void setAsBroadcast(const hkVector4f &);
    hkMxVectorfStorage<N> m_vec;
};

#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxmaskf.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.inl"
