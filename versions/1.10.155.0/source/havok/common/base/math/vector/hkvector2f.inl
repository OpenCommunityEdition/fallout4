#pragma once

__forceinline float hkVector2f::signedDistanceToLineTimesLength(const hkVector2f &a, const hkVector2f &b) const {
    return (b.x - a.x) * (y - a.y) - (x - a.x) * (b.y - a.y);
}

__forceinline unsigned int hkVector2f::rightOfLine(const hkVector2f &a, const hkVector2f &b) const {
    return signedDistanceToLineTimesLength(a, b) < 0.0f;
}

__forceinline unsigned int hkVector2f::leftOfLine(const hkVector2f &a, const hkVector2f &b) const {
    return signedDistanceToLineTimesLength(a, b) > 0.0f;
}

__forceinline unsigned int hkVector2f::equals(const hkVector2f &v) const {
    return x == v.x && y == v.y;
}

__forceinline float hkVector2f::dot(const hkVector2f &b) const {
    return x * b.x + y * b.y;
}

__forceinline void hkVector2f::setMax(const hkVector2f &a, const hkVector2f &b) {
    x = a.x > b.x ? a.x : b.x;
    y = a.y > b.y ? a.y : b.y;
}

__forceinline void hkVector2f::setMin(const hkVector2f &a, const hkVector2f &b) {
    x = a.x < b.x ? a.x : b.x;
    y = a.y < b.y ? a.y : b.y;
}

__forceinline void hkVector2f::setAll(float a) {
    x = a;
    y = a;
}

__forceinline void hkVector2f::load(const float *p) {
    x = p[0];
    y = p[1];
}

__forceinline void hkVector2f::convertFromVector4(const hkVector4f &v) {
    _mm_store_sd(reinterpret_cast<double *>(this), _mm_castps_pd(v.m_quad));
}

__forceinline void hkVector2f::convertToVector4(hkVector4f &v) const {
    _mm_store_pd(reinterpret_cast<double *>(&v), _mm_load_sd(reinterpret_cast<const double *>(this)));
}

__forceinline void hkVector2f::set(const hkSimdFloat32 &a, const hkSimdFloat32 &b) {
    a.store<1>(&x);
    b.store<1>(&y);
}

__forceinline void hkVector2f::set(float a, float b) {
    x = a;
    y = b;
}

__forceinline void hkVector2f::setPerp(const hkVector2f &a) {
    const float ax = a.x;
    x = -a.y;
    y = ax;
}

__forceinline void hkVector2f::setAdd(const hkVector2f &a, const hkVector2f &b) {
    x = a.x + b.x;
    y = a.y + b.y;
}

__forceinline void hkVector2f::add(const hkVector2f &a) {
    x = x + a.x;
    y = y + a.y;
}

__forceinline void hkVector2f::sub(const hkVector2f &a) {
    x = x - a.x;
    y = y - a.y;
}

__forceinline void hkVector2f::setMul(const hkVector2f &a, const hkVector2f &b) {
    x = a.x * b.x;
    y = a.y * b.y;
}

__forceinline void hkVector2f::setMul(const hkVector2f &a, float r) {
    x = r * a.x;
    y = r * a.y;
}

__forceinline void hkVector2f::mul(float r) {
    x = x * r;
    y = y * r;
}

__forceinline void hkVector2f::setAddMul(const hkVector2f &a, const hkVector2f &b, float r) {
    x = a.x + r * b.x;
    y = a.y + r * b.y;
}

__forceinline void hkVector2f::addMul(float r, const hkVector2f &b) {
    x = x + r * b.x;
    y = y + r * b.y;
}

__forceinline void hkVector2f::addMul(const hkVector2f &b, float r) {
    x = x + r * b.x;
    y = y + r * b.y;
}

__forceinline void hkVector2f::addMul(const hkVector2f &a, const hkVector2f &b) {
    x = x + a.x * b.x;
    y = y + a.y * b.y;
}

__forceinline void hkVector2f::setSub(const hkVector2f &a, const hkVector2f &b) {
    x = a.x - b.x;
    y = a.y - b.y;
}

__forceinline void hkVector2f::setInterpolate(const hkVector2f &a, const hkVector2f &b, float t) {
    x = a.x + t * (b.x - a.x);
    y = a.y + t * (b.y - a.y);
}

__forceinline float hkVector2f::length() const {
    hkVector4f v;
    convertToVector4(v);
    return v.length<2>().getReal();
}

__forceinline float hkVector2f::distanceTo(const hkVector2f &p) const {
    hkVector2f d;
    d.setSub(*this, p);
    return d.length();
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline float hkVector2f::normalizeWithLength() {
    hkVector4f v;
    convertToVector4(v);
    const hkSimdFloat32 len = v.normalizeWithLength<2, A, S>();
    convertFromVector4(v);
    return len.getReal();
}

__forceinline float hkVector2f::normalizeWithLength() {
    return normalizeWithLength<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

__forceinline void hkVector2f::normalize() {
    hkVector4f v;
    convertToVector4(v);
    v.normalize<2>();
    convertFromVector4(v);
}

__forceinline void hkVector2f::setZero() {
    x = 0.0f;
    y = 0.0f;
}

__forceinline unsigned int hkVector2f::lexLess(const hkVector2f &b) {
    return x < b.x || (x == b.x && y < b.y);
}

__forceinline void hkVector2f::setNeg(const hkVector2f &a) {
    x = -a.x;
    y = -a.y;
}

__forceinline float hkVector2f::cross(const hkVector2f &a, const hkVector2f &b) {
    return a.x * b.y - a.y * b.x;
}
