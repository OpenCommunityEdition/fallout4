#pragma once

__forceinline hkFourTransposedPointsf::hkFourTransposedPointsf() {
    m_vertices[0].setZero();
    m_vertices[1].setZero();
    m_vertices[2].setZero();
}

__forceinline void hkFourTransposedPointsf::set(const hkVector4f &v0, const hkVector4f &v1, const hkVector4f &v2, const hkVector4f &v3) {
    hkVector4f x = v0;
    hkVector4f y = v1;
    hkVector4f z = v2;
    hkVector4f w = v3;
    HK_TRANSPOSE4f(x, y, z, w);
    m_vertices[0] = x;
    m_vertices[1] = y;
    m_vertices[2] = z;
}

__forceinline void hkFourTransposedPointsf::extractWithW(const hkVector4f &w, hkVector4f &v0, hkVector4f &v1, hkVector4f &v2, hkVector4f &v3) const {
    v0 = m_vertices[0];
    v1 = m_vertices[1];
    v2 = m_vertices[2];
    v3 = w;
    HK_TRANSPOSE4f(v0, v1, v2, v3);
}

__forceinline void hkFourTransposedPointsf::extract(hkVector4f &v0, hkVector4f &v1, hkVector4f &v2, hkVector4f &v3) const {
    hkVector4f zero;
    zero.setZero();
    extractWithW(zero, v0, v1, v2, v3);
}

__forceinline void hkFourTransposedPointsf::setAll(const hkVector4f &v) {
    m_vertices[0].setBroadcast<0>(v);
    m_vertices[1].setBroadcast<1>(v);
    m_vertices[2].setBroadcast<2>(v);
}

__forceinline void hkFourTransposedPointsf::setSub(const hkFourTransposedPointsf &v, const hkFourTransposedPointsf &a) {
    m_vertices[0].setSub(v.m_vertices[0], a.m_vertices[0]);
    m_vertices[1].setSub(v.m_vertices[1], a.m_vertices[1]);
    m_vertices[2].setSub(v.m_vertices[2], a.m_vertices[2]);
}

__forceinline void hkFourTransposedPointsf::setSub(const hkFourTransposedPointsf &v, const hkVector4f &a) {
    const hkSimdFloat32 x = a.getComponent<0>();
    const hkSimdFloat32 y = a.getComponent<1>();
    const hkSimdFloat32 z = a.getComponent<2>();
    m_vertices[0].setSub(v.m_vertices[0], x);
    m_vertices[1].setSub(v.m_vertices[1], y);
    m_vertices[2].setSub(v.m_vertices[2], z);
}

__forceinline void hkFourTransposedPointsf::setSub(const hkVector4f &v, const hkFourTransposedPointsf &a) {
    hkFourTransposedPointsf all;
    all.setAll(v);
    setSub(all, a);
}

__forceinline void hkFourTransposedPointsf::setAdd(const hkFourTransposedPointsf &v, const hkFourTransposedPointsf &a) {
    m_vertices[0].setAdd(v.m_vertices[0], a.m_vertices[0]);
    m_vertices[1].setAdd(v.m_vertices[1], a.m_vertices[1]);
    m_vertices[2].setAdd(v.m_vertices[2], a.m_vertices[2]);
}

__forceinline void hkFourTransposedPointsf::setMulC(const hkFourTransposedPointsf &v, const hkVector4f &a) {
    const hkSimdFloat32 x = a.getComponent<0>();
    const hkSimdFloat32 y = a.getComponent<1>();
    const hkSimdFloat32 z = a.getComponent<2>();
    m_vertices[0].setMul(v.m_vertices[0], x);
    m_vertices[1].setMul(v.m_vertices[1], y);
    m_vertices[2].setMul(v.m_vertices[2], z);
}

__forceinline void hkFourTransposedPointsf::setMulT(const hkFourTransposedPointsf &v, const hkVector4f &a) {
    m_vertices[0].setMul(v.m_vertices[0], a);
    m_vertices[1].setMul(v.m_vertices[1], a);
    m_vertices[2].setMul(v.m_vertices[2], a);
}

