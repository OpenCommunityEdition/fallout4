#pragma once

__forceinline hkVector4d &hkTransformd::getColumn(int x) {
    return reinterpret_cast<hkVector4d *>(this)[x];
}

__forceinline const hkVector4d &hkTransformd::getColumn(int x) const {
    return reinterpret_cast<const hkVector4d *>(this)[x];
}

template <int I>
__forceinline const hkVector4d &hkTransformd::getColumn() const {
    return reinterpret_cast<const hkVector4d *>(this)[I];
}

template <int I>
__forceinline void hkTransformd::setColumn(const hkVector4d &c) {
    reinterpret_cast<hkVector4d *>(this)[I] = c;
}

__forceinline void hkTransformd::setTranslation(const hkVector4d &v) {
    m_translation = v;
}

__forceinline hkRotationd &hkTransformd::getRotation() {
    return m_rotation;
}

__forceinline const hkRotationd &hkTransformd::getRotation() const {
    return m_rotation;
}

__forceinline hkVector4d &hkTransformd::getTranslation() {
    return m_translation;
}

__forceinline const hkVector4d &hkTransformd::getTranslation() const {
    return m_translation;
}

__forceinline void hkVector4d::_setTransformedPos(const hkTransformd &t, const hkVector4d &b) {
    hkVector4d tb;
    tb._setRotatedDir(t.getRotation(), b);
    setAdd(tb, t.getTranslation());
}

__forceinline void hkVector4d::_setTransformedInversePos(const hkTransformd &t, const hkVector4d &b) {
    hkVector4d d;
    d.setSub(b, t.getColumn<3>());
    _setRotatedInverseDir(t.getRotation(), d);
}

__forceinline void hkTransformd::setRotation(const hkRotationd &rotation) {
    m_rotation = rotation;
}

__forceinline void hkTransformd::setRotation(const hkQuaterniond &rotation) {
    m_rotation.set(rotation);
}

__forceinline double &hkTransformd::operator()(int r, int c) {
    return getColumn(c)(r);
}

__forceinline const double &hkTransformd::operator()(int r, int c) const {
    return getColumn(c)(r);
}

template <int ROW, int COL>
__forceinline void hkTransformd::setElement(const hkSimdDouble64 &s) {
    getColumn(COL).setComponent<ROW>(s);
}

__forceinline void hkTransformd::set(const hkQuaterniond &r, const hkVector4d &t) {
    m_rotation.set(r);
    m_translation = t;
}

__forceinline void hkTransformd::set(const hkRotationd &r, const hkVector4d &t) {
    m_rotation = r;
    m_translation = t;
}

__forceinline const hkTransformd &hkTransformd::getIdentity() {
    return reinterpret_cast<const hkTransformd &>(g_vectordConstants[HK_QUADREAL_1000]);
}

__forceinline void hkTransformd::setIdentity() {
    m_rotation.setIdentity();
    m_translation.setZero();
}

__forceinline void hkTransformd::_setInverse(const hkTransformd &t) {
    m_rotation._setTranspose(t.m_rotation);
    hkVector4d negTranslation;
    negTranslation.setNeg<4>(t.m_translation);
    m_translation._setRotatedDir(m_rotation, negTranslation);
}

__forceinline void hkTransformd::_setMulInverseMul(const hkTransformd &bTa, const hkTransformd &bTc) {
    for (int i = 3; i >= 0; i--) {
        getColumn(i)._setRotatedInverseDir(bTa.getRotation(), bTc.getColumn(i));
    }
    m_translation._setTransformedInversePos(bTa, bTc.m_translation);
}

__forceinline void hkTransformd::setRows4(const hkVector4d &r0, const hkVector4d &r1, const hkVector4d &r2, const hkVector4d &r3) {
    hkVector4d c0 = r0;
    hkVector4d c1 = r1;
    hkVector4d c2 = r2;
    hkVector4d c3 = r3;
    HK_TRANSPOSE4d(c0, c1, c2, c3);
    getColumn(0) = c0;
    getColumn(1) = c1;
    getColumn(2) = c2;
    getColumn(3) = c3;
}
