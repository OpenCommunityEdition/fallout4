#pragma once

__forceinline const hkVector4d &hkMatrix4d::getColumn(int i) const {
    return (&m_col0)[i];
}

__forceinline hkVector4d &hkMatrix4d::getColumn(int i) {
    return (&m_col0)[i];
}

__forceinline void hkMatrix4d::setColumn(int i, const hkVector4d &c) {
    (&m_col0)[i] = c;
}

template <int I>
__forceinline const hkVector4d &hkMatrix4d::getColumn() const {
    return (&m_col0)[I];
}

template <int I>
__forceinline void hkMatrix4d::setColumn(const hkVector4d &c) {
    (&m_col0)[I] = c;
}

__forceinline double &hkMatrix4d::operator()(int row, int col) {
    return getColumn(col)(row);
}

__forceinline const double &hkMatrix4d::operator()(int row, int col) const {
    return getColumn(col)(row);
}

template <int ROW, int COL>
__forceinline const hkSimdDouble64 hkMatrix4d::getElement() const {
    return getColumn<COL>().template getComponent<ROW>();
}

__forceinline void hkMatrix4d::setRows(const hkVector4d &r0, const hkVector4d &r1, const hkVector4d &r2, const hkVector4d &r3) {
    hkVector4d c0 = r0;
    hkVector4d c1 = r1;
    hkVector4d c2 = r2;
    hkVector4d c3 = r3;
    HK_TRANSPOSE4d(c0, c1, c2, c3);
    m_col0 = c0;
    m_col1 = c1;
    m_col2 = c2;
    m_col3 = c3;
}

__forceinline void hkMatrix4d::getRows(hkVector4d &r0, hkVector4d &r1, hkVector4d &r2, hkVector4d &r3) const {
    hkVector4d c0 = m_col0;
    hkVector4d c1 = m_col1;
    hkVector4d c2 = m_col2;
    hkVector4d c3 = m_col3;
    HK_TRANSPOSE4d(c0, c1, c2, c3);
    r0 = c0;
    r1 = c1;
    r2 = c2;
    r3 = c3;
}

__forceinline void hkMatrix4d::setCols(const hkVector4d &c0, const hkVector4d &c1, const hkVector4d &c2, const hkVector4d &c3) {
    m_col0 = c0;
    m_col1 = c1;
    m_col2 = c2;
    m_col3 = c3;
}

__forceinline void hkMatrix4d::operator=(const hkMatrix4d &m) {
    m_col0 = m.m_col0;
    m_col1 = m.m_col1;
    m_col2 = m.m_col2;
    m_col3 = m.m_col3;
}

__forceinline void hkMatrix4d::getCols(hkVector4d &c0, hkVector4d &c1, hkVector4d &c2, hkVector4d &c3) const {
    c0 = m_col0;
    c1 = m_col1;
    c2 = m_col2;
    c3 = m_col3;
}

__forceinline void hkMatrix4d::getRow(int i, hkVector4d &r) const {
    r.set(m_col0(i), m_col1(i), m_col2(i), m_col3(i));
}

template <int I>
__forceinline void hkMatrix4d::getRow(hkVector4d &r) const {
    r.set(m_col0.getComponent<I>(), m_col1.getComponent<I>(), m_col2.getComponent<I>(), m_col3.getComponent<I>());
}

__forceinline void hkMatrix4d::setZero() {
    m_col0.setZero();
    m_col1.setZero();
    m_col2.setZero();
    m_col3.setZero();
}

__forceinline void hkMatrix4d::setDiagonal(const hkVector4d &v) {
    m_col0.setMul(v, hkVector4d::getConstant<HK_QUADREAL_1000>());
    m_col1.setMul(v, hkVector4d::getConstant<HK_QUADREAL_0100>());
    m_col2.setMul(v, hkVector4d::getConstant<HK_QUADREAL_0010>());
    m_col3.setMul(v, hkVector4d::getConstant<HK_QUADREAL_0001>());
}

