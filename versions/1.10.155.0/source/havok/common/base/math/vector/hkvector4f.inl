#pragma once

template <int N>
inline unsigned int hkVector4f::allExactlyEqual(const hkVector4f &a) const {
    return equal(a).allAreSet<(1 << N) - 1>();
}

template <int N>
inline unsigned int hkVector4f::allExactlyEqualZero() const {
    return equalZero().allAreSet<(1 << N) - 1>();
}

template <int N>
inline unsigned int hkVector4f::allEqual(const hkVector4f &a, const hkSimdFloat32 &epsilon) const {
    hkVector4f t;
    t.setSub(*this, a);
    t.setAbs(t);
    return hkVector4fComparison::convert(_mm_cmple_ps(t.m_quad, epsilon.m_real)).allAreSet<(1 << N) - 1>();
}

template <int N>
inline unsigned int hkVector4f::allEqualZero(const hkSimdFloat32 &epsilon) const {
    hkVector4f t;
    t.setAbs(*this);
    return hkVector4fComparison::convert(_mm_cmple_ps(t.m_quad, epsilon.m_real)).allAreSet<(1 << N) - 1>();
}

template <int N>
inline unsigned int hkVector4f::allLess(const hkVector4f &a) const {
    return less(a).allAreSet<(1 << N) - 1>();
}

template <int N>
inline unsigned int hkVector4f::allComponentsEqual() const {
    return hkVector4fComparison::convert(_mm_cmpeq_ps(_mm_shuffle_ps(m_quad, m_quad, 0), m_quad)).allAreSet<(1 << N) - 1>();
}

template <int I>
inline void hkVector4f::setBroadcast(const hkVector4f &v) {
    m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
}

inline void hkVector4f::setBroadcast(const int i, const hkVector4f &v) {
    m_quad = v.getComponent(i).m_real;
}

template <int I>
inline void hkVector4f::broadcast() {
    m_quad = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(I, I, I, I));
}

inline void hkVector4f::broadcast(int i) {
    m_quad = getComponent(i).m_real;
}

inline const hkSimdFloat32 hkVector4f::getW() const {
    return getComponent<3>();
}

template <int I>
inline const float * hkVector4f::getComponentAddress() const {
    return reinterpret_cast<const float *>(&m_quad) + I;
}

template <int I>
inline float * hkVector4f::getComponentAddress() {
    return reinterpret_cast<float *>(&m_quad) + I;
}

inline const float * hkVector4f::getComponentAddress(int i) const {
    return reinterpret_cast<const float *>(&m_quad) + i;
}

inline float * hkVector4f::getComponentAddress(int i) {
    return reinterpret_cast<float *>(&m_quad) + i;
}

inline const hkVector4f & hkVector4f::getZero() {
    return getConstant<HK_QUADREAL_0>();
}

template <int vectorConstant>
inline const hkVector4f & hkVector4f::getConstant() {
    return reinterpret_cast<const hkVector4f &>(g_vectorfConstants[vectorConstant]);
}

inline const hkVector4f & hkVector4f::getConstant(hkVectorConstant vectorConstant) {
    return reinterpret_cast<const hkVector4f &>(g_vectorfConstants[vectorConstant]);
}

template <int N>
inline const hkSimdFloat32 hkVector4f::lengthSquared() const {
    return dot<N>(*this);
}

inline const hkSimdFloat32 hkVector4f::distanceToSquared(const hkVector4f &p) const {
    hkVector4f d;
    d.setSub(*this, p);
    return d.lengthSquared<3>();
}

template <int N>
inline void hkVector4f::setDot(const hkVector4f &a, const hkVector4f &b) {
    setAll(a.dot<N>(b));
}

template <int N>
inline void hkVector4f::setHorizontalAdd(const hkVector4f &v) {
    setAll(v.horizontalAdd<N>());
}

template <int N>
inline void hkVector4f::setHorizontalMin(const hkVector4f &v) {
    setAll(v.horizontalMin<N>());
}