__forceinline void hkFourTransposedPointsf::setMul(const hkFourTransposedPointsf &v, const hkSimdFloat32 &a) {
    m_vertices[0].setMul(v.m_vertices[0], a);
    m_vertices[1].setMul(v.m_vertices[1], a);
    m_vertices[2].setMul(v.m_vertices[2], a);
}

__forceinline void hkFourTransposedPointsf::setMul(const hkFourTransposedPointsf &v, const hkFourTransposedPointsf &a) {
    m_vertices[0].setMul(v.m_vertices[0], a.m_vertices[0]);
    m_vertices[1].setMul(v.m_vertices[1], a.m_vertices[1]);
    m_vertices[2].setMul(v.m_vertices[2], a.m_vertices[2]);
}

__forceinline void hkFourTransposedPointsf::setMin(const hkFourTransposedPointsf &v, const hkFourTransposedPointsf &a) {
    m_vertices[0].setMin(v.m_vertices[0], a.m_vertices[0]);
    m_vertices[1].setMin(v.m_vertices[1], a.m_vertices[1]);
    m_vertices[2].setMin(v.m_vertices[2], a.m_vertices[2]);
}

__forceinline void hkFourTransposedPointsf::setMax(const hkFourTransposedPointsf &v, const hkFourTransposedPointsf &a) {
    m_vertices[0].setMax(v.m_vertices[0], a.m_vertices[0]);
    m_vertices[1].setMax(v.m_vertices[1], a.m_vertices[1]);
    m_vertices[2].setMax(v.m_vertices[2], a.m_vertices[2]);
}

__forceinline void hkFourTransposedPointsf::dot3(const hkFourTransposedPointsf &a, hkVector4f &dotOut) const {
    hkVector4f dots;
    dots.setMul(m_vertices[0], a.m_vertices[0]);
    dots.addMul(m_vertices[1], a.m_vertices[1]);
    dotOut.setAddMul(dots, m_vertices[2], a.m_vertices[2]);
}

__forceinline void hkFourTransposedPointsf::dot3(const hkVector4f &a, hkVector4f &dotOut) const {
    hkVector4f dots;
    dots.setMul(m_vertices[0], a.getComponent<0>());
    dots.addMul(m_vertices[1], a.getComponent<1>());
    dotOut.setAddMul(dots, m_vertices[2], a.getComponent<2>());
}

__forceinline void hkFourTransposedPointsf::add(const hkFourTransposedPointsf &a) {
    m_vertices[0].add(a.m_vertices[0]);
    m_vertices[1].add(a.m_vertices[1]);
    m_vertices[2].add(a.m_vertices[2]);
}

__forceinline void hkFourTransposedPointsf::sub(const hkFourTransposedPointsf &a) {
    m_vertices[0].sub(a.m_vertices[0]);
    m_vertices[1].sub(a.m_vertices[1]);
    m_vertices[2].sub(a.m_vertices[2]);
}

__forceinline void hkFourTransposedPointsf::sub(const hkVector4f &a) {
    setSub(*this, a);
}

__forceinline void hkFourTransposedPointsf::mul(const hkFourTransposedPointsf &a) {
    m_vertices[0].mul(a.m_vertices[0]);
    m_vertices[1].mul(a.m_vertices[1]);
    m_vertices[2].mul(a.m_vertices[2]);
}

__forceinline void hkFourTransposedPointsf::mul(const hkSimdFloat32 &a) {
    m_vertices[0].mul(a);
    m_vertices[1].mul(a);
    m_vertices[2].mul(a);
}

__forceinline void hkFourTransposedPointsf::setAddMulT(const hkFourTransposedPointsf &v, const hkFourTransposedPointsf &u, const hkVector4f &a) {
    m_vertices[0].setAddMul(v.m_vertices[0], u.m_vertices[0], a);
    m_vertices[1].setAddMul(v.m_vertices[1], u.m_vertices[1], a);
    m_vertices[2].setAddMul(v.m_vertices[2], u.m_vertices[2], a);
}

__forceinline void hkFourTransposedPointsf::setSubMulT(const hkFourTransposedPointsf &v, const hkFourTransposedPointsf &u, const hkVector4f &a) {
    m_vertices[0].setSubMul(v.m_vertices[0], u.m_vertices[0], a);
    m_vertices[1].setSubMul(v.m_vertices[1], u.m_vertices[1], a);
    m_vertices[2].setSubMul(v.m_vertices[2], u.m_vertices[2], a);
}

