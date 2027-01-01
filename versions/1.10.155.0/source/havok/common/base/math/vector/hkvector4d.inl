#pragma once

template <int N>
__forceinline unsigned int hkVector4d::allExactlyEqual(const hkVector4d &a) const {
    return equal(a).allAreSet<(1 << N) - 1>();
}

template <int N>
__forceinline unsigned int hkVector4d::allExactlyEqualZero() const {
    return equalZero().allAreSet<(1 << N) - 1>();
}

template <int N>
__forceinline unsigned int hkVector4d::allEqual(const hkVector4d &a, const hkSimdDouble64 &epsilon) const {
    hkVector4d t;
    t.setSub(*this, a);
    t.setAbs(t);
    hkVector4d epsilonV;
    epsilonV.setAll(epsilon);
    return t.lessEqual(epsilonV).allAreSet<(1 << N) - 1>();
}

template <int N>
__forceinline unsigned int hkVector4d::allEqualZero(const hkSimdDouble64 &epsilon) const {
    hkVector4d t;
    t.setAbs(*this);
    hkVector4d epsilonV;
    epsilonV.setAll(epsilon);
    return t.lessEqual(epsilonV).allAreSet<(1 << N) - 1>();
}

template <int N>
__forceinline unsigned int hkVector4d::allLess(const hkVector4d &a) const {
    return less(a).allAreSet<(1 << N) - 1>();
}

template <int N>
__forceinline unsigned int hkVector4d::allComponentsEqual() const {
    hkVector4d x;
    x.setBroadcast<0>(*this);
    return equal(x).allAreSet<(1 << N) - 1>();
}

template <int I>
__forceinline void hkVector4d::setBroadcast(const hkVector4d &v) {
    setAll(v.getComponent<I>());
}

__forceinline void hkVector4d::setBroadcast(const int i, const hkVector4d &v) {
    setAll(v.getComponent(i));
}

template <int I>
__forceinline void hkVector4d::broadcast() {
    setAll(getComponent<I>());
}

__forceinline void hkVector4d::broadcast(int i) {
    setAll(getComponent(i));
}

__forceinline const hkSimdDouble64 hkVector4d::getW() const {
    return getComponent<3>();
}

template <int I>
__forceinline const double * hkVector4d::getComponentAddress() const {
    return reinterpret_cast<const double *>(&m_quad) + I;
}

template <int I>
__forceinline double * hkVector4d::getComponentAddress() {
    return reinterpret_cast<double *>(&m_quad) + I;
}

__forceinline const double * hkVector4d::getComponentAddress(int i) const {
    return reinterpret_cast<const double *>(&m_quad) + i;
}

__forceinline double * hkVector4d::getComponentAddress(int i) {
    return reinterpret_cast<double *>(&m_quad) + i;
}

__forceinline const hkVector4d & hkVector4d::getZero() {
    return getConstant<HK_QUADREAL_0>();
}

template <int vectorConstant>
__forceinline const hkVector4d & hkVector4d::getConstant() {
    return reinterpret_cast<const hkVector4d &>(g_vectordConstants[vectorConstant]);
}

__forceinline const hkVector4d & hkVector4d::getConstant(hkVectorConstant vectorConstant) {
    return reinterpret_cast<const hkVector4d &>(g_vectordConstants[vectorConstant]);
}

template <int N>
__forceinline const hkSimdDouble64 hkVector4d::lengthSquared() const {
    return dot<N>(*this);
}

__forceinline const hkSimdDouble64 hkVector4d::distanceToSquared(const hkVector4d &p) const {
    hkVector4d d;
    d.setSub(*this, p);
    return d.lengthSquared<3>();
}

template <int N>
__forceinline void hkVector4d::setDot(const hkVector4d &a, const hkVector4d &b) {
    setAll(a.dot<N>(b));
}

template <int N>
__forceinline void hkVector4d::setHorizontalAdd(const hkVector4d &v) {
    setAll(v.horizontalAdd<N>());
}

template <int N>
__forceinline void hkVector4d::setHorizontalMin(const hkVector4d &v) {
    setAll(v.horizontalMin<N>());
}