template <int N>
inline void hkVector4f::setHorizontalMax(const hkVector4f &v) {
    setAll(v.horizontalMax<N>());
}

inline void hkVector4f::operator=(const hkVector4f &v) {
    m_quad = v.m_quad;
}

inline void hkVector4f::operator=(const __m128 &v) {
    m_quad = v;
}

inline void hkVector4f::add(const hkVector4f &a) {
    m_quad = _mm_add_ps(m_quad, a.m_quad);
}

inline void hkVector4f::sub(const hkVector4f &a) {
    m_quad = _mm_sub_ps(m_quad, a.m_quad);
}

inline void hkVector4f::mul(const hkVector4f &a) {
    m_quad = _mm_mul_ps(m_quad, a.m_quad);
}

inline void hkVector4f::mul(const hkSimdFloat32 &a) {
    m_quad = _mm_mul_ps(m_quad, a.m_real);
}

inline void hkVector4f::setMul(const hkSimdFloat32 &r, const hkVector4f &a) {
    m_quad = _mm_mul_ps(a.m_quad, r.m_real);
}

inline void hkVector4f::addMul(const hkVector4f &x, const hkVector4f &y) {
    m_quad = _mm_add_ps(m_quad, _mm_mul_ps(x.m_quad, y.m_quad));
}

inline void hkVector4f::addMul(const hkSimdFloat32 &x, const hkVector4f &y) {
    m_quad = _mm_add_ps(m_quad, _mm_mul_ps(x.m_real, y.m_quad));
}

inline void hkVector4f::addMul(const hkVector4f &x, const hkSimdFloat32 &y) {
    m_quad = _mm_add_ps(m_quad, _mm_mul_ps(x.m_quad, y.m_real));
}

inline void hkVector4f::subMul(const hkVector4f &x, const hkVector4f &y) {
    m_quad = _mm_sub_ps(m_quad, _mm_mul_ps(x.m_quad, y.m_quad));
}

inline void hkVector4f::subMul(const hkSimdFloat32 &x, const hkVector4f &y) {
    m_quad = _mm_sub_ps(m_quad, _mm_mul_ps(x.m_real, y.m_quad));
}

inline void hkVector4f::subMul(const hkVector4f &x, const hkSimdFloat32 &y) {
    m_quad = _mm_sub_ps(m_quad, _mm_mul_ps(x.m_quad, y.m_real));
}

inline void hkVector4f::setInterpolate(const hkVector4f &v0, const hkVector4f &v1, const hkSimdFloat32 &t) {
    m_quad = _mm_add_ps(v0.m_quad, _mm_mul_ps(t.m_real, _mm_sub_ps(v1.m_quad, v0.m_quad)));
}

inline void hkVector4f::setClamped(const hkVector4f &a, const hkVector4f &minVal, const hkVector4f &maxVal) {
    const __m128 isLess = _mm_cmplt_ps(a.m_quad, maxVal.m_quad);
    m_quad = _mm_max_ps(_mm_or_ps(_mm_and_ps(a.m_quad, isLess), _mm_andnot_ps(isLess, maxVal.m_quad)), minVal.m_quad);
}