__forceinline void hkFourTransposedPointsf::addMulT(const hkFourTransposedPointsf &u, const hkVector4f &a) {
    setAddMulT(*this, u, a);
}

__forceinline void hkFourTransposedPointsf::subMulT(const hkFourTransposedPointsf &u, const hkVector4f &a) {
    setSubMulT(*this, u, a);
}

__forceinline void hkFourTransposedPointsf::mulT(const hkVector4f &a) {
    m_vertices[0].mul(a);
    m_vertices[1].mul(a);
    m_vertices[2].mul(a);
}

__forceinline void hkFourTransposedPointsf::flipSigns(const hkVector4f &a) {
    m_vertices[0].setFlipSign(m_vertices[0], a);
    m_vertices[1].setFlipSign(m_vertices[1], a);
    m_vertices[2].setFlipSign(m_vertices[2], a);
}

__forceinline void hkFourTransposedPointsf::setSelect(const hkVector4fComparison &mask, const hkFourTransposedPointsf &trueVecs, const hkFourTransposedPointsf &falseVecs) {
    m_vertices[0].setSelect(mask, trueVecs.m_vertices[0], falseVecs.m_vertices[0]);
    m_vertices[1].setSelect(mask, trueVecs.m_vertices[1], falseVecs.m_vertices[1]);
    m_vertices[2].setSelect(mask, trueVecs.m_vertices[2], falseVecs.m_vertices[2]);
}

__forceinline void hkFourTransposedPointsf::_setTransformedInverseDir(const hkMatrix3f &m, const hkFourTransposedPointsf &v) {
    const hkVector4f c0 = m.getColumn<0>();
    const hkVector4f c1 = m.getColumn<1>();
    const hkVector4f c2 = m.getColumn<2>();
    hkVector4f v0;
    hkVector4f v1;
    hkVector4f v2;
    v0.setMul(v.m_vertices[0], c0.getComponent<0>());
    v0.addMul(v.m_vertices[1], c0.getComponent<1>());
    v0.addMul(v.m_vertices[2], c0.getComponent<2>());
    v1.setMul(v.m_vertices[0], c1.getComponent<0>());
    v1.addMul(v.m_vertices[1], c1.getComponent<1>());
    v1.addMul(v.m_vertices[2], c1.getComponent<2>());
    v2.setMul(v.m_vertices[0], c2.getComponent<0>());
    v2.addMul(v.m_vertices[1], c2.getComponent<1>());
    v2.addMul(v.m_vertices[2], c2.getComponent<2>());
    m_vertices[0] = v0;
    m_vertices[1] = v1;
    m_vertices[2] = v2;
}

__forceinline void hkFourTransposedPointsf::_setRotatedDir(const hkMatrix3f &m, const hkFourTransposedPointsf &v) {
    const hkVector4f c0 = m.getColumn<0>();
    const hkVector4f c1 = m.getColumn<1>();
    const hkVector4f c2 = m.getColumn<2>();
    hkVector4f v0;
    hkVector4f v1;
    hkVector4f v2;
    v0.setMul(v.m_vertices[0], c0.getComponent<0>());
    v0.addMul(v.m_vertices[1], c1.getComponent<0>());
    v0.addMul(v.m_vertices[2], c2.getComponent<0>());
    v1.setMul(v.m_vertices[0], c0.getComponent<1>());
    v1.addMul(v.m_vertices[1], c1.getComponent<1>());
    v1.addMul(v.m_vertices[2], c2.getComponent<1>());
    v2.setMul(v.m_vertices[0], c0.getComponent<2>());
    v2.addMul(v.m_vertices[1], c1.getComponent<2>());
    v2.addMul(v.m_vertices[2], c2.getComponent<2>());
    m_vertices[0] = v0;
    m_vertices[1] = v1;
    m_vertices[2] = v2;
}

__forceinline void hkFourTransposedPointsf::_setTransformedInversePos(const hkTransformf &t, const hkFourTransposedPointsf &v) {
    hkFourTransposedPointsf relative;
    relative.setSub(v, t.getTranslation());
    setTransformedInverseDir(t.getRotation(), relative);
}