__forceinline void hkMatrix4d::getDiagonal(hkVector4d &v) const {
    v.setZero();
    v.addMul(m_col0, hkVector4d::getConstant<HK_QUADREAL_1000>());
    v.addMul(m_col1, hkVector4d::getConstant<HK_QUADREAL_0100>());
    v.addMul(m_col2, hkVector4d::getConstant<HK_QUADREAL_0010>());
    v.addMul(m_col3, hkVector4d::getConstant<HK_QUADREAL_0001>());
}

__forceinline void hkMatrix4d::setIdentity() {
    m_col0 = hkVector4d::getConstant<HK_QUADREAL_1000>();
    m_col1 = hkVector4d::getConstant<HK_QUADREAL_0100>();
    m_col2 = hkVector4d::getConstant<HK_QUADREAL_0010>();
    m_col3 = hkVector4d::getConstant<HK_QUADREAL_0001>();
}

__forceinline void hkMatrix4d::transformPosition(const hkVector4d &positionIn, hkVector4d &positionOut) const {
    const hkSimdDouble64 x = positionIn.getComponent<0>();
    const hkSimdDouble64 y = positionIn.getComponent<1>();
    const hkSimdDouble64 z = positionIn.getComponent<2>();
    hkVector4d r;
    r.setAddMul(m_col3, m_col0, x);
    r.addMul(m_col1, y);
    r.addMul(m_col2, z);
    positionOut = r;
}

__forceinline void hkMatrix4d::multiplyVector(const hkVector4d &vectorIn, hkVector4d &resultOut) const {
    const hkSimdDouble64 x = vectorIn.getComponent<0>();
    const hkSimdDouble64 y = vectorIn.getComponent<1>();
    const hkSimdDouble64 z = vectorIn.getComponent<2>();
    const hkSimdDouble64 w = vectorIn.getComponent<3>();
    hkVector4d r;
    r.setMul(m_col0, x);
    r.addMul(m_col1, y);
    r.addMul(m_col2, z);
    r.addMul(m_col3, w);
    resultOut = r;
}

__forceinline void hkMatrix4d::transformDirection(const hkVector4d &directionIn, hkVector4d &directionOut) const {
    const hkSimdDouble64 x = directionIn.getComponent<0>();
    const hkSimdDouble64 y = directionIn.getComponent<1>();
    const hkSimdDouble64 z = directionIn.getComponent<2>();
    hkVector4d r;
    r.setMul(m_col0, x);
    r.addMul(m_col1, y);
    r.addMul(m_col2, z);
    directionOut = r;
}

__forceinline const hkMatrix4d &hkMatrix4d::getIdentity() {
    return reinterpret_cast<const hkMatrix4d &>(g_vectordConstants[HK_QUADREAL_1000]);
}

// Both have 0, 0, 0, 1 for their last row.
__forceinline void hkMatrix4d::setMulAffine(const hkMatrix4d &a, const hkMatrix4d &b) {
    const hkVector4d a0 = a.getColumn<0>();
    const hkVector4d a1 = a.getColumn<1>();
    const hkVector4d a2 = a.getColumn<2>();
    hkVector4d c0;
    hkVector4d c1;
    hkVector4d c2;
    hkVector4d c3;
    c0.setMul(a0, b.getElement<0, 0>());
    c1.setMul(a0, b.getElement<0, 1>());
    c2.setMul(a0, b.getElement<0, 2>());
    c3.setAddMul(a.getColumn<3>(), a0, b.getElement<0, 3>());
    c0.addMul(a1, b.getElement<1, 0>());
    c1.addMul(a1, b.getElement<1, 1>());
    c2.addMul(a1, b.getElement<1, 2>());
    c3.addMul(a1, b.getElement<1, 3>());
    c0.addMul(a2, b.getElement<2, 0>());
    c1.addMul(a2, b.getElement<2, 1>());
    c2.addMul(a2, b.getElement<2, 2>());
    c3.addMul(a2, b.getElement<2, 3>());
    setCols(c0, c1, c2, c3);
}

