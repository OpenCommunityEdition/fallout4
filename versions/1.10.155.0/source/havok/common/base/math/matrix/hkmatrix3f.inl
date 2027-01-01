#pragma once

__forceinline hkVector4f &hkMatrix3f::getColumn(int x) {
    return (&m_col0)[x];
}

__forceinline const hkVector4f &hkMatrix3f::getColumn(int x) const {
    return (&m_col0)[x];
}

template <int I>
__forceinline const hkVector4f &hkMatrix3f::getColumn() const {
    return (&m_col0)[I];
}

template <int I>
__forceinline hkVector4f &hkMatrix3f::getColumn() {
    return (&m_col0)[I];
}

template <int I>
__forceinline void hkMatrix3f::setColumn(const hkVector4f &c) {
    (&m_col0)[I] = c;
}

__forceinline float &hkMatrix3f::operator()(int row, int col) {
    return getColumn(col)(row);
}

__forceinline const float &hkMatrix3f::operator()(int row, int col) const {
    return getColumn(col)(row);
}

template <int ROW, int COL>
__forceinline const hkSimdFloat32 hkMatrix3f::getElement() const {
    return getColumn<COL>().template getComponent<ROW>();
}

template <int ROW, int COL>
__forceinline void hkMatrix3f::setElement(const hkSimdFloat32 &s) {
    getColumn<COL>().template setComponent<ROW>(s);
}

__forceinline void hkMatrix3f::operator=(const hkMatrix3f &m) {
    m_col0 = m.m_col0;
    m_col1 = m.m_col1;
    m_col2 = m.m_col2;
}

__forceinline void hkMatrix3f::setCols(const hkVector4f &c0, const hkVector4f &c1, const hkVector4f &c2) {
    m_col0 = c0;
    m_col1 = c1;
    m_col2 = c2;
}

