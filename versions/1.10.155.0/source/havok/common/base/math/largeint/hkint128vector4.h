#pragma once
#include "havok/common/base/math/largeint/hksimdint.h"

class hkInt64Vector4;
class hkVector4fComparison;

class hkInt128Vector4 {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void set(const hkSimdInt<128> &, const hkSimdInt<128> &, const hkSimdInt<128> &, const hkSimdInt<128> &);
    void setAll(int);
    void setCross(const hkInt64Vector4 &, const hkInt64Vector4 &);
    const hkVector4fComparison lessZero() const;
    const hkSimdInt<128> getComponent(int) const;
    hkSimdInt<128> m_x;  // 0x0
    hkSimdInt<128> m_y;  // 0x10
    hkSimdInt<128> m_z;  // 0x20
    hkSimdInt<128> m_w;  // 0x30
};
