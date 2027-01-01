#pragma once

__forceinline hkSimdDouble64 hkSimdDouble64::fromFloat(const double &x) {
    hkSimdDouble64 s;
    s.setFromFloat(x);
    return s;
}

__forceinline hkSimdDouble64 hkSimdDouble64::fromHalf(const hkHalf &x) {
    hkSimdDouble64 s;
    s.setFromHalf(x);
    return s;
}

__forceinline hkSimdDouble64 hkSimdDouble64::fromUint16(const unsigned short &x) {
    hkSimdDouble64 s;
    s.setFromUint16(x);
    return s;
}

__forceinline hkSimdDouble64 hkSimdDouble64::fromUint8(const unsigned char &x) {
    hkSimdDouble64 s;
    s.setFromUint8(x);
    return s;
}

__forceinline hkSimdDouble64 hkSimdDouble64::fromInt32(const int &x) {
    hkSimdDouble64 s;
    s.setFromInt32(x);
    return s;
}

__forceinline void hkSimdDouble64::operator=(const hkSimdDouble64 &v) {
    m_real = v.m_real;
}

__forceinline void hkSimdDouble64::setAdd(const hkSimdDouble64 &a, const hkSimdDouble64 &b) {
    m_real = _mm_add_pd(a.m_real, b.m_real);
}

__forceinline void hkSimdDouble64::setSub(const hkSimdDouble64 &a, const hkSimdDouble64 &b) {
    m_real = _mm_sub_pd(a.m_real, b.m_real);
}

__forceinline void hkSimdDouble64::setMul(const hkSimdDouble64 &a, const hkSimdDouble64 &b) {
    m_real = _mm_mul_pd(a.m_real, b.m_real);
}

__forceinline void hkSimdDouble64::setAddMul(const hkSimdDouble64 &a, const hkSimdDouble64 &b, const hkSimdDouble64 &c) {
    m_real = _mm_add_pd(a.m_real, _mm_mul_pd(b.m_real, c.m_real));
}

__forceinline void hkSimdDouble64::setSubMul(const hkSimdDouble64 &a, const hkSimdDouble64 &b, const hkSimdDouble64 &c) {
    m_real = _mm_sub_pd(a.m_real, _mm_mul_pd(b.m_real, c.m_real));
}

__forceinline void hkSimdDouble64::add(const hkSimdDouble64 &a) {
    m_real = _mm_add_pd(m_real, a.m_real);
}

__forceinline void hkSimdDouble64::sub(const hkSimdDouble64 &a) {
    m_real = _mm_sub_pd(m_real, a.m_real);
}

__forceinline void hkSimdDouble64::mul(const hkSimdDouble64 &a) {
    m_real = _mm_mul_pd(m_real, a.m_real);
}

__forceinline void hkSimdDouble64::addMul(const hkSimdDouble64 &a, const hkSimdDouble64 &b) {
    m_real = _mm_add_pd(m_real, _mm_mul_pd(a.m_real, b.m_real));
}

__forceinline void hkSimdDouble64::subMul(const hkSimdDouble64 &a, const hkSimdDouble64 &b) {
    m_real = _mm_sub_pd(m_real, _mm_mul_pd(a.m_real, b.m_real));
}

__forceinline void hkSimdDouble64::setInterpolate(const hkSimdDouble64 &a, const hkSimdDouble64 &b, const hkSimdDouble64 &t) {
    m_real = _mm_add_pd(a.m_real, _mm_mul_pd(t.m_real, _mm_sub_pd(b.m_real, a.m_real)));
}

__forceinline void hkSimdDouble64::setClamped(const hkSimdDouble64 &a, const hkSimdDouble64 &minVal, const hkSimdDouble64 &maxVal) {
    const hkVector4dComparison maxValGtA = maxVal.greater(a);
    hkSimdDouble64 clamped;
    clamped.setSelect(maxValGtA, a, maxVal);
    setMax(minVal, clamped);
}

__forceinline void hkSimdDouble64::setClampedZeroOne(const hkSimdDouble64 &a) {
    m_real = _mm_min_pd(_mm_max_pd(a.m_real, _mm_setzero_pd()), g_vectordConstants[HK_QUADREAL_1].xy);
}

__forceinline bool hkSimdDouble64::approxEqual(const hkSimdDouble64 &v, const hkSimdDouble64 &epsilon) const {
    hkSimdDouble64 d;
    d.setSub(*this, v);
    d.setAbs(d);
    return d < epsilon;
}

__forceinline const hkSimdDouble64 hkSimdDouble64::reciprocal() const {
    hkSimdDouble64 r;
    r.setReciprocal(*this);
    return r;
}

template <hkMathAccuracyMode A, hkMathDivByZeroMode D>
__forceinline const hkSimdDouble64 hkSimdDouble64::reciprocal() const {
    hkSimdDouble64 r;
    r.setReciprocal<A, D>(*this);
    return r;
}
