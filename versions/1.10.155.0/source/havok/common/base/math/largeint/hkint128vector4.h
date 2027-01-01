// No pragma: hksimdint.h includes this file once more, in the middle, and that one is the one that counts.
#include "havok/common/base/math/largeint/hksimdint.h"
#ifndef HK_MATH_INT128_VECTOR4_H
#define HK_MATH_INT128_VECTOR4_H
#include "havok/common/base/math/largeint/hkint64vector4.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

// Four signed integers of 128 bits.
class hkInt128Vector4 {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkInt128Vector4);
    void set(const hkSimdInt<128> &x, const hkSimdInt<128> &y, const hkSimdInt<128> &z, const hkSimdInt<128> &w);
    void setAll(int i);
    void setCross(const hkInt64Vector4 &a, const hkInt64Vector4 &b);
    const hkVector4fComparison lessZero() const;
    const hkSimdInt<128> getComponent(int i) const;
    template <int N> void setAbs(const hkInt128Vector4 &a);
    template <int N> void setMul(const hkInt64Vector4 &a, const hkInt64Vector4 &b);
    template <int N> void setMul(const hkSimdInt<128> &a, const hkInt64Vector4 &b);
    template <int N> void setSub(const hkInt128Vector4 &a, const hkInt128Vector4 &b);
    template <int N> void subMul(const hkSimdInt<128> &a, const hkInt64Vector4 &b);
    template <int N> const hkSimdInt<256> dot(const hkInt64Vector4 &a);
    template <int N> const hkSimdInt<256> dot(const hkInt128Vector4 &a);
    template <int N> void setUnsignedDiv(const hkInt128Vector4 &a, const hkInt128Vector4 &b);
    template <int N> int getIndexOfMaxComponent() const;
    template <int N> const hkVector4fComparison less(const hkInt128Vector4 &a) const;
    template <int N> void setFlipSign(const hkInt128Vector4 &a, const hkVector4fComparison &mask);
    hkSimdInt<128> m_x;
    hkSimdInt<128> m_y;
    hkSimdInt<128> m_z;
    hkSimdInt<128> m_w;
};

#endif
