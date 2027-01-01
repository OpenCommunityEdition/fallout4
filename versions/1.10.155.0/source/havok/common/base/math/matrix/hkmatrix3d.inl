#pragma once

__forceinline hkVector4d &hkMatrix3d::getColumn(int x) {
    return (&m_col0)[x];
}

__forceinline const hkVector4d &hkMatrix3d::getColumn(int x) const {
    return (&m_col0)[x];
}

template <int I>
__forceinline const hkVector4d &hkMatrix3d::getColumn() const {
    return (&m_col0)[I];
}

template <int I>
__forceinline hkVector4d &hkMatrix3d::getColumn() {
    return (&m_col0)[I];
}

template <int I>
__forceinline void hkMatrix3d::setColumn(const hkVector4d &c) {
    (&m_col0)[I] = c;
}

__forceinline double &hkMatrix3d::operator()(int row, int col) {
    return getColumn(col)(row);
}

__forceinline const double &hkMatrix3d::operator()(int row, int col) const {
    return getColumn(col)(row);
}

template <int ROW, int COL>
__forceinline const hkSimdDouble64 hkMatrix3d::getElement() const {
    return getColumn<COL>().template getComponent<ROW>();
}

template <int ROW, int COL>
__forceinline void hkMatrix3d::setElement(const hkSimdDouble64 &s) {
    getColumn<COL>().template setComponent<ROW>(s);
}

__forceinline void hkMatrix3d::operator=(const hkMatrix3d &m) {
    m_col0 = m.m_col0;
    m_col1 = m.m_col1;
    m_col2 = m.m_col2;
}

__forceinline void hkMatrix3d::setCols(const hkVector4d &c0, const hkVector4d &c1, const hkVector4d &c2) {
    m_col0 = c0;
    m_col1 = c1;
    m_col2 = c2;
}

__forceinline void hkVector4d::_setRotatedDir(const hkMatrix3d &r, const hkVector4d &b) {
    const hkQuadDouble64 c0 = r.getColumn<0>().m_quad;
    const hkQuadDouble64 c1 = r.getColumn<1>().m_quad;
    const hkQuadDouble64 c2 = r.getColumn<2>().m_quad;
    const __m128d b0 = _mm_unpacklo_pd(b.m_quad.xy, b.m_quad.xy);
    const __m128d b1 = _mm_unpackhi_pd(b.m_quad.xy, b.m_quad.xy);
    const __m128d b2 = _mm_unpacklo_pd(b.m_quad.zw, b.m_quad.zw);
    const __m128d xy = _mm_add_pd(_mm_add_pd(_mm_mul_pd(c0.xy, b0), _mm_mul_pd(c1.xy, b1)), _mm_mul_pd(c2.xy, b2));
    const __m128d zw = _mm_add_pd(_mm_add_pd(_mm_mul_pd(c0.zw, b0), _mm_mul_pd(c1.zw, b1)), _mm_mul_pd(c2.zw, b2));
    m_quad.xy = xy;
    m_quad.zw = zw;
}

__forceinline void hkVector4d::_setRotatedInverseDir(const hkMatrix3d &r, const hkVector4d &b) {
    hkVector4d dots;
    dots.set(r.getColumn<0>().dot<3>(b), r.getColumn<1>().dot<3>(b), r.getColumn<2>().dot<3>(b), r.getColumn<2>().dot<3>(b));
    *this = dots;
}

__forceinline void hkVector4d::setMul3(const hkMatrix3d &a, const hkVector4d &b) {
    _setRotatedDir(a, b);
}

__forceinline void hkMatrix3d::setRows(const hkVector4d &r0, const hkVector4d &r1, const hkVector4d &r2) {
    m_col0 = r0;
    m_col1 = r1;
    m_col2 = r2;
    HK_TRANSPOSE3d(m_col0, m_col1, m_col2);
}

__forceinline void hkMatrix3d::getRows(hkVector4d &r0, hkVector4d &r1, hkVector4d &r2) const {
    hkVector4d c0 = m_col0;
    hkVector4d c1 = m_col1;
    hkVector4d c2 = m_col2;
    HK_TRANSPOSE3d(c0, c1, c2);
    r0 = c0;
    r1 = c1;
    r2 = c2;
}

__forceinline void hkMatrix3d::getCols(hkVector4d &c0, hkVector4d &c1, hkVector4d &c2) const {
    c0 = m_col0;
    c1 = m_col1;
    c2 = m_col2;
}

__forceinline void hkMatrix3d::_setTranspose(const hkMatrix3d &s) {
    hkVector4d c0 = s.m_col0;
    hkVector4d c1 = s.m_col1;
    hkVector4d c2 = s.m_col2;
    HK_TRANSPOSE3d(c0, c1, c2);
    m_col0 = c0;
    m_col1 = c1;
    m_col2 = c2;
}