template <int N>
__forceinline void hkVector4d::setHorizontalMax(const hkVector4d &v) {
    setAll(v.horizontalMax<N>());
}

__forceinline void hkVector4d::operator=(const hkVector4d &v) {
    m_quad = v.m_quad;
}

__forceinline void hkVector4d::operator=(const hkQuadDouble64 &v) {
    m_quad = v;
}

__forceinline void hkVector4d::add(const hkVector4d &a) {
    setAdd(*this, a);
}

__forceinline void hkVector4d::sub(const hkVector4d &a) {
    setSub(*this, a);
}

__forceinline void hkVector4d::mul(const hkVector4d &a) {
    setMul(*this, a);
}

__forceinline void hkVector4d::mul(const hkSimdDouble64 &a) {
    setMul(*this, a);
}

__forceinline void hkVector4d::setMul(const hkSimdDouble64 &r, const hkVector4d &a) {
    setMul(a, r);
}

__forceinline void hkVector4d::addMul(const hkVector4d &x, const hkVector4d &y) {
    setAddMul(*this, x, y);
}

__forceinline void hkVector4d::addMul(const hkSimdDouble64 &x, const hkVector4d &y) {
    setAddMul(*this, y, x);
}

__forceinline void hkVector4d::addMul(const hkVector4d &x, const hkSimdDouble64 &y) {
    setAddMul(*this, x, y);
}

__forceinline void hkVector4d::subMul(const hkVector4d &x, const hkVector4d &y) {
    setSubMul(*this, x, y);
}

__forceinline void hkVector4d::subMul(const hkSimdDouble64 &x, const hkVector4d &y) {
    setSubMul(*this, y, x);
}

__forceinline void hkVector4d::subMul(const hkVector4d &x, const hkSimdDouble64 &y) {
    setSubMul(*this, x, y);
}

__forceinline void hkVector4d::setInterpolate(const hkVector4d &v0, const hkVector4d &v1, const hkSimdDouble64 &t) {
    hkVector4d diff;
    diff.setSub(v1, v0);
    setAddMul(v0, diff, t);
}

__forceinline void hkVector4d::setClamped(const hkVector4d &a, const hkVector4d &minVal, const hkVector4d &maxVal) {
    hkVector4d notAbove;
    notAbove.setSelect(a.less(maxVal), a, maxVal);
    setMax(minVal, notAbove);
}

template <int N>
__forceinline bool hkVector4d::isNormalized(double epsilon) const {
    if (isOk<N>()) {
        const hkSimdDouble64 len2 = lengthSquared<N>();
        hkSimdDouble64 diff;
        diff.setAbs(len2 - hkSimdDouble64::getConstant<HK_QUADREAL_1>());
        return diff < hkSimdDouble64::fromFloat(epsilon);
    }
    return false;
}

template <int N, hkMathAccuracyMode A>
__forceinline void hkVector4d::setClampedToMaxLength(const hkVector4d &vSrc, const hkSimdDouble64 &maxLen) {
    const hkSimdDouble64 lenSqrd = vSrc.lengthSquared<N>();
    const hkSimdDouble64 invLen = lenSqrd.sqrtInverse<A, HK_SQRT_SET_ZERO>();
    const hkVector4dComparison maxExceeded = (invLen * lenSqrd).greater(maxLen);
    hkVector4d rescaledSrc;
    rescaledSrc.setMul(vSrc, maxLen * invLen);
    setSelect(maxExceeded, rescaledSrc, vSrc);
}

__forceinline void hkVector4d::setClampedToMaxLength(const hkVector4d &vSrc, const hkSimdDouble64 &maxLen) {
    setClampedToMaxLength<3, HK_ACC_23_BIT>(vSrc, maxLen);
}

template <int N>
__forceinline int hkVector4d::getIndexOfMaxAbsComponent() const {
    hkVector4d a;
    a.setAbs(*this);
    return a.getIndexOfMaxComponent<N>();
}

template <int N>
__forceinline int hkVector4d::getIndexOfMaxComponent() const {
    hkVector4d max;
    max.setAll(horizontalMax<N>());
    hkVector4dComparison isMax = max.lessEqual(*this);
    if (N < 4) {
        hkVector4dComparison mask;
        mask.set<(1 << N) - 1>();
        isMax.setAnd(isMax, mask);
    }
    return isMax.getIndexOfLastComponentSet();
}