__forceinline unsigned int hkMatrix4d::isApproximatelyIdentity(const hkSimdDouble64 &epsilon) const {
    hkVector4d d0;
    hkVector4d d1;
    hkVector4d d2;
    hkVector4d d3;
    d0.setSub(m_col0, hkVector4d::getConstant<HK_QUADREAL_1000>());
    d0.setAbs(d0);
    d1.setSub(m_col1, hkVector4d::getConstant<HK_QUADREAL_0100>());
    d1.setAbs(d1);
    d2.setSub(m_col2, hkVector4d::getConstant<HK_QUADREAL_0010>());
    d2.setAbs(d2);
    d3.setSub(m_col3, hkVector4d::getConstant<HK_QUADREAL_0001>());
    d3.setAbs(d3);
    d0.setMax(d0, d1);
    d2.setMax(d2, d3);
    d0.setMax(d0, d2);
    hkVector4d epsilonV;
    epsilonV.setAll(epsilon);
    return d0.lessEqual(epsilonV).allAreSet<hkVector4ComparisonMask::MASK_XYZW>();
}

__forceinline void hkMatrix4d::setMul(const hkMatrix4d &a, const hkMatrix4d &b) {
    const hkVector4d a0 = a.getColumn<0>();
    const hkVector4d a1 = a.getColumn<1>();
    const hkVector4d a2 = a.getColumn<2>();
    const hkVector4d a3 = a.getColumn<3>();
    hkVector4d c0;
    hkVector4d c1;
    hkVector4d c2;
    hkVector4d c3;
    c0.setMul(b.getElement<0, 0>(), a0);
    c1.setMul(b.getElement<0, 1>(), a0);
    c2.setMul(b.getElement<0, 2>(), a0);
    c3.setMul(b.getElement<0, 3>(), a0);
    c0.addMul(b.getElement<1, 0>(), a1);
    c1.addMul(b.getElement<1, 1>(), a1);
    c2.addMul(b.getElement<1, 2>(), a1);
    c3.addMul(b.getElement<1, 3>(), a1);
    c0.addMul(b.getElement<2, 0>(), a2);
    c1.addMul(b.getElement<2, 1>(), a2);
    c2.addMul(b.getElement<2, 2>(), a2);
    c3.addMul(b.getElement<2, 3>(), a2);
    c0.addMul(b.getElement<3, 0>(), a3);
    c1.addMul(b.getElement<3, 1>(), a3);
    c2.addMul(b.getElement<3, 2>(), a3);
    c3.addMul(b.getElement<3, 3>(), a3);
    setCols(c0, c1, c2, c3);
}

__forceinline void hkMatrix4d::setMul(const hkSimdDouble64 &scale, const hkMatrix4d &a) {
    m_col0.setMul(a.m_col0, scale);
    m_col1.setMul(a.m_col1, scale);
    m_col2.setMul(a.m_col2, scale);
    m_col3.setMul(a.m_col3, scale);
}

__forceinline void hkMatrix4d::mul(const hkSimdDouble64 &scale) {
    m_col0.mul(scale);
    m_col1.mul(scale);
    m_col2.mul(scale);
    m_col3.mul(scale);
}

__forceinline void hkMatrix4d::resetFourthRow() {
    m_col0.zeroComponent<3>();
    m_col1.zeroComponent<3>();
    m_col2.zeroComponent<3>();
    m_col3.setW(hkSimdDouble64::getConstant<HK_QUADREAL_1>());
}

__forceinline void hkMatrix4d::set(const hkTransformd &t) {
    m_col0 = t.getColumn<0>();
    m_col1 = t.getColumn<1>();
    m_col2 = t.getColumn<2>();
    m_col3 = t.getColumn<3>();
    resetFourthRow();
}

__forceinline void hkMatrix4d::get(hkTransformd &t) const {
    t.setColumn<0>(m_col0);
    t.setColumn<1>(m_col1);
    t.setColumn<2>(m_col2);
    t.setColumn<3>(m_col3);
}

__forceinline void hkMatrix4d::_add(const hkMatrix4d &a) {
    m_col0.add(a.m_col0);
    m_col1.add(a.m_col1);
    m_col2.add(a.m_col2);
    m_col3.add(a.m_col3);
}
