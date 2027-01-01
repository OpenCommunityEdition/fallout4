#pragma once

template <int N>
__forceinline unsigned int hkVector4f::allExactlyEqual(const hkVector4f &a) const {
    return equal(a).allAreSet<(1 << N) - 1>();
}

template <int N>
__forceinline unsigned int hkVector4f::allExactlyEqualZero() const {
    return equalZero().allAreSet<(1 << N) - 1>();
}

template <int N>
__forceinline unsigned int hkVector4f::allEqual(const hkVector4f &a, const hkSimdFloat32 &epsilon) const {
    hkVector4f t;
    t.setSub(*this, a);
    t.setAbs(t);
    hkVector4f epsilonV;
    epsilonV.setAll(epsilon);
    return t.lessEqual(epsilonV).allAreSet<(1 << N) - 1>();
}

template <int N>
__forceinline unsigned int hkVector4f::allEqualZero(const hkSimdFloat32 &epsilon) const {
    hkVector4f t;
    t.setAbs(*this);
    hkVector4f epsilonV;
    epsilonV.setAll(epsilon);
    return t.lessEqual(epsilonV).allAreSet<(1 << N) - 1>();
}

template <int N>
__forceinline unsigned int hkVector4f::allLess(const hkVector4f &a) const {
    return less(a).allAreSet<(1 << N) - 1>();
}

template <int N>
__forceinline unsigned int hkVector4f::allComponentsEqual() const {
    hkVector4f x;
    x.setBroadcast<0>(*this);
    return equal(x).allAreSet<(1 << N) - 1>();
}

template <int I>
__forceinline void hkVector4f::setBroadcast(const hkVector4f &v) {
    setAll(v.getComponent<I>());
}

__forceinline void hkVector4f::setBroadcast(const int i, const hkVector4f &v) {
    setAll(v.getComponent(i));
}

template <int I>
__forceinline void hkVector4f::broadcast() {
    setAll(getComponent<I>());
}

__forceinline void hkVector4f::broadcast(int i) {
    setAll(getComponent(i));
}

__forceinline const hkSimdFloat32 hkVector4f::getW() const {
    return getComponent<3>();
}

template <int I>
__forceinline const float * hkVector4f::getComponentAddress() const {
    return reinterpret_cast<const float *>(&m_quad) + I;
}

template <int I>
__forceinline float * hkVector4f::getComponentAddress() {
    return reinterpret_cast<float *>(&m_quad) + I;
}

__forceinline const float * hkVector4f::getComponentAddress(int i) const {
    return reinterpret_cast<const float *>(&m_quad) + i;
}

__forceinline float * hkVector4f::getComponentAddress(int i) {
    return reinterpret_cast<float *>(&m_quad) + i;
}

__forceinline const hkVector4f & hkVector4f::getZero() {
    return getConstant<HK_QUADREAL_0>();
}

template <int vectorConstant>
__forceinline const hkVector4f & hkVector4f::getConstant() {
    return reinterpret_cast<const hkVector4f &>(g_vectorfConstants[vectorConstant]);
}

__forceinline const hkVector4f & hkVector4f::getConstant(hkVectorConstant vectorConstant) {
    return reinterpret_cast<const hkVector4f &>(g_vectorfConstants[vectorConstant]);
}

template <int N>
__forceinline const hkSimdFloat32 hkVector4f::lengthSquared() const {
    return dot<N>(*this);
}

__forceinline const hkSimdFloat32 hkVector4f::distanceToSquared(const hkVector4f &p) const {
    hkVector4f d;
    d.setSub(*this, p);
    return d.lengthSquared<3>();
}

template <int N>
__forceinline void hkVector4f::setDot(const hkVector4f &a, const hkVector4f &b) {
    setAll(a.dot<N>(b));
}

template <int N>
__forceinline void hkVector4f::setHorizontalAdd(const hkVector4f &v) {
    setAll(v.horizontalAdd<N>());
}

template <int N>
__forceinline void hkVector4f::setHorizontalMin(const hkVector4f &v) {
    setAll(v.horizontalMin<N>());
}