template <int N>
__forceinline int hkVector4d::getIndexOfMinAbsComponent() const {
    hkVector4d a;
    a.setAbs(*this);
    return a.getIndexOfMinComponent<N>();
}

template <int N>
__forceinline int hkVector4d::getIndexOfMinComponent() const {
    hkVector4d min;
    min.setAll(horizontalMin<N>());
    hkVector4dComparison isMin = lessEqual(min);
    if (N < 4) {
        hkVector4dComparison mask;
        mask.set<(1 << N) - 1>();
        isMin.setAnd(isMin, mask);
    }
    return isMin.getIndexOfFirstComponentSet();
}

__forceinline int hkVector4d::getMajorAxis3() const {
    return getIndexOfMaxAbsComponent<3>();
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline unsigned int hkVector4d::normalizeIfNotZero() {
    const hkSimdDouble64 len2 = lengthSquared<N>();
    const hkVector4dComparison isPositive = (-len2).lessZero();
    hkVector4d n;
    n.setMul(*this, len2.sqrtInverse<A, S>());
    setSelect(isPositive, n, *this);
    return isPositive.anyIsSet();
}

template <int N>
__forceinline unsigned int hkVector4d::normalizeIfNotZero() {
    return normalizeIfNotZero<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

__forceinline hkResult hkVector4d::normalize3IfNotZero() {
    return normalizeIfNotZero<3>() ? HK_SUCCESS : HK_FAILURE;
}

__forceinline hkBool hkVector4d::isNormalized3(double epsilon) const {
    return isNormalized<3>(epsilon);
}

__forceinline hkBool hkVector4d::isNormalized4(double epsilon) const {
    return isNormalized<4>(epsilon);
}

__forceinline int hkVector4d::getInt16W() const {
    return reinterpret_cast<const unsigned short *>(&m_quad)[12];
}

__forceinline void hkVector4d::setAll3(double x) {
    hkVector4d v;
    v.setAll(x);
    hkSimdDouble64 zero;
    zero.setZero();
    setXYZ_W(v, zero);
}

__forceinline void hkVector4d::setReciprocal3(const hkVector4d &a) {
    setReciprocal(a);
    setW(hkSimdDouble64::getConstant<HK_QUADREAL_1>());
}

__forceinline void hkVector4d::setInt24W(int value) {
    reinterpret_cast<int *>(&m_quad)[6] = value | 0x3f000000;
}

__forceinline int hkVector4d::getInt24W() const {
    return reinterpret_cast<const int *>(&m_quad)[6] & ~0x3f000000;
}

__forceinline const hkQuadDouble64 & hkVector4d::getQuad() const {
    return m_quad;
}

__forceinline hkQuadDouble64 & hkVector4d::getQuad() {
    return m_quad;
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline const hkSimdDouble64 hkVector4d::length() const {
    const hkSimdDouble64 len2 = lengthSquared<N>();
    return len2.sqrt<A, S>();
}

template <int N>
__forceinline const hkSimdDouble64 hkVector4d::length() const {
    return length<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline const hkSimdDouble64 hkVector4d::lengthInverse() const {
    const hkSimdDouble64 len2 = lengthSquared<N>();
    return len2.sqrtInverse<A, S>();
}

template <int N>
__forceinline const hkSimdDouble64 hkVector4d::lengthInverse() const {
    return lengthInverse<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline void hkVector4d::normalize() {
    mul(lengthInverse<N, A, S>());
}

template <int N>
__forceinline void hkVector4d::normalize() {
    normalize<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline const hkSimdDouble64 hkVector4d::normalizeWithLength() {
    const hkSimdDouble64 len2 = lengthSquared<N>();
    const hkSimdDouble64 invLen = len2.sqrtInverse<A, S>();
    mul(invLen);
    return len2 * invLen;
}

template <int N>
__forceinline const hkSimdDouble64 hkVector4d::normalizeWithLength() {
    return normalizeWithLength<N, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
__forceinline const hkSimdDouble64 hkVector4d::distanceTo(const hkVector4d &p) const {
    hkVector4d d;
    d.setSub(*this, p);
    const hkSimdDouble64 len2 = d.lengthSquared<3>();
    const hkSimdDouble64 invLen = len2.sqrtInverse<A, S>();
    return len2 * invLen;
}

__forceinline const hkSimdDouble64 hkVector4d::distanceTo(const hkVector4d &p) const {
    hkVector4d d;
    d.setSub(*this, p);
    return d.lengthSquared<3>().sqrt();
}

__forceinline void hkVector4d::add4(const hkVector4d &v) {
    add(v);
}

__forceinline void hkVector4d::sub4(const hkVector4d &v) {
    sub(v);
}

__forceinline void hkVector4d::mul4(const hkVector4d &a) {
    mul(a);
}

__forceinline void hkVector4d::mul4(const hkSimdDouble64 &a) {
    mul(a);
}

__forceinline void hkVector4d::setMul4(const hkVector4d &a, const hkVector4d &b) {
    setMul(a, b);
}

__forceinline void hkVector4d::setMul4(const hkSimdDouble64 &a, const hkVector4d &b) {
    setMul(a, b);
}

__forceinline void hkVector4d::setAdd4(const hkVector4d &a, const hkVector4d &b) {
    setAdd(a, b);
}

__forceinline void hkVector4d::setSub4(const hkVector4d &a, const hkVector4d &b) {
    setSub(a, b);
}

__forceinline void hkVector4d::setMin4(const hkVector4d &a, const hkVector4d &b) {
    setMin(a, b);
}

__forceinline void hkVector4d::setMax4(const hkVector4d &a, const hkVector4d &b) {
    setMax(a, b);
}

__forceinline void hkVector4d::setAbs4(const hkVector4d &a) {
    setAbs(a);
}

__forceinline void hkVector4d::setNeg3(const hkVector4d &a) {
    setNeg<3>(a);
}

__forceinline void hkVector4d::setNeg4(const hkVector4d &v) {
    setNeg<4>(v);
}

__forceinline void hkVector4d::setZero4() {
    setZero();
}

__forceinline void hkVector4d::setXYZ0(const hkVector4d &a) {
    setXYZ_0(a);
}

__forceinline void hkVector4d::setXYZW(const hkVector4d &a, const hkVector4d &b) {
    setXYZ_W(a, b);
}

__forceinline void hkVector4d::setXYZW(const hkVector4d &a, const hkSimdDouble64 &b) {
    setXYZ_W(a, b);
}

__forceinline void hkVector4d::setDot3(const hkVector4d &a, const hkVector4d &b) {
    setDot<3>(a, b);
}

__forceinline void hkVector4d::setDot4(const hkVector4d &a, const hkVector4d &b) {
    setDot<4>(a, b);
}

__forceinline void hkVector4d::normalize3() {
    normalize<3>();
}

__forceinline void hkVector4d::normalize4() {
    normalize<4>();
}

__forceinline void hkVector4d::fastNormalize3() {
    normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
}

__forceinline void hkVector4d::fastNormalize3NonZero() {
    normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
}

__forceinline void hkVector4d::add3clobberW(const hkVector4d &a) {
    add(a);
}

__forceinline void hkVector4d::sub3clobberW(const hkVector4d &a) {
    sub(a);
}

__forceinline void hkVector4d::setReciprocal4(const hkVector4d &a) {
    setReciprocal(a);
}

__forceinline void hkVector4d::setSqrtInverse4(const hkVector4d &a) {
    setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>(a);
}

__forceinline void hkVector4d::setHorizontalMax4(const hkVector4d &v) {
    setHorizontalMax<4>(v);
}

__forceinline void hkVector4d::setInterpolate4(const hkVector4d &a, const hkVector4d &b, const hkSimdDouble64 &t) {
    setInterpolate(a, b, t);
}

__forceinline void hkVector4d::setSelect4(const hkVector4dComparison &comp, const hkVector4d &a, const hkVector4d &b) {
    setSelect(comp, a, b);
}

__forceinline void hkVector4d::select32(const hkVector4d &a, const hkVector4d &b, const hkVector4dComparison &comp) {
    setSelect(comp, b, a);
}

__forceinline void hkVector4d::addMul4(const hkVector4d &a, const hkVector4d &b) {
    addMul(a, b);
}

__forceinline void hkVector4d::addMul4(const hkSimdDouble64 &a, const hkVector4d &b) {
    addMul(a, b);
}

__forceinline void hkVector4d::subMul4(const hkVector4d &a, const hkVector4d &b) {
    subMul(a, b);
}

__forceinline void hkVector4d::subMul4(const hkSimdDouble64 &a, const hkVector4d &b) {
    subMul(a, b);
}

__forceinline void hkVector4d::setAddMul4(const hkVector4d &a, const hkVector4d &b, const hkVector4d &r) {
    setAddMul(a, b, r);
}

__forceinline void hkVector4d::setAddMul4(const hkVector4d &a, const hkVector4d &b, const hkSimdDouble64 &r) {
    setAddMul(a, b, r);
}

__forceinline void hkVector4d::setSubMul4(const hkVector4d &a, const hkVector4d &b, const hkVector4d &r) {
    setSubMul(a, b, r);
}

__forceinline void hkVector4d::setSubMul4(const hkVector4d &a, const hkVector4d &b, const hkSimdDouble64 &r) {
    setSubMul(a, b, r);
}

__forceinline hkSimdDouble64 hkVector4d::dot3(const hkVector4d &v) const {
    return dot<3>(v);
}

__forceinline hkSimdDouble64 hkVector4d::dot4(const hkVector4d &v) const {
    return dot<4>(v);
}

__forceinline hkSimdDouble64 hkVector4d::distanceTo3(const hkVector4d &v) const {
    return distanceTo(v);
}

__forceinline hkSimdDouble64 hkVector4d::distanceToSquared3(const hkVector4d &v) const {
    return distanceToSquared(v);
}

__forceinline hkSimdDouble64 hkVector4d::length3() const {
    return length<3>();
}

__forceinline hkSimdDouble64 hkVector4d::length4() const {
    return length<4>();
}

__forceinline hkSimdDouble64 hkVector4d::lengthSquared3() const {
    return lengthSquared<3>();
}

__forceinline hkSimdDouble64 hkVector4d::lengthSquared4() const {
    return lengthSquared<4>();
}

__forceinline hkSimdDouble64 hkVector4d::lengthInverse3() const {
    return lengthInverse<3>();
}

__forceinline hkSimdDouble64 hkVector4d::lengthInverse4() const {
    return lengthInverse<4>();
}

__forceinline hkSimdDouble64 hkVector4d::horizontalAdd3() const {
    return horizontalAdd<3>();
}

__forceinline hkSimdDouble64 hkVector4d::horizontalAdd4() const {
    return horizontalAdd<4>();
}

__forceinline hkSimdDouble64 hkVector4d::getHorizontalMin3() const {
    return horizontalMin<3>();
}

__forceinline hkSimdDouble64 hkVector4d::getHorizontalMax3() const {
    return horizontalMax<3>();
}

__forceinline hkSimdDouble64 hkVector4d::getSimdAt(int i) const {
    return getComponent(i);
}

__forceinline hkSimdDouble64 hkVector4d::normalizeWithLength3() {
    return normalizeWithLength<3>();
}

__forceinline hkSimdDouble64 hkVector4d::normalizeWithLength4() {
    return normalizeWithLength<4>();
}

__forceinline hkSimdDouble64 hkVector4d::fastNormalizeWithLength3() {
    return normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
}

__forceinline hkVector4dComparison hkVector4d::compareEqual4(const hkVector4d &a) const {
    return equal(a);
}

__forceinline hkVector4dComparison hkVector4d::compareLessThan4(const hkVector4d &a) const {
    return less(a);
}

__forceinline hkVector4dComparison hkVector4d::compareLessThanEqual4(const hkVector4d &a) const {
    return lessEqual(a);
}

__forceinline hkVector4dComparison hkVector4d::compareGreaterThan4(const hkVector4d &a) const {
    return greater(a);
}

__forceinline hkVector4dComparison hkVector4d::compareGreaterThanEqual4(const hkVector4d &a) const {
    return greaterEqual(a);
}

__forceinline hkVector4dComparison hkVector4d::compareLessThanZero4() const {
    return lessZero();
}

__forceinline unsigned int hkVector4d::allLessThan3(const hkVector4d &a) const {
    return allLess<3>(a);
}

__forceinline unsigned int hkVector4d::allLessThan4(const hkVector4d &a) const {
    return allLess<4>(a);
}

__forceinline hkBool hkVector4d::isOk3() const {
    return isOk<3>() != 0;
}

__forceinline hkBool hkVector4d::isOk4() const {
    return isOk<4>() != 0;
}

__forceinline unsigned int hkVector4d::equals3(const hkVector4d &a, double epsilon) const {
    hkVector4d t;
    t.setSub(*this, a);
    t.setAbs(t);
    hkVector4d epsilon_v;
    epsilon_v.setAll(epsilon);
    return t.lessEqual(epsilon_v).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

__forceinline unsigned int hkVector4d::equals4(const hkVector4d &a, double epsilon) const {
    hkVector4d t;
    t.setSub(*this, a);
    t.setAbs(t);
    hkVector4d epsilon_v;
    epsilon_v.setAll(epsilon);
    return t.lessEqual(epsilon_v).allAreSet<hkVector4ComparisonMask::MASK_XYZW>();
}

__forceinline double hkVector4d::dot3fpu(const hkVector4d &a) const {
    return (*this)(0) * a(0) + (*this)(1) * a(1) + (*this)(2) * a(2);
}

__forceinline void hkVector4d::load3(const double *p) {
    load<3, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4d::load3(const float *p) {
    load<3, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4d::store3(double *p) const {
    store<3, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4d::store3(float *p) const {
    store<3, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4d::load4(const double *p) {
    load<4, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4d::load4(const float *p) {
    load<4, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4d::store4(double *p) const {
    store<4, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4d::store4(float *p) const {
    store<4, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4d::load4a(const double *p) {
    load<4, HK_IO_SIMD_ALIGNED>(p);
}

__forceinline void hkVector4d::load4a(const float *p) {
    load<4, HK_IO_SIMD_ALIGNED>(p);
}

__forceinline void hkVector4d::store4a(double *p) const {
    store<4, HK_IO_SIMD_ALIGNED>(p);
}

__forceinline void hkVector4d::store4a(float *p) const {
    store<4, HK_IO_SIMD_ALIGNED>(p);
}

__forceinline void hkVector4d::storeX(double *p) const {
    store<1, HK_IO_NATIVE_ALIGNED>(p);
}

__forceinline void hkVector4d::storeX(float *p) const {
    store<1, HK_IO_NATIVE_ALIGNED>(p);
}

template <int N>
__forceinline int hkVector4d::findComponent(const hkSimdDouble64 &s) const {
    hkVector4d v;
    v.setAll(s);
    const hkVector4dComparison isEqual = equal(v);
    return isEqual.anyIsSet<(1 << N) - 1>() ? isEqual.getIndexOfFirstComponentSet() : -1;
}

// Returns the length, or 0 if it is too small: then the result is the x axis.
template <int N, hkMathAccuracyMode A>
__forceinline const hkSimdDouble64 hkVector4d::setNormalizedEnsureUnitLength(const hkVector4d &v) {
    hkSimdDouble64 len2 = v.lengthSquared<N>();
    const hkSimdDouble64 invLen = len2.sqrtInverse<A, HK_SQRT_IGNORE>();
    const hkVector4dComparison isSmall = len2.less(hkSimdDouble64::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4d n;
    n.setMul(v, invLen);
    hkSimdDouble64 len = len2 * invLen;
    setSelect(isSmall, hkVector4d::getConstant<HK_QUADREAL_1000>(), n);
    len.zeroIfTrue(isSmall);
    return len;
}

template <int N>
__forceinline const hkSimdDouble64 hkVector4d::setNormalizedEnsureUnitLength(const hkVector4d &v) {
    return setNormalizedEnsureUnitLength<N, HK_ACC_23_BIT>(v);
}
