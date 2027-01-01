#pragma once

__forceinline hkVector4f &hkTransformf::getColumn(int x) {
    return reinterpret_cast<hkVector4f *>(this)[x];
}

__forceinline const hkVector4f &hkTransformf::getColumn(int x) const {
    return reinterpret_cast<const hkVector4f *>(this)[x];
}

template <int I>
__forceinline const hkVector4f &hkTransformf::getColumn() const {
    return reinterpret_cast<const hkVector4f *>(this)[I];
}

template <int I>
__forceinline void hkTransformf::setColumn(const hkVector4f &c) {
    reinterpret_cast<hkVector4f *>(this)[I] = c;
}

__forceinline void hkTransformf::setTranslation(const hkVector4f &v) {
    m_translation = v;
}

__forceinline hkRotationf &hkTransformf::getRotation() {
    return m_rotation;
}

__forceinline const hkRotationf &hkTransformf::getRotation() const {
    return m_rotation;
}

__forceinline hkVector4f &hkTransformf::getTranslation() {
    return m_translation;
}

__forceinline const hkVector4f &hkTransformf::getTranslation() const {
    return m_translation;
}

__forceinline void hkVector4f::_setTransformedPos(const hkTransformf &t, const hkVector4f &b) {
    const __m128 x = _mm_mul_ps(t.getColumn<0>().m_quad, _mm_shuffle_ps(b.m_quad, b.m_quad, 0));
    const __m128 y = _mm_mul_ps(t.getColumn<1>().m_quad, _mm_shuffle_ps(b.m_quad, b.m_quad, 0x55));
    const __m128 z = _mm_mul_ps(t.getColumn<2>().m_quad, _mm_shuffle_ps(b.m_quad, b.m_quad, 0xaa));
    m_quad = _mm_add_ps(_mm_add_ps(_mm_add_ps(x, y), z), t.getColumn<3>().m_quad);
}

__forceinline void hkVector4f::_setTransformedInversePos(const hkTransformf &t, const hkVector4f &b) {
    hkVector4f d;
    d.setSub(b, t.getColumn<3>());
    _setRotatedInverseDir(t.getRotation(), d);
}

__forceinline void hkTransformf::setRotation(const hkRotationf &rotation) {
    m_rotation = rotation;
}

__forceinline void hkTransformf::setRotation(const hkQuaternionf &rotation) {
    m_rotation.set(rotation);
}

__forceinline float &hkTransformf::operator()(int r, int c) {
    return getColumn(c)(r);
}

__forceinline const float &hkTransformf::operator()(int r, int c) const {
    return getColumn(c)(r);
}

template <int ROW, int COL>
__forceinline void hkTransformf::setElement(const hkSimdFloat32 &s) {
    getColumn(COL).setComponent<ROW>(s);
}

__forceinline void hkTransformf::set(const hkQuaternionf &r, const hkVector4f &t) {
    m_rotation.set(r);
    m_translation = t;
}

__forceinline void hkTransformf::set(const hkRotationf &r, const hkVector4f &t) {
    m_rotation = r;
    m_translation = t;
}

__forceinline const hkTransformf &hkTransformf::getIdentity() {
    return reinterpret_cast<const hkTransformf &>(g_vectorfConstants[HK_QUADREAL_1000]);
}

__forceinline void hkTransformf::setIdentity() {
    m_rotation.setIdentity();
    m_translation.setZero();
}

__forceinline void hkTransformf::_setInverse(const hkTransformf &t) {
    m_rotation._setTranspose(t.m_rotation);
    hkVector4f negTranslation;
    negTranslation.setNeg<4>(t.m_translation);
    m_translation._setRotatedDir(m_rotation, negTranslation);
}

__forceinline void hkTransformf::_setMulInverseMul(const hkTransformf &bTa, const hkTransformf &bTc) {
    for (int i = 3; i >= 0; i--) {
        getColumn(i)._setRotatedInverseDir(bTa.getRotation(), bTc.getColumn(i));
    }
    m_translation._setTransformedInversePos(bTa, bTc.m_translation);
}

__forceinline void hkTransformf::setRows4(const hkVector4f &r0, const hkVector4f &r1, const hkVector4f &r2, const hkVector4f &r3) {
    hkVector4f c0 = r0;
    hkVector4f c1 = r1;
    hkVector4f c2 = r2;
    hkVector4f c3 = r3;
    HK_TRANSPOSE4f(c0, c1, c2, c3);
    getColumn(0) = c0;
    getColumn(1) = c1;
    getColumn(2) = c2;
    getColumn(3) = c3;
}