template <int N>
__forceinline void hkVector4f::setHorizontalMax(const hkVector4f &v) {
    setAll(v.horizontalMax<N>());
}

__forceinline void hkVector4f::operator=(const hkVector4f &v) {
    m_quad = v.m_quad;
}

__forceinline void hkVector4f::operator=(const __m128 &v) {
    m_quad = v;
}

__forceinline void hkVector4f::add(const hkVector4f &a) {
    setAdd(*this, a);
}

__forceinline void hkVector4f::sub(const hkVector4f &a) {
    setSub(*this, a);
}

__forceinline void hkVector4f::mul(const hkVector4f &a) {
    setMul(*this, a);
}

__forceinline void hkVector4f::mul(const hkSimdFloat32 &a) {
    setMul(*this, a);
}

__forceinline void hkVector4f::setMul(const hkSimdFloat32 &r, const hkVector4f &a) {
    setMul(a, r);
}

__forceinline void hkVector4f::addMul(const hkVector4f &x, const hkVector4f &y) {
    setAddMul(*this, x, y);
}

__forceinline void hkVector4f::addMul(const hkSimdFloat32 &x, const hkVector4f &y) {
    setAddMul(*this, y, x);
}

__forceinline void hkVector4f::addMul(const hkVector4f &x, const hkSimdFloat32 &y) {
    setAddMul(*this, x, y);
}

__forceinline void hkVector4f::subMul(const hkVector4f &x, const hkVector4f &y) {
    setSubMul(*this, x, y);
}

__forceinline void hkVector4f::subMul(const hkSimdFloat32 &x, const hkVector4f &y) {
    setSubMul(*this, y, x);
}

__forceinline void hkVector4f::subMul(const hkVector4f &x, const hkSimdFloat32 &y) {
    setSubMul(*this, x, y);
}

__forceinline void hkVector4f::setInterpolate(const hkVector4f &v0, const hkVector4f &v1, const hkSimdFloat32 &t) {
    hkVector4f diff;
    diff.setSub(v1, v0);
    setAddMul(v0, diff, t);
}

__forceinline void hkVector4f::setClamped(const hkVector4f &a, const hkVector4f &minVal, const hkVector4f &maxVal) {
    hkVector4f notAbove;
    notAbove.setSelect(a.less(maxVal), a, maxVal);
    setMax(minVal, notAbove);
}

