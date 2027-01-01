#pragma once

__forceinline hkSimdFloat32 hkSimdFloat32::fromFloat(const float &x) {
    hkSimdFloat32 s;
    s.setFromFloat(x);
    return s;
}

__forceinline hkSimdFloat32 hkSimdFloat32::fromHalf(const hkHalf &x) {
    hkSimdFloat32 s;
    s.setFromHalf(x);
    return s;
}

__forceinline hkSimdFloat32 hkSimdFloat32::fromUint16(const unsigned short &x) {
    hkSimdFloat32 s;
    s.setFromUint16(x);
    return s;
}

__forceinline hkSimdFloat32 hkSimdFloat32::fromUint8(const unsigned char &x) {
    hkSimdFloat32 s;
    s.setFromUint8(x);
    return s;
}

__forceinline hkSimdFloat32 hkSimdFloat32::fromInt32(const int &x) {
    hkSimdFloat32 s;
    s.setFromInt32(x);
    return s;
}

__forceinline void hkSimdFloat32::operator=(const hkSimdFloat32 &v) {
    m_real = v.m_real;
}

__forceinline void hkSimdFloat32::setAdd(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    m_real = _mm_add_ps(a.m_real, b.m_real);
}

__forceinline void hkSimdFloat32::setSub(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    m_real = _mm_sub_ps(a.m_real, b.m_real);
}

__forceinline void hkSimdFloat32::setMul(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    m_real = _mm_mul_ps(a.m_real, b.m_real);
}

__forceinline void hkSimdFloat32::setAddMul(const hkSimdFloat32 &a, const hkSimdFloat32 &b, const hkSimdFloat32 &c) {
    m_real = _mm_add_ps(a.m_real, _mm_mul_ps(b.m_real, c.m_real));
}

__forceinline void hkSimdFloat32::setSubMul(const hkSimdFloat32 &a, const hkSimdFloat32 &b, const hkSimdFloat32 &c) {
    m_real = _mm_sub_ps(a.m_real, _mm_mul_ps(b.m_real, c.m_real));
}

__forceinline void hkSimdFloat32::add(const hkSimdFloat32 &a) {
    m_real = _mm_add_ps(m_real, a.m_real);
}

__forceinline void hkSimdFloat32::sub(const hkSimdFloat32 &a) {
    m_real = _mm_sub_ps(m_real, a.m_real);
}

__forceinline void hkSimdFloat32::mul(const hkSimdFloat32 &a) {
    m_real = _mm_mul_ps(m_real, a.m_real);
}

__forceinline void hkSimdFloat32::addMul(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    m_real = _mm_add_ps(m_real, _mm_mul_ps(a.m_real, b.m_real));
}

__forceinline void hkSimdFloat32::subMul(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    m_real = _mm_sub_ps(m_real, _mm_mul_ps(a.m_real, b.m_real));
}

__forceinline void hkSimdFloat32::setInterpolate(const hkSimdFloat32 &a, const hkSimdFloat32 &b, const hkSimdFloat32 &t) {
    m_real = _mm_add_ps(a.m_real, _mm_mul_ps(t.m_real, _mm_sub_ps(b.m_real, a.m_real)));
}

__forceinline void hkSimdFloat32::setClamped(const hkSimdFloat32 &a, const hkSimdFloat32 &minVal, const hkSimdFloat32 &maxVal) {
    const hkVector4fComparison maxValGtA = maxVal.greater(a);
    hkSimdFloat32 clamped;
    clamped.setSelect(maxValGtA, a, maxVal);
    setMax(minVal, clamped);
}

__forceinline void hkSimdFloat32::setClampedZeroOne(const hkSimdFloat32 &a) {
    m_real = _mm_min_ps(_mm_max_ps(a.m_real, _mm_setzero_ps()), g_vectorfConstants[HK_QUADREAL_1]);
}

__forceinline bool hkSimdFloat32::approxEqual(const hkSimdFloat32 &v, const hkSimdFloat32 &epsilon) const {
    hkSimdFloat32 d;
    d.setSub(*this, v);
    d.setAbs(d);
    return d < epsilon;
}

__forceinline const hkSimdFloat32 hkSimdFloat32::reciprocal() const {
    hkSimdFloat32 r;
    r.setReciprocal(*this);
    return r;
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline const hkSimdFloat32 hkSimdFloat32::reciprocal() const {
    hkSimdFloat32 r;
    r.setReciprocal<A, D>(*this);
    return r;
}

__forceinline hkVector4fComparison hkSimdFloat32::isNegative() const {
    return signBitSet();
}

__forceinline hkVector4fComparison hkSimdFloat32::compareGreaterThan(const hkSimdFloat32 &a) const {
    return greater(a);
}