template <int N>
inline unsigned int hkVector4f::isNormalized(float epsilon) const {
    if (!isOk<N>()) {
        return 0;
    }
    hkSimdFloat32 d;
    d.setSub(lengthSquared<N>(), hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    d.setAbs(d);
    return d.isLess(hkSimdFloat32(epsilon));
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
inline unsigned int hkVector4f::normalizeIfNotZero() {
    const hkSimdFloat32 len2 = lengthSquared<N>();
    const hkVector4fComparison isPositive = len2.greaterZero();
    hkVector4f n;
    n.setMul(*this, len2.sqrtInverse<A, S>());
    setSelect(isPositive, n, *this);
    return isPositive.anyIsSet();
}

template <int N>
inline unsigned int hkVector4f::normalizeIfNotZero() {
    return normalizeIfNotZero<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

inline hkResult hkVector4f::normalize3IfNotZero() {
    return normalizeIfNotZero<3>() ? HK_SUCCESS : HK_FAILURE;
}

inline hkBool hkVector4f::isNormalized3(float epsilon) const {
    return isNormalized<3>(epsilon) != 0;
}

inline hkBool hkVector4f::isNormalized4(float epsilon) const {
    return isNormalized<4>(epsilon) != 0;
}

inline int hkVector4f::getInt16W() const {
    return reinterpret_cast<const unsigned short *>(&m_quad)[6];
}

inline void hkVector4f::setAll3(float x) {
    setAll(x);
    zeroComponent<3>();
}

inline void hkVector4f::setReciprocal3(const hkVector4f &a) {
    setReciprocal(a);
    zeroComponent<3>();
}

inline void hkVector4f::setInt24W(int value) {
    reinterpret_cast<int *>(&m_quad)[3] = value | 0x3f000000;
}

inline int hkVector4f::getInt24W() const {
    return reinterpret_cast<const int *>(&m_quad)[3] & ~0x3f000000;
}

inline const __m128 & hkVector4f::getQuad() const {
    return m_quad;
}

inline __m128 & hkVector4f::getQuad() {
    return m_quad;
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
inline const hkSimdFloat32 hkVector4f::length() const {
    return lengthSquared<N>().sqrt<A, S>();
}

template <int N>
inline const hkSimdFloat32 hkVector4f::length() const {
    return length<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
inline const hkSimdFloat32 hkVector4f::lengthInverse() const {
    return lengthSquared<N>().sqrtInverse<A, S>();
}

template <int N>
inline const hkSimdFloat32 hkVector4f::lengthInverse() const {
    return lengthInverse<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
inline void hkVector4f::normalize() {
    mul(lengthInverse<N, A, S>());
}

template <int N>
inline void hkVector4f::normalize() {
    normalize<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
inline const hkSimdFloat32 hkVector4f::normalizeWithLength() {
    const hkSimdFloat32 len2 = lengthSquared<N>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<A, S>();
    mul(invLen);
    return len2 * invLen;
}

template <int N>
inline const hkSimdFloat32 hkVector4f::normalizeWithLength() {
    return normalizeWithLength<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
inline const hkSimdFloat32 hkVector4f::distanceTo(const hkVector4f &p) const {
    hkVector4f d;
    d.setSub(*this, p);
    return d.length<3, A, S>();
}

inline const hkSimdFloat32 hkVector4f::distanceTo(const hkVector4f &p) const {
    return distanceTo<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(p);
}

inline void hkVector4f::add4(const hkVector4f &v) {
    add(v);
}

inline void hkVector4f::sub4(const hkVector4f &v) {
    sub(v);
}

inline void hkVector4f::mul4(const hkVector4f &a) {
    mul(a);
}

inline void hkVector4f::mul4(const hkSimdFloat32 &a) {
    mul(a);
}

inline void hkVector4f::setMul4(const hkVector4f &a, const hkVector4f &b) {
    setMul(a, b);
}

inline void hkVector4f::setMul4(const hkSimdFloat32 &a, const hkVector4f &b) {
    setMul(a, b);
}

inline void hkVector4f::setAdd4(const hkVector4f &a, const hkVector4f &b) {
    setAdd(a, b);
}

inline void hkVector4f::setSub4(const hkVector4f &a, const hkVector4f &b) {
    setSub(a, b);
}

inline void hkVector4f::setMin4(const hkVector4f &a, const hkVector4f &b) {
    setMin(a, b);
}

inline void hkVector4f::setMax4(const hkVector4f &a, const hkVector4f &b) {
    setMax(a, b);
}

inline void hkVector4f::setAbs4(const hkVector4f &a) {
    setAbs(a);
}

inline void hkVector4f::setNeg3(const hkVector4f &a) {
    setNeg<3>(a);
}

inline void hkVector4f::setNeg4(const hkVector4f &v) {
    setNeg<4>(v);
}

inline void hkVector4f::setZero4() {
    setZero();
}

inline void hkVector4f::setXYZ0(const hkVector4f &a) {
    setXYZ_0(a);
}

inline void hkVector4f::setXYZW(const hkVector4f &a, const hkVector4f &b) {
    setXYZ_W(a, b);
}

inline void hkVector4f::setXYZW(const hkVector4f &a, const hkSimdFloat32 &b) {
    setXYZ_W(a, b);
}

inline void hkVector4f::setDot3(const hkVector4f &a, const hkVector4f &b) {
    setDot<3>(a, b);
}

inline void hkVector4f::setDot4(const hkVector4f &a, const hkVector4f &b) {
    setDot<4>(a, b);
}

inline void hkVector4f::normalize3() {
    normalize<3>();
}

inline void hkVector4f::normalize4() {
    normalize<4>();
}

inline void hkVector4f::fastNormalize3() {
    normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
}

inline void hkVector4f::fastNormalize3NonZero() {
    normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
}

inline void hkVector4f::add3clobberW(const hkVector4f &a) {
    add(a);
}

inline void hkVector4f::sub3clobberW(const hkVector4f &a) {
    sub(a);
}

inline void hkVector4f::setReciprocal4(const hkVector4f &a) {
    setReciprocal(a);
}

inline void hkVector4f::setSqrtInverse4(const hkVector4f &a) {
    setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>(a);
}

inline void hkVector4f::setHorizontalMax4(const hkVector4f &v) {
    setHorizontalMax<4>(v);
}

inline void hkVector4f::setInterpolate4(const hkVector4f &a, const hkVector4f &b, const hkSimdFloat32 &t) {
    setInterpolate(a, b, t);
}

inline void hkVector4f::setSelect4(const hkVector4fComparison &comp, const hkVector4f &a, const hkVector4f &b) {
    setSelect(comp, a, b);
}

inline void hkVector4f::select32(const hkVector4f &a, const hkVector4f &b, const hkVector4fComparison &comp) {
    setSelect(comp, b, a);
}

inline void hkVector4f::addMul4(const hkVector4f &a, const hkVector4f &b) {
    addMul(a, b);
}

inline void hkVector4f::addMul4(const hkSimdFloat32 &a, const hkVector4f &b) {
    addMul(a, b);
}

inline void hkVector4f::subMul4(const hkVector4f &a, const hkVector4f &b) {
    subMul(a, b);
}

inline void hkVector4f::subMul4(const hkSimdFloat32 &a, const hkVector4f &b) {
    subMul(a, b);
}

inline void hkVector4f::setAddMul4(const hkVector4f &a, const hkVector4f &b, const hkVector4f &r) {
    setAddMul(a, b, r);
}

inline void hkVector4f::setAddMul4(const hkVector4f &a, const hkVector4f &b, const hkSimdFloat32 &r) {
    setAddMul(a, b, r);
}

inline void hkVector4f::setSubMul4(const hkVector4f &a, const hkVector4f &b, const hkVector4f &r) {
    setSubMul(a, b, r);
}

inline void hkVector4f::setSubMul4(const hkVector4f &a, const hkVector4f &b, const hkSimdFloat32 &r) {
    setSubMul(a, b, r);
}

inline hkSimdFloat32 hkVector4f::dot3(const hkVector4f &v) const {
    return dot<3>(v);
}

inline hkSimdFloat32 hkVector4f::dot4(const hkVector4f &v) const {
    return dot<4>(v);
}

inline hkSimdFloat32 hkVector4f::distanceTo3(const hkVector4f &v) const {
    return distanceTo(v);
}

inline hkSimdFloat32 hkVector4f::distanceToSquared3(const hkVector4f &v) const {
    return distanceToSquared(v);
}

inline hkSimdFloat32 hkVector4f::length3() const {
    return length<3>();
}

inline hkSimdFloat32 hkVector4f::length4() const {
    return length<4>();
}

inline hkSimdFloat32 hkVector4f::lengthSquared3() const {
    return lengthSquared<3>();
}

inline hkSimdFloat32 hkVector4f::lengthSquared4() const {
    return lengthSquared<4>();
}

inline hkSimdFloat32 hkVector4f::lengthInverse3() const {
    return lengthInverse<3>();
}

inline hkSimdFloat32 hkVector4f::lengthInverse4() const {
    return lengthInverse<4>();
}

inline hkSimdFloat32 hkVector4f::horizontalAdd3() const {
    return horizontalAdd<3>();
}

inline hkSimdFloat32 hkVector4f::horizontalAdd4() const {
    return horizontalAdd<4>();
}

inline hkSimdFloat32 hkVector4f::getHorizontalMin3() const {
    return horizontalMin<3>();
}

inline hkSimdFloat32 hkVector4f::getHorizontalMax3() const {
    return horizontalMax<3>();
}

inline hkSimdFloat32 hkVector4f::getSimdAt(int i) const {
    return getComponent(i);
}

inline hkSimdFloat32 hkVector4f::normalizeWithLength3() {
    return normalizeWithLength<3>();
}

inline hkSimdFloat32 hkVector4f::normalizeWithLength4() {
    return normalizeWithLength<4>();
}

inline hkSimdFloat32 hkVector4f::fastNormalizeWithLength3() {
    return normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
}

inline hkVector4fComparison hkVector4f::compareEqual4(const hkVector4f &a) const {
    return equal(a);
}

inline hkVector4fComparison hkVector4f::compareLessThan4(const hkVector4f &a) const {
    return less(a);
}

inline hkVector4fComparison hkVector4f::compareLessThanEqual4(const hkVector4f &a) const {
    return lessEqual(a);
}

inline hkVector4fComparison hkVector4f::compareGreaterThan4(const hkVector4f &a) const {
    return greater(a);
}

inline hkVector4fComparison hkVector4f::compareGreaterThanEqual4(const hkVector4f &a) const {
    return greaterEqual(a);
}

inline hkVector4fComparison hkVector4f::compareLessThanZero4() const {
    return lessZero();
}

inline unsigned int hkVector4f::allLessThan3(const hkVector4f &a) const {
    return allLess<3>(a);
}

inline unsigned int hkVector4f::allLessThan4(const hkVector4f &a) const {
    return allLess<4>(a);
}

inline hkBool hkVector4f::isOk3() const {
    return isOk<3>() != 0;
}

inline hkBool hkVector4f::isOk4() const {
    return isOk<4>() != 0;
}

inline unsigned int hkVector4f::equals3(const hkVector4f &a, float epsilon) const {
    return allEqual<3>(a, hkSimdFloat32(_mm_set_ps1(epsilon)));
}

inline unsigned int hkVector4f::equals4(const hkVector4f &a, float epsilon) const {
    return allEqual<4>(a, hkSimdFloat32(_mm_set_ps1(epsilon)));
}

inline float hkVector4f::dot3fpu(const hkVector4f &a) const {
    return (*this)(0) * a(0) + (*this)(1) * a(1) + (*this)(2) * a(2);
}

inline void hkVector4f::load3(const float *p) {
    load<3, HK_IO_NATIVE_ALIGNED>(p);
}

inline void hkVector4f::store3(float *p) const {
    store<3, HK_IO_NATIVE_ALIGNED>(p);
}

inline void hkVector4f::load4(const float *p) {
    load<4, HK_IO_NATIVE_ALIGNED>(p);
}

inline void hkVector4f::store4(float *p) const {
    store<4, HK_IO_NATIVE_ALIGNED>(p);
}

inline void hkVector4f::load4a(const float *p) {
    load<4, HK_IO_SIMD_ALIGNED>(p);
}

inline void hkVector4f::store4a(float *p) const {
    store<4, HK_IO_SIMD_ALIGNED>(p);
}

inline void hkVector4f::storeX(float *p) const {
    store<1, HK_IO_NATIVE_ALIGNED>(p);
}
