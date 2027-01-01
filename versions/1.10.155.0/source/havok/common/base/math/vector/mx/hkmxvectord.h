#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"
#include "havok/common/base/math/vector/hkvector4d.h"

class hkMatrix4d;
class hkPackedReald;
class hkSimdDouble64;
class hkVector4d;
template <int T> class hkMxMaskd;
template <int T> class hkMxReald;
template <int T> class hkMxVectord;

class hkPackedReald : public hkVector4d {
};

namespace hkCompileError {

template <int T>
struct MX_SUBVECTORd_INDEX_OUT_OF_RANGE {
};

template <int T>
struct MX_VECTOR4d_SUBVECTOR_INDEX_OUT_OF_RANGE {
};

template <int T>
struct MX_UNKNOWNd_PERMUTATION {
};

template <int T>
struct MX_NOT_IMPLEMENTEDd_FOR_THIS_VECTOR_LENGTH {
};

template <int T>
struct MX_VECTOR4d_UNSUPPORTED_VECTOR_LENGTH {
};

}  // namespace hkCompileError

template <int T>
class hkMxVectord {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void operator=(const hkMxVectord<T> &);
    void setBroadcast(const hkMxReald<T> &);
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
    void add(const hkMxSingled<T> &);
    void add(const hkMxVectord<T> &);
    void sub(const hkMxSingled<T> &);
    void sub(const hkMxVectord<T> &);
    void mul(const hkMxReald<T> &);
    void mul(const hkMxSingled<T> &);
    void mul(const hkMxVectord<T> &);
    void setXYZ(const hkMxVectord<T> &);
    void setW(const hkMxSingled<T> &);
    void setW(const hkMxReald<T> &);
    void setW(const hkMxVectord<T> &);
    void setAbs(const hkMxVectord<T> &);
    void setSqrtInverse(const hkMxVectord<T> &);
    void setAdd(const hkMxVectord<T> &, const hkMxSingled<T> &);
    void setAdd(const hkMxVectord<T> &, const hkMxVectord<T> &);
    void setSub(const hkMxSingled<T> &, const hkMxVectord<T> &);
    void setSub(const hkMxVectord<T> &, const hkMxSingled<T> &);
    void setSub(const hkMxVectord<T> &, const hkMxVectord<T> &);
    void setMul(const hkMxReald<T> &, const hkMxVectord<T> &);
    void setMul(const hkMxReald<T> &, const hkMxSingled<T> &);
    void setMul(const hkMxVectord<T> &, const hkMxSingled<T> &);
    void setMul(const hkMxVectord<T> &, const hkMxVectord<T> &);
    void setDiv(const hkMxVectord<T> &, const hkMxVectord<T> &);
    void setRotatedDir(const hkMxQuaterniond<T> &, const hkMxVectord<T> &);
    void setRotatedInverseDir(const hkMxQuaterniond<T> &, const hkMxVectord<T> &);
    void setCross(const hkMxSingled<T> &, const hkMxVectord<T> &);
    void setCross(const hkMxVectord<T> &, const hkMxSingled<T> &);
    void setCross(const hkMxVectord<T> &, const hkMxVectord<T> &);
    void setXYZ_W(const hkMxVectord<T> &, const hkMxReald<T> &);
    void setXYZ_W(const hkMxVectord<T> &, const hkMxVectord<T> &);
    void setMax(const hkMxVectord<T> &, const hkMxSingled<T> &);
    void setMax(const hkMxVectord<T> &, const hkMxVectord<T> &);
    void setMin(const hkMxVectord<T> &, const hkMxSingled<T> &);
    void setMin(const hkMxVectord<T> &, const hkMxVectord<T> &);
    void addMul(const hkMxReald<T> &, const hkMxVectord<T> &);
    void addMul(const hkMxSingled<T> &, const hkMxSingled<T> &);
    void addMul(const hkMxVectord<T> &, const hkMxSingled<T> &);
    void addMul(const hkMxVectord<T> &, const hkMxVectord<T> &);
    void subMul(const hkMxReald<T> &, const hkMxVectord<T> &);
    void subMul(const hkMxSingled<T> &, const hkMxSingled<T> &);
    void subMul(const hkMxVectord<T> &, const hkMxSingled<T> &);
    void subMul(const hkMxVectord<T> &, const hkMxVectord<T> &);
    void setAddMul(const hkMxVectord<T> &, const hkMxVectord<T> &, const hkVector4d &);
    void setAddMul(const hkMxVectord<T> &, const hkMxVectord<T> &, const hkMxSingled<T> &);
    void setAddMul(const hkMxVectord<T> &, const hkMxVectord<T> &, const hkMxVectord<T> &);
    void setSubMul(const hkMxVectord<T> &, const hkMxSingled<T> &, const hkMxReald<T> &);
    void setSubMul(const hkMxVectord<T> &, const hkMxVectord<T> &, const hkMxReald<T> &);
    void setSubMul(const hkMxVectord<T> &, const hkMxVectord<T> &, const hkMxSingled<T> &);
    void setSubMul(const hkMxVectord<T> &, const hkMxVectord<T> &, const hkMxVectord<T> &);
    void setInterpolate(const hkMxVectord<T> &, const hkMxVectord<T> &, const hkMxReald<T> &);
    void greater(const hkMxSingled<T> &, hkMxMaskd<T> &) const;
    void greater(const hkMxVectord<T> &, hkMxMaskd<T> &) const;
    void less(const hkMxSingled<T> &, hkMxMaskd<T> &) const;
    void less(const hkMxVectord<T> &, hkMxMaskd<T> &) const;
    void lessEqual(const hkMxSingled<T> &, hkMxMaskd<T> &) const;
    void lessEqual(const hkMxVectord<T> &, hkMxMaskd<T> &) const;
    void greaterEqual(const hkMxSingled<T> &, hkMxMaskd<T> &) const;
    void greaterEqual(const hkMxVectord<T> &, hkMxMaskd<T> &) const;
    void equal(const hkMxSingled<T> &, hkMxMaskd<T> &) const;
    void equal(const hkMxVectord<T> &, hkMxMaskd<T> &) const;
    void notEqual(const hkMxSingled<T> &, hkMxMaskd<T> &) const;
    void notEqual(const hkMxVectord<T> &, hkMxMaskd<T> &) const;
    void setSelect(const hkMxMaskd<T> &, const hkMxVectord<T> &, const hkMxSingled<T> &);
    void setSelect(const hkMxMaskd<T> &, const hkMxSingled<T> &, const hkMxVectord<T> &);
    void setSelect(const hkMxMaskd<T> &, const hkMxVectord<T> &, const hkMxVectord<T> &);
    void reduceAdd(hkVector4d &) const;
    void storeTransposed4(hkMatrix4d &) const;
    void setAsBroadcast(const hkVector4d &);
    hkMxVectordStorage<T> m_vec;
};