template <int N>
__forceinline bool hkVector4f::isNormalized(float epsilon) const {
    if (isOk<N>()) {
        const hkSimdFloat32 len2 = lengthSquared<N>();
        hkSimdFloat32 diff;
        diff.setAbs(len2 - hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        return diff < hkSimdFloat32::fromFloat(epsilon);
    }
    return false;
}

template <int N, hkMathAccuracyMode A>
__forceinline void hkVector4f::setClampedToMaxLength(const hkVector4f &vSrc, const hkSimdFloat32 &maxLen) {
    const hkSimdFloat32 lenSqrd = vSrc.lengthSquared<N>();
    const hkSimdFloat32 invLen = lenSqrd.sqrtInverse<A, HK_SQRT_SET_ZERO>();
    const hkVector4fComparison maxExceeded = (invLen * lenSqrd).greater(maxLen);
    hkVector4f rescaledSrc;
    rescaledSrc.setMul(vSrc, maxLen * invLen);
    setSelect(maxExceeded, rescaledSrc, vSrc);
}

__forceinline void hkVector4f::setClampedToMaxLength(const hkVector4f &vSrc, const hkSimdFloat32 &maxLen) {
    setClampedToMaxLength<3, HK_ACC_23_BIT>(vSrc, maxLen);
}

template <int N>
__forceinline int hkVector4f::getIndexOfMaxAbsComponent() const {
    hkVector4f a;
    a.setAbs(*this);
    return a.getIndexOfMaxComponent<N>();
}

template <int N>
__forceinline int hkVector4f::getIndexOfMaxComponent() const {
    hkVector4f max;
    max.setAll(horizontalMax<N>());
    hkVector4fComparison isMax = max.lessEqual(*this);
    if (N < 4) {
        hkVector4fComparison mask;
        mask.set<(1 << N) - 1>();
        isMax.setAnd(isMax, mask);
    }
    return isMax.getIndexOfLastComponentSet();
}

template <int N>
__forceinline int hkVector4f::getIndexOfMinAbsComponent() const {
    hkVector4f a;
    a.setAbs(*this);
    return a.getIndexOfMinComponent<N>();
}

template <int N>
__forceinline int hkVector4f::getIndexOfMinComponent() const {
    hkVector4f min;
    min.setAll(horizontalMin<N>());
    hkVector4fComparison isMin = lessEqual(min);
    if (N < 4) {
        hkVector4fComparison mask;
        mask.set<(1 << N) - 1>();
        isMin.setAnd(isMin, mask);
    }
    return isMin.getIndexOfFirstComponentSet();
}

__forceinline int hkVector4f::getMajorAxis3() const {
    return getIndexOfMaxAbsComponent<3>();
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline unsigned int hkVector4f::normalizeIfNotZero() {
    const hkSimdFloat32 len2 = lengthSquared<N>();
    const hkVector4fComparison isPositive = (-len2).lessZero();
    hkVector4f n;
    n.setMul(*this, len2.sqrtInverse<A, S>());
    setSelect(isPositive, n, *this);
    return isPositive.anyIsSet();
}

template <int N>
__forceinline unsigned int hkVector4f::normalizeIfNotZero() {
    return normalizeIfNotZero<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

__forceinline hkResult hkVector4f::normalize3IfNotZero() {
    return normalizeIfNotZero<3>() ? HK_SUCCESS : HK_FAILURE;
}

__forceinline hkBool hkVector4f::isNormalized3(float epsilon) const {
    return isNormalized<3>(epsilon);
}

__forceinline hkBool hkVector4f::isNormalized4(float epsilon) const {
    return isNormalized<4>(epsilon);
}

__forceinline int hkVector4f::getInt16W() const {
    return reinterpret_cast<const unsigned short *>(&m_quad)[6];
}

__forceinline void hkVector4f::setAll3(float x) {
    hkVector4f v;
    v.setAll(x);
    hkSimdFloat32 zero;
    zero.setZero();
    setXYZ_W(v, zero);
}

__forceinline void hkVector4f::setReciprocal3(const hkVector4f &a) {
    setReciprocal(a);
    setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}

__forceinline void hkVector4f::setInt24W(int value) {
    reinterpret_cast<int *>(&m_quad)[3] = value | 0x3f000000;
}

__forceinline int hkVector4f::getInt24W() const {
    return reinterpret_cast<const int *>(&m_quad)[3] & ~0x3f000000;
}

__forceinline const __m128 & hkVector4f::getQuad() const {
    return m_quad;
}

__forceinline __m128 & hkVector4f::getQuad() {
    return m_quad;
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline const hkSimdFloat32 hkVector4f::length() const {
    const hkSimdFloat32 len2 = lengthSquared<N>();
    return len2.sqrt<A, S>();
}

template <int N>
__forceinline const hkSimdFloat32 hkVector4f::length() const {
    return length<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline const hkSimdFloat32 hkVector4f::lengthInverse() const {
    const hkSimdFloat32 len2 = lengthSquared<N>();
    return len2.sqrtInverse<A, S>();
}

template <int N>
__forceinline const hkSimdFloat32 hkVector4f::lengthInverse() const {
    return lengthInverse<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline void hkVector4f::normalize() {
    mul(lengthInverse<N, A, S>());
}

template <int N>
__forceinline void hkVector4f::normalize() {
    normalize<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline const hkSimdFloat32 hkVector4f::normalizeWithLength() {
    const hkSimdFloat32 len2 = lengthSquared<N>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<A, S>();
    mul(invLen);
    return len2 * invLen;
}

template <int N>
__forceinline const hkSimdFloat32 hkVector4f::normalizeWithLength() {
    return normalizeWithLength<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline const hkSimdFloat32 hkVector4f::distanceTo(const hkVector4f &p) const {
    hkVector4f d;
    d.setSub(*this, p);
    const hkSimdFloat32 len2 = d.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<A, S>();
    return len2 * invLen;
}

__forceinline const hkSimdFloat32 hkVector4f::distanceTo(const hkVector4f &p) const {
    hkVector4f d;
    d.setSub(*this, p);
    return d.lengthSquared<3>().sqrt();
}

__forceinline void hkVector4f::add4(const hkVector4f &v) {
    add(v);
}

__forceinline void hkVector4f::sub4(const hkVector4f &v) {
    sub(v);
}

__forceinline void hkVector4f::mul4(const hkVector4f &a) {
    mul(a);
}

__forceinline void hkVector4f::mul4(const hkSimdFloat32 &a) {
    mul(a);
}

__forceinline void hkVector4f::setMul4(const hkVector4f &a, const hkVector4f &b) {
    setMul(a, b);
}

__forceinline void hkVector4f::setMul4(const hkSimdFloat32 &a, const hkVector4f &b) {
    setMul(a, b);
}

__forceinline void hkVector4f::setAdd4(const hkVector4f &a, const hkVector4f &b) {
    setAdd(a, b);
}

__forceinline void hkVector4f::setSub4(const hkVector4f &a, const hkVector4f &b) {
    setSub(a, b);
}

__forceinline void hkVector4f::setMin4(const hkVector4f &a, const hkVector4f &b) {
    setMin(a, b);
}

__forceinline void hkVector4f::setMax4(const hkVector4f &a, const hkVector4f &b) {
    setMax(a, b);
}

__forceinline void hkVector4f::setAbs4(const hkVector4f &a) {
    setAbs(a);
}

__forceinline void hkVector4f::setNeg3(const hkVector4f &a) {
    setNeg<3>(a);
}

__forceinline void hkVector4f::setNeg4(const hkVector4f &v) {
    setNeg<4>(v);
}

__forceinline void hkVector4f::setZero4() {
    setZero();
}

__forceinline void hkVector4f::setXYZ0(const hkVector4f &a) {
    setXYZ_0(a);
}

__forceinline void hkVector4f::setXYZW(const hkVector4f &a, const hkVector4f &b) {
    setXYZ_W(a, b);
}

__forceinline void hkVector4f::setXYZW(const hkVector4f &a, const hkSimdFloat32 &b) {
    setXYZ_W(a, b);
}

__forceinline void hkVector4f::setDot3(const hkVector4f &a, const hkVector4f &b) {
    setDot<3>(a, b);
}

__forceinline void hkVector4f::setDot4(const hkVector4f &a, const hkVector4f &b) {
    setDot<4>(a, b);
}

__forceinline void hkVector4f::normalize3() {
    normalize<3>();
}

__forceinline void hkVector4f::normalize4() {
    normalize<4>();
}

__forceinline void hkVector4f::fastNormalize3() {
    normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
}

__forceinline void hkVector4f::fastNormalize3NonZero() {
    normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
}

__forceinline void hkVector4f::add3clobberW(const hkVector4f &a) {
    add(a);
}

__forceinline void hkVector4f::sub3clobberW(const hkVector4f &a) {
    sub(a);
}

__forceinline void hkVector4f::setReciprocal4(const hkVector4f &a) {
    setReciprocal(a);
}

__forceinline void hkVector4f::setSqrtInverse4(const hkVector4f &a) {
    setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>(a);
}

__forceinline void hkVector4f::setHorizontalMax4(const hkVector4f &v) {
    setHorizontalMax<4>(v);
}

__forceinline void hkVector4f::setInterpolate4(const hkVector4f &a, const hkVector4f &b, const hkSimdFloat32 &t) {
    setInterpolate(a, b, t);
}

__forceinline void hkVector4f::setSelect4(const hkVector4fComparison &comp, const hkVector4f &a, const hkVector4f &b) {
    setSelect(comp, a, b);
}

__forceinline void hkVector4f::select32(const hkVector4f &a, const hkVector4f &b, const hkVector4fComparison &comp) {
    setSelect(comp, b, a);
}

__forceinline void hkVector4f::addMul4(const hkVector4f &a, const hkVector4f &b) {
    addMul(a, b);
}

__forceinline void hkVector4f::addMul4(const hkSimdFloat32 &a, const hkVector4f &b) {
    addMul(a, b);
}

__forceinline void hkVector4f::subMul4(const hkVector4f &a, const hkVector4f &b) {
    subMul(a, b);
}

__forceinline void hkVector4f::subMul4(const hkSimdFloat32 &a, const hkVector4f &b) {
    subMul(a, b);
}

__forceinline void hkVector4f::setAddMul4(const hkVector4f &a, const hkVector4f &b, const hkVector4f &r) {
    setAddMul(a, b, r);
}

__forceinline void hkVector4f::setAddMul4(const hkVector4f &a, const hkVector4f &b, const hkSimdFloat32 &r) {
    setAddMul(a, b, r);
}

__forceinline void hkVector4f::setSubMul4(const hkVector4f &a, const hkVector4f &b, const hkVector4f &r) {
    setSubMul(a, b, r);
}

__forceinline void hkVector4f::setSubMul4(const hkVector4f &a, const hkVector4f &b, const hkSimdFloat32 &r) {
    setSubMul(a, b, r);
}

__forceinline hkSimdFloat32 hkVector4f::dot3(const hkVector4f &v) const {
    return dot<3>(v);
}

__forceinline hkSimdFloat32 hkVector4f::dot4(const hkVector4f &v) const {
    return dot<4>(v);
}

__forceinline hkSimdFloat32 hkVector4f::distanceTo3(const hkVector4f &v) const {
    return distanceTo(v);
}

__forceinline hkSimdFloat32 hkVector4f::distanceToSquared3(const hkVector4f &v) const {
    return distanceToSquared(v);
}

__forceinline hkSimdFloat32 hkVector4f::length3() const {
    return length<3>();
}

__forceinline hkSimdFloat32 hkVector4f::length4() const {
    return length<4>();
}

__forceinline hkSimdFloat32 hkVector4f::lengthSquared3() const {
    return lengthSquared<3>();
}

__forceinline hkSimdFloat32 hkVector4f::lengthSquared4() const {
    return lengthSquared<4>();
}

__forceinline hkSimdFloat32 hkVector4f::lengthInverse3() const {
    return lengthInverse<3>();
}

__forceinline hkSimdFloat32 hkVector4f::lengthInverse4() const {
    return lengthInverse<4>();
}

__forceinline hkSimdFloat32 hkVector4f::horizontalAdd3() const {
    return horizontalAdd<3>();
}

__forceinline hkSimdFloat32 hkVector4f::horizontalAdd4() const {
    return horizontalAdd<4>();
}

__forceinline hkSimdFloat32 hkVector4f::getHorizontalMin3() const {
    return horizontalMin<3>();
}

__forceinline hkSimdFloat32 hkVector4f::getHorizontalMax3() const {
    return horizontalMax<3>();
}

__forceinline hkSimdFloat32 hkVector4f::getSimdAt(int i) const {
    return getComponent(i);
}

__forceinline hkSimdFloat32 hkVector4f::normalizeWithLength3() {
    return normalizeWithLength<3>();
}

__forceinline hkSimdFloat32 hkVector4f::normalizeWithLength4() {
    return normalizeWithLength<4>();
}

__forceinline hkSimdFloat32 hkVector4f::fastNormalizeWithLength3() {
    return normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
}

__forceinline hkVector4fComparison hkVector4f::compareEqual4(const hkVector4f &a) const {
    return equal(a);
}

__forceinline hkVector4fComparison hkVector4f::compareLessThan4(const hkVector4f &a) const {
    return less(a);
}

__forceinline hkVector4fComparison hkVector4f::compareLessThanEqual4(const hkVector4f &a) const {
    return lessEqual(a);
}

__forceinline hkVector4fComparison hkVector4f::compareGreaterThan4(const hkVector4f &a) const {
    return greater(a);
}

__forceinline hkVector4fComparison hkVector4f::compareGreaterThanEqual4(const hkVector4f &a) const {
    return greaterEqual(a);
}

__forceinline hkVector4fComparison hkVector4f::compareLessThanZero4() const {
    return lessZero();
}

__forceinline unsigned int hkVector4f::allLessThan3(const hkVector4f &a) const {
    return allLess<3>(a);
}

__forceinline unsigned int hkVector4f::allLessThan4(const hkVector4f &a) const {
    return allLess<4>(a);
}

__forceinline hkBool hkVector4f::isOk3() const {
    return isOk<3>() != 0;
}

__forceinline hkBool hkVector4f::isOk4() const {
    return isOk<4>() != 0;
}

__forceinline unsigned int hkVector4f::equals3(const hkVector4f &a, float epsilon) const {
    hkVector4f t;
    t.setSub(*this, a);
    t.setAbs(t);
    hkVector4f epsilon_v;
    epsilon_v.setAll(epsilon);
    return t.lessEqual(epsilon_v).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

__forceinline unsigned int hkVector4f::equals4(const hkVector4f &a, float epsilon) const {
    hkVector4f t;
    t.setSub(*this, a);
    t.setAbs(t);
    hkVector4f epsilon_v;
    epsilon_v.setAll(epsilon);
    return t.lessEqual(epsilon_v).allAreSet<hkVector4ComparisonMask::MASK_XYZW>();
}

__forceinline float hkVector4f::dot3fpu(const hkVector4f &a) const {
    return (*this)(0) * a(0) + (*this)(1) * a(1) + (*this)(2) * a(2);
}

__forceinline void hkVector4f::load3(const float *p) {
    load<3, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4f::load3(const double *p) {
    load<3, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4f::store3(float *p) const {
    store<3, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4f::store3(double *p) const {
    store<3, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4f::load4(const float *p) {
    load<4, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4f::load4(const double *p) {
    load<4, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4f::store4(float *p) const {
    store<4, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4f::store4(double *p) const {
    store<4, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4f::load4a(const float *p) {
    load<4, HK_IO_SIMD_ALIGNED>(p);
}

__forceinline void hkVector4f::load4a(const double *p) {
    load<4, HK_IO_SIMD_ALIGNED>(p);
}

__forceinline void hkVector4f::store4a(float *p) const {
    store<4, HK_IO_SIMD_ALIGNED>(p);
}

__forceinline void hkVector4f::store4a(double *p) const {
    store<4, HK_IO_SIMD_ALIGNED>(p);
}

__forceinline void hkVector4f::storeX(float *p) const {
    store<1, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4f::storeX(double *p) const {
    store<1, HK_IO_NATIVE_ALIGNED>(p);
}

template <int N>
__forceinline int hkVector4f::findComponent(const hkSimdFloat32 &s) const {
    hkVector4f v;
    v.setAll(s);
    const hkVector4fComparison isEqual = equal(v);
    return isEqual.anyIsSet<(1 << N) - 1>() ? isEqual.getIndexOfFirstComponentSet() : -1;
}

// Returns the length, or 0 if it is too small: then the result is the x axis.
template <int N, hkMathAccuracyMode A>
__forceinline const hkSimdFloat32 hkVector4f::setNormalizedEnsureUnitLength(const hkVector4f &v) {
    hkSimdFloat32 len2 = v.lengthSquared<N>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<A, HK_SQRT_IGNORE>();
    const hkVector4fComparison isSmall = len2.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f n;
    n.setMul(v, invLen);
    hkSimdFloat32 len = len2 * invLen;
    setSelect(isSmall, hkVector4f::getConstant<HK_QUADREAL_1000>(), n);
    len.zeroIfTrue(isSmall);
    return len;
}

template <int N>
__forceinline const hkSimdFloat32 hkVector4f::setNormalizedEnsureUnitLength(const hkVector4f &v) {
    return setNormalizedEnsureUnitLength<N, HK_ACC_23_BIT>(v);
}
