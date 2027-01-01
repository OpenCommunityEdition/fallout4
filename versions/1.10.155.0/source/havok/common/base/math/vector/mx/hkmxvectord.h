#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkMatrix4d;
class hkPackedReald;
class hkSimdDouble64;
class hkVector4d;
template <int N> class hkMxMaskd;
template <int N> class hkMxSingled;
template <int N> class hkMxQuaterniond;
template <int N> class hkMxReald;
template <int N> class hkMxVectord;

class hkPackedReald : public hkVector4d {
};

namespace hkCompileError {

template <int N>
struct MX_SUBVECTORd_INDEX_OUT_OF_RANGE {
};

template <int N>
struct MX_VECTOR4d_SUBVECTOR_INDEX_OUT_OF_RANGE {
};

template <int N>
struct MX_UNKNOWNd_PERMUTATION {
};

template <int N>
struct MX_NOT_IMPLEMENTEDd_FOR_THIS_VECTOR_LENGTH {
};

template <int N>
struct MX_VECTOR4d_UNSUPPORTED_VECTOR_LENGTH {
};

}  // namespace hkCompileError

template <int N>
class hkMxVectord {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMxVectord);
    void operator=(const hkMxVectord<N> &);
    void setBroadcast(const hkMxReald<N> &);
    void setAll(const hkPackedReald &);
    void setAll(const hkSimdDouble64 &);
    void moveLoad(const hkVector4d *);
    void loadNotAligned(const double *);
    void loadNotCached(const double *);
    void moveStore(hkVector4d *) const;
    void store(double *) const;
    void storeNotAligned(double *) const;
    void storeNotCached(double *) const;
    void setZero();
    void add(const hkMxSingled<N> &);
    void add(const hkMxVectord<N> &);
    void sub(const hkMxSingled<N> &);
    void sub(const hkMxVectord<N> &);
    void mul(const hkMxReald<N> &);
    void mul(const hkMxSingled<N> &);
    void mul(const hkMxVectord<N> &);
    void setXYZ(const hkMxVectord<N> &);
    void setW(const hkMxSingled<N> &);
    void setW(const hkMxReald<N> &);
    void setW(const hkMxVectord<N> &);
    void setAbs(const hkMxVectord<N> &);
    void setSqrtInverse(const hkMxVectord<N> &);
    void setAdd(const hkMxVectord<N> &, const hkMxSingled<N> &);
    void setAdd(const hkMxVectord<N> &, const hkMxVectord<N> &);
    void setSub(const hkMxSingled<N> &, const hkMxVectord<N> &);
    void setSub(const hkMxVectord<N> &, const hkMxSingled<N> &);
    void setSub(const hkMxVectord<N> &, const hkMxVectord<N> &);
    void setMul(const hkMxReald<N> &, const hkMxVectord<N> &);
    void setMul(const hkMxReald<N> &, const hkMxSingled<N> &);
    void setMul(const hkMxVectord<N> &, const hkMxSingled<N> &);
    void setMul(const hkMxVectord<N> &, const hkMxVectord<N> &);
    void setDiv(const hkMxVectord<N> &, const hkMxVectord<N> &);
    void setRotatedDir(const hkMxQuaterniond<N> &, const hkMxVectord<N> &);
    void setRotatedInverseDir(const hkMxQuaterniond<N> &, const hkMxVectord<N> &);
    void setCross(const hkMxSingled<N> &, const hkMxVectord<N> &);
    void setCross(const hkMxVectord<N> &, const hkMxSingled<N> &);
    void setCross(const hkMxVectord<N> &, const hkMxVectord<N> &);
    void setXYZ_W(const hkMxVectord<N> &, const hkMxReald<N> &);
    void setXYZ_W(const hkMxVectord<N> &, const hkMxVectord<N> &);
    void setMax(const hkMxVectord<N> &, const hkMxSingled<N> &);
    void setMax(const hkMxVectord<N> &, const hkMxVectord<N> &);
    void setMin(const hkMxVectord<N> &, const hkMxSingled<N> &);
    void setMin(const hkMxVectord<N> &, const hkMxVectord<N> &);
    void addMul(const hkMxReald<N> &, const hkMxVectord<N> &);
    void addMul(const hkMxSingled<N> &, const hkMxSingled<N> &);
    void addMul(const hkMxVectord<N> &, const hkMxSingled<N> &);
    void addMul(const hkMxVectord<N> &, const hkMxVectord<N> &);
    void subMul(const hkMxReald<N> &, const hkMxVectord<N> &);
    void subMul(const hkMxSingled<N> &, const hkMxSingled<N> &);
    void subMul(const hkMxVectord<N> &, const hkMxSingled<N> &);
    void subMul(const hkMxVectord<N> &, const hkMxVectord<N> &);
    void setAddMul(const hkMxVectord<N> &, const hkMxVectord<N> &, const hkVector4d &);
    void setAddMul(const hkMxVectord<N> &, const hkMxVectord<N> &, const hkMxSingled<N> &);
    void setAddMul(const hkMxVectord<N> &, const hkMxVectord<N> &, const hkMxVectord<N> &);
    void setSubMul(const hkMxVectord<N> &, const hkMxSingled<N> &, const hkMxReald<N> &);
    void setSubMul(const hkMxVectord<N> &, const hkMxVectord<N> &, const hkMxReald<N> &);
    void setSubMul(const hkMxVectord<N> &, const hkMxVectord<N> &, const hkMxSingled<N> &);
    void setSubMul(const hkMxVectord<N> &, const hkMxVectord<N> &, const hkMxVectord<N> &);
    void setInterpolate(const hkMxVectord<N> &, const hkMxVectord<N> &, const hkMxReald<N> &);
    void greater(const hkMxSingled<N> &, hkMxMaskd<N> &) const;
    void greater(const hkMxVectord<N> &, hkMxMaskd<N> &) const;
    void less(const hkMxSingled<N> &, hkMxMaskd<N> &) const;
    void less(const hkMxVectord<N> &, hkMxMaskd<N> &) const;
    void lessEqual(const hkMxSingled<N> &, hkMxMaskd<N> &) const;
    void lessEqual(const hkMxVectord<N> &, hkMxMaskd<N> &) const;
    void greaterEqual(const hkMxSingled<N> &, hkMxMaskd<N> &) const;
    void greaterEqual(const hkMxVectord<N> &, hkMxMaskd<N> &) const;
    void equal(const hkMxSingled<N> &, hkMxMaskd<N> &) const;
    void equal(const hkMxVectord<N> &, hkMxMaskd<N> &) const;
    void notEqual(const hkMxSingled<N> &, hkMxMaskd<N> &) const;
    void notEqual(const hkMxVectord<N> &, hkMxMaskd<N> &) const;
    void setSelect(const hkMxMaskd<N> &, const hkMxVectord<N> &, const hkMxSingled<N> &);
    void setSelect(const hkMxMaskd<N> &, const hkMxSingled<N> &, const hkMxVectord<N> &);
    void setSelect(const hkMxMaskd<N> &, const hkMxVectord<N> &, const hkMxVectord<N> &);
    void reduceAdd(hkVector4d &) const;
    void storeTransposed4(hkMatrix4d &) const;
    void setAsBroadcast(const hkVector4d &);
    hkMxVectordStorage<N> m_vec;
};
