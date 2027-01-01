#pragma once
#include "havok/common/base/math/types/mx/hkmxmathtypes.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hkMatrix4f;
class hkPackedRealf;
class hkSimdFloat32;
class hkVector4f;
template <int T> class hkMxMaskf;
template <int T> class hkMxQuaternionf;
template <int T> class hkMxRealf;
template <int T> class hkMxSinglef;
template <int T> class hkMxVectorf;

class hkPackedRealf : public hkVector4f {
};

namespace hkCompileError {

template <int T>
struct MX_SUBVECTORf_INDEX_OUT_OF_RANGE {
};

template <int T>
struct MX_VECTOR4f_SUBVECTOR_INDEX_OUT_OF_RANGE {
};

template <int T>
struct MX_UNKNOWNf_PERMUTATION {
};

template <int T>
struct MX_NOT_IMPLEMENTEDf_FOR_THIS_VECTOR_LENGTH {
};

template <int T>
struct MX_VECTOR4f_UNSUPPORTED_VECTOR_LENGTH {
};

}  // namespace hkCompileError

template <int T>
class hkMxVectorf {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void operator=(const hkMxVectorf<T> & v);
    void setBroadcast(const hkMxRealf<T> & r);
    void setAll(const hkPackedRealf & r);
    void setAll(const hkSimdFloat32 & r);
    void moveLoad(const hkVector4f * v);
    void loadNotAligned(const float *);
    void loadNotCached(const float *);
    void moveStore(hkVector4f *) const;
    void store(float * r) const;
    void storeNotAligned(float *) const;
    void storeNotCached(float *) const;
    void setZero();
    void add(const hkMxSinglef<T> & m);
    void add(const hkMxVectorf<T> & m);
    void sub(const hkMxSinglef<T> &);
    void sub(const hkMxVectorf<T> &);
    void mul(const hkMxRealf<T> & s);
    void mul(const hkMxSinglef<T> & s);
    void mul(const hkMxVectorf<T> & s);
    void setXYZ(const hkMxVectorf<T> &);
    void setW(const hkMxSinglef<T> & s);
    void setW(const hkMxRealf<T> & s);
    void setW(const hkMxVectorf<T> & s);
    void setAbs(const hkMxVectorf<T> & m);
    void setSqrtInverse(const hkMxVectorf<T> &);
    void setAdd(const hkMxVectorf<T> & v0, const hkMxSinglef<T> & v1);
    void setAdd(const hkMxVectorf<T> & v0, const hkMxVectorf<T> & v1);
    void setSub(const hkMxSinglef<T> & v0, const hkMxVectorf<T> & v1);
    void setSub(const hkMxVectorf<T> & v0, const hkMxSinglef<T> & v1);
    void setSub(const hkMxVectorf<T> & v0, const hkMxVectorf<T> & v1);
    void setMul(const hkMxRealf<T> & v0, const hkMxVectorf<T> & v1);
    void setMul(const hkMxRealf<T> & v0, const hkMxSinglef<T> & v1);
    void setMul(const hkMxVectorf<T> & v0, const hkMxSinglef<T> & v1);
    void setMul(const hkMxVectorf<T> & v0, const hkMxVectorf<T> & v1);
    void setDiv(const hkMxVectorf<T> &, const hkMxVectorf<T> &);
    void setRotatedDir(const hkMxQuaternionf<T> &, const hkMxVectorf<T> &);
    void setRotatedInverseDir(const hkMxQuaternionf<T> &, const hkMxVectorf<T> &);
    void setCross(const hkMxSinglef<T> & v0, const hkMxVectorf<T> & v1);
    void setCross(const hkMxVectorf<T> & v0, const hkMxSinglef<T> & v1);
    void setCross(const hkMxVectorf<T> & v0, const hkMxVectorf<T> & v1);
    void setXYZ_W(const hkMxVectorf<T> &, const hkMxRealf<T> &);
    void setXYZ_W(const hkMxVectorf<T> &, const hkMxVectorf<T> &);
    void setMax(const hkMxVectorf<T> & v, const hkMxSinglef<T> & s);
    void setMax(const hkMxVectorf<T> & v, const hkMxVectorf<T> & s);
    void setMin(const hkMxVectorf<T> & v0, const hkMxSinglef<T> & v1);
    void setMin(const hkMxVectorf<T> & v0, const hkMxVectorf<T> & v1);
    void addMul(const hkMxRealf<T> & v0, const hkMxVectorf<T> & v1);
    void addMul(const hkMxSinglef<T> & v0, const hkMxSinglef<T> & v1);
    void addMul(const hkMxVectorf<T> & v0, const hkMxSinglef<T> & v1);
    void addMul(const hkMxVectorf<T> & v0, const hkMxVectorf<T> & v1);
    void subMul(const hkMxRealf<T> &, const hkMxVectorf<T> &);
    void subMul(const hkMxSinglef<T> &, const hkMxSinglef<T> &);
    void subMul(const hkMxVectorf<T> &, const hkMxSinglef<T> &);
    void subMul(const hkMxVectorf<T> &, const hkMxVectorf<T> &);
    void setAddMul(const hkMxVectorf<T> & v0, const hkMxVectorf<T> & v1, const hkVector4f & v2);
    void setAddMul(const hkMxVectorf<T> & v0, const hkMxVectorf<T> & v1, const hkMxSinglef<T> & v2);
    void setAddMul(const hkMxVectorf<T> & v0, const hkMxVectorf<T> & v1, const hkMxVectorf<T> & v2);
    void setSubMul(const hkMxVectorf<T> &, const hkMxSinglef<T> &, const hkMxRealf<T> &);
    void setSubMul(const hkMxVectorf<T> &, const hkMxVectorf<T> &, const hkMxRealf<T> &);
    void setSubMul(const hkMxVectorf<T> &, const hkMxVectorf<T> &, const hkMxSinglef<T> &);
    void setSubMul(const hkMxVectorf<T> &, const hkMxVectorf<T> &, const hkMxVectorf<T> &);
    void setInterpolate(const hkMxVectorf<T> &, const hkMxVectorf<T> &, const hkMxRealf<T> &);
    void greater(const hkMxSinglef<T> &, hkMxMaskf<T> &) const;
    void greater(const hkMxVectorf<T> &, hkMxMaskf<T> &) const;
    void less(const hkMxSinglef<T> &, hkMxMaskf<T> &) const;
    void less(const hkMxVectorf<T> &, hkMxMaskf<T> &) const;
    void lessEqual(const hkMxSinglef<T> &, hkMxMaskf<T> &) const;
    void lessEqual(const hkMxVectorf<T> &, hkMxMaskf<T> &) const;
    void greaterEqual(const hkMxSinglef<T> &, hkMxMaskf<T> &) const;
    void greaterEqual(const hkMxVectorf<T> &, hkMxMaskf<T> &) const;
    void equal(const hkMxSinglef<T> &, hkMxMaskf<T> &) const;
    void equal(const hkMxVectorf<T> &, hkMxMaskf<T> &) const;
    void notEqual(const hkMxSinglef<T> & v1, hkMxMaskf<T> & mask) const;
    void notEqual(const hkMxVectorf<T> & v1, hkMxMaskf<T> & mask) const;
    void setSelect(const hkMxMaskf<T> & mask, const hkMxVectorf<T> & trueValue, const hkMxSinglef<T> & falseValue);
    void setSelect(const hkMxMaskf<T> & mask, const hkMxSinglef<T> & trueValue, const hkMxVectorf<T> & falseValue);
    void setSelect(const hkMxMaskf<T> & mask, const hkMxVectorf<T> & trueValue, const hkMxVectorf<T> & falseValue);
    void reduceAdd(hkVector4f & addOut) const;
    void storeTransposed4(hkMatrix4f & matrix4) const;
    void setAsBroadcast(const hkVector4f &);
    hkMxVectorfStorage<T> m_vec;
};