__forceinline void hkMatrix3d::_setMul(const hkMatrix3d &a, const hkMatrix3d &b) {
    m_col0._setRotatedDir(a, b.m_col0);
    m_col1._setRotatedDir(a, b.m_col1);
    m_col2._setRotatedDir(a, b.m_col2);
}

__forceinline void hkMatrix3d::_invertSymmetric() {
    hkVector4d r0;
    hkVector4d r1;
    hkVector4d r2;
    r0.setCross(m_col1, m_col2);
    r1.setCross(m_col2, m_col0);
    r2.setCross(m_col0, m_col1);
    const hkSimdDouble64 determinant = m_col0.dot<3>(r0);
    hkSimdDouble64 dInv;
    dInv.setReciprocal(determinant);
    m_col0.setMul(r0, dInv);
    m_col1.setMul(r1, dInv);
    m_col2.setMul(r2, dInv);
}

__forceinline void hkMatrix3d::_mul(const hkSimdDouble64 &scale) {
    m_col0.mul(scale);
    m_col1.mul(scale);
    m_col2.mul(scale);
}

// A matrix that is nearly singular gets 0 for its inverse.
__forceinline void hkMatrix3d::setInverseSymmetric(const hkMatrix3d &src) {
    const hkVector4d c0 = src.m_col0;
    const hkVector4d c1 = src.m_col1;
    const hkVector4d c2 = src.m_col2;
    hkVector4d r0;
    hkVector4d r1;
    hkVector4d r2;
    r0.setCross(c1, c2);
    r1.setCross(c2, c0);
    r2.setCross(c0, c1);
    const hkSimdDouble64 determinant = r0.dot<3>(c0);

    hkSimdDouble64 absDet;
    absDet.setAbs(determinant);
    hkVector4d c0_abs;
    hkVector4d c1_abs;
    hkVector4d c2_abs;
    c0_abs.setAbs(c0);
    c1_abs.setAbs(c1);
    c2_abs.setAbs(c2);
    const hkVector4dComparison isRegular = absDet.greater(c0_abs.horizontalAdd<3>() * hkSimdDouble64::getConstant<HK_QUADREAL_EPS>() * c1_abs.horizontalAdd<3>() * c2_abs.horizontalAdd<3>());

    hkSimdDouble64 dInv;
    dInv.setReciprocal(determinant);
    dInv.zeroIfFalse(isRegular);
    m_col0.setMul(r0, dInv);
    m_col1.setMul(r1, dInv);
    m_col2.setMul(r2, dInv);
}

__forceinline void hkMatrix3d::solveSymmetric(const hkVector4d &b, hkVector4d &v) {
    hkMatrix3d inv;
    inv.setInverseSymmetric(*this);
    inv.multiplyVector(b, v);
}

__forceinline void hkMatrix3d::addDiagonal(const hkSimdDouble64 &diag) {
    m_col0.addMul(hkVector4d::getConstant<HK_QUADREAL_1000>(), diag);
    m_col1.addMul(hkVector4d::getConstant<HK_QUADREAL_0100>(), diag);
    m_col2.addMul(hkVector4d::getConstant<HK_QUADREAL_0010>(), diag);
}

__forceinline void hkMatrix3d::multiplyVector(const hkVector4d &vb, hkVector4d &result) const {
    const hkSimdDouble64 xb = vb.getComponent<0>();
    const hkSimdDouble64 yb = vb.getComponent<1>();
    const hkSimdDouble64 zb = vb.getComponent<2>();
    hkVector4d t0;
    t0.setMul(m_col0, xb);
    t0.addMul(m_col1, yb);
    t0.addMul(m_col2, zb);
    result = t0;
}

__forceinline void hkMatrix3d::_addMul(const hkSimdDouble64 &s, const hkMatrix3d &m) {
    m_col0.addMul(m.m_col0, s);
    m_col1.addMul(m.m_col1, s);
    m_col2.addMul(m.m_col2, s);
}

__forceinline void hkMatrix3d::setZero() {
    m_col0.setZero();
    m_col1.setZero();
    m_col2.setZero();
}

__forceinline void hkMatrix3d::setIdentity() {
    m_col0 = hkVector4d::getConstant<HK_QUADREAL_1000>();
    m_col1 = hkVector4d::getConstant<HK_QUADREAL_0100>();
    m_col2 = hkVector4d::getConstant<HK_QUADREAL_0010>();
}

__forceinline const hkMatrix3d &hkMatrix3d::getIdentity() {
    return reinterpret_cast<const hkMatrix3d &>(g_vectordConstants[HK_QUADREAL_1000]);
}
