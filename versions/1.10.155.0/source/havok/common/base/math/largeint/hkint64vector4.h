#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/math/types/sse/hkssemathtypes.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/math/vector/hkvector4dcomparison.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkVector4d;
template <int N> class hkSimdInt;

// Four signed integers of 64 bits.
class hkInt64Vector4 {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkInt64Vector4);
    HK_DECLARE_POD_TYPE();
    void setAll(__int64 v);
    void set(__int64 x, __int64 y, __int64 z, __int64 w);
    void setZero();
    void setComponent(int i, __int64 v);
    void setMul(const hkIntVector &, const hkIntVector &);
    void setMul_128(const hkInt64Vector4 &, const hkInt64Vector4 &);
    void setUnsignedDiv(const hkInt64Vector4 &a, const hkInt64Vector4 &b);
    void setSub(const hkInt64Vector4 &a, const hkInt64Vector4 &b);
    void setCross(const hkIntVector &, const hkIntVector &);
    const hkVector4fComparison lessZero() const;
    const hkVector4fComparison equalZero() const;
    const hkVector4fComparison equal(const hkInt64Vector4 &a) const;
    void setAbs(const hkInt64Vector4 &a);
    void setAnd(const hkInt64Vector4 &a, const hkInt64Vector4 &b);
    void setFlipSign(const hkInt64Vector4 &a, const hkVector4fComparison &mask);
    void setSelect(const hkVector4fComparison &comp, const hkInt64Vector4 &trueValue, const hkInt64Vector4 &falseValue);
    void setShiftLeft(const hkInt64Vector4 &a, int shift);
    __int64 getComponent(int i) const;
    void loadXy(const hkSimdInt<128> &v);
    void loadZw(const hkSimdInt<128> &v);
    void storeXy(hkSimdInt<128> &v) const;
    void storeZw(hkSimdInt<128> &v) const;
    void convertS64ToF64(hkVector4d &out) const;
    template <int I> void setComponent(__int64 v);
    template <int I> __int64 getComponent() const;
    template <int I> void zeroComponent();
    template <class CMP> const CMP lessZero() const;
    template <int N> void setNeg(const hkInt64Vector4 &a);
    template <int S> void setShiftLeft(const hkInt64Vector4 &a);
    // With UNSIGNED, zeros come in, otherwise the sign.
    template <int UNSIGNED> void setShiftRight(const hkInt64Vector4 &a, int shift);
    template <int S, int UNSIGNED> void setShiftRight(const hkInt64Vector4 &a);
    template <int S> void setShiftRight(const hkInt64Vector4 &a);
    template <int N> const hkSimdInt<128> dot(const hkIntVector &a) const;
    template <int N> __int64 dot_64(const hkIntVector &a) const;
    // One hexadecimal digit for each component, x first.
    template <int P> void setPermutation(const hkInt64Vector4 &a);
    // The products of the y and the w components, with all 128 bits, in xy and in zw.
    template <int N> void setUnsignedMul_128(const hkInt64Vector4 &a, const hkInt64Vector4 &b);
    template <int N> __int64 horizontalMax() const;
    template <int N> int getIndexOfMaxComponent() const;
    template <int N> void countLeadingZeros(hkIntVector &out) const;
    template <int N, hkMathIoMode A> void load(const unsigned __int64 *p);
    template <int N, hkMathIoMode A> void store(unsigned __int64 *p) const;
    hkQuadUlong m_quad;
};

#include "havok/common/base/math/largeint/hksimdint.h"