__forceinline void hkVector4f::_setRotatedDir(const hkMatrix3f &r, const hkVector4f &b) {
    const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 r0 = _mm_mul_ps(r.getColumn<0>().m_quad, b0);
    const __m128 r1 = _mm_mul_ps(r.getColumn<1>().m_quad, b1);
    const __m128 r2 = _mm_mul_ps(r.getColumn<2>().m_quad, b2);
    m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkVector4f::_setRotatedInverseDir(const hkMatrix3f &r, const hkVector4f &b) {
    hkVector4f c0 = r.getColumn<0>();
    hkVector4f c1 = r.getColumn<1>();
    hkVector4f c2 = r.getColumn<2>();
    HK_TRANSPOSE3f(c0, c1, c2);
    const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 r0 = _mm_mul_ps(b0, c0.m_quad);
    const __m128 r1 = _mm_mul_ps(b1, c1.m_quad);
    const __m128 r2 = _mm_mul_ps(b2, c2.m_quad);
    m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkVector4f::setMul3(const hkMatrix3f &a, const hkVector4f &b) {
    _setRotatedDir(a, b);
}

__forceinline void hkMatrix3f::setRows(const hkVector4f &r0, const hkVector4f &r1, const hkVector4f &r2) {
    m_col0 = r0;
    m_col1 = r1;
    m_col2 = r2;
    HK_TRANSPOSE3f(m_col0, m_col1, m_col2);
}

__forceinline void hkMatrix3f::getRows(hkVector4f &r0, hkVector4f &r1, hkVector4f &r2) const {
    hkVector4f c0 = m_col0;
    hkVector4f c1 = m_col1;
    hkVector4f c2 = m_col2;
    HK_TRANSPOSE3f(c0, c1, c2);
    r0 = c0;
    r1 = c1;
    r2 = c2;
}

__forceinline void hkMatrix3f::getCols(hkVector4f &c0, hkVector4f &c1, hkVector4f &c2) const {
    c0 = m_col0;
    c1 = m_col1;
    c2 = m_col2;
}

__forceinline void hkMatrix3f::_setTranspose(const hkMatrix3f &s) {
    hkVector4f c0 = s.m_col0;
    hkVector4f c1 = s.m_col1;
    hkVector4f c2 = s.m_col2;
    HK_TRANSPOSE3f(c0, c1, c2);
    m_col0 = c0;
    m_col1 = c1;
    m_col2 = c2;
}

__forceinline void hkMatrix3f::_setMul(const hkMatrix3f &a, const hkMatrix3f &b) {
    m_col0._setRotatedDir(a, b.m_col0);
    m_col1._setRotatedDir(a, b.m_col1);
    m_col2._setRotatedDir(a, b.m_col2);
}

__forceinline void hkMatrix3f::_invertSymmetric() {
    hkVector4f r0;
    hkVector4f r1;
    hkVector4f r2;
    r0.setCross(m_col1, m_col2);
    r1.setCross(m_col2, m_col0);
    r2.setCross(m_col0, m_col1);
    const hkSimdFloat32 determinant = m_col0.dot<3>(r0);
    hkSimdFloat32 dInv;
    dInv.setReciprocal(determinant);
    m_col0.setMul(r0, dInv);
    m_col1.setMul(r1, dInv);
    m_col2.setMul(r2, dInv);
}

__forceinline void hkMatrix3f::_mul(const hkSimdFloat32 &scale) {
    m_col0.mul(scale);
    m_col1.mul(scale);
    m_col2.mul(scale);
}

// A matrix that is nearly singular gets 0 for its inverse.
__forceinline void hkMatrix3f::setInverseSymmetric(const hkMatrix3f &src) {
    const hkVector4f c0 = src.m_col0;
    const hkVector4f c1 = src.m_col1;
    const hkVector4f c2 = src.m_col2;
    hkVector4f r0;
    hkVector4f r1;
    hkVector4f r2;
    r0.setCross(c1, c2);
    r1.setCross(c2, c0);
    r2.setCross(c0, c1);
    const hkSimdFloat32 determinant = r0.dot<3>(c0);

    hkSimdFloat32 absDet;
    absDet.setAbs(determinant);
    hkVector4f c0_abs;
    hkVector4f c1_abs;
    hkVector4f c2_abs;
    c0_abs.setAbs(c0);
    c1_abs.setAbs(c1);
    c2_abs.setAbs(c2);
    const hkVector4fComparison isRegular = absDet.greater(c0_abs.horizontalAdd<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * c1_abs.horizontalAdd<3>() * c2_abs.horizontalAdd<3>());

    hkSimdFloat32 dInv;
    dInv.setReciprocal(determinant);
    dInv.zeroIfFalse(isRegular);
    m_col0.setMul(r0, dInv);
    m_col1.setMul(r1, dInv);
    m_col2.setMul(r2, dInv);
}

__forceinline void hkMatrix3f::solveSymmetric(const hkVector4f &b, hkVector4f &v) {
    hkMatrix3f inv;
    inv.setInverseSymmetric(*this);
    inv.multiplyVector(b, v);
}

__forceinline void hkMatrix3f::addDiagonal(const hkSimdFloat32 &diag) {
    m_col0.addMul(hkVector4f::getConstant<HK_QUADREAL_1000>(), diag);
    m_col1.addMul(hkVector4f::getConstant<HK_QUADREAL_0100>(), diag);
    m_col2.addMul(hkVector4f::getConstant<HK_QUADREAL_0010>(), diag);
}

__forceinline void hkMatrix3f::multiplyVector(const hkVector4f &vb, hkVector4f &result) const {
    const hkSimdFloat32 xb = vb.getComponent<0>();
    const hkSimdFloat32 yb = vb.getComponent<1>();
    const hkSimdFloat32 zb = vb.getComponent<2>();
    hkVector4f t0;
    t0.setMul(m_col0, xb);
    t0.addMul(m_col1, yb);
    t0.addMul(m_col2, zb);
    result = t0;
}

__forceinline void hkMatrix3f::_addMul(const hkSimdFloat32 &s, const hkMatrix3f &m) {
    m_col0.addMul(m.m_col0, s);
    m_col1.addMul(m.m_col1, s);
    m_col2.addMul(m.m_col2, s);
}

__forceinline void hkMatrix3f::setZero() {
    m_col0.setZero();
    m_col1.setZero();
    m_col2.setZero();
}

__forceinline void hkMatrix3f::setIdentity() {
    m_col0 = hkVector4f::getConstant<HK_QUADREAL_1000>();
    m_col1 = hkVector4f::getConstant<HK_QUADREAL_0100>();
    m_col2 = hkVector4f::getConstant<HK_QUADREAL_0010>();
}

__forceinline const hkMatrix3f &hkMatrix3f::getIdentity() {
    return reinterpret_cast<const hkMatrix3f &>(g_vectorfConstants[HK_QUADREAL_1000]);
}
