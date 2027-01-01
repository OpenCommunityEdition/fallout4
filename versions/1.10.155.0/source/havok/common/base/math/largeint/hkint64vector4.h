#pragma once
#include "havok/common/base/math/types/sse/hkssemathtypes.h"

class hkInt64Vector4;
class hkIntVector;
class hkVector4d;
class hkVector4fComparison;
template <int T> class hkSimdInt;
namespace hkTrait { template <int T> struct TraitBool; }

class hkInt64Vector4 {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    void setAll(__int64);
    void set(__int64, __int64, __int64, __int64);
    void setZero();
    void setComponent(int, __int64);
    void setMul(const hkIntVector &, const hkIntVector &);
    void setMul_128(const hkInt64Vector4 &, const hkInt64Vector4 &);
    void setUnsignedDiv(const hkInt64Vector4 &, const hkInt64Vector4 &);
    void setSub(const hkInt64Vector4 &, const hkInt64Vector4 &);
    void setCross(const hkIntVector &, const hkIntVector &);
    const hkVector4fComparison lessZero() const;
    const hkVector4fComparison equalZero() const;
    const hkVector4fComparison equal(const hkInt64Vector4 &) const;
    void setAbs(const hkInt64Vector4 &);
    void setAnd(const hkInt64Vector4 &, const hkInt64Vector4 &);
    void setFlipSign(const hkInt64Vector4 &, const hkVector4fComparison &);
    void setSelect(const hkVector4fComparison &, const hkInt64Vector4 &, const hkInt64Vector4 &);
    void setShiftLeft(const hkInt64Vector4 &, int);
    __int64 getComponent(int) const;
    void loadXy(const hkSimdInt<128> &);
    void loadZw(const hkSimdInt<128> &);
    void storeXy(hkSimdInt<128> &) const;
    void storeZw(hkSimdInt<128> &) const;
    void convertS64ToF64(hkVector4d &) const;
    hkQuadUlong m_quad;  // 0x0
};
