#pragma once
#include "havok/common/base/math/largeint/hksimdint.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkInt64Vector4;
class hkVector4fComparison;

class hkInt128Vector4 {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkInt128Vector4);
    void set(const hkSimdInt<128> &, const hkSimdInt<128> &, const hkSimdInt<128> &, const hkSimdInt<128> &);
    void setAll(int);
    void setCross(const hkInt64Vector4 &, const hkInt64Vector4 &);
    const hkVector4fComparison lessZero() const;
    const hkSimdInt<128> getComponent(int) const;
    hkSimdInt<128> m_x;
    hkSimdInt<128> m_y;
    hkSimdInt<128> m_z;
    hkSimdInt<128> m_w;
};
